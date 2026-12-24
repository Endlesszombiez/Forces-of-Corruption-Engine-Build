#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
namespace engine::ui {
struct Named_Metadata_Record {
 const char* Name;
 void* Binding;
 std::uintptr_t Callbacks[7];
};
static_assert(sizeof(Named_Metadata_Record)==0x48 && offsetof(Named_Metadata_Record,Binding)==8 && offsetof(Named_Metadata_Record,Callbacks)==0x10);
inline constexpr std::size_t kNamedMetadataCount=965;
std::array<Named_Metadata_Record,kNamedMetadataCount>& Named_Metadata() noexcept;
void Bind_Named_Metadata();

void Named_Callback_140346560(void* widget);
void Named_Callback_140346840(void* widget);
std::uintptr_t Named_Callback_1403469a0(void* widget);
std::uintptr_t Named_Callback_1403469b0(void* widget);
void Named_Callback_1403469c0(void* widget);
void Named_Callback_1403469d0(void* widget);
void Named_Callback_1403469e0(void* widget);
bool Named_Callback_1403469f0(void* widget);
bool Named_Callback_140346a00(void* widget);
void Named_Callback_140346ad0(void* widget);
void Named_Callback_140346cf0(void* widget);
void Named_Callback_140346d10(void* widget);
std::uintptr_t Named_Callback_140346db0(void* widget);
std::uintptr_t Named_Callback_140346dc0(void* widget);
void Named_Callback_140346dd0(void* widget);
void Named_Callback_1403470f0(void* widget);
void Named_Callback_140347340(void* widget);
void Named_Callback_140347350(void* widget);
void Named_Callback_140347570(void* widget);
void Named_Callback_1403475f0(void* widget);
std::uint32_t Named_Callback_140347660(void* widget);
void Named_Callback_140347670(void* widget);
void Named_Callback_140347700(void* widget);
void Named_Callback_140347760(void* widget);
void Named_Callback_140347780(void* widget);
void Named_Callback_1403477a0(void* widget);
void Named_Callback_1403477b0(void* widget);
std::uintptr_t Named_Callback_1403477c0(void* widget);
void Named_Callback_1403477d0(void* widget);
void Named_Callback_1403477e0(void* widget);
void Named_Callback_140347810(void* widget);
void Named_Callback_140347830(void* widget);
void Named_Callback_140347950(void* widget);
bool Named_Callback_140347960(void* widget);
void Named_Callback_140347990(void* widget);
void Named_Callback_1403479a0(void* widget);
std::uintptr_t Named_Callback_1403479b0(void* widget);
void Named_Callback_1403479c0(void* widget);
void Named_Callback_1403479d0(void* widget);
void Named_Callback_1403479e0(void* widget);
std::uint32_t Named_Callback_140347ab0(void* widget);
void Named_Callback_140347ae0(void* widget);
std::uint64_t Named_Callback_140346980(void* widget);
void Named_Callback_1403477f0(void* widget);
void Named_Callback_140347970(void* widget);
std::uintptr_t Named_Callback_140347930(void* widget,std::uintptr_t,std::uintptr_t,std::uintptr_t pass_r9);
}
