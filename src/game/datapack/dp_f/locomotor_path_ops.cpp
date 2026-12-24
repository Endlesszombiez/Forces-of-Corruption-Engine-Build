#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/sum_of_squares_sqrt.hpp"
#include <bit>
#include <xmmintrin.h>
namespace {
__declspec(noinline) float Add(float a,float b) { return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b))); }
__declspec(noinline) float Sub(float a,float b) { return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b))); }
__declspec(noinline) float Mul(float a,float b) { return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b))); }
__declspec(noinline) float Max(float current,float previous) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(current),_mm_set_ss(previous))); }
float Segment_Length(const LocomotorPathKey& first,const LocomotorPathKey& second) {
    const auto y=Sub(second.Position[1],first.Position[1]);
    const auto x=Sub(second.Position[0],first.Position[0]);
    const auto z=Sub(second.Position[2],first.Position[2]);
    return leaf_math::Sqrt_Sum_Of_Squares(Add(Add(Mul(y,y),Mul(x,x)),Mul(z,z)));
}
}
void LocomotorSubObject::Add_Unique_Word(std::int32_t value) {
    const auto word=static_cast<std::uint32_t>(value);
    for(const auto current:Words) if(current==word) return;
    Words.push_back(word);
}
REIMPL_METHOD(0x14054e6d0, LocomotorSubObject, Add_Unique_Word);
bool LocomotorSubObject::Contains_Word(std::int32_t value) {
    const auto word=static_cast<std::uint32_t>(value);
    for(const auto current:Words) if(current==word) return true;
    return false;
}
REIMPL_METHOD(0x1405501d0, LocomotorSubObject, Contains_Word);
float LocomotorSubObject::Maximum_Key_Scalar() {
    float maximum=0.0f;
    const auto count=Keys.size();
    for(std::uint32_t index=0;index<count;++index)
        maximum=Max(std::bit_cast<float>(Keys[index].Value_18),maximum);
    return maximum;
}
REIMPL_METHOD(0x14054f5b0, LocomotorSubObject, Maximum_Key_Scalar);
void LocomotorSubObject::Extend_Last_Key(float distance) {
    // COMISS rejects negative values but lets unordered values reach the math.
    if (distance<0.0f || Keys.size()<2) return;
    const auto count=static_cast<std::uint32_t>(Keys.size());
    auto x=Sub(Keys[count-1].Position[0],Keys[count-2].Position[0]);
    auto y=Sub(Keys[count-1].Position[1],Keys[count-2].Position[1]);
    float z=0.0f;
    const auto length=leaf_math::Sqrt_Sum_Of_Squares(Add(Add(Mul(x,x),Mul(y,y)),0.0f));
    if(length>0.0f) {
        const auto inverse=1.0f/length;
        x=Mul(x,inverse);y=Mul(inverse,y);z=Mul(inverse,0.0f);
    }
    auto& last=Keys[count-1];
    const auto new_y=Add(Mul(y,distance),last.Position[1]);
    const auto new_x=Add(Mul(x,distance),last.Position[0]);
    const auto new_z=Add(Mul(z,distance),last.Position[2]);
    last.Position[1]=new_y;last.Position[0]=new_x;last.Position[2]=new_z;
}
REIMPL_METHOD(0x14054f030, LocomotorSubObject, Extend_Last_Key);
float LocomotorSubObject::Distance_At_Key(std::uint32_t index,float fraction) {
    const auto count=Keys.size();
    if(count==0) return 0.0f;
    auto stop=index;
    if(count<=index) stop=static_cast<std::uint32_t>(count)-1;
    float distance=0.0f;
    for(std::uint64_t current=0;current<stop;++current)
        distance=Add(distance,Segment_Length(Keys[current+1],Keys[current]));
    if(index<count-1)
        distance=Add(Mul(Segment_Length(Keys[index],Keys[std::uint32_t(index+1)]),fraction),distance);
    return distance;
}
REIMPL_METHOD(0x14054f9d0, LocomotorSubObject, Distance_At_Key);

void LocomotorSubObject::Insert_Position(const float* position,std::uint32_t index) {
    LocomotorPathKey key{};
    key.Position[0]=position[0];key.Position[1]=position[1];key.Position[2]=position[2];
    key.Value_2c=0x3fffff;
    const auto where=index<Keys.size()?Keys.begin()+index:Keys.end();
    Keys.insert(where,key);
}
REIMPL_METHOD(0x140550130, LocomotorSubObject, Insert_Position);
namespace {
__declspec(noinline) float Div(float a,float b) {return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a),_mm_set_ss(b)));}
void Copy_Position(float* destination,const float* source) {
    destination[0]=source[0];destination[1]=source[1];destination[2]=source[2];
}
}
bool LocomotorSubObject::Advance_Position(float distance,std::uint32_t* index,float* fraction,float* output) {
    if(distance<0.0f) return false;
    float position[3];
    leaf::Interpolate_Path_Position_CS(this,position,*index,*fraction);
    Copy_Position(output,position);
    // The retail routine has no empty-vector guard before subtracting one.
    if(*index<Keys.size()-1 && distance>0.0f) {
        while(true) {
            const auto current=*index;
            const auto next=std::uint32_t(current+1);
            const auto x=Sub(Keys[next].Position[0],Keys[current].Position[0]);
            const auto y=Sub(Keys[next].Position[1],Keys[current].Position[1]);
            const auto z=Sub(Keys[next].Position[2],Keys[current].Position[2]);
            const auto length=leaf_math::Sqrt_Sum_Of_Squares(Add(Add(Mul(x,x),Mul(y,y)),Mul(z,z)));
            const auto remaining=Mul(Sub(1.0f,*fraction),length);
            if(!(distance>remaining)) {
                const auto updated=Add(Div(distance,length),*fraction);
                *fraction=updated;
                leaf::Interpolate_Path_Position_CS(this,position,*index,updated);
                Copy_Position(output,position);
                break;
            }
            ++*index;
            distance=Sub(distance,remaining);
            *fraction=0.0f;
            Copy_Position(output,Keys[*index].Position);
            if(*index==Keys.size()-1 || !(distance>0.0f)) break;
        }
    }
    return true;
}
REIMPL_METHOD(0x14054ff50, LocomotorSubObject, Advance_Position);

namespace {
__declspec(noinline) float Min(float a,float b) {return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
bool LocomotorSubObject::Sample_Distance(float distance,std::uint32_t* index,float* fraction,float* output) {
    if(Keys.empty()) return false;
    float accumulated=0.0f;
    for(std::uint32_t current=0;std::uint64_t(current)<Keys.size()-1;++current) {
        const auto next=std::uint32_t(current+1);
        const auto length=Segment_Length(Keys[next],Keys[current]);
        if(Add(length,accumulated)>=distance) {
            *index=current;
            float amount=0.0f;
            if(length>0.0f) {
                const auto ratio=Div(Sub(distance,accumulated),length);
                if(!(0.0f>ratio)) amount=Min(1.0f,ratio);
            }
            *fraction=amount;
            if(0.0001>double(amount)) *fraction=0.0f;
            else if(double(amount)>0.9999) *fraction=1.0f;
            const auto f=*fraction;
            const auto z=Add(Mul(Sub(Keys[next].Position[2],Keys[current].Position[2]),f),Keys[current].Position[2]);
            const auto y=Add(Mul(Sub(Keys[next].Position[1],Keys[current].Position[1]),f),Keys[current].Position[1]);
            const auto x=Add(Mul(Sub(Keys[next].Position[0],Keys[current].Position[0]),f),Keys[current].Position[0]);
            output[2]=z;output[1]=y;output[0]=x;
            return true;
        }
        accumulated=Add(accumulated,length);
    }
    if(Keys.size()==1) {
        *index=0;*fraction=0.0f;
        Copy_Position(output,Keys[0].Position);
    } else {
        const auto remaining=Sub(distance,accumulated);
        const auto last=std::uint32_t(Keys.size()-1),previous=std::uint32_t(Keys.size()-2);
        const auto x=Keys[last].Position[0],y=Keys[last].Position[1],z=Keys[last].Position[2];
        float direction[3]={Sub(x,Keys[previous].Position[0]),Sub(y,Keys[previous].Position[1]),Sub(z,Keys[previous].Position[2])};
        leaf::Normalize_Vector3_Fast_BP(direction);
        const auto outz=Add(Mul(direction[2],remaining),z);
        const auto outy=Add(Mul(direction[1],remaining),y);
        const auto outx=Add(x,Mul(direction[0],remaining));
        output[2]=outz;output[1]=outy;output[0]=outx;
        *index=static_cast<std::uint32_t>(Keys.size())-1;*fraction=1.0f;
    }
    return false;
}
REIMPL_METHOD(0x14054ead0, LocomotorSubObject, Sample_Distance);

bool LocomotorSubObject::Sample_Position_And_Direction(float distance,float* position,float* direction) {
    std::uint32_t index=0;float fraction=0.0f;
    const bool sampled=Sample_Distance(distance,&index,&fraction,position);
    if(!sampled) return sampled;
    const auto count=Keys.size();
    if(count>1) {
        if(index>=count-1) index=static_cast<std::uint32_t>(count)-2;
        const auto next=std::uint32_t(index+1);
        float delta[3]={Sub(Keys[next].Position[0],Keys[index].Position[0]),
            Sub(Keys[next].Position[1],Keys[index].Position[1]),Sub(Keys[next].Position[2],Keys[index].Position[2])};
        if(delta[0]!=0.0f || delta[1]!=0.0f || delta[2]!=0.0f) {
            leaf::Normalize_Vector3_Fast_BP(delta);
            direction[0]=delta[0];direction[2]=delta[2];direction[1]=delta[1];
        }
    }
    return sampled;
}
REIMPL_METHOD(0x14054eee0, LocomotorSubObject, Sample_Position_And_Direction);
