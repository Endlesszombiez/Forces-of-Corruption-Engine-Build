#pragma once
namespace engine::modes {
// Existing native IT537710 constructor:16-byte owner,24-byte list sentinel.
void* Construct_Score_List(void*);
void* Create_Score_List();
// Construction is transactional. Reinitialization supports an empty previous
// list; populated replacement is rejected before allocation or mutation.
void* Replace_Empty_Score_List(void* previous);
// Empty cleanup retires sentinel/header fixups. Populated cleanup delegates to
// existing QL code, whose record cleanup dependencies/failure safety are unproven.
void Delete_Score_List(void*);
}
