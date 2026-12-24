#pragma once
namespace engine::maps {
using Load_Progress_Callback=void(*)(float);
// Optional process-wide callback (original a61a68). A mode borrows a snapshot
// at +200; clearing this slot neither cancels snapshots nor waits for callbacks.
Load_Progress_Callback Load_Progress() noexcept;
void Set_Load_Progress(Load_Progress_Callback) noexcept;
// The loading UI installs process-stable native code for one loading operation.
// Clear at the recovered normal point, and on exception unwind as well.
class Load_Progress_Scope {
public:
 explicit Load_Progress_Scope(Load_Progress_Callback callback) noexcept {Set_Load_Progress(callback);}
 ~Load_Progress_Scope(){Clear();}
 void Clear() noexcept {if(Active){Set_Load_Progress(nullptr);Active=false;}}
 Load_Progress_Scope(const Load_Progress_Scope&)=delete;
 Load_Progress_Scope& operator=(const Load_Progress_Scope&)=delete;
private:
 bool Active=true;
};
}
