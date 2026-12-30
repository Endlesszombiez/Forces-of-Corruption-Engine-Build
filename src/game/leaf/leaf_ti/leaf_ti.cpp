#include "game/simulation/work_profile.hpp"
#include "game/ui/battle_load.hpp"
#include "game/io/verbose_log.hpp"
#include <chrono>
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include <memory>
#include "game/ai/perception_tokens.hpp"
#include "game/ability/callbacks.hpp"
#include "game/ability/sabotage_notice.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ai/the_ai.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/audio/sfx_database.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/sample_pool.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown; layouts follow the loads in 0x14071ea20 and 0x1405fc8d0.
struct Interpolator_TI {
    std::uint8_t Unknown00[0xa0];
    void* Source;
    std::uintptr_t Context;
    game_stl::Vector<std::uint64_t> Values;
};
static_assert(offsetof(Interpolator_TI, Source) == 0xa0);
static_assert(offsetof(Interpolator_TI, Context) == 0xa8);
static_assert(offsetof(Interpolator_TI, Values) == 0xb0);
struct Task_Type_TI {
    std::uint8_t Unknown00[0x28];
    game_stl::String Name;
};
static_assert(offsetof(Task_Type_TI, Name) == 0x28);
struct Task_Object_TI {
    std::uint8_t Unknown00[0xe8];
    Task_Type_TI* Type;
};
static_assert(offsetof(Task_Object_TI, Type) == 0xe8);
struct Task_Reference_TI {
    std::uint8_t Unknown00[8];
    Task_Object_TI* Object;
};
static_assert(offsetof(Task_Reference_TI, Object) == 8);
}
namespace leaf {
bool Set_Interpolator_Source_TI(void* self, void* source, std::uintptr_t context, const void* values) {
    if (!source) return false;
    auto* object = static_cast<Interpolator_TI*>(self);
    object->Source = source;
    object->Context = context;
    auto* input = static_cast<const game_stl::Vector<std::uint64_t>*>(values);
    auto* vector = &object->Values;
    if (vector != input) {
        auto* first = input->First;
        const auto bytes = reinterpret_cast<std::uintptr_t>(input->Last) - reinterpret_cast<std::uintptr_t>(first);
        auto* destination = vector->First;
        if (bytes / 8 > vector->capacity()) {
            Reset_Qword_Capacity_SW(vector, bytes / 8);
            destination = vector->First;
        }
        std::memmove(destination, first, bytes);
        vector->Last = reinterpret_cast<std::uint64_t*>(reinterpret_cast<std::uintptr_t>(destination) + bytes);
    }
    return true;
}
REIMPL_REPLACE(0x14071ea20, leaf::Set_Interpolator_Source_TI);

void* Get_Task_Force_Label_TI(void* self, void* output) {
    game_stl::String text;
    // The original literal is "Task Force ", 11 bytes at 0x1408a9030.
    std::memcpy(text.Buffer, "Task Force ", 11);
    text.Buffer[11] = 0;
    text.Size = 11;
    text.Capacity = 15;
    auto* owner = static_cast<Task_Reference_TI*>(self);
    const auto& name = owner->Object->Type->Name;
    game_stl::String* result;
    if (name.Size <= 4) {
        text.Size = 11 + name.Size;
        std::memmove(text.Buffer + 11, name.c_str(), name.Size);
        text.Buffer[text.Size] = 0;
        result = &text;
    } else {
        result = static_cast<game_stl::String*>(Grow_String_Append_SW(&text, name.Size, 0, name.c_str(), name.Size));
    }
    auto* destination = static_cast<game_stl::String*>(output);
    destination->Pointer = nullptr;
    destination->Size = 0;
    destination->Capacity = 0;
    *destination = *result;
    game_stl::Construct_Empty(result);
    game_stl::Tidy(&text);
    return output;
}
REIMPL_REPLACE(0x1405fc8d0, leaf::Get_Task_Force_Label_TI);

std::int32_t Initialize_Language_Codes_TI() {
    for (std::size_t i = 0; i != 9; ++i) {
        auto* text = reimpl::at<game_stl::String>(0x140a142f0 + i * 0x20);
        std::memcpy(text->Buffer, reimpl::at<const char>(0x1408512f8 + i * 4), 3);
    }
    Assign_String_TA(reimpl::at<void>(0x140a14410), "POL", 3);
    auto* last = reimpl::at<game_stl::String>(0x140a14430);
    last->Size = 0;
    last->Capacity = 15;
    last->Pointer = nullptr;
    Assign_String_TA(last, "THA", 3);
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(0x1407ecc50));
}
REIMPL_REPLACE(0x140014580, leaf::Initialize_Language_Codes_TI);

void Advance_Hero_Clash_TI(void* event) {
    auto& current = *audio::Speech_Conversation_Field<void*,0x8>();
    if (!event || !current || event != current) return;
    current = nullptr;
    auto& state = *reinterpret_cast<std::int32_t*>(&audio::Speech_Conversation_Phase());
    auto& index = *audio::Speech_Conversation_Field<std::int32_t,0x0>();
    auto* names = audio::Speech_Conversation_Names();
    if (state == 1) {
        const char* name = names[index];
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
        game_stl::String text;
        game_stl::Construct_Empty(&text);
        Assign_String_TA(&text, name, std::strlen(name));
        void* next = Find_Name_Value_Sentinel10(audio::Speech_Field<void,0x0>(), &text);
        game_stl::Tidy(&text);
        if (next) {
            Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(), next);
            current = next;
            state = 2;
        } else {
            state = 0;
            index = 0;
        }
    } else if (state == 2) {
        if (!names[index]) {
            index = 0;
            state = 4;
        } else state = 3;
    }
}
REIMPL_REPLACE(0x140322400, leaf::Advance_Hero_Clash_TI);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
namespace {
struct Triple_TI { std::uint32_t X, Y, Z; };
static_assert(sizeof(Triple_TI) == 12);
static_assert(offsetof(Triple_TI,X)==0);
static_assert(offsetof(Triple_TI,Y)==4);
static_assert(offsetof(Triple_TI,Z)==8);
struct Spline_TI {
    std::uint32_t Kind;
    std::uint8_t Unknown04[4];
    game_stl::Vector<Triple_TI> Points;
    std::uint8_t Unknown20[0x30];
    std::uint32_t Flags;
    std::uint8_t Closed;
    std::uint8_t Active;
};
static_assert(offsetof(Spline_TI, Kind) == 0);
static_assert(offsetof(Spline_TI, Points) == 8);
static_assert(offsetof(Spline_TI, Flags) == 0x50);
static_assert(offsetof(Spline_TI, Closed) == 0x54);
static_assert(offsetof(Spline_TI, Active) == 0x55);
struct Owned24_TI {
    void* Owned;
    std::uint8_t Unknown08[8];
    std::uint32_t Value;
    std::uint8_t Unknown14[4];
};
static_assert(sizeof(Owned24_TI) == 0x18);
static_assert(offsetof(Owned24_TI, Owned) == 0);
static_assert(offsetof(Owned24_TI, Value) == 0x10);
struct Text_Style_TI {
    std::uint8_t Unknown00[0x39c];
    float Interval;
};
static_assert(offsetof(Text_Style_TI, Interval) == 0x39c);
struct Text_Callbacks_TI {
    std::uint8_t Unknown00[0x30];
    std::uintptr_t (*Changed)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
};
static_assert(offsetof(Text_Callbacks_TI, Changed) == 0x30);
struct Text_Control_TI {
    void** Vtable;
    std::uint8_t Unknown08[0x78];
    Text_Style_TI* Style;
    std::uint8_t Unknown88[0x10];
    Text_Callbacks_TI* Callbacks;
    std::uint8_t UnknownA0[0x568];
    game_stl::WString Text;
    std::uint8_t Unknown628[0x20];
    game_stl::WString Saved_Text;
    std::uint8_t Unknown668[0x15c];
    std::uint8_t Editing;
    std::uint8_t Unknown7C5[0xb];
    float Elapsed;
    std::uint8_t Dirty;
};
static_assert(offsetof(Text_Control_TI, Vtable) == 0);
static_assert(offsetof(Text_Control_TI, Style) == 0x80);
static_assert(offsetof(Text_Control_TI, Callbacks) == 0x98);
static_assert(offsetof(Text_Control_TI, Text) == 0x608);
static_assert(offsetof(Text_Control_TI, Saved_Text) == 0x648);
static_assert(offsetof(Text_Control_TI, Editing) == 0x7c4);
static_assert(offsetof(Text_Control_TI, Elapsed) == 0x7d0);
static_assert(offsetof(Text_Control_TI, Dirty) == 0x7d4);
}
namespace leaf {
std::uint32_t Load_Spline_Points_TI(void*, void* input, void* version, void* output) {
    auto* reader = static_cast<ChunkReaderClass*>(input);
    auto* spline = static_cast<Spline_TI*>(output);
    std::uint8_t success = 1;
    while (reader->Open_Chunk()) {
        const auto id = reader->Cur_Chunk_Id();
        if (id == 4) {
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 0) reader->Read(version, 4, nullptr);
                else success = 0;
                reader->Close_Micro_Chunk();
            }
        } else if (id == 5) {
            std::uint8_t loaded = 1;
            while (reader->Open_Chunk()) {
                const auto sub = reader->Cur_Chunk_Id();
                if (sub == 0) {
                    while (reader->Open_Micro_Chunk()) {
                        switch (reader->Cur_Micro_Chunk_Id()) {
                        case 0: reader->Read(&spline->Kind, 4, nullptr); break;
                        case 2: reader->Read(&spline->Closed, 1, nullptr); break;
                        case 3: reader->Read(&spline->Active, 1, nullptr); break;
                        case 4: reader->Read(&spline->Flags, 4, nullptr); break;
                        default: loaded = 0; break;
                        }
                        reader->Close_Micro_Chunk();
                    }
                } else if (sub == 1) {
                    while (reader->Open_Micro_Chunk()) {
                        Triple_TI point{};
                        if (reader->Cur_Micro_Chunk_Id() == 1) {
                            loaded &= static_cast<std::uint8_t>(reader->Read(&point.X, 4, nullptr));
                            loaded &= static_cast<std::uint8_t>(reader->Read(&point.Y, 4, nullptr));
                            loaded &= static_cast<std::uint8_t>(reader->Read(&point.Z, 4, nullptr));
                            if (loaded) {
                                auto& vector = spline->Points;
                                if (vector.Last != vector.End) *vector.Last++ = point;
                                else Insert_Triple_Vector_TB(&vector, vector.Last, &point);
                            }
                        } else loaded = 0;
                        reader->Close_Micro_Chunk();
                    }
                } else loaded = 0;
                reader->Close_Chunk();
            }
            success &= loaded;
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x140538b70, leaf::Load_Spline_Points_TI);

std::uint32_t Load_Script_Reference_TI(void*, void* input, void* name, void** reference, void* values) {
    auto* reader = static_cast<ChunkReaderClass*>(input);
    auto* vector = static_cast<game_stl::Vector<std::uint64_t>*>(values);
    std::uint8_t success = 1;
    while (reader->Open_Chunk()) {
        const auto id = reader->Cur_Chunk_Id();
        if (id == 0x50007) {
            while (reader->Open_Micro_Chunk()) {
                const auto sub = reader->Cur_Micro_Chunk_Id();
                if (sub == 0) reader->Read_String(static_cast<std::string*>(name), nullptr);
                else if (sub == 1) {
                    if (*reference) {
                        // signature from call site 0x140589bd3: RCX receiver; RDX/R8/R9 volatile.
                        using Release = void (*)(void*);
                        (*reinterpret_cast<Release**>(*reference))[1](*reference);
                        *reference = nullptr;
                    }
                    std::uint64_t saved=0;
                    const auto loaded = static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                    if (loaded && saved) Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uintptr_t>(reference), 0x10, saved, 0, 0);
                    success &= loaded & 1;
                } else success = 0;
                reader->Close_Micro_Chunk();
            }
        } else if (id == 0x50008) {
            vector->Last = vector->First;
            std::uint8_t loaded = 1;
            while (reader->Open_Micro_Chunk()) {
                // Read overwrites all eight bytes before the value is consumed.
                std::uint64_t value = 0;
                if (reader->Cur_Micro_Chunk_Id() == 3) {
                    loaded &= static_cast<std::uint8_t>(reader->Read(&value, 8, nullptr));
                    if (loaded) {
                        if (vector->Last != vector->End) *vector->Last++ = value;
                        else Insert_Qword_And_Reset_TE(vector, vector->Last, &value);
                    }
                }
                reader->Close_Micro_Chunk();
            }
            success &= loaded;
        } else success = 0;
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x140589ab0, leaf::Load_Script_Reference_TI);

void Assign_Owned24_Range_TI(void* self, const void* first, const void* last) {
    auto* vector = static_cast<game_stl::Vector<Owned24_TI>*>(self);
    auto* begin = static_cast<const Owned24_TI*>(first);
    auto* end = static_cast<const Owned24_TI*>(last);
    const auto count = static_cast<std::uint64_t>(end - begin);
    auto old_count = vector->size();
    auto* destination = vector->First;
    if (old_count < count) {
        if (vector->capacity() < count) {
            Reset_Owned24_Capacity_SU(vector, count);
            destination = vector->First;
            old_count = 0;
        }
        for (std::uint64_t i = 0; i != old_count; ++i) {
            Assign_Registered_Text_KL(destination + i, begin + i);
            destination[i].Value = begin[i].Value;
        }
        auto* output = vector->Last;
        for (auto* source = begin + old_count; source != end; ++source, ++output) {
            Copy_Registered_String_QE(output, source);
            output->Value = source->Value;
        }
        vector->Last = output;
    } else {
        auto* new_end = destination + count;
        auto* old_end = vector->Last;
        if (begin != end) {
            for (auto* source = begin; source != end; ++source, ++destination) {
                Assign_Registered_Text_KL(destination, source);
                destination->Value = source->Value;
            }
            old_end = vector->Last;
        }
        for (auto* record = new_end; record != old_end; ++record) Release_Owned_Pointer_Base(&record->Owned);
        vector->Last = new_end;
    }
}
REIMPL_REPLACE(0x140366390, leaf::Assign_Owned24_Range_TI);

std::uintptr_t Set_Text_Editing_TI(void* self, std::uint8_t enabled) {
    auto* control = static_cast<Text_Control_TI*>(self);
    control->Editing = enabled;
    if (enabled) {
        Measure_Text_Prefix_SL(self);
        control->Dirty = 1;
        control->Elapsed = control->Style ? control->Style->Interval : 0.0f;
        return reinterpret_cast<std::uintptr_t>(Assign_Wide_Text_TC(&control->Saved_Text, control->Text.c_str(), control->Text.Size));
    }
    if (control->Text.Size) return 0;
    Assign_Wide_Text_TC(&control->Text, control->Saved_Text.c_str(), control->Saved_Text.Size);
    // signature from call site 0x140352d4c: RCX=self, RDX=text, R8B=1, R9D=0.
    using Set_Text = void (*)(void*, void*, std::uint8_t, std::uint32_t);
    reinterpret_cast<Set_Text>(control->Vtable[0x148 / 8])(self, &control->Text, 1, 0);
    // signature from call site 0x140352d6f: only RCX is defined; RDX holds the target.
    if (auto callback = control->Callbacks->Changed) return callback(self, 0, 0, 0);
    return 0;
}
REIMPL_REPLACE(0x140352c90, leaf::Set_Text_Editing_TI);
}

#include <windows.h>
#include <oleauto.h>
#include "game/core/debug.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct Chat_Message_TI {
    std::uint32_t Type;
    std::uint8_t Unknown04[4];
    game_stl::String Text;
    std::uint64_t Data;
};
static_assert(offsetof(Chat_Message_TI, Type) == 0);
static_assert(offsetof(Chat_Message_TI, Text) == 8);
static_assert(offsetof(Chat_Message_TI, Data) == 0x28);
struct Perception_Node_TI {
    Perception_Node_TI* Next;
    std::uint8_t Unknown08[0x28];
    void* Script;
};
static_assert(offsetof(Perception_Node_TI, Next) == 0);
static_assert(offsetof(Perception_Node_TI, Script) == 0x30);
struct Perception_List_TI {
    std::uint8_t Unknown00[0x10];
    Perception_Node_TI* Head;
};
static_assert(offsetof(Perception_List_TI, Head) == 0x10);
struct Named_Script_TI {
    std::uint8_t Unknown00[0x68];
    game_stl::String Name;
};
static_assert(offsetof(Named_Script_TI, Name) == 0x68);
struct Firewall_State_TI {
    std::uint8_t Unknown00[0x60];
    void* Manager;
    std::uint8_t Pending;
};
static_assert(offsetof(Firewall_State_TI, Manager) == 0x60);
static_assert(offsetof(Firewall_State_TI, Pending) == 0x68);
struct Effect_State_TI {
    std::uint8_t Unknown00[0xa0];
    std::uint8_t Tree[0x10];
};
static_assert(offsetof(Effect_State_TI, Tree) == 0xa0);
struct Effect_Object_TI {
    std::uint8_t Unknown00[0xb8];
    Effect_State_TI* Effects;
    std::uint8_t UnknownC0[0x275];
    std::uint8_t Owner;
};
static_assert(offsetof(Effect_Object_TI, Effects) == 0xb8);
static_assert(offsetof(Effect_Object_TI, Owner) == 0x335);
struct Effect_Record_TI {
    std::uint8_t Metadata[0x10];
    leaf_h::RecordKey Key;
};
static_assert(offsetof(Effect_Record_TI, Key) == 0x10);
static_assert(sizeof(Effect_Record_TI) == 0x30);
}
namespace leaf {
bool Decode_Steam_Chat_TI(void* self, const std::uint8_t* input, std::uint64_t bytes) {
    if (bytes < 5 || (input[0] & 1)) return false;
    auto invalid = [] {
        *reimpl::original<unsigned long* (*)()>(0x140780a40)() = 22;
        reimpl::original<void (*)()>(0x1407711ac)();
    };
    auto* message = static_cast<Chat_Message_TI*>(self);
    const auto start = reinterpret_cast<std::uintptr_t>(input);
    std::uint32_t type = 0;
    if (start + 1) std::memcpy(&type, reinterpret_cast<void*>(start + 1), 4);
    else invalid();
    message->Type = type;
    if (bytes < 13) return false;
    if (reinterpret_cast<std::uintptr_t>(&message->Data) == 0) invalid();
    else if (start + 5) std::memcpy(&message->Data, reinterpret_cast<void*>(start + 5), 8);
    else { message->Data = 0; invalid(); }
    if (bytes < 17) return false;
    std::uint32_t length = 0;
    if (start + 13) std::memcpy(&length, reinterpret_cast<void*>(start + 13), 4);
    else invalid();
    if (static_cast<std::uint64_t>(length) + 18 > bytes) return false;
    auto& text = message->Text;
    const auto old = text.Size;
    if (length <= old) {
        text.Size = length;
        const_cast<char*>(text.c_str())[length] = 0;
    } else if (length - old <= text.Capacity - old) {
        text.Size = length;
        auto* tail = const_cast<char*>(text.c_str()) + old;
        std::memset(tail, 0, length - old);
        tail[length - old] = 0;
    } else Grow_String_Fill_SX(&text, length - old, 0, length - old, 0);
    if (length) {
        auto* destination = const_cast<char*>(text.c_str());
        if (destination) {
            if (start + 17) std::memmove(destination, reinterpret_cast<void*>(start + 17), length);
            else { std::memset(destination, 0, length); invalid(); }
        } else invalid();
    }
    Debug_Printf("%s -- Type: %d, Data: %lld, Text: %s\012", "SimpleSteamChatMessageClass::Decode", message->Type, message->Data, text.c_str());
    return true;
}
REIMPL_REPLACE(0x14006c820, leaf::Decode_Steam_Chat_TI);

std::uint32_t Register_Perception_Scripts_TI() {
    bool success=true;
    auto* registry=*reinterpret_cast<Perception_List_TI**>(&engine::ai::Evaluator_Registry_Slot());
    if(!registry || !registry->Head)return 0;
    auto* head=registry->Head;
    for(auto* node=head->Next;node!=head;node=node->Next){
        if(!node->Script){success=false;continue;}
        const auto& name=static_cast<Named_Script_TI*>(node->Script)->Name;
        game_stl::String key{};key.Capacity=15;
        auto tidy=[](game_stl::String* p){game_stl::Tidy(p);};std::unique_ptr<game_stl::String,decltype(tidy)> scoped(&key,tidy);
        Assign_String_TA(&key,"Script_",7);
        if(name.Size)Grow_String_Append_SW(&key,name.Size,0,name.c_str(),name.Size);
        std::uint32_t id=0xffffffff;
        auto* manager=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        using Find=bool(*)(void*,const void*,std::uint32_t*);
        if(!manager || !(*reinterpret_cast<Find**>(manager))[4](manager,&key,&id))success=false;
        else if(!engine::ai::Publish_New_Evaluator(id,engine::ai::New_Script_Evaluator(node->Script)))success=false;
    }
    return success?1u:0u;
}
REIMPL_REPLACE(0x1404db5e0, leaf::Register_Perception_Scripts_TI);

// Entry implemented by game/net/firewall.cpp.


bool Remove_Production_Effect_TI(void* self, void* source, void* target) {
    if (!source || !target) return false;
    auto* object = static_cast<Effect_Object_TI*>(target);
    if (object->Owner == 0xff || !object->Effects) return false;
    leaf_h::RecordKey temporary;
    auto* key = static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(self, &temporary, source, 0));
    const std::int32_t type = 3;
    auto* vector = static_cast<game_stl::Vector<Effect_Record_TI>*>(Tree_Vector_Value_TA(object->Effects->Tree, &type));
    std::int32_t removed = 0;
    for (auto* record = vector->First; record != vector->Last;) {
        if (leaf_h::Record_Key_Equal(&record->Key, key)) {
            for (auto* next = record + 1; next != vector->Last; ++next) *(next - 1) = *next;
            Clear_Object_Key_Record(&(vector->Last - 1)->Key);
            --vector->Last;
            ++removed;
        } else ++record;
    }
    Clear_Object_Key_Record(&temporary);
    Remove_Named_Object_Effect(self, source, target, 0);
    return removed > 0;
}
REIMPL_REPLACE(0x140708e40, leaf::Remove_Production_Effect_TI);
}

#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include <algorithm>
#include <vector>
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
namespace {
struct Evaluator_TI {
    std::uint8_t Unknown00[0x98];
    void* Owner;
};
static_assert(offsetof(Evaluator_TI, Owner) == 0x98);
struct Evaluation_Context_TI {
    std::uint8_t Unknown00[0x40];
    void* Collection;
    std::uint8_t Unknown48[8];
    void* Owner;
};
static_assert(offsetof(Evaluation_Context_TI, Collection) == 0x40);
static_assert(offsetof(Evaluation_Context_TI, Owner) == 0x50);
struct Evaluation_TI {
    std::uint8_t Unknown00[0x58];
    Evaluation_Context_TI* Context;
};
static_assert(offsetof(Evaluation_TI, Context) == 0x58);
struct Production_Object_TI {
    std::uint8_t Unknown00[0xd0];
    void* Production;
};
static_assert(offsetof(Production_Object_TI, Production) == 0xd0);
struct Position_TI {
    std::uint8_t Unknown00[0x78];
    float X, Y, Z;
};
static_assert(offsetof(Position_TI, X) == 0x78);
static_assert(offsetof(Position_TI, Y) == 0x7c);
static_assert(offsetof(Position_TI, Z) == 0x80);
struct Pair_TI { float X, Y; };
static_assert(sizeof(Pair_TI) == 8);
static_assert(offsetof(Pair_TI,X)==0);
static_assert(offsetof(Pair_TI,Y)==4);
}
namespace leaf {
bool Evaluate_Production_Balance_TI(void* self, void* input, double* output) {
    auto* evaluator = static_cast<Evaluator_TI*>(self);
    auto* context = static_cast<Evaluation_TI*>(input)->Context;
    if (evaluator->Owner != context->Owner) return false;
    std::uint32_t index = 0xffffffff;
    Lookup_Lua_Dword_NL(input, *engine::ai::Perception_Token_Field<std::uint32_t,0x140a43ed0>(), &index);
    if (index == 0xffffffff) return false;
    // signature from call site 0x1406677cd: RCX collection; remaining registers volatile.
    using Get_List = game_stl::Vector<void*>* (*)(void*);
    auto* objects = (*reinterpret_cast<Get_List**>(context->Collection))[8](context->Collection);
    *output = 0.0;
    double maximum = 0.0;
    std::uint32_t count = 0;
    for (std::uint32_t i = 0; i < objects->size(); ++i) {
        // signature from call sites 0x14066780c/84e/86a/88a/8be/8dd: only RCX receiver defined.
        using Get_Object = void* (*)(void*);
        auto get_object = [objects, i]() { auto* object = objects->First[i]; return (*reinterpret_cast<Get_Object**>(object))[6](object); };
        auto* object = get_object();
        // signature from call sites 0x14066781a/8cc: RCX object, EDX behavior id; R8 vtable scratch.
        using Get_Behavior = void* (*)(void*, std::uint32_t);
        auto* behavior = (*reinterpret_cast<Get_Behavior**>(object))[2](object, 3);
        // signature from call site 0x140667827: RCX behavior; RDX vtable scratch.
        auto* value = (*reinterpret_cast<Get_Object**>(behavior))[19](behavior);
        if (!leaf::Flag_Clear_And_Value_Positive_Entry(value, evaluator->Owner)) continue;
        auto active = static_cast<std::int32_t>(reimpl::original<std::uint32_t (*)(void*, void*)>(0x1403f8aa0)(behavior, get_object()));
        if (active < 1) {
            active = static_cast<std::int32_t>(reimpl::original<std::uint32_t (*)(void*, void*)>(0x1403f8b30)(behavior, get_object()));
            if (active < 1) continue;
        }
        auto* production = static_cast<Production_Object_TI*>(get_object())->Production;
        auto* entry = Pointer_Pair_At_38(production, static_cast<std::int32_t>(index));
        const double first = static_cast<double>(Sum_Production_Timing_TC(entry, 0, nullptr));
        object = get_object();
        behavior = (*reinterpret_cast<Get_Behavior**>(object))[2](object, 6);
        const double second = static_cast<double>(Sum_Production_Intervals_CA(reinterpret_cast<std::uintptr_t>(behavior), get_object(), static_cast<std::int32_t>(index)));
        const double total = first + second;
        *output = total + *output;
        if (!(maximum > total)) maximum = total;
        ++count;
    }
    if (*output != 0.0) *output = (*output / static_cast<double>(static_cast<std::int32_t>(count))) / maximum;
    return true;
}
REIMPL_REPLACE(0x140667750, leaf::Evaluate_Production_Balance_TI);

void Find_Threat_Clusters_TI(void*, void* destination, void* input) {
    auto* centers = static_cast<game_stl::Vector<Threat_Center>*>(destination);
    auto* objects = static_cast<game_stl::Vector<GameObjectClass*>*>(input);
    const auto size = objects->size();
    centers->Last = centers->First;
    if (!size) return;
    const auto clusters = (std::min<std::uint64_t>)(Max_Threat_Centers, (size + 3) / 4);
    if (clusters <= 1) {
        Threat_Center center{};
        for (std::uint32_t i = 0; i < size; ++i) { center.X += objects->First[i]->PositionX; center.Y += objects->First[i]->PositionY; }
        const float inverse = 1.0f / static_cast<float>(size);
        center.X *= inverse; center.Y *= inverse;
        if (centers->Last != centers->End) *centers->Last++ = center;
        else Insert_Pair32_Allocated_SY(centers, centers->Last, &center);
        return;
    }
    if (centers->capacity() < clusters) Grow_Zero_Pairs_SV(centers, clusters);
    else centers->Last = centers->First + clusters;
    float min_x = 1e18f, min_y = 1e18f, max_x = -1e18f, max_y = -1e18f;
    const auto object_count = objects->size();
    for (std::uint32_t i = 0; i < object_count; ++i) {
        const auto* object = objects->First[i];
        if (!(max_x > object->PositionX)) max_x = object->PositionX;
        if (!(object->PositionX > min_x)) min_x = object->PositionX;
        if (!(max_y > object->PositionY)) max_y = object->PositionY;
        if (!(object->PositionY > min_y)) min_y = object->PositionY;
    }
    leaf_f::Log_Masked_Formatted(8, "Find_Best_Local_Threat_Center: %llu clusters\n", clusters);
    // Preserve the Y then X draw order of the shared simulation stream.
    for (std::uint32_t i = 0; i < centers->size(); ++i) {
        const float y = leaf_h::Random_Float_Between(min_y, max_y);
        const float x = leaf_h::Random_Float_Between(min_x, max_x);
        centers->First[i] = {x, y};
    }
    std::vector<std::uint32_t> assignments(size);
    float counts[Max_Threat_Centers];
    for (int iteration = 0; iteration != 5; ++iteration) {
        for (std::uint32_t i = 0; i < objects->size(); ++i) {
            float best = 1e18f;
            for (std::uint32_t j = 0; j < centers->size(); ++j) {
                const float dy = objects->First[i]->PositionY - centers->First[j].Y;
                const float dx = objects->First[i]->PositionX - centers->First[j].X;
                const float distance = dy * dy + dx * dx;
                if (distance < best) { assignments[i] = j; best = distance; }
            }
        }
        for (std::uint32_t i = 0; i < centers->size(); ++i) counts[i] = 0;
        for (std::uint32_t i = 0; i < objects->size(); ++i) {
            const auto bucket = assignments[i];
            if (counts[bucket] == 0.0f) centers->First[bucket] = {0.0f, 0.0f};
            centers->First[bucket].X = objects->First[i]->PositionX + centers->First[bucket].X;
            centers->First[bucket].Y = objects->First[i]->PositionY + centers->First[bucket].Y;
            counts[bucket] += 1.0f;
        }
        for (std::uint32_t i = 0; i < centers->size(); ++i) {
            if (counts[i] > 0.0f) {
                const float inverse = 1.0f / counts[i];
                centers->First[i].Y = inverse * centers->First[i].Y;
                centers->First[i].X = inverse * centers->First[i].X;
            }
        }
    }
    for (auto* center = centers->First; center != centers->Last; ++center)
        leaf_f::Log_Masked_Formatted(8, "Threat center (%f, %f)\n", center->X, center->Y);
}
REIMPL_REPLACE(0x1406a8eb0, leaf::Find_Threat_Clusters_TI);
}

#include <cmath>
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct Point3_TI { float X, Y, Z; };
static_assert(sizeof(Point3_TI) == 12);
static_assert(offsetof(Point3_TI,X)==0);
static_assert(offsetof(Point3_TI,Y)==4);
static_assert(offsetof(Point3_TI,Z)==8);
using Object_Vector_TI = game_stl::Vector<Position_TI*>;
void Append_Cluster_Object_TI(Object_Vector_TI* vector, Position_TI* object) {
    if (vector->Last != vector->End) *vector->Last++ = object;
    else leaf::Insert_Qword_Vector_TB(vector, vector->Last, reinterpret_cast<const std::uint64_t*>(&object));
}
struct Name_Node_TI {
    Name_Node_TI* Next;
    Name_Node_TI* Previous;
    std::int32_t Key;
    std::uint8_t Unknown14[4];
    game_stl::String Name;
};
static_assert(offsetof(Name_Node_TI, Previous) == 8);
static_assert(offsetof(Name_Node_TI, Key) == 0x10);
static_assert(offsetof(Name_Node_TI, Name) == 0x18);
struct Name_Bucket_TI { Name_Node_TI* First; Name_Node_TI* Last; };
static_assert(sizeof(Name_Bucket_TI) == 16);
static_assert(offsetof(Name_Bucket_TI,First)==0);
static_assert(offsetof(Name_Bucket_TI,Last)==8);
struct Name_Map_TI {
    std::uint8_t Unknown00[0x10];
    Name_Node_TI* Head;
    std::uint8_t Unknown18[8];
    Name_Bucket_TI* Buckets;
    std::uint8_t Unknown28[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(Name_Map_TI, Head) == 0x10);
static_assert(offsetof(Name_Map_TI, Buckets) == 0x20);
static_assert(offsetof(Name_Map_TI, Mask) == 0x38);
std::uint64_t Integer_Name_Hash_TI(std::uint32_t key) {
    const auto value = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const auto bits = (value % 0x1f31du) * 0x41a7u - (value / 0x1f31du) * 0xb14u;
    const auto hash = static_cast<std::int32_t>(bits);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(hash < 0 ? static_cast<std::int32_t>(bits + 0x7fffffffu) : hash));
}
void Prepend_And_Move_TI(game_stl::String* output, game_stl::String* suffix) {
    const char* prefix = output->c_str();
    const auto count = output->Size;
    game_stl::String* result = suffix;
    if (count <= suffix->Capacity - suffix->Size) {
        auto* buffer = const_cast<char*>(suffix->c_str());
        const auto old = suffix->Size;
        suffix->Size = count + old;
        auto split = count;
        const auto source = reinterpret_cast<std::uintptr_t>(prefix);
        const auto destination = reinterpret_cast<std::uintptr_t>(buffer);
        if (destination < source + count && source <= destination + old) split = source < destination ? destination - source : 0;
        std::memmove(buffer + count, buffer, old + 1);
        std::memmove(buffer, prefix, split);
        std::memmove(buffer + split, prefix + split + count, count - split);
    } else result = static_cast<game_stl::String*>(leaf::Grow_Insert_String_ST(suffix, count, 0, 0, prefix, count));
    const game_stl::String moved = *result;
    game_stl::Construct_Empty(result);
    if (output->Capacity >= 16) game_stl::Deallocate_Bytes(output->Pointer, output->Capacity + 1);
    *output = moved;
    if (suffix->Capacity >= 16) game_stl::Deallocate_Bytes(suffix->Pointer, suffix->Capacity + 1);
}
struct Story_Parameter_TI { std::uint32_t Keyword; std::uint32_t Type; void* Value; };
static_assert(sizeof(Story_Parameter_TI) == 16);
static_assert(offsetof(Story_Parameter_TI, Keyword) == 0);
static_assert(offsetof(Story_Parameter_TI, Type) == 4);
static_assert(offsetof(Story_Parameter_TI, Value) == 8);
struct Story_Line_TI {
    std::int32_t Number;
    std::uint8_t Unknown04[4];
    game_stl::Vector<Story_Parameter_TI*> Parameters;
};
static_assert(sizeof(Story_Line_TI) == 32);
static_assert(offsetof(Story_Line_TI, Number) == 0);
static_assert(offsetof(Story_Line_TI, Parameters) == 8);
struct Story_Dialog_TI {
    std::uint8_t Unknown00[0x20];
    game_stl::Vector<Story_Line_TI*> Lines;
};
static_assert(offsetof(Story_Dialog_TI, Lines) == 0x20);
struct Story_Keyword_TI { char Text[32]; std::int32_t Type; };
static_assert(sizeof(Story_Keyword_TI) == 36);
static_assert(offsetof(Story_Keyword_TI, Text) == 0);
static_assert(offsetof(Story_Keyword_TI, Type) == 32);
}
namespace leaf {
void Cluster_Collision_Objects_TI(void* input, void* output) {
    auto* objects = static_cast<Object_Vector_TI*>(input);
    auto* groups = static_cast<game_stl::Vector<Object_Vector_TI>*>(output);
    float area = 0.0f;
    for (std::uint32_t i = 0; i < objects->size(); ++i) {
        if (objects->First[i]) {
            float width[4], height[4]; // original home areas are 16 bytes apart.
            collision::Collision_Object_Dimensions(objects->First[i], width, height);
            area = area + (width[0] * height[0]) * 4.0f;
        }
    }
    const float scale = (20.0f);
    const float ratio = (area / (scale * scale)) / *engine::config::Game_Constants_Field<float,0x1540>();
    const auto converted = _mm_cvttss_si64(_mm_set_ss(ratio));
    const auto count = static_cast<std::uint32_t>(converted) + 1u;
    if (count == 1 || count > objects->size()) {
        if (groups->Last != groups->End) {
            Copy_Construct_Pointer_Vector_JL(groups->Last, objects);
            ++groups->Last;
        } else Insert_Pointer_Vector_SL(groups, groups->Last, objects);
        return;
    }
    game_stl::Vector<Point3_TI> centers{};
    for (std::uint32_t i = 0; i < count; ++i) {
        Object_Vector_TI empty{};
        if (groups->Last != groups->End) *groups->Last++ = empty;
        else Insert_Triple_Move_Reallocate_TD(groups, groups->Last, &empty);
        if (empty.First) game_stl::Deallocate_Bytes(empty.First, empty.capacity() * 8);
        const Point3_TI zero{};
        if (centers.Last != centers.End) *centers.Last++ = zero;
        else Insert_Triple_Vector_TB(&centers, centers.Last, &zero);
    }
    for (std::uint32_t i = 0; i < objects->size(); ++i) if (objects->First[i]) Append_Cluster_Object_TI(&groups->First[i % count], objects->First[i]);
    constexpr std::uint32_t max_iterations = 100; // 0x140a28bc8
    for (std::uint32_t iteration = 0; iteration < max_iterations; ++iteration) {
        if (!count) break;
        for (std::uint32_t i = 0; i < count; ++i) {
            auto& group = groups->First[i];
            const auto size = static_cast<std::uint32_t>(group.size());
            if (!size) continue;
            Point3_TI sum{};
            for (std::uint32_t j = 0; j < size; ++j) {
                sum.X += group.First[j]->X; sum.Y += group.First[j]->Y; sum.Z += group.First[j]->Z;
            }
            const float inverse = 1.0f / static_cast<float>(static_cast<std::uint64_t>(size));
            centers.First[i] = {sum.X * inverse, sum.Y * inverse, sum.Z * inverse};
        }
        bool unchanged = true;
        for (std::uint32_t i = 0; i < count; ++i) {
            auto* group = &groups->First[i];
            for (auto* cursor = group->First; cursor != group->Last;) {
                Position_TI* object = *cursor;
                float nearest = -1.0f;
                std::uint32_t selected = 0;
                for (std::uint32_t j = 0; j < count; ++j) {
                    const float dx = object->X - centers.First[j].X;
                    const float dy = object->Y - centers.First[j].Y;
                    const float dz = object->Z - centers.First[j].Z;
                    const float distance = foundation::Square_Root((dx * dx + dy * dy) + dz * dz);
                    if (nearest == -1.0f || nearest > distance) { nearest = distance; selected = j; }
                }
                if (selected == i) ++cursor;
                else {
                    std::memmove(cursor, cursor + 1, reinterpret_cast<std::uintptr_t>(group->Last) - reinterpret_cast<std::uintptr_t>(cursor + 1));
                    --group->Last;
                    Append_Cluster_Object_TI(&groups->First[selected], object);
                    unchanged = false;
                }
            }
        }
        if (unchanged) break;
    }
    if (centers.First) game_stl::Deallocate_Bytes(centers.First, centers.capacity() * 12);
}
REIMPL_REPLACE(0x14043aac0, leaf::Cluster_Collision_Objects_TI);

void* Format_Flag_Names_TI(void* self, void* result, std::int32_t flags) {
    auto* map = static_cast<Name_Map_TI*>(self);
    auto* output = static_cast<game_stl::String*>(result);
    output->Pointer = nullptr; output->Capacity = 15; output->Size = 0;
    struct Text_Guard {game_stl::String Value;Text_Guard(){game_stl::Construct_Empty(&Value);}~Text_Guard(){game_stl::Tidy(&Value);}};
    bool any = false;
    auto remaining = static_cast<std::uint64_t>(static_cast<std::int64_t>(flags));
    std::uint64_t bit = 1;
    while (remaining) {
        if (remaining & 1) {
            if (any) {
                Text_Guard owned_separator;auto& separator=owned_separator.Value;
                separator.Pointer = nullptr;
                std::memcpy(separator.Buffer, " | ", 3);
                separator.Buffer[3] = 0; separator.Size = 3; separator.Capacity = 15;
                Prepend_And_Move_TI(output, &separator);
            }
            const auto key = static_cast<std::int32_t>(bit);
            const auto& bucket = map->Buckets[Integer_Name_Hash_TI(static_cast<std::uint32_t>(bit)) & map->Mask];
            auto* node = bucket.Last;
            bool found = node != map->Head;
            if (found) {
                while (node->Key > key) {
                    if (node == bucket.First) { found = false; break; }
                    node = node->Previous;
                }
                if (node == map->Head || node->Key < key) found = false;
            }
            Text_Guard owned_text;auto& text=owned_text.Value;
            if (found) Copy_String_Construct(&text, &node->Name);
            else {
                std::memcpy(text.Buffer, "-BAD VALUE-", 11);
                text.Buffer[11] = 0; text.Size = 11; text.Capacity = 15;
            }
            Prepend_And_Move_TI(output, &text);
            any = true;
        }
        bit += bit;
        remaining >>= 1;
    }
    return result;
}
REIMPL_REPLACE(0x140510df0, leaf::Format_Flag_Names_TI);

bool Parse_Story_Dialog_TI(char* input, void* output) {
    return engine::story::Parse_Dialog(input,output);
}

REIMPL_REPLACE(0x14047eac0, leaf::Parse_Story_Dialog_TI);
}

#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
// Original names unknown; style/control fields are read by 0x140353f40.
struct Setup_Style_TI {
    std::uint8_t Pad00[0x40]; game_stl::Vector<game_stl::String> Images;
    game_stl::Vector<game_stl::String> Fonts; game_stl::String Name;
    std::uint8_t Pad90[0x18]; game_stl::Vector<game_stl::String> Selected;
    game_stl::String Image; game_stl::String Disabled;
    std::uint8_t Pad100[0x298]; float Scale;
};
static_assert(offsetof(Setup_Style_TI, Images)==0x40);
static_assert(offsetof(Setup_Style_TI, Fonts)==0x58);
static_assert(offsetof(Setup_Style_TI, Name)==0x70);
static_assert(offsetof(Setup_Style_TI, Selected)==0xa8);
static_assert(offsetof(Setup_Style_TI, Image)==0xc0);
static_assert(offsetof(Setup_Style_TI, Disabled)==0xe0);
static_assert(offsetof(Setup_Style_TI, Scale)==0x398);
struct Setup_Binding_TI { void* Owner; std::uint8_t Pad08[0x24]; std::uint32_t Weight; std::uint8_t Pad34[0x1c]; };
static_assert(sizeof(Setup_Binding_TI)==0x50);
static_assert(offsetof(Setup_Binding_TI, Owner)==0);
static_assert(offsetof(Setup_Binding_TI, Weight)==0x2c);
struct Setup_Control_TI {
    void** Vtable; std::uint8_t Pad08[0x78]; Setup_Style_TI* Style; void* Context;
    std::uint8_t Pad90[0xb8]; Setup_Binding_TI Bindings[3];
    std::uint8_t Pad238[0x4c]; std::uint8_t Image_Flags;
    std::uint8_t Pad285[0x9b]; std::uint8_t Images[5][0x50];
};
static_assert(offsetof(Setup_Control_TI,Vtable)==0);
static_assert(offsetof(Setup_Control_TI,Style)==0x80);
static_assert(offsetof(Setup_Control_TI,Context)==0x88);
static_assert(offsetof(Setup_Control_TI,Bindings)==0x148);
static_assert(offsetof(Setup_Control_TI,Image_Flags)==0x284);
static_assert(offsetof(Setup_Control_TI,Images)==0x320);
struct Message_TI { game_stl::WString Text; void* Voice; float Color[4]; };
static_assert(sizeof(Message_TI)==0x38);
static_assert(offsetof(Message_TI,Text)==0);
static_assert(offsetof(Message_TI,Voice)==0x20);
static_assert(offsetof(Message_TI,Color)==0x28);
struct Message_Deque_TI { void* Proxy; Message_TI** Map; std::uint64_t Map_Size, Offset, Size; };
static_assert(sizeof(Message_Deque_TI)==0x28);
static_assert(offsetof(Message_Deque_TI,Map)==8);
static_assert(offsetof(Message_Deque_TI,Map_Size)==0x10);
static_assert(offsetof(Message_Deque_TI,Offset)==0x18);
static_assert(offsetof(Message_Deque_TI,Size)==0x20);
struct Message_Owner_TI {
    std::uint8_t Pad00[0x211c]; std::int32_t Queue_Index;
    std::uint8_t Pad2120[0x850]; Message_Deque_TI Queues[4]; std::uint32_t Timer;
};
static_assert(offsetof(Message_Owner_TI,Queue_Index)==0x211c);
static_assert(offsetof(Message_Owner_TI,Queues)==0x2970);
static_assert(offsetof(Message_Owner_TI,Timer)==0x2a10);
struct Message_Type_TI { std::uint8_t Pad00[0x2f58]; void* Normal; std::uint8_t Pad2F60[8]; void* Priority; };
static_assert(offsetof(Message_Type_TI,Normal)==0x2f58);
static_assert(offsetof(Message_Type_TI,Priority)==0x2f68);
struct Message_Player_TI { std::uint8_t Pad00[0x68]; Message_Type_TI* Type; };
static_assert(offsetof(Message_Player_TI,Type)==0x68);
}
namespace leaf {
std::uintptr_t Setup_Text_Style_TI(void* self, void* context) {
    auto* c=static_cast<Setup_Control_TI*>(self); c->Context=context;
    if(c->Style && c->Style->Name.Size && c->Style->Name.c_str()) {
        struct Text_Guard {game_stl::String Value{};Text_Guard(){game_stl::Construct_Empty(&Value);}~Text_Guard(){game_stl::Tidy(&Value);}} pending;
        auto& text=pending.Value;
        Assign_String_TA(&text,c->Style->Name.c_str(),std::strlen(c->Style->Name.c_str()));
        // signature from call site 0x140353fdf: RCX self, RDX text, R8D zero.
        reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>(c->Vtable[20])(self,text.c_str(),0);
    }
    for(auto& b:c->Bindings) { b.Owner=self; b.Weight=100; }
    auto first=[](const game_stl::Vector<game_stl::String>& v)->const char* { return v.size() && v.First->Size ? v.First->c_str():nullptr; };
    // signature from call site 0x140354095: RCX self, RDX optional font.
    reinterpret_cast<void(*)(void*,const char*)>(c->Vtable[22])(self,c->Style?first(c->Style->Fonts):nullptr);
    for(unsigned i=0;i<5;++i) {
        auto* style=c->Style; const char* name=nullptr;
        if(style) { if(i==0) name=first(style->Selected); else if(i==1) name=first(style->Images); else { auto& text=i==2?style->Image:style->Disabled; if(text.Size) name=text.c_str(); } }
        const auto value=static_cast<std::uint8_t>(Set_Quad_Texture_KY(c->Images[i],name,nullptr,style?style->Scale:1.0f));
        c->Image_Flags=static_cast<std::uint8_t>((c->Image_Flags & ~(2u<<i)) | (static_cast<unsigned>(value)<<(i+1)));
    }
    // signature from call site 0x14035426b: RCX self, EDX zero.
    reinterpret_cast<void(*)(void*,std::uint32_t)>(c->Vtable[26])(self,0);
    // signature from call site 0x140354288; rule 9 preserves unused integer positions.
    return reinterpret_cast<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(c->Vtable[27])(self,0,0,0);
}
REIMPL_REPLACE(0x140353f40, leaf::Setup_Text_Style_TI);
void Queue_Text_Message_TI(void* self, const void* input, const float* color, std::uint8_t priority, void* voice) {
    auto* owner=static_cast<Message_Owner_TI*>(self); auto* text=static_cast<const game_stl::WString*>(input);
    if(!owner->Queue_Index || !text->Size) return;
    if(!voice) { auto* player=static_cast<Message_Player_TI*>(Current_Pointer(::players::Primary_Field<void>())); voice=priority?player->Type->Priority:player->Type->Normal; }
    struct Local_Message : Message_TI {~Local_Message(){game_stl::Tidy(&Text);}};
    Local_Message local{}; local.Text.Capacity=7; Float4_Set_One(local.Color);
    Assign_Wide_Text_TC(&local.Text,text->c_str(),text->Size); local.Voice=voice; std::memcpy(local.Color,color,16);
    auto* queue=&owner->Queues[owner->Queue_Index];
    if(queue->Map_Size<=queue->Size+1) Grow_Deque_Map_SR(queue,1);
    const auto normalized=queue->Offset & (queue->Map_Size-1);
    const auto offset=priority ? (normalized?normalized:queue->Map_Size)-1 : normalized+queue->Size;
    const auto slot=offset & (queue->Map_Size-1);
    if(!queue->Map[slot]) queue->Map[slot]=static_cast<Message_TI*>(game_stl::Game_New(0x38));
    auto* entry=queue->Map[slot]; entry->Text.Pointer=nullptr; entry->Text.Size=0; entry->Text.Capacity=7; Float4_Set_One(entry->Color);
    // A failed copy may retain the spare block, but never a live uncounted string.
    try{Assign_Wide_Text_TC(&entry->Text,local.Text.c_str(),local.Text.Size);}
    catch(...){game_stl::Tidy(&entry->Text);throw;}
    entry->Voice=local.Voice; std::memcpy(entry->Color,local.Color,16); ++queue->Size;
    queue->Offset=priority?offset:normalized;
    if(priority) owner->Timer=0;
}
REIMPL_REPLACE(0x1402dd630, leaf::Queue_Text_Message_TI);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
namespace {
struct Selection_Type_TI { std::uint8_t Pad00[0x108]; std::uint8_t Excluded; std::uint8_t Pad109[0x1f9f]; std::uint8_t Preferred; };
static_assert(offsetof(Selection_Type_TI,Excluded)==0x108);
static_assert(offsetof(Selection_Type_TI,Preferred)==0x20a8);
struct Selection_Player_TI { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x12]; std::uint8_t Human; std::uint8_t Pad63[5]; Selection_Type_TI* Type; };
static_assert(offsetof(Selection_Player_TI,Id)==0x4c);
static_assert(offsetof(Selection_Player_TI,Human)==0x62);
static_assert(offsetof(Selection_Player_TI,Type)==0x68);
struct Selection_Context_TI { std::uint8_t Pad00[0x28]; void* Player; };
static_assert(offsetof(Selection_Context_TI,Player)==0x28);
struct Selection_TI { std::uint8_t Pad00[0x28]; Selection_Context_TI* Context; std::int32_t Player,Mode; void* Controls[6]; std::uint8_t Pad68; std::uint8_t Initialized; };
static_assert(offsetof(Selection_TI,Context)==0x28);
static_assert(offsetof(Selection_TI,Player)==0x30);
static_assert(offsetof(Selection_TI,Mode)==0x34);
static_assert(offsetof(Selection_TI,Controls)==0x38);
static_assert(offsetof(Selection_TI,Initialized)==0x69);
struct Selection_Manager_TI { std::uint8_t Pad00[0x18]; void* Players; };
static_assert(offsetof(Selection_Manager_TI,Players)==0x18);
struct Selection_Record_TI { std::uint8_t Pad00[0x30]; std::int32_t Active; };
static_assert(offsetof(Selection_Record_TI,Active)==0x30);
struct Match_Player_TI { std::uint8_t Pad00[0x68]; void* Type; std::uint8_t Pad70[0x330]; void* Costs; };
static_assert(offsetof(Match_Player_TI,Type)==0x68);
static_assert(offsetof(Match_Player_TI,Costs)==0x3a0);
struct Match_Context_Player_TI { std::uint8_t Pad00[0x28]; Match_Player_TI* Player; };
static_assert(offsetof(Match_Context_Player_TI,Player)==0x28);
struct Match_Receiver_TI { std::uint8_t Pad00[0x58]; void* Object; };
static_assert(offsetof(Match_Receiver_TI,Object)==0x58);
struct Match_Mode_TI { std::uint8_t Pad00[0xa8]; std::uint8_t Suppress; };
static_assert(offsetof(Match_Mode_TI,Suppress)==0xa8);
struct Match_Context_TI { std::uint8_t Pad00[0x20]; Match_Receiver_TI* Receiver; Match_Context_Player_TI* Owner; std::uint8_t Pad30[0x14]; float Cost; std::uint8_t Pad48[8]; Match_Mode_TI* Mode; std::uint8_t Pad58[0x78]; void** Objects; std::uint8_t PadD8[0x60]; game_stl::Vector<std::uint64_t> Matched; game_stl::Vector<std::uint64_t> Candidates; };
static_assert(offsetof(Match_Context_TI,Receiver)==0x20);
static_assert(offsetof(Match_Context_TI,Owner)==0x28);
static_assert(offsetof(Match_Context_TI,Cost)==0x44);
static_assert(offsetof(Match_Context_TI,Mode)==0x50);
static_assert(offsetof(Match_Context_TI,Objects)==0xd0);
static_assert(offsetof(Match_Context_TI,Matched)==0x138);
static_assert(offsetof(Match_Context_TI,Candidates)==0x150);
struct Match_Record_TI { std::uint32_t Unused; std::int32_t First,Second; std::uint8_t Pad0C[0xac]; };
static_assert(sizeof(Match_Record_TI)==0xb8);
static_assert(offsetof(Match_Record_TI,First)==4);
static_assert(offsetof(Match_Record_TI,Second)==8);
struct Match_Object_TI { std::uint8_t Pad00[0x78]; float X,Y; std::uint8_t Pad80[0x218]; void* Type; };
static_assert(offsetof(Match_Object_TI,X)==0x78);
static_assert(offsetof(Match_Object_TI,Y)==0x7c);
static_assert(offsetof(Match_Object_TI,Type)==0x298);
void Append_Match_TI(game_stl::Vector<std::uint64_t>* vector,void* value) { const auto bits=reinterpret_cast<std::uint64_t>(value); if(vector->Last!=vector->End) *vector->Last++=bits; else leaf::Insert_Qword_Vector_TB(vector,vector->Last,&bits); }
}
namespace leaf {
void Populate_Wrapped_Dialog_TI(const char* name,const std::wstring* text,void* value) {
    game_stl::Vector<game_stl::WString> lines{};
    auto key=[&]() { game_stl::String result{}; game_stl::Construct_Empty(&result); Assign_String_TA(&result,name,std::strlen(name)); return result; };
    auto string=key();
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<std::string*>(&string),false); game_stl::Tidy(&string);
    string=key(); Wrap_Gadget_Text_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<std::string*>(&string),text,reinterpret_cast<std::vector<std::wstring>*>(&lines)); game_stl::Tidy(&string);
    for(std::uint32_t i=0;i<lines.size();++i) { string=key(); Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<std::string*>(&string),lines.First+i,i,value,value,0,0,1,0); game_stl::Tidy(&string); }
    string=key(); engine::ui::Reset_Named_Listbox_Scroll(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<std::string*>(&string)); game_stl::Tidy(&string);
    string=key(); engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<std::string*>(&string)); game_stl::Tidy(&string);
    if(lines.First) { for(auto* line=lines.First;line!=lines.Last;++line) game_stl::Tidy(line); game_stl::Deallocate_Bytes(lines.First,lines.capacity()*32); }
}
REIMPL_REPLACE(0x140091f10, leaf::Populate_Wrapped_Dialog_TI);
std::uintptr_t Refresh_Player_Selection_TI(void* self) {
    auto* state=static_cast<Selection_TI*>(self);
    if(!state->Initialized) {
        auto* current=state->Context->Player;
        auto* table=::players::Primary_Field<game_stl::Vector<void*>>();
        for(std::int32_t i=0;i<static_cast<std::int32_t>(table->size());++i) {
            auto* p=static_cast<Selection_Player_TI*>(collision::Find_Owner_By_Index(table,i));
            if(!p || !collision::Owners_Related(p,current)) continue;
            auto* manager=*engine::modes::Manager_Field<Selection_Manager_TI*,0x38>();
            auto* record=static_cast<Selection_Record_TI*>(Record72_At_Index_Entry(manager->Players,p->Id));
            if(!record || !record->Active || p->Type->Excluded) continue;
            if(!state->Mode) { if(p->Human) { state->Player=p->Id; break; } if(p->Type->Preferred) state->Player=p->Id; }
            else if(state->Player==-1 || p->Id==Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>()) || p->Id==leaf::Get_Child_Value_4_Or_Minus_One_O(engine::modes::Manager_Field<void,0x0>())) state->Player=p->Id;
        }
        // signature from call sites 0x1405f5bc5..bed: only RCX defined, slot 6.
        for(unsigned i=0;i<5;++i) { auto* c=state->Controls[i]; (*reinterpret_cast<void(***)(void*)>(c))[6](c); }
        Initialize_Plan_Targets_TC(state->Controls[5]); state->Initialized=1;
    }
    auto* singleton=engine::ai::Get_The_AI();
    auto forward=[state](unsigned index) {
        using namespace std::chrono;
        const bool trace=engine::verbose::Enabled();
        const auto start=trace ? steady_clock::now() : steady_clock::time_point{};
        auto* control=state->Controls[index];
        // Signature from 0x1405f5cc8/5d58: slot 2, RCX, trailing arguments unused.
        auto result=(*reinterpret_cast<std::uintptr_t(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(control))[2](control,0,0,0);
        if(trace) {
            const auto elapsed=steady_clock::now()-start;
            engine::simulation::Work_Profile::Add(index,elapsed);
            const auto us=duration_cast<microseconds>(elapsed).count();
            static constexpr const char* names[]{"perception","goals","planning","execution","learning","templates"};
            if(us>=1000) engine::verbose::Log("AI service","system=%s elapsed_us=%lld",names[index],us);
        }
        return result;
    };
    if(engine::ai::The_AI_Mode_Enabled(singleton,state->Mode)) {
        for(unsigned i=0;i<6;++i) if(Is_Epoch_Current_SA(state->Controls[i])) { if(i==5) return forward(i); forward(i); }
    } else if(!state->Mode) {
        auto* dialog=*engine::simulation::Auto_Resolve_Field<void*,0x0>();
        // signature from call site 0x1405f5c9d: RCX dialog; EAX tested.
        if((*reinterpret_cast<std::int32_t(***)(void*)>(dialog))[28](dialog) && Is_Epoch_Current_SA(state->Controls[2])) return forward(2);
    }
    return 0;
}
REIMPL_REPLACE(0x1405f5ab0, leaf::Refresh_Player_Selection_TI);
void Match_Production_Candidate_TI(void*,std::int32_t index,void* context) {
    auto* c=static_cast<Match_Context_TI*>(context); void* object=c->Objects[index];
    auto test=[&]() { return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(object),0x2a,-1); };
    auto* records=*engine::ai::Selection_Cache_Buffer<Match_Record_TI*>(engine::ai::Selection_Buffer::GoalRecords);
    if(!c->Mode->Suppress && records[index].First==-1 && records[index].Second==-1) { float cost; if(test()) cost=static_cast<float>(Scaled_Tactical_Cost_QB(object,c->Owner->Player)); else cost=Modified_Object_Cost_QL(c->Owner->Player->Costs,object); c->Cost=cost+c->Cost; }
    (*engine::ai::Selection_Cache_Buffer<Match_Record_TI*>(engine::ai::Selection_Buffer::GoalRecords))[index].First=-1;
    if(!test()) { Append_Match_TI(&c->Matched,nullptr); return; }
    void* receiver=c->Receiver->Object; if(!receiver) return;
    auto* candidates=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Match_Object_TI*>>(engine::ai::Selection_Buffer::BuildObjects);
    std::uint32_t selected=0xffffffff; float minimum=1e18f;
    for(std::uint32_t i=0;i<candidates->size();++i) {
        auto* candidate=candidates->First[i]; void* type=c->Owner->Player->Type;
        auto count=static_cast<std::int32_t>(Production_Option_Count_BW(candidate->Type,type));
        for(std::int32_t j=0;j<count;++j) if(Production_Option_At_BW(candidate->Type,type,j)==object) {
            // signature from call site 0x14072822b: RCX receiver; RAX points at float coordinates, slot 13.
            const auto* position=(*reinterpret_cast<float*(***)(void*)>(receiver))[13](receiver);
            const float dx=candidate->X-position[0],dy=candidate->Y-position[1]; const float distance=dx*dx+dy*dy;
            if(minimum>distance) { minimum=distance; selected=i; } break;
        }
    }
    if(selected==0xffffffff) { Append_Match_TI(&c->Matched,nullptr); return; }
    Append_Match_TI(&c->Candidates,candidates->First[static_cast<std::int32_t>(selected)]);
    auto* cursor=candidates->First+static_cast<std::int32_t>(selected); std::memmove(cursor,cursor+1,reinterpret_cast<std::uintptr_t>(candidates->Last)-reinterpret_cast<std::uintptr_t>(cursor+1)); --candidates->Last;
    Append_Match_TI(&c->Matched,object);
}
REIMPL_REPLACE(0x140728000, leaf::Match_Production_Candidate_TI);
}

#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/mega/mega_file.hpp"
namespace {
struct Sound_Node_TI { Sound_Node_TI* Next; Sound_Node_TI* Previous; std::uint32_t Key; std::uint8_t Pad14[4]; void* Value; };
static_assert(sizeof(Sound_Node_TI)==0x20);
static_assert(offsetof(Sound_Node_TI,Next)==0);
static_assert(offsetof(Sound_Node_TI,Previous)==8);
static_assert(offsetof(Sound_Node_TI,Key)==0x10);
static_assert(offsetof(Sound_Node_TI,Value)==0x18);
struct Sound_Bucket_TI { Sound_Node_TI* First; Sound_Node_TI* Last; };
static_assert(offsetof(Sound_Bucket_TI,First)==0);
static_assert(offsetof(Sound_Bucket_TI,Last)==8);
struct Sound_Record_TI { std::uint8_t Pad00[8]; std::uint32_t Kind; std::uint8_t Pad0C[0x24]; std::uint32_t Playing; std::uint8_t Pad34[4]; std::int32_t Sample,Stream,Active; std::uint8_t Pad44[0x44]; };
static_assert(sizeof(Sound_Record_TI)==0x88);
static_assert(offsetof(Sound_Record_TI,Kind)==8);
static_assert(offsetof(Sound_Record_TI,Playing)==0x30);
static_assert(offsetof(Sound_Record_TI,Sample)==0x38);
static_assert(offsetof(Sound_Record_TI,Stream)==0x3c);
static_assert(offsetof(Sound_Record_TI,Active)==0x40);
struct Sound_Manager_TI { std::uint8_t Active; std::uint8_t Pad01[3]; std::uint32_t State; std::uint8_t Pad08[0x10]; Sound_Node_TI* Head; std::uint64_t Size; Sound_Bucket_TI* Buckets; std::uint8_t Pad30[0x10]; std::uint64_t Mask; std::uint8_t Pad48[8]; void* First; void* Last; std::uint8_t Pad60[8]; void* Proxy; Sound_Record_TI** Records; std::int32_t Count; std::uint8_t Pad7C[0x18]; std::uint8_t Flag; std::uint8_t Pad95[3]; float Scale; std::uint8_t Pad9C[4]; game_stl::String Name; void* Other_First; void* Other_Last; };
static_assert(offsetof(Sound_Manager_TI,Active)==0);
static_assert(offsetof(Sound_Manager_TI,State)==4);
static_assert(offsetof(Sound_Manager_TI,Head)==0x18);
static_assert(offsetof(Sound_Manager_TI,Size)==0x20);
static_assert(offsetof(Sound_Manager_TI,Buckets)==0x28);
static_assert(offsetof(Sound_Manager_TI,Mask)==0x40);
static_assert(offsetof(Sound_Manager_TI,First)==0x50);
static_assert(offsetof(Sound_Manager_TI,Last)==0x58);
static_assert(offsetof(Sound_Manager_TI,Proxy)==0x68);
static_assert(offsetof(Sound_Manager_TI,Records)==0x70);
static_assert(offsetof(Sound_Manager_TI,Count)==0x78);
static_assert(offsetof(Sound_Manager_TI,Flag)==0x94);
static_assert(offsetof(Sound_Manager_TI,Scale)==0x98);
static_assert(offsetof(Sound_Manager_TI,Name)==0xa0);
static_assert(offsetof(Sound_Manager_TI,Other_First)==0xc0);
static_assert(offsetof(Sound_Manager_TI,Other_Last)==0xc8);
struct Archive_Lock_TI { HANDLE Handle; const char* Owner; };
static_assert(offsetof(Archive_Lock_TI,Handle)==0);
static_assert(offsetof(Archive_Lock_TI,Owner)==8);
struct Archive_Owner_TI { std::uint8_t Pad00[0x28]; Archive_Lock_TI Lock; };
static_assert(offsetof(Archive_Owner_TI,Lock)==0x28);
struct Archive_Entry_TI { std::uint8_t Pad00[0x28]; MegaFileClass Archive; };
static_assert(offsetof(Archive_Entry_TI,Archive)==0x28);
struct Production_Type_TI { std::uint8_t Pad00[0xf8]; game_stl::String Name; std::uint8_t Pad118[8]; game_stl::String Registered_Name; game_stl::WString Display_Name; };
static_assert(offsetof(Production_Type_TI,Name)==0xf8);
static_assert(offsetof(Production_Type_TI,Registered_Name)==0x120);
static_assert(offsetof(Production_Type_TI,Display_Name)==0x140);
struct Credit_Node_TI { Credit_Node_TI* Next; Credit_Node_TI* Previous; std::uint8_t Active; std::uint8_t Pad11[3]; std::int32_t Expiry; std::uint32_t Crc; std::uint8_t Pad1C[4]; leaf_h::RecordKey Key; };
static_assert(sizeof(Credit_Node_TI)==0x40);
static_assert(offsetof(Credit_Node_TI,Next)==0);
static_assert(offsetof(Credit_Node_TI,Previous)==8);
static_assert(offsetof(Credit_Node_TI,Active)==0x10);
static_assert(offsetof(Credit_Node_TI,Expiry)==0x14);
static_assert(offsetof(Credit_Node_TI,Crc)==0x18);
static_assert(offsetof(Credit_Node_TI,Key)==0x20);
struct Production_Effects_TI { std::uint8_t Pad00[0xa0]; std::uint8_t Tree[0x10]; std::uint8_t PadB0[0x1d8]; Credit_Node_TI* Credit_Head; std::uint64_t Credit_Size; };
static_assert(offsetof(Production_Effects_TI,Tree)==0xa0);
static_assert(offsetof(Production_Effects_TI,Credit_Head)==0x288);
static_assert(offsetof(Production_Effects_TI,Credit_Size)==0x290);
struct Production_Source_TI { std::uint8_t Pad00[0x58]; std::int32_t Owner; std::uint8_t Pad5C[0x5c]; Production_Effects_TI* Effects; std::uint8_t PadC0[0x1d8]; Production_Type_TI* Type; };
static_assert(offsetof(Production_Source_TI,Owner)==0x58);
static_assert(offsetof(Production_Source_TI,Effects)==0xb8);
static_assert(offsetof(Production_Source_TI,Type)==0x298);
struct Production_Effect_TI { void** Vtable; std::uint8_t Pad08[0x34]; std::int32_t Mode; std::uint8_t Pad40[0x138]; std::uint32_t Value; float Duration,Credit_Duration; };
static_assert(offsetof(Production_Effect_TI,Vtable)==0);
static_assert(offsetof(Production_Effect_TI,Mode)==0x3c);
static_assert(offsetof(Production_Effect_TI,Value)==0x178);
static_assert(offsetof(Production_Effect_TI,Duration)==0x17c);
static_assert(offsetof(Production_Effect_TI,Credit_Duration)==0x180);
struct Timed_Effect_TI { std::uint32_t Value; std::int32_t Expiry; std::uint32_t Crc; std::uint8_t Pad0C[4]; leaf_h::RecordKey Key; };
static_assert(sizeof(Timed_Effect_TI)==0x30);
static_assert(offsetof(Timed_Effect_TI,Value)==0);
static_assert(offsetof(Timed_Effect_TI,Expiry)==4);
static_assert(offsetof(Timed_Effect_TI,Crc)==8);
static_assert(offsetof(Timed_Effect_TI,Key)==0x10);
struct Cached_Owner_TI { std::uint32_t Unused; std::int32_t Id; };
static_assert(offsetof(Cached_Owner_TI,Id)==4);
std::int32_t Effect_Expiry_TI(float duration) { if(duration>0) { const auto now=leaf::Get_Registry_Value10(); const float ticks=leaf::Get_Global_Count_As_Float_RV()*duration+0.5f; return static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(ticks)))+static_cast<std::uint32_t>(now)); } return duration==-1.0f?-1:0; }
std::uint32_t Effect_Crc_TI(const char* text) { return text?leaf::crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0):0; }
}
namespace leaf {
// Native whole-manager cleanup is implemented in audio/sfx_manager.cpp.
void Get_Archive_Member_Name_TI(void* self,std::int32_t id,std::int32_t member,void* output) {
    auto* entry=static_cast<Archive_Entry_TI*>(Find_Locked_Id_SZ(self,id)); auto* text=static_cast<game_stl::String*>(output);
    if(!entry) { text->Size=0; const_cast<char*>(text->c_str())[0]=0; return; }
    auto* lock=&static_cast<Archive_Owner_TI*>(self)->Lock;
    if((*reimpl::at<DWORD(WINAPI*)(HANDLE,DWORD)>(reimpl::Import::KERNEL32_WaitForSingleObject))(lock->Handle,10000)==0) lock->Owner=nullptr;
    else Debug_Printf("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",lock->Owner?lock->Owner:"Unknown");
    entry->Archive.Get_Member_Name(member,*static_cast<std::string*>(output));
    const auto* owner=lock->Owner; lock->Owner=nullptr;
    if(!(*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_ReleaseMutex))(lock->Handle)) { const auto error=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))(); Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner); }
}
REIMPL_REPLACE(0x140219b20, leaf::Get_Archive_Member_Name_TI);
bool Apply_Production_Effect_TI(void* self,void* source,void* target) {
    auto* effect=static_cast<Production_Effect_TI*>(self); auto* s=static_cast<Production_Source_TI*>(source); auto* t=static_cast<Production_Source_TI*>(target);
    // signature from call site 0x140708aa1: RCX self, RDX source, R8 target are untouched parameters; AL tested.
    if(!reinterpret_cast<bool(*)(void*,void*,void*)>(effect->Vtable[5])(self,source,target) || !t->Effects) return false;
    float duration=-1.0f; if(effect->Mode==6) { auto* manager=*engine::modes::Manager_Field<Selection_Manager_TI*,0x38>(); struct Hero_Manager_TI { std::uint8_t Pad00[0xa0]; std::uint8_t Events; }; static_assert(offsetof(Hero_Manager_TI,Events)==0xa0); Story_Hero_Landed_BT(&reinterpret_cast<Hero_Manager_TI*>(manager)->Events,target,source); duration=effect->Duration; }
    game_stl::String name; Copy_String_Construct(&name,&s->Type->Registered_Name);
    leaf_h::RecordKey key; void* built=Init_Object_Key_From_Name(self,&key,source,0);
    const std::int32_t kind=3; auto* vector=static_cast<game_stl::Vector<Timed_Effect_TI>*>(Tree_Vector_Value_TA(t->Effects->Tree,&kind)); if(vector->capacity()<16) Rebuild_Key_Vector_KQ(vector,16);
    Timed_Effect_TI record; record.Expiry=Effect_Expiry_TI(duration); record.Value=effect->Value; Copy_Object_Key_Record_Entry(&record.Key,built); record.Crc=Effect_Crc_TI(name.c_str());
    if(vector->Last==vector->End) Insert_Key_Triple_TE(vector,vector->Last,&record); else { vector->Last->Value=record.Value; vector->Last->Expiry=record.Expiry; vector->Last->Crc=record.Crc; Copy_Object_Key_Record_Entry(&vector->Last->Key,&record.Key); ++vector->Last; }
    Clear_Object_Key_Record(&record.Key); Clear_Object_Key_Record(&key); game_stl::Tidy(&name);
    Apply_Named_Object_Effect(self,source,target,0,1); Apply_Effect_To_Two_Objects_CG(self,source,target); return true;
}
REIMPL_REPLACE(0x140708a80, leaf::Apply_Production_Effect_TI);
bool Sabotage_Credit_Production_TI(void* self,void* source,void* target) {
    if(!source || !target) return false; auto* effect=static_cast<Production_Effect_TI*>(self); auto* s=static_cast<Production_Source_TI*>(source); auto* t=static_cast<Production_Source_TI*>(target); if(!t->Effects) return false;
    const char* name=s->Type->Name.c_str(); const float duration=effect->Credit_Duration;
    leaf_h::RecordKey key; void* built=Init_Object_Key_From_Name(self,&key,source,0); const auto expiry=Effect_Expiry_TI(duration);
    auto* list=t->Effects; auto* node=list->Credit_Head->Next;
    while(node!=list->Credit_Head && leaf_h::Record_Key_Not_Equal(&node->Key,static_cast<leaf_h::RecordKey*>(built))) node=node->Next;
    if(node!=list->Credit_Head) { node->Expiry=expiry; node->Active=1; node->Crc=Effect_Crc_TI(name); }
    else {
        Timed_Effect_TI local; reinterpret_cast<std::uint8_t*>(&local.Value)[0]=1; local.Expiry=expiry; Copy_Object_Key_Record_Entry(&local.Key,built); local.Crc=Effect_Crc_TI(name);
        auto* head=list->Credit_Head;
        if(list->Credit_Size==0x3ffffffffffffff) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
        node=static_cast<Credit_Node_TI*>(game_stl::Game_New(0x40)); node->Active=1; node->Expiry=local.Expiry; node->Crc=local.Crc; Copy_Object_Key_Record_Entry(&node->Key,&local.Key);
        ++list->Credit_Size; auto* tail=head->Previous; node->Previous=tail; node->Next=head; head->Previous=node; tail->Next=node; Clear_Object_Key_Record(&local.Key);
    }
    Clear_Object_Key_Record(&key);
    bool friendly=s->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(!friendly) { auto* owner=static_cast<Cached_Owner_TI*>(Get_Cached_Owner_Value_KR(target)); if(owner->Id!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) return true; }
    engine::abilities::Notify_Sabotage(
        friendly ? L"%ls halted credit production on %ls for %g seconds."
                 : L"Enemy agent %ls halted credit production on %ls for %g seconds.",
        s->Type->Display_Name.c_str(), t->Type->Display_Name.c_str(), static_cast<double>(duration));
    return true;
}
REIMPL_REPLACE(0x1405b2450, leaf::Sabotage_Credit_Production_TI);
}

#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
namespace {
struct Render_Style_TI {
    game_stl::String Name;
    std::uint8_t Pad20[0x308];
    Pair_TI Progress_Offset;
    Pair_TI Secondary_Offset;
    Pair_TI Underlay_Offset;
    Pair_TI Overlay_Offsets[3];
    std::uint8_t Pad358[0x44];
    float Interval;
    std::uint8_t Pad3A0[0x41];
    std::uint8_t Text_Flags;
    std::int8_t World_Flags;
    std::uint8_t Flags;
    std::int8_t Background_Flags;
    std::int8_t Overlay_Flags;
};
static_assert(offsetof(Render_Style_TI,Name)==0x0);
static_assert(offsetof(Render_Style_TI,Progress_Offset)==0x328);
static_assert(offsetof(Render_Style_TI,Secondary_Offset)==0x330);
static_assert(offsetof(Render_Style_TI,Underlay_Offset)==0x338);
static_assert(offsetof(Render_Style_TI,Overlay_Offsets)==0x340);
static_assert(offsetof(Render_Style_TI,Interval)==0x39c);
static_assert(offsetof(Render_Style_TI,Text_Flags)==0x3e1);
static_assert(offsetof(Render_Style_TI,World_Flags)==0x3e2);
static_assert(offsetof(Render_Style_TI,Flags)==0x3e3);
static_assert(offsetof(Render_Style_TI,Background_Flags)==0x3e4);
static_assert(offsetof(Render_Style_TI,Overlay_Flags)==0x3e5);
struct Render_Quad_TI {
    std::uint8_t Pad0[0x8];
    Point3_TI Position;
    std::uint8_t Pad14[0x18];
    std::int32_t Percent;
    std::uint8_t Pad30[0x9];
    std::uint8_t Red;
    std::uint8_t Green;
    std::uint8_t Blue;
    std::uint8_t Pad3C[0x4];
    void* Resource;
    std::uint8_t Tail[8];
};
static_assert(offsetof(Render_Quad_TI,Position)==0x8);
static_assert(offsetof(Render_Quad_TI,Percent)==0x2c);
static_assert(offsetof(Render_Quad_TI,Red)==0x39);
static_assert(offsetof(Render_Quad_TI,Green)==0x3a);
static_assert(offsetof(Render_Quad_TI,Blue)==0x3b);
static_assert(offsetof(Render_Quad_TI,Resource)==0x40);
static_assert(offsetof(Render_Quad_TI,Tail)==0x48);
static_assert(sizeof(Render_Quad_TI)==0x50);
struct Render_Control_TI {
    void** Vtable;
    std::uint8_t Pad8[0x28];
    Pair_TI Screen;
    Pair_TI Screen_Offset;
    std::uint8_t Pad40[0x40];
    Render_Style_TI* Style;
    void* Parent;
    std::uint8_t Pad90[0x1c];
    float Fill_Amount;
    std::uint8_t PadB0[0xc];
    std::int32_t Level;
    std::uint8_t Visibility;
    std::uint8_t PadC1[0x87];
    Render_Quad_TI Text;
    std::uint8_t Pad198[0x50];
    Render_Quad_TI Fill;
    std::uint8_t Pad238[0x4];
    float Elapsed;
    std::uint8_t Pad240[0x20];
    Pair_TI Text_Offset;
    Pair_TI Selected_Offset;
    std::uint8_t Text_Flags;
    std::uint8_t Pad271[0x7];
    Point3_TI Position_Offset;
    std::uint8_t Image_Flags;
    std::uint8_t Image_Flags2;
    std::uint8_t Pad286[0x2];
    Point3_TI Color;
    std::uint8_t Pad294[0x3c];
    Render_Quad_TI Background;
    Render_Quad_TI Selected;
    Render_Quad_TI Hover;
    Render_Quad_TI Pressed;
    Render_Quad_TI Progress;
    Render_Quad_TI Secondary;
    Render_Quad_TI Underlay;
    Render_Quad_TI Overlays[3];
    std::int32_t State;
    std::uint8_t Pad5F4[0x4];
    Pair_TI Pressed_Offset;
};
static_assert(offsetof(Render_Control_TI,Vtable)==0x0);
static_assert(offsetof(Render_Control_TI,Screen)==0x30);
static_assert(offsetof(Render_Control_TI,Screen_Offset)==0x38);
static_assert(offsetof(Render_Control_TI,Style)==0x80);
static_assert(offsetof(Render_Control_TI,Parent)==0x88);
static_assert(offsetof(Render_Control_TI,Fill_Amount)==0xac);
static_assert(offsetof(Render_Control_TI,Level)==0xbc);
static_assert(offsetof(Render_Control_TI,Visibility)==0xc0);
static_assert(offsetof(Render_Control_TI,Text)==0x148);
static_assert(offsetof(Render_Control_TI,Fill)==0x1e8);
static_assert(offsetof(Render_Control_TI,Elapsed)==0x23c);
static_assert(offsetof(Render_Control_TI,Text_Offset)==0x260);
static_assert(offsetof(Render_Control_TI,Selected_Offset)==0x268);
static_assert(offsetof(Render_Control_TI,Text_Flags)==0x270);
static_assert(offsetof(Render_Control_TI,Position_Offset)==0x278);
static_assert(offsetof(Render_Control_TI,Image_Flags)==0x284);
static_assert(offsetof(Render_Control_TI,Image_Flags2)==0x285);
static_assert(offsetof(Render_Control_TI,Color)==0x288);
static_assert(offsetof(Render_Control_TI,Background)==0x2d0);
static_assert(offsetof(Render_Control_TI,Selected)==0x320);
static_assert(offsetof(Render_Control_TI,Hover)==0x370);
static_assert(offsetof(Render_Control_TI,Pressed)==0x3c0);
static_assert(offsetof(Render_Control_TI,Progress)==0x410);
static_assert(offsetof(Render_Control_TI,Secondary)==0x460);
static_assert(offsetof(Render_Control_TI,Underlay)==0x4b0);
static_assert(offsetof(Render_Control_TI,Overlays)==0x500);
static_assert(offsetof(Render_Control_TI,State)==0x5f0);
static_assert(offsetof(Render_Control_TI,Pressed_Offset)==0x5f8);

void Position_Quad_TI(Render_Quad_TI* quad,const Point3_TI& position) { quad->Position=position; }
void Add_Quad_TI(Render_Quad_TI* quad,std::int32_t level,std::int32_t flags) { leaf::Add_Object_By_Level_KQ(engine::ui::Command_Bar_At<void,0x140b27f60>(),quad,level,flags); }
}
namespace leaf {
void Render_Text_Control_TI(void* self) {
    auto* c=static_cast<Render_Control_TI*>(self); const auto initial_state=c->State;
    if(!initial_state || (c->Visibility&2) || (c->Parent && leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(c->Parent)))) return;
    if(c->Text_Flags&4) {
        const float interval=c->Style?c->Style->Interval:0.0f;
        const bool alternate=(_mm_cvttss_si32(_mm_set_ss(c->Elapsed/interval))&1)!=0;
        if(alternate && (!c->Style || !(c->Style->Flags&0x10))) return;
        auto channel=[&](float value) { auto result=static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(value*255.0f))); return static_cast<std::uint8_t>(alternate?result>>1:result); };
        const auto red=channel(c->Color.X),green=channel(c->Color.Y),blue=channel(c->Color.Z);
        c->Background.Red=red; c->Background.Green=green; c->Background.Blue=blue;
        c->Text.Red=red; c->Text.Green=green; c->Text.Blue=blue;
    }
    c->Image_Flags2 &= 0xf7; auto* style=c->Style; std::int32_t level=c->Level; Point3_TI position;
    if((initial_state==5 && (!style || style->Overlay_Flags<0)) || (style && style->World_Flags<0)) {
        void* camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
        // signature from call sites 0x14034e41e/426: RCX camera only, slots 0 and 1; result unused.
        if(camera) { (*reinterpret_cast<void(***)(void*)>(camera))[0](camera); (*reinterpret_cast<void(***)(void*)>(camera))[1](camera); }
        float direction[4]; // original local spans 16 bytes; Camera_Pixel_Ray writes three floats.
        Camera_Pixel_Ray_RY(camera,_mm_cvttss_si32(_mm_set_ss(c->Screen.X)),_mm_cvttss_si32(_mm_set_ss(c->Screen.Y)),&position.X,direction);
        if(!(c->Visibility&1)) { position.X+=c->Screen_Offset.X; position.Y+=c->Screen_Offset.Y; } position.Z=0;
    } else {
        float output[4]; // signature from call site 0x14034e47f: RCX self, RDX 16-byte output; RAX float pointer.
        auto* result=reinterpret_cast<float*(*)(void*,void*)>(c->Vtable[10])(self,output); position={result[0],result[1],result[2]};
    }
    c->Image_Flags2=static_cast<std::uint8_t>((c->Image_Flags2&0xfb)|(c->State==2?4:0)); style=c->Style;
    if(style && (style->Flags&4)) { position.X+=c->Position_Offset.X; position.Y+=c->Position_Offset.Y; position.Z+=c->Position_Offset.Z; }
    if(c->State==5 && (!style || style->Overlay_Flags<0)) level=(std::min)(level+4,5);
    if(style && (style->Overlay_Flags&0x10) && c->State==3) { position.X+=1.0f; position.Y-=1.0f; }
    auto regular=[&]() { return c->State!=5 || (c->Style && c->Style->Overlay_Flags>=0); };
    if((c->Image_Flags&0x40) && regular()) { Position_Quad_TI(&c->Underlay,position); style=c->Style; const auto* offset=style?&style->Underlay_Offset:nullptr; c->Underlay.Position.X+=offset->X; c->Underlay.Position.Y=offset->Y+c->Underlay.Position.Y; const auto under_level=level>0?level-1:level; Add_Quad_TI(&c->Underlay,under_level,((style?(style->Overlay_Flags&1):0)^1)+1); level=under_level+1; }
    if((c->Image_Flags&1) && (c->State!=5 || (c->Style && (c->Style->Background_Flags<0 || c->Style->Overlay_Flags>=0)))) { Position_Quad_TI(&c->Background,position); Add_Quad_TI(&c->Background,level,2); }
    style=c->Style;
    if(((c->Text_Flags&1) && (!style || !(style->Text_Flags&1) || c->State==1)) || c->Text.Resource) {
        Position_Quad_TI(&c->Text,position); c->Text.Position.X=c->Text_Offset.X+position.X; c->Text.Position.Y=c->Text_Offset.Y+position.Y;
        const auto flags=c->Text.Resource?0:((c->Style && (c->Style->Text_Flags&2)) || (c->Text_Flags&0x20))?1:2; Add_Quad_TI(&c->Text,level,flags);
    }
    if((c->Image_Flags&2) && c->State==2) { c->Selected.Position={c->Selected_Offset.X+position.X,c->Selected_Offset.Y+position.Y,position.Z}; Add_Quad_TI(&c->Selected,level,(c->Style?(c->Style->Text_Flags&1):0)+1); c->State=1; }
    if((c->Image_Flags&4) && c->State==3) { Position_Quad_TI(&c->Hover,position); style=c->Style; Add_Quad_TI(&c->Hover,level,style && (style->Text_Flags&1)?2:((style?style->Flags>>7:0)+1)); }
    const char* name=c->Style && c->Style->Name.Size?c->Style->Name.c_str():nullptr;
    game_stl::String temporary{}; game_stl::Construct_Empty(&temporary); Assign_String_TA(&temporary,name,std::strlen(name));
    if((c->Image_Flags&8) && c->State==4) { Position_Quad_TI(&c->Pressed,position); c->Pressed.Position.X=c->Pressed_Offset.X+position.X; c->Pressed.Position.Y=c->Pressed_Offset.Y+c->Pressed.Position.Y; Add_Quad_TI(&c->Pressed,level,2); }
    for(unsigned i=0;i<3;++i) {
        const auto enabled=i==0?(c->Image_Flags&0x80):(c->Image_Flags2&(1u<<(i-1)));
        if(enabled && regular()) { auto& quad=c->Overlays[i]; Position_Quad_TI(&quad,position); style=c->Style; const Pair_TI* offset=style?&style->Overlay_Offsets[i]:nullptr; quad.Position.X=offset->X+quad.Position.X; quad.Position.Y=offset->Y+position.Y; const auto shift=i==0?1:2; const auto flag=style?(static_cast<std::uint8_t>(style->Overlay_Flags)>>shift)&1:0; Add_Quad_TI(&quad,level,(flag^1)+1); ++level; }
    }
    if((c->Image_Flags&0x10) && c->Progress.Percent!=100) { Position_Quad_TI(&c->Progress,position); const auto* offset=c->Style?&c->Style->Progress_Offset:nullptr; c->Progress.Position.X=offset->X+c->Progress.Position.X; c->Progress.Position.Y=offset->Y+c->Progress.Position.Y; Add_Quad_TI(&c->Progress,level,1); }
    if((c->Image_Flags&0x20) && c->Secondary.Percent!=100) { Position_Quad_TI(&c->Secondary,position); const auto* offset=c->Style?&c->Style->Secondary_Offset:nullptr; c->Secondary.Position.X=offset->X+c->Secondary.Position.X; c->Secondary.Position.Y=offset->Y+c->Secondary.Position.Y; Add_Quad_TI(&c->Secondary,level,1); }
    if(c->Fill_Amount!=0.0f) { Position_Quad_TI(&c->Fill,position); c->Fill.Position.X=c->Text_Offset.X+position.X; c->Fill.Position.Y=c->Text_Offset.Y+c->Fill.Position.Y; Add_Quad_TI(&c->Fill,level,1); }
    game_stl::Tidy(&temporary);
}
REIMPL_REPLACE(0x14034e280, leaf::Render_Text_Control_TI);
}

#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/foundation/reference_fixups.hpp"
namespace {
struct Serialized_Pair_TI {
    std::uint32_t Id;
    std::uint8_t Pad4[0x4];
    game_stl::String First_Name;
    game_stl::String Second_Name;
};
static_assert(offsetof(Serialized_Pair_TI,Id)==0x0);
static_assert(offsetof(Serialized_Pair_TI,First_Name)==0x8);
static_assert(offsetof(Serialized_Pair_TI,Second_Name)==0x28);
static_assert(sizeof(Serialized_Pair_TI)==0x48);
struct Serialized_Option_TI {
    game_stl::String Name;
    std::uint32_t Value;
    std::uint32_t Flags;
};
static_assert(offsetof(Serialized_Option_TI,Name)==0x0);
static_assert(offsetof(Serialized_Option_TI,Value)==0x20);
static_assert(offsetof(Serialized_Option_TI,Flags)==0x24);
static_assert(sizeof(Serialized_Option_TI)==0x28);
struct Serialized_State_TI {
    std::uint8_t Pad0[0x10];
    DynamicVectorClass<Serialized_Pair_TI*> Primary;
    DynamicVectorClass<Serialized_Pair_TI*> Secondary;
    std::uint8_t Enabled;
    std::uint8_t Visible;
    std::uint8_t Selected;
    std::uint8_t Pad43[0x1];
    Point3_TI Position;
    Point3_TI Direction;
    Point3_TI Scale;
    std::uint32_t Value;
    std::uint32_t Count;
    std::uint8_t Active;
    std::uint8_t Paused;
    std::uint8_t Hidden;
    std::uint8_t Pad73[0x1];
    std::uint32_t Mode;
    std::uint8_t Pad78[0x18];
    DynamicVectorClass<std::uint32_t> First_Ids;
    DynamicVectorClass<std::uint32_t> Second_Ids;
    DynamicVectorClass<void*> Named_Objects;
    void* Owner;
    game_stl::String Name;
    game_stl::String Description;
    std::uint8_t Has_Resource;
    std::uint8_t Pad121[0x7];
    game_stl::String Resource_Name;
    std::uint32_t Resource_Id;
    std::uint8_t Pad14C[0x4];
    game_stl::String Texture_Name;
    std::uint8_t Has_Options;
    std::uint8_t Pad171[0x7];
    Serialized_Option_TI Options[2];
    std::uint32_t First_Value;
    std::uint32_t Second_Value;
    std::uint8_t Use_First;
    std::uint8_t Pad1D1[0x3];
    std::uint32_t First_Count;
    std::uint32_t Second_Count;
    std::uint32_t Third_Count;
    std::uint8_t Use_Second;
    std::uint8_t Pad1E1[0x13];
    std::uint8_t Use_Third;
    std::uint8_t Use_Fourth;
    std::uint8_t Pad1F6[0x2];
    game_stl::String Category;
    std::uint8_t Pad218[0x10];
    void* References[7];
    std::uint8_t Pad260[0x8];
    DynamicVectorClass<game_stl::String> Strings;
    GameObjectVectorClass Other_Objects;
    std::uint8_t Load_Flags[7];
    std::uint8_t Pad29F[0x1];
    GameObjectVectorClass Object_Lists[4];
    GameObjectVectorClass Last_Objects;
};
static_assert(offsetof(Serialized_State_TI,Primary)==0x10);
static_assert(offsetof(Serialized_State_TI,Secondary)==0x28);
static_assert(offsetof(Serialized_State_TI,Enabled)==0x40);
static_assert(offsetof(Serialized_State_TI,Visible)==0x41);
static_assert(offsetof(Serialized_State_TI,Selected)==0x42);
static_assert(offsetof(Serialized_State_TI,Position)==0x44);
static_assert(offsetof(Serialized_State_TI,Direction)==0x50);
static_assert(offsetof(Serialized_State_TI,Scale)==0x5c);
static_assert(offsetof(Serialized_State_TI,Value)==0x68);
static_assert(offsetof(Serialized_State_TI,Count)==0x6c);
static_assert(offsetof(Serialized_State_TI,Active)==0x70);
static_assert(offsetof(Serialized_State_TI,Paused)==0x71);
static_assert(offsetof(Serialized_State_TI,Hidden)==0x72);
static_assert(offsetof(Serialized_State_TI,Mode)==0x74);
static_assert(offsetof(Serialized_State_TI,First_Ids)==0x90);
static_assert(offsetof(Serialized_State_TI,Second_Ids)==0xa8);
static_assert(offsetof(Serialized_State_TI,Named_Objects)==0xc0);
static_assert(offsetof(Serialized_State_TI,Owner)==0xd8);
static_assert(offsetof(Serialized_State_TI,Name)==0xe0);
static_assert(offsetof(Serialized_State_TI,Description)==0x100);
static_assert(offsetof(Serialized_State_TI,Has_Resource)==0x120);
static_assert(offsetof(Serialized_State_TI,Resource_Name)==0x128);
static_assert(offsetof(Serialized_State_TI,Resource_Id)==0x148);
static_assert(offsetof(Serialized_State_TI,Texture_Name)==0x150);
static_assert(offsetof(Serialized_State_TI,Has_Options)==0x170);
static_assert(offsetof(Serialized_State_TI,Options)==0x178);
static_assert(offsetof(Serialized_State_TI,First_Value)==0x1c8);
static_assert(offsetof(Serialized_State_TI,Second_Value)==0x1cc);
static_assert(offsetof(Serialized_State_TI,Use_First)==0x1d0);
static_assert(offsetof(Serialized_State_TI,First_Count)==0x1d4);
static_assert(offsetof(Serialized_State_TI,Second_Count)==0x1d8);
static_assert(offsetof(Serialized_State_TI,Third_Count)==0x1dc);
static_assert(offsetof(Serialized_State_TI,Use_Second)==0x1e0);
static_assert(offsetof(Serialized_State_TI,Use_Third)==0x1f4);
static_assert(offsetof(Serialized_State_TI,Use_Fourth)==0x1f5);
static_assert(offsetof(Serialized_State_TI,Category)==0x1f8);
static_assert(offsetof(Serialized_State_TI,References)==0x228);
static_assert(offsetof(Serialized_State_TI,Strings)==0x268);
static_assert(offsetof(Serialized_State_TI,Other_Objects)==0x280);
static_assert(offsetof(Serialized_State_TI,Load_Flags)==0x298);
static_assert(offsetof(Serialized_State_TI,Object_Lists)==0x2a0);
static_assert(offsetof(Serialized_State_TI,Last_Objects)==0x300);

HANDLE Process_Heap_TI() { return (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
template<class T> void Free_Dynamic_TI(DynamicVectorClass<T>* vector) {
    if(!vector->Vector) return;
    if(vector->IsAllocated) (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_TI(),0,vector->Vector);
    else if constexpr(std::is_same_v<T,game_stl::String>) { auto* block=reinterpret_cast<std::uint64_t*>(vector->Vector)-1; const auto count=*block; for(auto i=count;i;--i) game_stl::Tidy(vector->Vector+i-1); reimpl::call<void>(0x140769ca4,block,count*32+8); }
    else game_stl::Game_Delete(vector->Vector,0);
    vector->Vector=nullptr; vector->ActiveCount=0; vector->VectorMax=0;
}
template<class T> void Ensure_Dynamic_TI(DynamicVectorClass<T>* vector) {
    const std::int32_t old_capacity=vector->VectorMax;
    if(vector->ActiveCount<old_capacity) return;
    const auto capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(old_capacity)+static_cast<std::uint32_t>((std::max)(old_capacity/10,10)));
    if(!capacity) { Free_Dynamic_TI(vector); return; }
    T* old=vector->Vector; const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity)); const auto bytes=count*sizeof(T);
    T* data;
    if(vector->IsAllocated) {
        if(old) data=static_cast<T*>((*reimpl::at<void*(WINAPI*)(HANDLE,DWORD,void*,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(Process_Heap_TI(),0,old,bytes));
        else data=static_cast<T*>((*reimpl::at<void*(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_TI(),0,bytes));
    } else {
        auto checked=count>UINT64_MAX/sizeof(T)?UINT64_MAX:bytes;
        if constexpr(std::is_same_v<T,game_stl::String>) {
            checked=checked>UINT64_MAX-8?UINT64_MAX:checked+8; auto* block=static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c,checked)); data=nullptr;
            if(block) { *block=count; data=reinterpret_cast<T*>(block+1); for(std::uint64_t i=0;i<count;++i) { data[i].Pointer=nullptr; data[i].Size=0; data[i].Capacity=15; } }
        } else data=static_cast<T*>(reimpl::call<void*>(0x140769c9c,checked));
        if(old) {
            const auto overlap=(std::min)(old_capacity,capacity);
            for(std::int32_t i=0;i<overlap;++i) {
                if constexpr(std::is_same_v<T,game_stl::String>) leaf::Assign_String_TA(data+i,old[i].c_str(),old[i].Size);
                else data[i]=old[i];
            }
            if constexpr(std::is_same_v<T,game_stl::String>) { auto* block=reinterpret_cast<std::uint64_t*>(old)-1; const auto n=*block; for(auto i=n;i;--i) game_stl::Tidy(old+i-1); reimpl::call<void>(0x140769ca4,block,n*32+8); }
            else game_stl::Game_Delete(old,0);
        }
    }
    vector->Vector=data; vector->VectorMax=capacity;
    vector->ActiveCount=old?(std::min)(vector->ActiveCount,capacity):0;
}
void Fixup_Slot_TI(void** slot) { foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(slot),reinterpret_cast<std::uint64_t>(*slot),0,0); }
void Clear_Serialized_Pairs_TI(DynamicVectorClass<Serialized_Pair_TI*>* vector) { for(std::int32_t i=0;i<vector->ActiveCount;++i) if(auto* pair=vector->Vector[i]) { game_stl::Tidy(&pair->Second_Name); game_stl::Tidy(&pair->First_Name); game_stl::Game_Delete(pair,0x48); } Free_Dynamic_TI(vector); }
}
namespace leaf {
bool Load_Serialized_State_TI(void* self,void* input) {
    auto* state=static_cast<Serialized_State_TI*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    Clear_Serialized_Pairs_TI(&state->Primary); Clear_Serialized_Pairs_TI(&state->Secondary); Free_Dynamic_TI(&state->Named_Objects);
    std::uint8_t success=1; std::uint32_t option=0;
    auto read=[&](auto* field) { return reader->Read(field,static_cast<std::int32_t>(sizeof(*field)),nullptr); };
    auto text=[&](game_stl::String* field) { return reader->Read_String(reinterpret_cast<std::string*>(field),nullptr); };
    auto reference=[&](void** slot) { success &= static_cast<std::uint8_t>(read(slot)); if(*slot) Fixup_Slot_TI(slot); };
    auto pair=[&](DynamicVectorClass<Serialized_Pair_TI*>* vector) { auto* value=static_cast<Serialized_Pair_TI*>(game_stl::Game_New(0x48)); if(value) { value->Id=0; value->First_Name.Pointer=nullptr; value->First_Name.Size=0; value->First_Name.Capacity=15; value->Second_Name.Pointer=nullptr; value->Second_Name.Size=0; value->Second_Name.Capacity=15; } Ensure_Dynamic_TI(vector); vector->Vector[vector->ActiveCount++]=value; success &= static_cast<std::uint8_t>(read(&value->Id)); };
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==2) {
            while(reader->Open_Chunk()) {
                GameObjectVectorClass* vector=nullptr;
                switch(reader->Cur_Chunk_Id()) { case 0x37: vector=&state->Object_Lists[0]; break; case 0x38: vector=&state->Object_Lists[1]; break; case 0x39: vector=&state->Object_Lists[2]; break; case 0x3a: vector=&state->Object_Lists[3]; break; case 0x3d: vector=&state->Last_Objects; break; case 0x3e: vector=&state->Other_Objects; break; default: break; }
                if(vector) { const bool loaded=Load_Game_Object_References(reader,vector); if(loaded) for(std::int32_t i=0;i<vector->ActiveCount;++i) Fixup_Slot_TI(vector->Vector+i); success &= static_cast<std::uint8_t>(loaded); }
                reader->Close_Chunk();
            }
        } else if(id==0x14) success &= static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,&state->First_Ids));
        else if(id==0x15) success &= static_cast<std::uint8_t>(Load_Dword_Collection_CV(reader,&state->Second_Ids));
        else if(id==0x1c) {
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
case 0: read(&state->Enabled); break;
case 1: read(&state->Selected); break;
case 2: read(&state->Position); break;
case 3: read(&state->Direction); break;
case 4: read(&state->Scale); break;
case 5: read(&state->Value); break;
case 6: read(&state->Count); break;
case 7: read(&state->Active); break;
case 8: read(&state->Paused); break;
case 9: read(&state->Visible); break;
case 10: read(&state->Mode); break;
case 11: read(&state->Has_Resource); break;
case 12: read(&state->Resource_Id); break;
case 13: read(&state->Has_Options); break;
case 14: read(&state->First_Value); break;
case 15: read(&state->Second_Value); break;
case 16: read(&state->Use_First); break;
case 17: read(&state->First_Count); break;
case 18: read(&state->Second_Count); break;
case 19: read(&state->Third_Count); break;
case 22: text(&state->Name); break;
case 23: text(&state->Description); break;
case 24: reference(&state->Owner); break;
case 25: text(&state->Resource_Name); break;
case 26: text(&state->Texture_Name); break;
case 27: text(&state->Category); break;
case 29: pair(&state->Primary); break;
case 30: text(&state->Primary.Vector[state->Primary.ActiveCount-1]->First_Name); break;
case 31: text(&state->Primary.Vector[state->Primary.ActiveCount-1]->Second_Name); break;
case 32: pair(&state->Secondary); break;
case 33: text(&state->Secondary.Vector[state->Secondary.ActiveCount-1]->First_Name); break;
case 34: text(&state->Secondary.Vector[state->Secondary.ActiveCount-1]->Second_Name); break;
case 35: { game_stl::String name{}; game_stl::Construct_Empty(&name); success &= static_cast<std::uint8_t>(text(&name)); void* object=Find_Named_Element_Entry((&engine::factions::Primary()),&name); Ensure_Dynamic_TI(&state->Named_Objects); state->Named_Objects.Vector[state->Named_Objects.ActiveCount++]=object; game_stl::Tidy(&name); break; }
case 36: read(&state->Options[static_cast<std::int32_t>(option)].Value); break;
case 37: text(&state->Options[static_cast<std::int32_t>(option)].Name); break;
case 38: read(&state->Options[static_cast<std::int32_t>(option)].Flags); ++option; break;
case 39: read(&state->Use_Second); break;
case 40: read(&state->Use_Fourth); break;
case 41: reference(&state->References[0]); break;
case 42: reference(&state->References[1]); break;
case 43: reference(&state->References[2]); break;
case 44: read(&state->Load_Flags[0]); break;
case 45: read(&state->Hidden); break;
case 46: read(&state->Use_Third); break;
case 48: read(&state->Load_Flags[1]); break;
case 49: reference(&state->References[3]); break;
case 50: reference(&state->References[4]); break;
case 51: case 53: reference(&state->References[5]); break;
case 52: reference(&state->References[6]); break;
case 54: read(&state->Load_Flags[2]); break;
case 59: read(&state->Load_Flags[3]); break;
case 60: read(&state->Load_Flags[4]); break;
case 63: read(&state->Load_Flags[5]); break;
case 64: read(&state->Load_Flags[6]); break;
default: break;
                }
                reader->Close_Micro_Chunk();
            }
        } else if(id==0x2f) {
            Free_Dynamic_TI(&state->Strings);
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==0) { std::uint32_t ignored; read(&ignored); }
                else { game_stl::String string{}; game_stl::Construct_Empty(&string); text(&string); Ensure_Dynamic_TI(&state->Strings); auto* destination=state->Strings.Vector+state->Strings.ActiveCount++; Assign_String_TA(destination,string.c_str(),string.Size); game_stl::Tidy(&string); }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return success!=0;
}
REIMPL_REPLACE(0x140447310, leaf::Load_Serialized_State_TI);
}

namespace engine::ai {
bool Galactic_Player_Callback_667750(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Production_Balance_TI(p,in,const_cast<double*>(out)))!=0;}
}
