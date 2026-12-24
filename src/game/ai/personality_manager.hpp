#pragma once
#include "game/foundation/converter_registry.hpp"
#include "game/xml/document.hpp"
namespace engine::ai {
// Restore the caller cursor even when a nested parser throws.
struct Personality_Cursor_Guard {
 engine_xml::Document* Document;engine_xml::Node* Selected;
 explicit Personality_Cursor_Guard(void* p):Document(static_cast<engine_xml::Document*>(p)),Selected(Document->Selected){}
 ~Personality_Cursor_Guard(){Document->Selected=Selected;}
};
struct Personality {
 game_stl::String Name;float Probability[2];
 game_stl::Vector<game_stl::String> Scripts;
 game_stl::Vector<void*> Lists[6];void* Difficulty[3];
 std::uint32_t ExtensionSize;std::uint8_t Padding[4];
};
static_assert(sizeof(Personality)==0xf0&&offsetof(Personality,Scripts)==0x28&&offsetof(Personality,Lists)==0x40&&offsetof(Personality,Difficulty)==0xd0&&offsetof(Personality,ExtensionSize)==0xe8);
struct Personality_Manager {const void* Table;foundation::Converter_Names Names;};
static_assert(sizeof(Personality_Manager)==0x48&&offsetof(Personality_Manager,Names)==8);
void* Construct_Personality_Manager(void*);
void* Delete_Personality_Manager(void*,std::uint32_t);
void Clear_Personality_Manager(void*);
void* Get_Personality_Manager();
void* Peek_Personality_Manager() noexcept;
void Destroy_Personality_Manager();
void* Personality_Holder() noexcept;
void* Restore_Personality_Holder() noexcept;
void* Find_Personality(void*,const game_stl::String*);
bool Insert_Personality(void*,Personality*);
void Destroy_Personality(Personality*) noexcept;
game_stl::Vector<void*>& Unclassified_Personality_Goals();
void Destroy_Unclassified_Personality_Goals() noexcept;
}
