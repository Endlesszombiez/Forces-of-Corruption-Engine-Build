// Private save diagnostics. Use real galactic IDs, including both directions
// of the membership links. No live object pointer outlasts a single sample.
namespace Campaign_Cohort {
bool Requested(){
 static const bool enabled=engine::development::Background()&&
    engine::development::Environment("EAW_FORK_CAMPAIGN_COHORT")=="1";
 return enabled;
}

std::vector<unsigned> Observe(void* registry,void* fleet,int owner){
 auto registered=[&](void* object){
  return object&&Read<int>(object,0x58)==owner&&!(Read<unsigned>(object,0x3a0)&6)&&
     Read<void*>(object,0x298)&&collision::Find_Object_By_Id(registry,Read<unsigned>(object,0x50))==object;
 };
 if(!registered(fleet)||Read<unsigned char>(fleet,0x336)==0xff||::gameobject::Fleet_Target(nullptr,fleet))return {};
 auto* planet=Read<void*>(fleet,0x2b0);
 if(!registered(planet)||Read<unsigned char>(planet,0x335)==0xff)return {};
 auto* controller=leaf::Get_Cached_Owner_Value_KR(planet);
 auto* data=static_cast<char*>(Read<void*>(planet,0xb8));
 if(!controller||Read<int>(controller,4)!=owner||!data)return {};
 auto* orbit=reinterpret_cast<DynamicVectorClass<void*>*>(data+0xc0);
 if(!orbit->Vector||orbit->ActiveCount<1||orbit->ActiveCount>256||
    std::count(orbit->Vector,orbit->Vector+orbit->ActiveCount,fleet)!=1)return {};
 auto* contents=Read<void*>(fleet,0xc0);
 const int count=contents?Read<int>(contents,0x18):0;
 auto** members=contents?Read<void**>(contents,0x10):nullptr;
 if(!members||count<1||count>125)return {};
 std::vector<unsigned> ids;
 for(int i=0;i<count;++i){
  if(!registered(members[i])||Read<void*>(members[i],0x2b0)!=fleet)return {};
  ids.push_back(Read<unsigned>(members[i],0x50));
 }
 std::sort(ids.begin(),ids.end());
 if(std::adjacent_find(ids.begin(),ids.end())!=ids.end())return {};
 ids.push_back(Read<unsigned>(fleet,0x50));
 ids.push_back(Read<unsigned>(planet,0x50));
 return ids;
}

bool Start(bool reader,unsigned updates){
 const auto& session=engine::development::Current();
 if(!session.Installed||!session.ID.starts_with("check-")||!Current().Windowed||Current().Active||
    Base_Title()||!engine::story::Background_Story_Updates()||
    engine::development::Environment("EAW_FORK_MOUSE_INPUT")!="1"||
    engine::development::Environment("EAW_FORK_LOAD_GAME")!="1"||
    (engine::development::Environment("EAW_FORK_SAVE_GAME")=="1")==reader)
  throw std::runtime_error("Invalid private campaign observation role");
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!Quiet_Campaign_Map(mode)||Read<int>(engine::ui::Peek_Command_Bar(),0x211c)!=1)return false;
 static unsigned previous=0;
 const auto frame=Read<unsigned>(mode,0x10);
 const bool advancing=previous&&frame>previous;
 previous=frame;
 if(!advancing)return false;
 static const bool merge=engine::development::Environment("EAW_FORK_COHORT_MERGE")=="1";
 if(merge&&(reader||engine::development::Environment("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE"))
  throw std::runtime_error("Fleet merge requires a private stock Origin writer");
 if(reader)return true;
 auto* registry=Read<void*>(mode,0x18);
 const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 if(merge){
  // Native picker, drag threshold, queue and slot verification. Save only
  // after another paid update, with the source group gone from the registry.
  static Mission_Transfer transfer;
  if(!transfer.Merged){
   transfer.Home=5;
   Probe_Fleet_Merge(updates,nullptr,&transfer);
   return false;
  }
  auto ids=Observe(registry,collision::Find_Object_By_Id(registry,transfer.Merge_Into),owner);
  if(ids.size()<4||ids.back()!=transfer.Home||collision::Find_Object_By_Id(registry,transfer.Merge_From))
   throw std::runtime_error("Merged group is incomplete or its source remains registered");
  std::fprintf(stderr,"Fork cohort merge settled: from=%u into=%u members=%zu frame=%u retired=1\n",
      transfer.Merge_From,transfer.Merge_Into,ids.size()-2,frame);
  Begin_Postbattle_Save(ids.data(),static_cast<unsigned>(ids.size()));
  return true;
 }
 std::vector<unsigned> best;
 for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
  auto* fleet=leaf::Cached_List_Element_At_Entry(registry,i);
  if(!fleet||Read<unsigned char>(fleet,0x336)==0xff)continue;
  auto ids=Observe(registry,fleet,owner);
  if(ids.size()>best.size())best=std::move(ids);
 }
 if(best.empty())throw std::runtime_error("No stationary local fleet in a controlled orbit");
 Begin_Postbattle_Save(best.data(),static_cast<unsigned>(best.size()));
 return true;
}

template<class Units>
void Check(void* registry,const Units& rows,const char* phase){
 if(rows.size()<3||rows.size()>127)throw std::runtime_error("Invalid fleet observation size");
 const auto group=rows[rows.size()-2].Id;
 const int owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
 auto observed=Observe(registry,collision::Find_Object_By_Id(registry,group),owner);
 if(observed.size()!=rows.size()||!std::equal(observed.begin(),observed.end(),rows.begin(),
      [](unsigned id,const auto& record){return id==record.Id;}))
  throw std::runtime_error("Campaign fleet, orbit or local ownership changed");
 std::fprintf(stderr,"Fork campaign cohort: phase=%s fleet=%u planet=%u owner=%d members=%zu\n",
    phase,group,observed.back(),owner,observed.size()-2);
}
}
