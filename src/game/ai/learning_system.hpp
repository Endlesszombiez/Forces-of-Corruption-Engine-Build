#pragma once
namespace engine::ai {
void Install_Learning_Tables(void*);
void* Delete_Learning_System(void*,unsigned flags);
// Narrow facade for the existing private JH record-vector owner.
void Tidy_Learning_Record_Vector(void*);
}
