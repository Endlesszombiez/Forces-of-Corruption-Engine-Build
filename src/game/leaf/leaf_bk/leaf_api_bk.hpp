#pragma once
#include <cstdint>

namespace leaf {
void Resume_Fixed_Samples(void* self);  // 0x140228480
void Update_Fixed_Sample_Volumes(void* self, float category, float master);  // 0x1402286e0
void Pause_Dynamic_Samples(void* self);  // 0x140229f30
void Update_Dynamic_Sample_Volumes(void* self, float category, float master);  // 0x14022a140
std::int32_t Advance_Sample_Cache_Stamp(void* self);  // 0x14022ba40
void* Initialize_Music_Streams(void* self);  // 0x14022bb60
void Reset_Music_Streams(void* self);  // 0x14022bba0
void Pause_Music_Streams(void* self);  // 0x14022be40
void Resume_Music_Streams(void* self);  // 0x14022bea0
void Update_Music_Stream_Volumes(void* self, float category, float master);  // 0x14022bf90
void Update_Ambient_Stream_Volumes(void* self, float category, float master);  // 0x14022c990
bool Is_Ambient_Stream_Playing(void* self, std::int32_t id);  // 0x14022ccf0
void Close_Queued_Ambient_Stream(void* self);  // 0x14022d260
bool Has_Negative_Basis_Determinant(void* self);  // 0x14022dd30
bool Is_File_Transfer_Complete(void* self);  // 0x14022ef00
char* Describe_Symbol_Address(std::uintptr_t address);  // 0x14023b560
void Unload_Symbol_Library();  // 0x14023b7b0
bool Advance_Xml_Cursor(void* self);  // 0x14023ac00
void Clear_Signal_Listener_Map(void* self);  // 0x140240b50
void* Initialize_Float_Quantizer(void* self);  // 0x140241890
}