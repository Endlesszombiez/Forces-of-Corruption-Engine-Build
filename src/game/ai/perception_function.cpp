#include "perception_function.hpp"
#include "perception_expression.hpp"
#include "perceptual_wrappers.hpp"
#include "literal_index.hpp"
#include <algorithm>
#include "game/simulation/work_profile.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <bit>
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <optional>
#include "game/application/development_session.hpp"
#include <new>
#include <stdexcept>
#include <vector>
namespace engine::ai {
using perception_detail::Expression;
using perception_detail::Expression_Kind;
using perception_detail::Operation;
struct Perception_Program_Node {
    Expression_Kind Kind = Expression_Kind::Number;
    Operation Operator = Operation::Add;
    bool LiteralList = false;
    double Value = 0;
    game_stl::String Text{};
    std::vector<std::int32_t> Path, Keys;
    Perception_Program_Node() { game_stl::Construct_Empty(&Text); }
    ~Perception_Program_Node() { game_stl::Tidy(&Text); }
};
namespace {
Perception_Function_Services services{};
struct Evaluation_State {
    const void* Table;
    Perception_Evaluator_Map Parameters;
    double Value;
    std::uint32_t State, Padding;
    const Perception_Context* Context;
    const std::int32_t* First;
    const std::int32_t* Last;
    std::uint64_t Index;
};
static_assert(sizeof(Evaluation_State)==0x78);
static_assert(offsetof(Evaluation_State,Parameters)==8 && offsetof(Evaluation_State,Value)==0x48);
static_assert(offsetof(Evaluation_State,Context)==0x58 && offsetof(Evaluation_State,First)==0x60);
static_assert(offsetof(Evaluation_State,Last)==0x68 && offsetof(Evaluation_State,Index)==0x70);
struct State_Owner {
    Evaluation_State Value{};
    State_Owner() {
        try { leaf::Construct_Perception_Bindings_QF(&Value); }
        catch(...) { if(Value.Parameters.Head)leaf::Destroy_Perception_Bindings_VT(&Value);throw; }
    }
    State_Owner(const State_Owner&)=delete;
    ~State_Owner() { leaf::Destroy_Perception_Bindings_VT(&Value); }
    // Clear has already performed all Lua releases. Retain only a pristine
    // eight-bucket map in the invoking expression. Reentrant calls always
    // get separate storage, including calls from a release callback.
    bool Reset() noexcept {
        auto& m=Value.Parameters;
        if (m.Size || m.Mask!=7 || m.MaxIndex!=8 || m.MaxLoadFactor!=1 ||
            m.Head->Next!=m.Head || m.Head->Prev!=m.Head ||
            m.BucketsEnd-m.BucketsBegin!=16 || m.BucketsCapacity!=m.BucketsEnd) return false;
        for (auto p=m.BucketsBegin;p!=m.BucketsEnd;++p) if (*p!=m.Head) return false;
        Value.Value=0;
        Value.State=Value.Padding=0;
        Value.Context=nullptr;
        Value.First=Value.Last=nullptr;
        Value.Index=0;
        return true;
    }
};
struct Function_Table { void* (*Delete)(void*,std::uint32_t); };
const Function_Table function_table{Delete_Perception_Function};
void Delete_Node(Perception_Program_Node* p) noexcept {
    if(p) { p->~Perception_Program_Node(); game_stl::Game_Delete(p,sizeof(*p)); }
}
using Node_Owner = std::unique_ptr<Perception_Program_Node,decltype(&Delete_Node)>;
Node_Owner New_Node() {
    auto* storage=game_stl::Game_New(sizeof(Perception_Program_Node));
    try { return Node_Owner(new(storage) Perception_Program_Node,Delete_Node); }
    catch(...) { game_stl::Game_Delete(storage,sizeof(Perception_Program_Node));throw; }
}
void Append(Perception_Function& function,Node_Owner node) {
    auto& values=function.Nodes;
    if(values.Last==values.End) {
        const auto size=values.First?static_cast<std::size_t>(values.Last-values.First):0;
        const auto capacity=values.First?static_cast<std::size_t>(values.End-values.First):0;
        if(capacity>std::numeric_limits<std::size_t>::max()/sizeof(void*)/2)throw std::bad_array_new_length();
        const auto next=capacity?capacity*2:4;
        auto** data=static_cast<Perception_Program_Node**>(game_stl::Allocate_Bytes(next*sizeof(void*)));
        if(size)std::memcpy(data,values.First,size*sizeof(void*));
        if(values.First)game_stl::Deallocate_Bytes(values.First,capacity*sizeof(void*));
        values={data,data+size,data+next};
    }
    *values.Last++=node.release();
}
std::string Trim(std::string value) {
    const auto begin=value.find_first_not_of(" \t\r\n");
    if(begin==std::string::npos)return {};
    return value.substr(begin,value.find_last_not_of(" \t\r\n")-begin+1);
}
bool Token(const std::string& name,std::int32_t& token) {
    using Find=bool(*)(void*,const std::string*,std::int32_t*);
    return (*static_cast<Find**>(services.Tokens))[4](services.Tokens,&name,&token);
}
bool Compile(const Expression& expression,Perception_Function& function) {
    auto node=New_Node();node->Kind=expression.Kind;node->Operator=expression.Operator;
    switch(expression.Kind) {
    case Expression_Kind::Number:node->Value=expression.Number;break;
    case Expression_Kind::String: {
        std::string text=expression.Text;
        // 1800259e0 uppercases the unquoted string; it is not just a copy.
        for(auto& c:text)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        leaf::Assign_String_TA(&node->Text,text.data(),text.size());
        node->Value=std::bit_cast<double>(reinterpret_cast<std::uint64_t>(&node->Text));
        break;
    }
    case Expression_Kind::Conversion: {
        const std::string type=Trim(expression.Text),value=Trim(expression.Value);
        const auto* conversion=services.Conversion(type);
        std::uint64_t bits=0;
        using Convert=bool(*)(const Perception_Conversion*,const std::string*,std::uint64_t*);
        if(!conversion || !(*reinterpret_cast<Convert* const*>(conversion))[1](conversion,&value,&bits)) {
            Report_Perception_Error(function.Name.c_str(),"Unknown perception conversion constant");return false;
        }
        // Integer/enumeration payloads are bit-carried, never numerically cast.
        node->Value=std::bit_cast<double>(bits);break;
    }
    case Expression_Kind::Lookup: {
        bool success=true;
        for(const auto& part:expression.Path) {
            std::int32_t token=-1;
            if(Token(part,token))node->Path.push_back(token);else success=false;
        }
        for(std::size_t i=0;i<expression.Parameter_Names.size();++i) {
            std::int32_t token=-1;
            if(!Token(expression.Parameter_Names[i],token))success=false;
            else {node->Keys.push_back(token);if(!Compile(expression.Children[i],function))success=false;}
        }
        if(!success) {Report_Perception_Error(function.Name.c_str(),"Unknown lookup token or invalid parameter");return false;}
        node->LiteralList=node->Path.size()==3 && !node->Keys.empty() &&
            node->Keys.size()==expression.Children.size() &&
            std::all_of(node->Keys.begin(),node->Keys.end(),[&](auto key){return key==node->Keys.front();}) &&
            std::all_of(expression.Children.begin(),expression.Children.end(),[](const auto& child){
                return child.Kind==Expression_Kind::String;
            });
        break;
    }
    case Expression_Kind::Call: {
        // The recovered named-call compiler emits arguments before checking
        // the function name, and does not propagate argument compile failures.
        for(const auto& child:expression.Children)(void)Compile(child,function);
        auto name=Trim(expression.Text);
        for(auto& c:name)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if(name!="clamp") {Report_Perception_Error(function.Name.c_str(),"Unknown perception arithmetic function");return false;}
        node->Kind=Expression_Kind::Arithmetic;node->Operator=Operation::Clamp;break;
    }
    case Expression_Kind::Arithmetic:
        for(const auto& child:expression.Children)if(!Compile(child,function))return false;
        break;
    }
    Append(function,std::move(node));return true;
}
// Every program node pushes at most one operand. Each invocation owns its
// scratch, including recursive lookups. Large mod expressions remain dynamic.
class Operand_Stack {
    double local[32];
    std::unique_ptr<double[]> large;
    double* data;
    std::size_t used=0;
public:
    std::optional<State_Owner> bindings;
    explicit Operand_Stack(std::size_t nodes)
        : large(nodes>32 ? new double[nodes] : nullptr), data(large ? large.get() : local) {}
    std::size_t size() const noexcept { return used; }
    double back() const noexcept { return data[used-1]; }
    void pop_back() noexcept { --used; }
    void push_back(double value) noexcept { data[used++]=value; }
    void consume(unsigned count) noexcept { used-=count; }
    std::span<const double> values() const noexcept { return {data,used}; }
};
bool Execute(const Perception_Program_Node& node,Operand_Stack& stack,const Perception_Context* context,const char* name) {
    if(node.Kind==Expression_Kind::Arithmetic) {
        double value;
        const auto status=perception_detail::Evaluate_Arithmetic(node.Operator,stack.values(),value,services.Random);
        if(status!=perception_detail::Arithmetic_Result::Success) {Report_Perception_Error(name,"Invalid perception arithmetic operands");return false;}
        stack.consume(perception_detail::Operand_Count(node.Operator));stack.push_back(value);return true;
    }
    if(node.Kind!=Expression_Kind::Lookup) {stack.push_back(node.Value);return true;}
    if(stack.size()<node.Keys.size()) {Report_Perception_Error(name,"Missing perception parameter operand");return false;}
    simulation::Work_Profile::Hit(simulation::Work_Profile::Lookup);
    simulation::Work_Profile::Token timing(node.Path.empty() ? -1 : node.Path.back());
    static const auto mode=development::Background() ? development::Environment("EAW_FORK_BINDINGS") : "";
    static const bool verify=mode=="verify" || mode=="verify-index";
    static const bool probe=mode=="literal" || mode=="index" || verify;
    static const bool reuse=mode=="1" || probe;
    double predicted=0;
    const bool hit=probe && node.LiteralList && Try_Literal_Type(context,node.Path.data(),node.Keys[0],
        stack.values().last(node.Keys.size()),predicted);
    if (hit) {
        simulation::Work_Profile::Hit(simulation::Work_Profile::Literal);
        if (!verify) {
            stack.consume(static_cast<unsigned>(node.Keys.size()));
            stack.push_back(predicted);
            return true;
        }
    }
    if (stack.bindings) simulation::Work_Profile::Hit(simulation::Work_Profile::Reused);
    else stack.bindings.emplace();
    auto& state=*stack.bindings;
    state.Value.Context=context;state.Value.First=node.Path.data();state.Value.Last=node.Path.data()+node.Path.size();state.Value.Index=0;
    auto& binding=*reinterpret_cast<Perception_Evaluation_State*>(&state.Value);
    for(auto i=node.Keys.size();i>0;--i) {
        const double value=stack.back();stack.pop_back();
        (void)((binding.*services.Add)(node.Keys[i-1],value));
    }
    double result=0;
    const bool success=services.Evaluate(context,binding,result);
    (binding.*services.Clear)();
    if (!reuse || !state.Reset()) stack.bindings.reset();
    if (hit) {
        if (!success || std::memcmp(&result,&predicted,sizeof result)!=0)
            throw std::logic_error("Literal type cache mismatch");
        static thread_local unsigned long long checked=0;
        ++checked;
        if (!(checked & (checked-1)))
            std::fprintf(stderr,"Fork literal verified=%llu\n",checked);
    }
    if(success)stack.push_back(result);
    return success;
}
struct Token_String_Owner {
    game_stl::String Text{};
    Token_String_Owner() {game_stl::Construct_Empty(&Text);}
    ~Token_String_Owner() {game_stl::Tidy(&Text);}
};
}
void Configure_Perception_Functions(const Perception_Function_Services& value) {
    if(!value.Tokens || !value.Evaluate || !value.Hash || !value.Random || !value.Conversion || !value.Add || !value.Clear)
        throw std::invalid_argument("Incomplete perception host callbacks");
    services=value;
}
void Report_Perception_Error(const char* name,const char* message) {
    // Background validation must never open the original modal MessageBox.
    std::fprintf(stderr,"Perception error [%s]: %s\n",name,message);
    if(auto* log=std::fopen("PerceptionErrors.txt","ab")) {
        std::fprintf(log,"Perception error [%s]: %s\r\n",name,message);std::fclose(log);
    }
}
void Reset_Perception_Function(Perception_Function* function) noexcept {
    Literal_Index::Retire_Programs();
    for(auto* current=function->Nodes.First;current!=function->Nodes.Last;++current)Delete_Node(*current);
    function->Nodes.Last=function->Nodes.First;
}
void* Delete_Perception_Function(void* value,std::uint32_t flags) {
    auto* function=static_cast<Perception_Function*>(value);
    Reset_Perception_Function(function);game_stl::Tidy(&function->Name);
    if(function->Nodes.First)game_stl::Free_Storage(&function->Nodes);
    if(flags&1)game_stl::Game_Delete(function,sizeof(*function));
    return value;
}
Perception_Function* Build_Perception_Function(const std::string& expression,const std::string& name) {
    Expression tree;perception_detail::Parse_Error error;
    if(!perception_detail::Parse_Expression(expression,tree,error)) {Report_Perception_Error(name.c_str(),error.Message.c_str());return nullptr;}
    auto* function=static_cast<Perception_Function*>(game_stl::Game_New(sizeof(Perception_Function)));
    *function={};function->Table=&function_table;game_stl::Construct_Empty(&function->Name);
    try {
        if(!Compile(tree,*function)) {Delete_Perception_Function(function,1);return nullptr;}
        leaf::Assign_String_TA(&function->Name,name.data(),name.size());return function;
    } catch(...) {Delete_Perception_Function(function,1);throw;}
}
bool Rebuild_Perception_Function(Perception_Function* function,const std::string& expression) {
    Expression tree;perception_detail::Parse_Error error;
    if(!perception_detail::Parse_Expression(expression,tree,error)) {Report_Perception_Error(function->Name.c_str(),error.Message.c_str());return false;}
    Reset_Perception_Function(function);
    try {
        if(Compile(tree,*function))return true;
        Reset_Perception_Function(function);return false;
    } catch(...) {Reset_Perception_Function(function);throw;}
}
bool Evaluate_Perception_Function(const Perception_Function* function,const Perception_Context* context,double* output) {
    if(!services.Hash)throw std::logic_error("Perception host callbacks are not bound");
    simulation::Work_Profile::Span cost(simulation::Work_Profile::Evaluate);
    services.Hash(*context,*function);
    Operand_Stack stack(function->Nodes.size());
    for(auto* current=function->Nodes.First;current!=function->Nodes.Last;++current)
        if(!Execute(**current,stack,context,function->Name.c_str()))return false;
    if(stack.size()!=1)return false;
    *output=stack.back();return true;
}
const game_stl::String* Perception_Function_Token_Name(const Perception_Function* function) {
    static Token_String_Owner storage;
    const std::string text="Function_"+std::string(function->Name.c_str(),function->Name.Size);
    leaf::Assign_String_TA(&storage.Text,text.data(),text.size());return &storage.Text;
}
}
