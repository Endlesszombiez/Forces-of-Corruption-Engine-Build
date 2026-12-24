#include "game/application/movement_probe.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_ae/entry12_lookup.hpp"
#include "game/leaf/leaf_jc/owner_kind_query.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/config/game_constants.hpp"
#include "game/config/production.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Indirect-call recovery group pl. Descriptive names where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_pl.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/root_class.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_api.hpp"
#include "fleet_tolls.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <emmintrin.h>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class Fn> Fn Slot(void* self, std::size_t index) { return (*static_cast<Fn**>(self))[index]; }
std::int32_t Truncate(float x) { return _mm_cvttss_si32(_mm_set_ss(x)); }
float Min(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Max(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Abs(float a) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(a)&0x7fffffffu); }
struct Vec3 { float X,Y,Z; };
FIELD(Vec3,X,0); FIELD(Vec3,Y,4); FIELD(Vec3,Z,8); static_assert(sizeof(Vec3)==12);
struct Bounds { Vec3 Center,Extent; }; FIELD(Bounds,Extent,12); static_assert(sizeof(Bounds)==24);
// GameObjectClass layout from 388720 and the assigned routines.
struct Object {
    void* Vtable; std::uint8_t Pad08[0x48]; std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner;
    std::uint8_t Pad5C[0x1c]; Vec3 Position; std::uint8_t Pad84[0x24];
    struct Motion* Transform; std::uint8_t PadB0[0x60]; void* Team;
    std::uint8_t Pad118[0x98]; struct Index* Selection;
    std::uint8_t Pad1B8[0xe0]; struct Type* ObjectType; void* Model;
    std::uint8_t Pad2A8[8]; Object* Container; std::uint8_t Pad2B8[0x7d];
    std::int8_t FleetId; std::uint8_t Pad336; std::int8_t TransportId;
    std::int8_t ProductionId; std::uint8_t Pad339[0xf]; std::int8_t TeamId;
};
FIELD(Object,Vtable,0); FIELD(Object,Id,0x50); FIELD(Object,Owner,0x58); FIELD(Object,Position,0x78);
FIELD(Object,Transform,0xa8); FIELD(Object,Team,0x110); FIELD(Object,Selection,0x1b0);
FIELD(Object,ObjectType,0x298); FIELD(Object,Model,0x2a0); FIELD(Object,Container,0x2b0);
FIELD(Object,FleetId,0x335); FIELD(Object,TransportId,0x337); FIELD(Object,ProductionId,0x338); FIELD(Object,TeamId,0x348);
struct Motion { std::uint8_t Pad[0x14]; Vec3 Velocity; }; FIELD(Motion,Velocity,0x14);
struct Index { std::uint8_t Pad[8]; std::int32_t Value; }; FIELD(Index,Value,8);
struct Type {
    std::uint8_t Pad0[0x384]; float Acceleration; std::uint8_t Pad388[0x628]; float Tolerance;
    std::uint8_t Pad9B4[0x438]; float Priority; std::uint8_t PadDF0[0x1560]; std::int32_t CheapBribe,ExpensiveBribe;
    std::uint8_t Pad2358[0xcb8]; float Modifier[2];
};
FIELD(Type,Acceleration,0x384); FIELD(Type,Tolerance,0x9b0); FIELD(Type,Priority,0xdec);
FIELD(Type,CheapBribe,0x2350); FIELD(Type,ExpensiveBribe,0x2354); FIELD(Type,Modifier,0x3010);
struct Faction { std::uint8_t Pad[0x10b]; std::uint8_t CanPay,EasilyBribed; };
FIELD(Faction,CanPay,0x10b); FIELD(Faction,EasilyBribed,0x10c);
struct Player {
    std::uint8_t Pad0[0x62]; std::uint8_t Human; std::uint8_t Pad63[5]; Faction* FactionData;
    float Credits; std::uint8_t Pad74[0x2ec]; void* Adjustment; std::uint8_t Pad368[0x58]; std::uint8_t Free;
};
FIELD(Player,Human,0x62); FIELD(Player,FactionData,0x68); FIELD(Player,Credits,0x70); FIELD(Player,Adjustment,0x360); FIELD(Player,Free,0x3c0);
struct Adjustment { std::uint8_t Pad0[0x2c]; float Space,Land; std::uint8_t Pad34[0x18]; float Cost; };
FIELD(Adjustment,Space,0x2c); FIELD(Adjustment,Land,0x30); FIELD(Adjustment,Cost,0x4c);
Player* Player_By_Id(std::int32_t id) { return static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id)); }
void* Interface(Object* object,std::int32_t id) {
    // GameObjectClass IRootClass slot 2, implementation 140395ac0.
    return static_cast<IRootClass*>(static_cast<void*>(object))->Get_Interface(id);
}
struct Behavior { std::uint8_t Pad[0x28]; Object* Owner; }; FIELD(Behavior,Owner,0x28);
// The original nonrecursive contents query copied these direct members into
// a temporary vector. Effective type queries only read the member records.
std::optional<std::int32_t> Transit_Cost(BehaviorClass* behavior, GameObjectClass* planet, Player* payer) {
    auto* fleet = behavior ? behavior->Owner : nullptr;
    if (!fleet || !fleet->FleetData || !payer || !payer->FactionData || !planet || !planet->PlanetaryData)
        return std::nullopt;
    auto* recipient = Player_By_Id(planet->OwnerIndex);
    if (!recipient || !recipient->FactionData) return std::nullopt;
    auto* surface = static_cast<BehaviorClass*>(planet->Get_Interface(3));
    if (!surface || surface->Owner != planet) return std::nullopt;
    const auto& members = fleet->FleetData->Objects;
    if (leaf::Planetary_Find_Owner_NF(surface) == payer) return 0;

    const auto base = leaf::Base_Bribe_Cost_PL(members, recipient->FactionData->EasilyBribed);
    if (!base) return std::nullopt;
    auto sum = *base;
    if (::players::Control_Source_Present<std::uint8_t, void*>(payer) == 1 && !payer->Human) {
        auto* adjustment = static_cast<Adjustment*>(leaf::Get_Adjustment_KZ(payer->Adjustment));
        if (!adjustment) return std::nullopt;
        const float scaled = static_cast<float>(sum) * adjustment->Cost;
        if (!(scaled >= 0.0f && scaled < 0x1p31f)) return std::nullopt;
        sum = Truncate(scaled);
    }
    return sum;
}

Player* Fleet_Payer(BehaviorClass* fleet) {
    return fleet && fleet->Owner ? Player_By_Id(fleet->Owner->OwnerIndex) : nullptr;
}
// 72-byte per-player record: intrusive list sentinel is embedded at +8.
struct PopulationLink { PopulationLink* Previous; PopulationLink* Next; std::uint64_t Unknown; void* Member; };
FIELD(PopulationLink,Next,8); FIELD(PopulationLink,Member,0x18);
struct PopulationRecord { std::uint64_t Unknown; PopulationLink Head; std::uint8_t Pad28[0x20]; };
FIELD(PopulationRecord,Head,8); static_assert(sizeof(PopulationRecord)==0x48);
struct PopulationManager { std::uint8_t Pad0[0x20]; game::GameModeClass* Mode; std::uint8_t Pad28[0xa0]; PopulationRecord* Records; };
FIELD(PopulationManager,Mode,0x20); FIELD(PopulationManager,Records,0xc8);
// Modifier hash owner and embedded tree, read by 496f00.
struct ModifierNode { std::uint8_t Links[0x18]; std::uint8_t Tree[0x20]; }; FIELD(ModifierNode,Tree,0x18);
struct ModifierOwner { std::uint8_t Pad0[0x30]; std::int32_t PlayerId; std::uint8_t Pad34[4]; std::uint64_t HashVtable; void* Sentinel; std::uint8_t Rest[0x40]; };
FIELD(ModifierOwner,PlayerId,0x30); FIELD(ModifierOwner,HashVtable,0x38); FIELD(ModifierOwner,Sentinel,0x40);
struct BuildType { std::uint8_t Pad[0xa00]; std::uint32_t Cost; }; FIELD(BuildType,Cost,0xa00);
// GUI TextureRectClass vector and DrawTextClass/TeletypeTextClass children,
// established by 260490, 1cc020, 25b070 and 278010.
struct TextureRect { void* Vtable; std::uint8_t Rest[0x88]; }; static_assert(sizeof(TextureRect)==0x90); FIELD(TextureRect,Vtable,0);
struct TextRecord { std::uint8_t Pad[0x48]; void* Text; }; FIELD(TextRecord,Text,0x48); static_assert(sizeof(TextRecord)==0x50);
struct ListRow { std::uint64_t Keys; TextureRect Texture; TextRecord *First,*Last,*End; };
FIELD(ListRow,Texture,8); FIELD(ListRow,First,0x98); FIELD(ListRow,Last,0xa0);
struct Listbox {
    std::uint8_t Pad0[0x78]; std::uint8_t Dirty; std::uint8_t Pad79[0x2f]; ListRow** Rows;
    std::uint8_t PadB0[0x10]; std::uint8_t Enabled; std::uint8_t PadC1[0x17]; void* Scrollbar;
    std::uint8_t PadE0[0x10]; TextureRect *First,*Last; std::uint8_t Pad100[0x98]; std::int32_t Count;
};
FIELD(Listbox,Dirty,0x78); FIELD(Listbox,Rows,0xa8); FIELD(Listbox,Enabled,0xc0); FIELD(Listbox,Scrollbar,0xd8); FIELD(Listbox,First,0xf0); FIELD(Listbox,Last,0xf8); FIELD(Listbox,Count,0x198);
void Set_Color(void* object) {
    // TextureRectClass slot 5: 26f7d0; DrawTextClass 25bbd0 and
    // TeletypeTextClass 278b90: (self, const ColorClass*) with unused RAX.
    Slot<void(*)(void*,const void*)>(object,5)(object,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Gadget_Shade));
}
#undef FIELD
}

namespace leaf {
void GUIGadgetListboxClass_Reset_Colors_PL(void* pointer) {
    auto* self=static_cast<Listbox*>(pointer);
    if(self->Scrollbar) {
        // GUIGadgetVScrollbarClass slot 12 = 1401ec8e0, no extra parameters.
        Slot<void(*)(void*)>(self->Scrollbar,12)(self->Scrollbar);
        Refresh_Listbox_Scrollbar_OU(self);
    }
    if(self->Enabled) {
        for(std::int32_t i=0;i<static_cast<std::int32_t>(self->Last-self->First);++i) Set_Color(self->First+i);
        for(std::int32_t i=0;i<self->Count;++i) {
            Set_Color(&self->Rows[i]->Texture);
            if(self->Rows[i]->Last-self->Rows[i]->First!=0) {
                std::uint32_t j=0;
                do { Set_Color(self->Rows[i]->First[j].Text); ++j; }
                while(static_cast<std::uint64_t>(j)<static_cast<std::uint64_t>(self->Rows[i]->Last-self->Rows[i]->First));
            }
        }
    }
    self->Dirty=0;
}
REIMPL_REPLACE(0x1401ce200,leaf::GUIGadgetListboxClass_Reset_Colors_PL);

bool Population_Has_Capacity_PL(void* pointer,void* type,std::int32_t player,std::uint8_t includeProduction) {
    auto* self=static_cast<PopulationManager*>(pointer);
    if(!type) return false;
    Player* owner=Player_By_Id(player);
    if(!owner) return false;
    if(!owner->Human && !engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap) return true;
    std::int32_t used=0;
    if(self->Mode && self->Mode->Get_Sub_Mode_Type()==game::SubGameModeType::Galactic) {
        owner=Player_By_Id(player);
        if(owner && (owner->Human || engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap)) {
            float sum=0.0f;
            PopulationLink* head=&self->Records[player].Head;
            for(auto* link=head->Next;link!=head;link=link->Next) {
                auto* object=link->Member?reinterpret_cast<Object*>(static_cast<std::uint8_t*>(link->Member)-0x18):nullptr;
                if(!object) continue;
                auto* container=object;
                while(container && container->FleetId==-1) container=container->Container;
                if(container && !owner->Human) {
                    void* fleet=Interface(container,3);
                    if(fleet && !Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(fleet),container)) continue;
                }
                if(object->Container && static_cast<float>(Field_Pair_By_Index(GameObject_Get_Effective_Type_OV(object->Container),0))>0.0f) continue;
                sum+=static_cast<float>(Field_Pair_By_Index(GameObject_Get_Effective_Type_OV(object),0));
                if(includeProduction && object->ProductionId!=-1) {
                    void* production=Interface(object,6);
                    if(production) sum+=static_cast<float>(Total_Production_Value_CQ(production));
                }
            }
            used=Truncate(sum+0.5f);
        }
    }
    const std::uint32_t remaining=static_cast<std::uint32_t>(Count_Player_Population_OW(self,player))-static_cast<std::uint32_t>(used);
    const auto mode=static_cast<std::int32_t>(self->Mode->Get_Sub_Mode_Type());
    const auto required=Field_Pair_By_Index(type,mode);
    return (static_cast<std::int32_t>(remaining)>0?static_cast<std::int32_t>(remaining):0)>=required;
}
REIMPL_REPLACE(0x1402ac320,leaf::Population_Has_Capacity_PL);

std::optional<std::int32_t> Base_Bribe_Cost_PL(const DynamicVectorClass<GameObjectClass*>& members,
    bool easily_bribed) {
    if (members.Count() < 0 || members.Count() > members.VectorMax || (members.Count() && !members.Vector))
        return std::nullopt;
    std::int32_t sum = 0;
    for (int i = 0; i < members.Count(); ++i) {
        auto* member = members[i];
        if (!member || (member->Flags3A0 & 2)) return std::nullopt;
        auto* type = static_cast<Type*>(leaf::GameObject_Get_Effective_Type_OV(member));
        if (!type) return std::nullopt;
        const auto cost = easily_bribed ? type->CheapBribe : type->ExpensiveBribe;
        if (cost < 0 || cost > INT32_MAX - sum) return std::nullopt;
        sum += cost;
    }
    return sum;
}

std::optional<Fleet_Tolls> Quote_Fleet_Route_PL(void* registry, void* pointer,
    std::span<const std::uint32_t> path, std::int32_t player_count) {
    auto* fleet = static_cast<BehaviorClass*>(pointer);
    auto* payer = Fleet_Payer(fleet);
    if (!registry || path.size() < 2 || !payer || !payer->FactionData || !fleet->Owner->FleetData ||
        fleet->Owner->OwnerIndex >= player_count) return std::nullopt;
    Fleet_Tolls quote;
    quote.ByOwner.resize(player_count);
    for (const auto id : path.subspan(1, path.size() - 2)) {
        auto* planet = static_cast<GameObjectClass*>(Resolve_Fleet_Planet_AAM(registry, id));
        if (!planet || planet->OwnerIndex < 0 || planet->OwnerIndex >= player_count) return std::nullopt;
        const auto cost = Transit_Cost(fleet, planet, payer);
        if (!cost || *cost > INT32_MAX - quote.Total) return std::nullopt;
        quote.ByOwner[planet->OwnerIndex] += *cost;
        quote.Total += *cost;
    }
    return quote;
}

std::int32_t Contained_Object_Cost_PL(void* pointer,void* target) {
    auto* fleet = static_cast<BehaviorClass*>(pointer);
    return Transit_Cost(fleet, static_cast<GameObjectClass*>(target), Fleet_Payer(fleet)).value_or(0);
}
REIMPL_REPLACE(0x1404313e0,leaf::Contained_Object_Cost_PL);

bool Pay_Contained_Object_Cost_PL(void* pointer,void* target) {
    auto* fleet = static_cast<BehaviorClass*>(pointer);
    auto* player = Fleet_Payer(fleet);
    if (!player || !player->FactionData || !player->FactionData->CanPay ||
        !target || !Target_Field_2f4_Not_Minus_One(target)) return false;
    const auto cost = Transit_Cost(fleet, static_cast<GameObjectClass*>(target), player);
    if (!cost || !(static_cast<float>(*cost) <= player->Credits)) return false;
    Player_Add_Credits_NF(player, -static_cast<float>(*cost), 1);
    return true;
}
REIMPL_REPLACE(0x140434720,leaf::Pay_Contained_Object_Cost_PL);

float Modified_Build_Cost_PL(void* pointer,void* type) {
    if(!type) return (0x1.bc16d6p+59f);
    auto* self=static_cast<ModifierOwner*>(pointer);
    Player* player=Player_By_Id(self->PlayerId);
    if(player->Free) return (0x1.4p+2f);
    float cost=static_cast<float>(static_cast<std::uint64_t>(static_cast<BuildType*>(type)->Cost))* *engine::config::Game_Constants_Field<float,0x11734>();
    const float one=(1.0f);
    if(!player->Human && player->Adjustment) {
        float scale=one;
        auto* mode=game::Active_Game_Mode();
        std::int32_t kind=mode?static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        std::int32_t next=mode?*engine::modes::Manager_Field<std::int32_t,0x1c>():kind;
        if(kind==2) scale=static_cast<Adjustment*>(Get_Adjustment_KZ(player->Adjustment))->Space;
        else {
            mode=game::Active_Game_Mode();
            if(mode) next=static_cast<std::int32_t>(mode->Get_Sub_Mode_Type());
            if(next==1) scale=static_cast<Adjustment*>(Get_Adjustment_KZ(player->Adjustment))->Land;
        }
        cost*=scale;
    }
    float modifier=one;
    void* node=nullptr;
    Find_U64_Hash_Node_CR(&self->HashVtable,&node,reinterpret_cast<const std::uint8_t*>(&type));
    if(node!=self->Sentinel) {
        auto* record=static_cast<ModifierNode*>(node);
        Remove_Expired_Key_Records_KS(record->Tree);
        if(reimpl::original<bool(*)(void*)>(0x140282450)(record->Tree)) {
            void* next=nullptr;
            reimpl::original<void**(*)(void*,void**,void*)>(0x140496460)(&self->HashVtable,&next,node);
        } else {
            void* combine=engine::modifiers::Float_Greater_Table();
            void* compare=engine::modifiers::Float_Plus_Table();
            modifier=one-Reduce_Float_Modifiers_OV(record->Tree,&compare,&combine);
        }
    }
    void* current= *engine::modes::Manager_Field<void*,0x38>();
    float factionScale=one;
    if(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),current)) {
        bool special=false;
        void* object=Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>());
        if(object) special=Target_Field_2f4_Not_Minus_One(object);
        Player* owner=Player_By_Id(self->PlayerId);
        if(owner && owner->FactionData) factionScale=reimpl::original<float(*)(void*,std::uint32_t)>(0x14033e4a0)(owner->FactionData,special?1u:0u);
    }
    return (modifier*cost)*factionScale;
}
REIMPL_REPLACE(0x140496f00,leaf::Modified_Build_Cost_PL);
}

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct CameraPosition { std::uint8_t Pad[0x18]; Vec3 Position; }; FIELD(CameraPosition,Position,0x18);
struct Camera {
    std::uint8_t Pad0[8]; CameraPosition* Output; std::uint8_t Pad10[0x194]; float Scale,Distance;
    std::uint8_t Pad1AC[8]; float Yaw,Pitch; std::uint8_t Pad1BC[0x15c]; Object* Target;
};
FIELD(Camera,Output,8); FIELD(Camera,Scale,0x1a4); FIELD(Camera,Distance,0x1a8); FIELD(Camera,Yaw,0x1b4); FIELD(Camera,Pitch,0x1b8); FIELD(Camera,Target,0x318);
struct Matrix { float M[3][4]; }; static_assert(sizeof(Matrix)==0x30); FIELD(Matrix,M,0);
#undef FIELD
}
namespace leaf {
float Team_Adjust_Speed_PL(void* pointer,float speed,float lower,float upper) {
    auto* self=static_cast<Behavior*>(pointer);
    Object* team=self->Owner->Container;
    if(!team || team->TeamId==-1) return speed;
    void* behavior=Interface(team,22);
    auto* leader=static_cast<Object*>(Get_First_Node_Link(team->Team));
    if(!leader) return speed;
    lower=Min(lower,upper);
    Vec3 velocity=leader->Transform->Velocity;
    upper=Max(lower,upper);
    float length=foundation::Square_Root((velocity.X*velocity.X+velocity.Y*velocity.Y)+velocity.Z*velocity.Z);
    if(length>0.0f) {
        const float inverse=1.0f/length;
        velocity.Z*=inverse; velocity.X*=inverse; velocity.Y*=inverse;
    }
    auto* first=static_cast<Vec3*>(::leaf::Find_Entry12_For_Key(behavior,leader));
    Vec3 offset=*first;
    auto* second=static_cast<Vec3*>(::leaf::Find_Entry12_For_Key(behavior,self->Owner));
    Object* owner=self->Owner;
    float y=((owner->Position.Y-leader->Position.Y)+offset.Y)-second->Y;
    float z=((owner->Position.Z-leader->Position.Z)+offset.Z)-second->Z;
    float x=(offset.X+(owner->Position.X-leader->Position.X))-second->X;
    const float projected=(y*velocity.Y+velocity.X*x)+z*velocity.Z;
    const float residual=gameobject::Team_Formation_Residual(behavior);
    Vec3 ownVelocity=self->Owner->Transform->Velocity;
    const float ownLength=foundation::Square_Root((ownVelocity.X*ownVelocity.X+ownVelocity.Y*ownVelocity.Y)+ownVelocity.Z*ownVelocity.Z);
    const float low=Min(lower,ownLength);
    const float high=Max(upper,ownLength);
    const float below=(speed*speed-low*low)/(self->Owner->ObjectType->Acceleration*2.0f);
    const float above=(high*high-speed*speed)/(self->Owner->ObjectType->Acceleration*2.0f);
    auto* type=static_cast<Type*>(GameObject_Get_Effective_Type_OV(team));
    if(type->Tolerance>=Abs(residual)) return speed;
    type=static_cast<Type*>(GameObject_Get_Effective_Type_OV(team));
    if(projected>type->Tolerance) {
        if(!(below>0.0f)) return lower;
        float ratio=projected/below;
        ratio=ratio<0.0f?0.0f:Min(1.0f,ratio);
        return (1.0f-ratio)*length+ratio*lower;
    }
    type=static_cast<Type*>(GameObject_Get_Effective_Type_OV(team));
    if(-type->Tolerance>projected) {
        if(!(above>0.0f)) return upper;
        const float ratio=Max(-projected/above,0.0f);
        return (1.0f-ratio)*length+ratio*upper;
    }
    return speed;
}
REIMPL_REPLACE(0x1405ca4c0,leaf::Team_Adjust_Speed_PL);

void Camera_Orbit_Delta_PL(void* pointer,float* delta) {
    auto* self=static_cast<Camera*>(pointer);
    CameraPosition* output=self->Output;
    if(!output) { End_Cinematic_Mode(self); return; }
    delta[1]*=0.25f; delta[0]*=0.25f;
    auto* mode=game::Active_Game_Mode();
    // 7760bc is fabs(double), the arguments are widened from float.
    const float horizontal=static_cast<float>(foundation::Absolute(static_cast<double>(delta[0])));
    const float vertical=static_cast<float>(foundation::Absolute(static_cast<double>(delta[1])));
    if(!(horizontal<vertical) && !std::isnan(horizontal) && !std::isnan(vertical)) {
        float angle=delta[0];
        if(angle>360.0f) { do { angle-=360.0f; } while(angle>360.0f); delta[0]=angle; }
        if(-360.0f>=delta[0]) { angle=delta[0]; do { angle+=360.0f; } while(-360.0f>=angle); delta[0]=angle; }
        angle=self->Yaw-delta[0]; self->Yaw=angle;
        if(angle>=360.0f) { do { angle-=360.0f; } while(angle>=360.0f); self->Yaw=angle; }
        if(self->Yaw<0.0f) { angle=self->Yaw; do { angle+=360.0f; } while(0.0f>angle); self->Yaw=angle; }
    } else {
        self->Pitch=delta[1]+self->Pitch;
        mode->Get_Sub_Mode_Type();
        self->Pitch=-80.0f>self->Pitch?-80.0f:Min(80.0f,self->Pitch);
    }
    float distance=self->Distance*self->Scale;
    float high=distance,low=0.0f;
    const float pitch=self->Pitch;
    if(self->Target) {
        Bounds bounds;
        if(self->Target->Model) {
            // ModelClass slot 12 = 140264a10, (self,AABoxClass*) -> output.
            Slot<Bounds*(*)(void*,Bounds*)>(self->Target->Model,12)(self->Target->Model,&bounds);
        } else bounds=*static_cast<Bounds*>(GameObject_Get_Bounds_PA(self->Target));
        float radius=foundation::Square_Root((bounds.Extent.Y*bounds.Extent.Y+bounds.Extent.X*bounds.Extent.X)+bounds.Extent.Z*bounds.Extent.Z);
        low=radius*3.0f;
        radius=foundation::Square_Root((bounds.Extent.Y*bounds.Extent.Y+bounds.Extent.X*bounds.Extent.X)+bounds.Extent.Z*bounds.Extent.Z);
        high=radius*10.0f;
    }
    mode->Get_Sub_Mode_Type();
    distance=low>distance?low:Min(high,distance);
    distance=-distance;
    Matrix transform{{{1.0f,0.0f,0.0f,0.0f},{0.0f,1.0f,0.0f,0.0f},{0.0f,0.0f,1.0f,0.0f}}};
    const float pi=(0x1.921fb6p+1f);
    const float factor=(2.0f);
    const float base=(pi*factor)/360.0f;
    Rotate_Transform_X_BW(&transform,base*90.0f);
    Rotate_Matrix_Y_BT(&transform,base*self->Yaw);
    Rotate_Transform_X_BW(&transform,base*pitch);
    // Keep the zero multiplications (NaN and signed zero behavior).
    output->Position.X=transform.M[0][3]+((transform.M[0][1]*0.0f+transform.M[0][0]*0.0f)+transform.M[0][2]*distance);
    output->Position.Y=transform.M[1][3]+((transform.M[1][1]*0.0f+transform.M[1][0]*0.0f)+transform.M[1][2]*distance);
    output->Position.Z=transform.M[2][3]+((transform.M[2][1]*0.0f+transform.M[2][0]*0.0f)+transform.M[2][2]*distance);
}
REIMPL_REPLACE(0x1404ac830,leaf::Camera_Orbit_Delta_PL);
}

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// 59caa0: stack query occupies [rsp+50,rsp+98), initialized by 5c8a30.
struct Query {
    float RadiusX,RadiusY,Unit,Zero;
    float StartX,StartY,EndX,EndY;
    float TimeStart,TimeEnd; std::uint32_t ObjectId,Mask;
    std::uint64_t Ignored; std::uint32_t Kind; std::uint8_t Padding3C[4]; std::uint64_t Zero40;
};
FIELD(Query,RadiusX,0); FIELD(Query,RadiusY,4); FIELD(Query,Unit,8); FIELD(Query,Zero,0xc);
FIELD(Query,StartX,0x10); FIELD(Query,StartY,0x14); FIELD(Query,EndX,0x18); FIELD(Query,EndY,0x1c);
FIELD(Query,TimeStart,0x20); FIELD(Query,TimeEnd,0x24); FIELD(Query,ObjectId,0x28); FIELD(Query,Mask,0x2c);
FIELD(Query,Ignored,0x30); FIELD(Query,Kind,0x38); FIELD(Query,Zero40,0x40); static_assert(sizeof(Query)==0x48);
struct ModeRegistry { std::uint8_t Pad[0x18]; void* Registry; }; static_assert(offsetof(ModeRegistry,Registry)==0x18);
struct SearchOwner { std::uint8_t Pad[0x1dc]; float TurnScale; }; FIELD(SearchOwner,TurnScale,0x1dc);
struct ExclusionNode { ExclusionNode* Next; ExclusionNode* Prev; std::int32_t ObjectId; Vec3 Position; };
FIELD(ExclusionNode,Next,0); FIELD(ExclusionNode,ObjectId,0x10); FIELD(ExclusionNode,Position,0x14);
struct ExclusionList { std::uint64_t Unknown; ExclusionNode* Head; }; FIELD(ExclusionList,Head,8);
float Cosine(float angle) {
    if((std::bit_cast<std::uint32_t>(angle)&0x7f800000u)<=0x1d000000u) return 1.0f;
    return foundation::Cosine(angle);
}
float Sine(float angle) {
    if((std::bit_cast<std::uint32_t>(angle)&0x7f800000u)<=0x1d000000u) return angle;
    return foundation::Sine(angle);
}
#undef FIELD
}
namespace leaf {
float* Find_Ring_Position_PL(void* pointer,float* output,void* objectPointer,const float* center,std::uint8_t turn,float radius,std::uint32_t blockedMask,std::uint64_t ignored,void* exclusions) {
    auto* self=static_cast<SearchOwner*>(pointer); auto* object=static_cast<Object*>(objectPointer);
    const float step=*engine::config::Game_Constants_Field<float,0x1434>();
    float objectRadius=GameObject_Get_Bounds_Radius_OV(object)* *engine::config::Game_Constants_Field<float,0x1430>();
    if(turn) {
        const float speed=Scaled_Field_38C_By_Mode(object->ObjectType);
        const float turnRate=collision::Collision_Type_Speed(object->ObjectType,object);
        double extra=360.0/(3.141592653589793*2.0);
        extra*=static_cast<double>(turnRate/speed);
        extra*=static_cast<double>(self->TurnScale);
        objectRadius+=static_cast<float>(extra);
    }
    radius*=1.34f; // .rdata 1408a3560
    const float exclusionRadius=Radius_Plus_Angle_Term_KT_Entry(object);
    auto* mode=game::Active_Game_Mode();
    // GameModeClass slot 71: Land 3b8080, Space 3b8070, Galactic 17d070;
    // all read only RCX and return the obstacle-query system or null in RAX.
    void* obstacles=Slot<void*(*)(void*)>(mode,71)(mode);
    if(!obstacles) { output[0]=center[0]; output[1]=center[1]; output[2]=center[2]; return output; }
    Query query;
    leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    query.TimeEnd=4294967296.0f; // .rdata 1408a3568, low float bits 4f800000
    query.ObjectId=object->Id;
    query.TimeStart=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    query.Ignored=ignored;
    query.Unit=1.0f; query.Zero=0.0f;
    query.RadiusX=objectRadius; query.RadiusY=objectRadius;
    auto* list=static_cast<ExclusionList*>(exclusions);
    std::uint32_t firstBlocked=0;
    for(std::uint32_t ring=0;ring<40;++ring) {
        float y=object->Position.Y-center[1]; float x=object->Position.X-center[0]; float z=0.0f;
        const float lengthSquared=(x*x+y*y)+0.0f;
        if(lengthSquared>0.0f) {
            float inverse=std::bit_cast<float>(0x5f375a86u-(std::bit_cast<std::uint32_t>(lengthSquared)>>1));
            const float half=lengthSquared*0.5f;
            inverse*=1.5f-(half*inverse)*inverse;
            inverse=(1.5f-(half*inverse)*inverse)*inverse;
            x*=inverse; y*=inverse; z=inverse*0.0f;
        }
        const double circumference=static_cast<double>(radius*2.0f)*3.141592653589793;
        const auto count=static_cast<std::uint32_t>(_mm_cvttsd_si64(_mm_set_sd(circumference/static_cast<double>(objectRadius))))+1u;
        const float countFloat=static_cast<float>(static_cast<std::uint64_t>(count));
        for(std::uint32_t i=0;i<count;++i) {
            const float fraction=static_cast<float>(static_cast<std::uint64_t>(i))/countFloat;
            const float angle=static_cast<float>((static_cast<double>(fraction)*3.141592653589793)*2.0);
            const float cosine=Cosine(angle); const float sine=Sine(angle);
            float newY=x*sine+y*cosine;
            float newX=x*cosine-y*sine;
            const float scale=((Cosine(angle)+1.0f)*0.25f+0.5f)*radius;
            Vec3 candidate{newX*scale+center[0],newY*scale+center[1],z*scale+center[2]};
            if(!Point_Inside_Mode_Bounds_NF(&candidate.X,0.0f)) continue;
            query.StartX=candidate.X; query.StartY=candidate.Y; query.EndX=candidate.X; query.EndY=candidate.Y;
            query.Kind=static_cast<std::uint32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1)));
            auto blockedBits=Query_Collision_Mask_Entry(obstacles,&query)&blockedMask;
            if(!blockedBits) {
                query.Kind=8;
                blockedBits=Query_Collision_Mask_Entry(obstacles,&query)&blockedMask;
            }
            if(blockedBits) {
                if(ring==0 && i==0) firstBlocked=blockedBits;
                continue;
            }
            bool blocked=false;
            if(list) for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
                void* other=collision::Find_Object_By_Id(reinterpret_cast<ModeRegistry*>(game::Active_Game_Mode())->Registry,static_cast<std::uint32_t>(node->ObjectId));
                if(!other) continue;
                const float limit=Radius_Plus_Angle_Term_KT_Entry(other)+exclusionRadius;
                const float dy=center[1]-node->Position.Y,dx=center[0]-node->Position.X,dz=center[2]-node->Position.Z;
                const float separation=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
                if(limit>separation) { blocked=true; break; }
            }
            if(!blocked) {
                output[0]=candidate.X; output[1]=candidate.Y; output[2]=candidate.Z;
                engine::application::Observe_Space_Destination(object,center,output,ring,objectRadius,blockedMask,firstBlocked);
                return output;
            }
        }
        radius+=step;
    }
    output[0]=center[0]; output[1]=center[1]; output[2]=center[2]; return output;
}
REIMPL_REPLACE(0x14059caa0,leaf::Find_Ring_Position_PL);
}

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct SelectionNode {
    SelectionNode *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad1A[6];
    void* Key; Object* Value; std::int32_t Count;
};
FIELD(SelectionNode,Left,0); FIELD(SelectionNode,Parent,8); FIELD(SelectionNode,Right,0x10);
FIELD(SelectionNode,Nil,0x19); FIELD(SelectionNode,Key,0x20); FIELD(SelectionNode,Value,0x28); FIELD(SelectionNode,Count,0x30);
struct SelectionMap { SelectionNode* Head; }; FIELD(SelectionMap,Head,0);
SelectionNode* Next(SelectionNode* node) {
    if(node->Right->Nil) {
        auto* parent=node->Parent;
        while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; }
        return parent;
    }
    node=node->Right;
    while(!node->Left->Nil) node=node->Left;
    return node;
}
struct SelectionController { std::uint8_t Pad[0x2150]; struct SelectionTarget* Target; }; FIELD(SelectionController,Target,0x2150);
struct SelectionTarget { std::uint8_t Pad[0xb8]; void* Data; }; FIELD(SelectionTarget,Data,0xb8);
void Create_Control(void* self,std::int32_t id,void* object,void* key,std::int32_t count,std::uint8_t active,std::uint8_t a,std::uint8_t b) {
    reimpl::original<void(*)(void*,std::int32_t,std::uintptr_t,std::uintptr_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140309a80)(self,id,reinterpret_cast<std::uintptr_t>(object),reinterpret_cast<std::uintptr_t>(key),count,active,a,b);
}
#undef FIELD
}
namespace leaf {
std::int32_t Create_Selection_Controls_PL(void* pointer,void* mapPointer,std::int32_t first,std::uint8_t enabled,void* extra) {
    auto* self=static_cast<SelectionController*>(pointer); auto* map=static_cast<SelectionMap*>(mapPointer);
    const auto limit=Owned_Named_Category_Count(first);
    Object* best=nullptr;
    auto* target=self->Target;
    if(target->Data && !Object_Is_Visible_To_Owner_BU(target,-1) && Flag_Bit16_With_Entry_Check_Entry(target,-1)) {
        float priority=-1.0f;
        for(auto* node=map->Head->Left;node!=map->Head;node=Next(node)) {
            Object* object=node->Value;
            if(object && object->ObjectType && object->ObjectType->Priority>priority) { priority=object->ObjectType->Priority; best=object; }
        }
    }
    // Original calls folded true stub 14017dc70(self->Target,-1).
    const bool tactical=(+[](void*, std::int32_t) -> bool { return ::folded::Return_True(); })(self->Target,-1);
    std::int32_t index=0;
    for(auto* node=map->Head->Left;node!=map->Head;node=Next(node)) {
        Object* object=node->Value;
        index=object->Selection?object->Selection->Value:-1;
        if(index==-1) index=0;
        if(index>=limit) continue;
        const std::int32_t control=static_cast<std::int32_t>(static_cast<std::uint32_t>(first)+static_cast<std::uint32_t>(index));
        std::uint8_t active=object==best?1:enabled;
        void* key=node->Key; const auto count=node->Count;
        if(Has_Super_Category_NF(object->ObjectType) && tactical) active=1;
        Create_Control(self,control,object,key,count,active,1,0);
        void* gadget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(control));
        const char* text=nullptr;
        if(object->TransportId!=-1 && active) text=reimpl::original<const char*(*)(void*,std::int32_t)>(0x14034be00)(gadget,0);
        // Table 140a174e8 contains BaseComponentClass objects (3095c0).
        // Slot 22: Base/Icon/etc. 13b7d0; Button/TextButton 351050.
        // The latter reads (self,const char*) and returns AL/EAX or residual
        // RAX on its null-text fast path; rule 5 permits uintptr_t.
        Slot<std::uintptr_t(*)(void*,const char*)>(gadget,22)(gadget,text);
    }
    if(extra) Create_Control(self,static_cast<std::int32_t>(static_cast<std::uint32_t>(first)-1),extra,GameObject_Get_Effective_Type_OV(extra),1,1,1,1);
    return index;
}
REIMPL_REPLACE(0x1403d7470,leaf::Create_Selection_Controls_PL);
}
