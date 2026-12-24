#pragma once
namespace engine::graphics {
struct Asset_Manager;
// Registration and manager lifecycle operations are serialized by the caller.
// This scope also rejects synchronous allocation-handler reentry.
class Asset_Registration {
 Asset_Manager* Manager;
public:
 explicit Asset_Registration(Asset_Manager&);
 ~Asset_Registration();
 Asset_Registration(const Asset_Registration&)=delete;
 Asset_Registration& operator=(const Asset_Registration&)=delete;
 void Reserve_Renderable();
 void Add_Renderable(void*);
};
bool Asset_Registration_Active(const void*)noexcept;
void Require_Unreserved_Asset_Manager(const void*);
}
