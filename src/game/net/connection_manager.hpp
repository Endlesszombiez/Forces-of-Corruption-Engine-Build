#pragma once
#include "game/net/connection.hpp"
namespace net {
// Connection group ABI. Returned connections are borrowed; owners serialize
// lifecycle changes against external users of those pointers.
class ConnectionManager {
public:
    foundation::OwnedTrivialVector<Connection*> Items;
    void* Handler=nullptr;
    char* Name=nullptr;
    std::uint8_t OwnsHandler=0,Padding29[7]{};
    Connection* Pending=nullptr;
    std::uint16_t Port=0;
    std::uint8_t Padding3a[6]{};
    ConnectionManager()=default;
    ~ConnectionManager() noexcept(false);
    bool Initialize(const char*,void*,std::uint16_t);
    void Shutdown();
    void Clear();
    bool Start();
    bool Stop_Listening();
    bool Promote(const void*,const char*,bool callback=false);
    bool Add(const void*,void*,const char*);
    void Remove(Connection*);
    void Rename(const char*);
    void Service();
    Connection* By_Address(const void*);
    Connection* By_Name(const char*);
    Connection* By_Id(std::int32_t);
    Connection* At(std::int32_t);
    int Count();
};
static_assert(sizeof(ConnectionManager)==0x40);
static_assert(offsetof(ConnectionManager,Handler)==0x18 && offsetof(ConnectionManager,Name)==0x20);
static_assert(offsetof(ConnectionManager,Pending)==0x30 && offsetof(ConnectionManager,Port)==0x38);
bool Accept_Managed_Connection(const void*,const char*,void*);
template<class T=void>T* Manager_By_Id(void* self,std::int32_t id){return reinterpret_cast<T*>(static_cast<ConnectionManager*>(self)->By_Id(id));}
template<class T=void>T* Manager_At(void* self,std::int32_t index){return reinterpret_cast<T*>(static_cast<ConnectionManager*>(self)->At(index));}
inline std::uint64_t Manager_By_Id_Value(void* self,std::int32_t id){return reinterpret_cast<std::uint64_t>(Manager_By_Id(self,id));}
inline bool Connection_Timed_Out(void* self){return static_cast<Connection*>(self)->Has_Timed_Out();}
inline void Manager_Remove(void* self,void* item){static_cast<ConnectionManager*>(self)->Remove(static_cast<Connection*>(item));}
inline void Manager_Rename(void* self,const char* text){static_cast<ConnectionManager*>(self)->Rename(text);}
}
