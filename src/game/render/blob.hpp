#pragma once
namespace engine::graphics {
inline constexpr float Blob_Quad_UV[8]={0,0,1,0,1,1,0,1};
void Install_Blob_Tables(void* object);
void* Blob_Queue_Storage() noexcept;
template<class T> T* Blob_Queue() noexcept {return static_cast<T*>(Blob_Queue_Storage());}
// Task is borrowed from the frame's render-task list; bucket vectors own storage only.
struct Blob_Render_State {void* Task=nullptr;void* Buckets=nullptr;int Bucket_Count=0;int First_Vertex=-1;};
Blob_Render_State& Blob_State() noexcept;
void Resize_Blob_Buckets(int count);
void Install_Blob_Flush_Task_Table(void*) noexcept;
const void* Blob_Flush_Task_Identity() noexcept;
void Clear_Blob_Queue() noexcept;
}
