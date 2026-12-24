#pragma once
namespace foundation {
// Recovered CRT path semantics, including optional output buffers. Callers retain
// their original buffer capacities; no basename normalization is performed here.
void Split_Path(const char*,char* drive,char* directory,char* name,char* extension);
void Make_Path(char*,const char* drive,const char* directory,const char* name,const char* extension);
}
