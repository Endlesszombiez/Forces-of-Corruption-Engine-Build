// Private Origin save observation. Nothing from this record is serialized
// into a save or used to install a course or advance a simulation frame.
namespace Origin_Transit {
struct Sample {
 unsigned fleet,type,home,target,frame;
 int owner;
 float x,y,z;
 bool docked;

 void Report(const char* phase) const {
  std::fprintf(stderr,"Fork Origin transit: phase=%s fleet=%u type=%u owner=%d home=%u target=%u frame=%u x=%.6f y=%.6f z=%.6f members=6\n",
      phase,fleet,type,owner,home,target,frame,double(x),double(y),double(z));
  std::fflush(stderr);
 }
};

template<class Units>
Sample Observe(void* mode,const Units& ships,unsigned home){
 if(!mode||*static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data()||
    ships.size()!=6||home>=0x3fffff)throw std::runtime_error("Invalid Origin travel observation");
 auto* registry=Read<void*>(mode,0x18);
 const int local=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 if(!registry||local<0)throw std::runtime_error("Missing Origin travel registry or player");
 auto registered=[&](void* object){
  return object&&!(Read<unsigned>(object,0x3a0)&6)&&Read<void*>(object,0x298)&&
      collision::Find_Object_By_Id(registry,Read<unsigned>(object,0x50))==object;
 };
 void* fleet=nullptr;
 for(const auto& ship:ships){
  auto* object=collision::Find_Object_By_Id(registry,ship.Id);
  if(!registered(object)||Read<unsigned>(object,0x50)!=ship.Id||Read<int>(object,0x58)!=local||ship.Owner!=local||
     Read<unsigned>(Read<void*>(object,0x298),0x11c)!=ship.Type)
   throw std::runtime_error("Origin travelling ship identity changed");
  auto* parent=Read<void*>(object,0x2b0);
  if(!parent||(fleet&&fleet!=parent))throw std::runtime_error("Origin travelling fleet split");
  fleet=parent;
 }
 if(!registered(fleet)||Read<int>(fleet,0x58)!=local||Read<unsigned char>(fleet,0x336)==0xff)
  throw std::runtime_error("Missing registered Origin fleet");
 auto* contents=Read<void*>(fleet,0xc0);
 auto** members=contents?Read<void**>(contents,0x10):nullptr;
 if(!members||Read<int>(contents,0x18)!=6)throw std::runtime_error("Origin fleet size changed");
 unsigned seen=0;
 for(const auto& ship:ships){
  auto* object=collision::Find_Object_By_Id(registry,ship.Id);
  const auto i=std::find(members,members+6,object)-members;
  if(i==6||(seen&(1u<<i)))throw std::runtime_error("Broken Origin fleet membership");
  seen|=1u<<i;
 }
 auto* order=::gameobject::Fleet_Target(nullptr,fleet);
 auto* parent=Read<void*>(fleet,0x2b0);
 auto* target=order?order:parent;
 auto* origin=collision::Find_Object_By_Id(registry,home);
 if(!registered(origin)||!registered(target)||origin==target||Read<unsigned char>(origin,0x335)==0xff||
    Read<unsigned char>(target,0x335)==0xff||Read<void*>(contents,0x40)!=parent||(order&&parent))
  throw std::runtime_error("Inconsistent Origin fleet course or attachment");
 auto links=[&](void* planet){
  auto* data=static_cast<char*>(Read<void*>(planet,0xb8));
  auto* orbit=data?reinterpret_cast<DynamicVectorClass<void*>*>(data+0xc0):nullptr;
  if(!orbit||orbit->ActiveCount<0||orbit->ActiveCount>256||(orbit->ActiveCount&&!orbit->Vector))
   throw std::runtime_error("Invalid Origin orbit");
  return orbit->ActiveCount?std::count(orbit->Vector,orbit->Vector+orbit->ActiveCount,fleet):0;
 };
 if(links(origin)||links(target)!=(order?0:1))throw std::runtime_error("Wrong Origin reverse orbit link");
 Sample sample{Read<unsigned>(fleet,0x50),Read<unsigned>(Read<void*>(fleet,0x298),0x11c),home,
               Read<unsigned>(target,0x50),Read<unsigned>(mode,0x10),local,
               Read<float>(fleet,0x78),Read<float>(fleet,0x7c),Read<float>(fleet,0x80),!order};
 if(!std::isfinite(sample.x)||!std::isfinite(sample.y)||!std::isfinite(sample.z))
  throw std::runtime_error("Invalid Origin fleet position");
 return sample;
}

// Check every paid frame until attachment. This fixture travels to an
// unoccupied slot and must preserve the exact group without a merge.
struct Journey {
 Sample first{};
 bool moved=false;
 bool Advance(const Sample& current){
  if(first.docked||first.fleet!=current.fleet||first.type!=current.type||first.home!=current.home||
     first.target!=current.target||first.owner!=current.owner||current.frame<first.frame||current.frame-first.frame>300)
   throw std::runtime_error("Lost Origin order or fleet while awaiting arrival");
  if(current.docked){
   if(!moved)throw std::runtime_error("Origin fleet docked without observed travel");
   current.Report("docked");
   return true;
  }
  if(!moved&&current.frame>first.frame&&std::hypot(current.x-first.x,current.y-first.y,current.z-first.z)>5.f){
   current.Report("moving");
   moved=true;
  }
  return false;
 }
};
}
