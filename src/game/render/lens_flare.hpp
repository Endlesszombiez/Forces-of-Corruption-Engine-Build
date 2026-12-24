#pragma once
#include "renderable.hpp"
#include "game/statics/msvc_stl.hpp"
#include <string>
namespace engine::graphics {
struct Flare_Record {
 float Color[3]{1,1,1},Radius=10,Fraction=.5f;
 std::int32_t Slot_X=0,Slot_Y=0,Num_Slots=4;
};
static_assert(sizeof(Flare_Record)==32&&offsetof(Flare_Record,Slot_X)==0x14);
struct Lens_Flare_Operation;
bool Lens_Flare_Operation_Active()noexcept;
class Lens_Flare final:public Renderable {
 Lens_Flare(const Lens_Flare&,Lens_Flare_Operation&&);
 void Append_Unchecked(const Flare_Record&);
 friend void Parse_Lens_Flare(void*,void*);
public:
 Lens_Flare()=default;
 Lens_Flare(const Lens_Flare&);
 Lens_Flare& operator=(const Lens_Flare&)=delete;
 ~Lens_Flare()override;
 const Renderable_Type* Runtime_Type()const noexcept override;
 void* Clone()override;
 const char* Name()const noexcept override;
 float Local_Bounds(float*)override;
 void Update(float)override;
 void Queue(void*)override;
 void Append(const Flare_Record&);
 void Set_Name(const char*);
 static void* operator new(std::size_t);
 static void operator delete(void*)noexcept;
 float Value=0,Target=0;
 std::string Flare_Name;
 game_stl::Vector<Flare_Record> Records{};
};
static_assert(sizeof(Lens_Flare)==0x108&&offsetof(Lens_Flare,Value)==0xc8&&offsetof(Lens_Flare,Flare_Name)==0xd0&&offsetof(Lens_Flare,Records)==0xf0);
void Parse_Lens_Flare(void*,void*);
// Release only borrowed queue storage; render-task lifetime remains with its context.
void Release_Lens_Flare_Queue() noexcept;
}
