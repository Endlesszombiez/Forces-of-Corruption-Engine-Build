// Full-engine vertex registry entry points, linked directly by native tests.
#include "game/model/vertex_types.hpp"
#include "game/model/vertex_declarations.hpp"
#include "game/render/device_state.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "core/hook.hpp"
namespace leaf {
std::uintptr_t Initialize_Vertex_Declarations_NR() {
    if(FAILED(model::Initialize_Vertex_Types())) return 0;
    if(FAILED(model::Initialize_Vertex_Declarations(engine::graphics::Device()))) return 0;
    return reinterpret_cast<std::uintptr_t>(model::Vertex_Declaration(model::Vertex_Declaration_Count-1));
}
void Clear_Vertex_Interfaces_OJ() { model::Clear_Vertex_Types();model::Clear_Vertex_Declarations(); }
void* Get_Global_Table_Entry_RY(std::int32_t index) { return model::Vertex_Declaration(static_cast<std::size_t>(index)); }
std::int32_t Find_Vertex_Type_Name_OE(const char* name) { return model::Find_Vertex_Type(name); }
bool Vertex_Type_Has_Skin_OD(std::int32_t index) { auto* type=model::Get_Vertex_Type(index);return type && type->Methods->Has_Skin(type); }
std::uint32_t Vertex_Type_Size_LV(std::int32_t index) { auto* type=model::Get_Vertex_Type(index);return type ? type->Methods->Size(type) : 0; }
std::uint32_t Vertex_Type_Format_LV(std::int32_t index) { auto* type=model::Get_Vertex_Type(index);return type ? type->Methods->Format(type) : 0; }
std::uint32_t Vertex_Type_Read_Position_LV(std::int32_t index,const void* packed,void* out) { auto* type=model::Get_Vertex_Type(index);return type ? type->Methods->Position(type,packed,out) : 0; }
std::uint32_t Vertex_Type_Read_Normal_LV(std::int32_t index,const void* packed,void* out) { auto* type=model::Get_Vertex_Type(index);return type ? type->Methods->Normal(type,packed,out) : 0; }
std::uint32_t Vertex_Type_Pack_LV(std::int32_t index,void* packed,const void* general) { auto* type=model::Get_Vertex_Type(index);return type ? type->Methods->Pack(type,packed,general) : 0; }
REIMPL_REPLACE(0x14017ba90,leaf::Initialize_Vertex_Declarations_NR);
REIMPL_REPLACE(0x14017c2f0,leaf::Clear_Vertex_Interfaces_OJ);
REIMPL_REPLACE(0x14017c4f0,leaf::Get_Global_Table_Entry_RY);
REIMPL_REPLACE(0x14017c3d0,leaf::Find_Vertex_Type_Name_OE);
REIMPL_REPLACE(0x14017c4b0,leaf::Vertex_Type_Has_Skin_OD);
REIMPL_REPLACE(0x14017c470,leaf::Vertex_Type_Size_LV);
REIMPL_REPLACE(0x14017c490,leaf::Vertex_Type_Format_LV);
REIMPL_REPLACE(0x14017c510,leaf::Vertex_Type_Read_Position_LV);
REIMPL_REPLACE(0x14017c530,leaf::Vertex_Type_Read_Normal_LV);
REIMPL_REPLACE(0x14017c550,leaf::Vertex_Type_Pack_LV);
REIMPL_REPLACE(0x14017c570,model::Unpack_Vertex);
}
