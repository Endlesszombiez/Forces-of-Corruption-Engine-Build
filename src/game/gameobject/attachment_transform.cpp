#include "core/hook.hpp"
#include "attachment_transform.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstring>
namespace {
struct Vector3BU{float X,Y,Z;};struct Matrix34BU{float Rows[3][4];};
struct AttachmentTypeBU{std::uint8_t Pad[0x4c];std::uint8_t UseBone;};
struct AttachmentBU{std::uint8_t Pad[0x20];AttachmentTypeBU* Type;std::uint32_t Unknown28;std::int32_t Bone;};
struct ObjectBU{std::uint8_t Pad[0x78];Vector3BU Position;std::uint8_t Pad84[0x21c];void* Render;std::uint8_t Pad2a8[0x28];DynamicVectorClass<AttachmentBU*>* Attachments;};
struct MatrixModel{std::uint8_t Pad[0xe8];void* Matrices;};
struct MatrixStore{std::uint8_t Pad[8];std::int32_t Count;std::uint8_t Padc[0x1c];std::uint32_t (*Data)[12];};
struct RotationOwner{std::uint8_t Pad[0x10];ObjectBU* Object;std::uint8_t Pad18[0x20];std::int32_t Bone;};
static_assert(offsetof(ObjectBU,Position)==0x78&&offsetof(ObjectBU,Render)==0x2a0&&offsetof(ObjectBU,Attachments)==0x2d0);
static_assert(offsetof(AttachmentBU,Type)==0x20&&offsetof(AttachmentBU,Bone)==0x2c&&offsetof(AttachmentTypeBU,UseBone)==0x4c);
static_assert(offsetof(MatrixModel,Matrices)==0xe8&&offsetof(MatrixStore,Count)==8&&offsetof(MatrixStore,Data)==0x28);
static_assert(offsetof(RotationOwner,Object)==0x10&&offsetof(RotationOwner,Bone)==0x38);
template<class T>T Slot(void* p,unsigned i){return reinterpret_cast<T>((*static_cast<void***>(p))[i]);}
}
namespace leaf {
void* Get_Attachment_Position_BU(void* self, void* output, std::int32_t index) {
 auto* object=static_cast<ObjectBU*>(self); auto* out=static_cast<Vector3BU*>(output);
 auto* attachments=object->Attachments;
 if(attachments && index>=0 && index<attachments->ActiveCount) {
  auto* attachment=attachments->Vector[index];
  if(attachment && attachment->Type->UseBone && attachment->Bone!=-1) {
   auto* render=game::Get_Hierarchy_Model(object->Render); Matrix34BU transform;
   if(static_cast<std::uint8_t>(leaf::alHModel_Copy_Matrix_NF(render,attachment->Bone,&transform))==1) {
    out->X=transform.Rows[0][3]; out->Z=transform.Rows[2][3]; out->Y=transform.Rows[1][3]; return out;
   }
  }
 }
 out->X=object->Position.X; out->Y=object->Position.Y; out->Z=object->Position.Z; return out;
}
REIMPL_REPLACE(0x140396ce0,Get_Attachment_Position_BU);
bool alHModel_Copy_Matrix_NF(void* self, std::int32_t index, void* matrix) {
    auto* output = static_cast<std::uint32_t*>(matrix);
    auto* model = static_cast<MatrixModel*>(self);
    if (index >= 0 && index < static_cast<MatrixStore*>(model->Matrices)->Count) {
        // alHModel slot 15, 14012c7c0: update matrices, only rcx read at entry.
        Slot<std::uintptr_t (*)(void*)>(self, 15)(self);
        auto* source = static_cast<MatrixStore*>(model->Matrices)->Data[index];
        for (int i = 0; i < 12; ++i) output[i] = source[i];
        return true;
    }
    output[2] = output[3] = output[4] = output[7] = output[8] = output[9] = 0;
    output[0] = output[5] = output[10] = 0x3f800000;
    output[1] = output[6] = output[11] = 0;
    return false;
}
REIMPL_REPLACE(0x14012d2c0, leaf::alHModel_Copy_Matrix_NF);
}
namespace engine::gameobject {
void* Attachment_Rotation(void* self,void* output) {
    auto* owner=static_cast<RotationOwner*>(self);
    void* model=game::Get_Hierarchy_Model(owner->Object->Render);
    float matrix[12];
    if(!leaf::alHModel_Copy_Matrix_NF(model,owner->Bone,matrix)){
        std::memset(output,0,12);return output;
    }
    const float direction[3]{matrix[0],matrix[4],matrix[8]};
    const float origin[3]{};
    return leaf::Direction_To_Euler_BV(output,origin,direction);
}
REIMPL_REPLACE(0x140383af0,Attachment_Rotation);
}
