#pragma once
namespace engine::application {
// Explicit fork development entry after genuine resource startup, before menu creation.
// False means no campaign was requested; throws on invalid or failed startup.
bool Start_Optional_Fork_Campaign();
// Report a failed hidden diagnostic after normal mode and resource teardown.
void Rethrow_Fork_Campaign_Failure();
void Trace_Fork_Campaign_Loop(const char* stage,bool repeat=false);
}
