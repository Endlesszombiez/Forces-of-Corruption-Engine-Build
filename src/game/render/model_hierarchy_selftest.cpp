#include "game/render/model_access.hpp"
#include "model_hierarchy.hpp"
#include "core/hook.hpp"
namespace game {
namespace {
struct FixtureModel { RenderTypeObject Base; RenderTypeDescriptor* Type; ModelHierarchyOwner* Owner; RenderTypeObject* Alternate; unsigned Calls; bool Replace; };
RenderTypeDescriptor* Get_Fixture_Type(RenderTypeObject* self) {
    auto* model=reinterpret_cast<FixtureModel*>(self);++model->Calls;
    if(model->Replace) model->Owner->Model=model->Alternate;
    return model->Type;
}
}
void Run_Model_Hierarchy_Selftest(FILE* out) {
    RenderTypeVTable table{};table.Get_Type=Get_Fixture_Type;
    auto* target=engine::graphics::Hierarchy_Type<RenderTypeDescriptor>();
    for(unsigned depth=0;depth<6;++depth)for(unsigned matched=0;matched<2;++matched)for(unsigned replace=0;replace<2;++replace) {
        RenderTypeDescriptor chain[6]{};
        for(unsigned i=0;i<depth;++i)chain[i].Parent=(i+1<depth)?chain+i+1:(matched?target:nullptr);
        ModelHierarchyOwner owner{};RenderTypeObject alternate{};
        FixtureModel model{{&table},depth?chain:(matched?target:nullptr),&owner,&alternate,0,replace!=0};
        owner.Model=&model.Base;
        void* result=reimpl::call<void*>(0x1402648b0,&owner);
        std::fprintf(out,"hierarchy_model %u %u %u %u %u %u\n",depth,matched,replace,result==&model.Base,result==nullptr,model.Calls);
        std::fprintf(out,"hierarchy_owner %u\n",owner.Model==&alternate);
    }
    ModelHierarchyOwner empty{};
    std::fprintf(out,"hierarchy_empty %u\n",reimpl::call<void*>(0x1402648b0,&empty)==nullptr);
}
}
