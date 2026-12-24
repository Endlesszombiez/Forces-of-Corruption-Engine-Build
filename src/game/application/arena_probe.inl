// Included in campaign_commands.cpp to share its private development input helpers.
// Only a named, isolated arena session may enter this state machine.
namespace {
struct Arena_Probe {
 enum Phase {Discover, Assemble, Travel, WaitBattle, Hover, Press, Loading, Battle, Done};
 Phase phase=Discover;
 unsigned origin=0,goal=0,lead=0,edge=0,frame0=0,render0=0;
 int owner=-1,gravity_defender=-1;
 unsigned gravity_source=0,gravity_release=0;
 DWORD tick=0;
 LPARAM point=0;
 bool land=false,reader=false,defend=false,started=false,barrage=false,barrage_reader=false,recast=false,recasting=false,hunt=false;
 unsigned update_limit=3000;
 bool lift_restart=false;
 unsigned lift_target=0x3fffff;
 bool hero_landing=false,hero_approach=false,hero_cast=false,hero_contact=false;
 bool requested[5]{};
 unsigned next_drop=0;
 struct Infantry_Position {unsigned id,team;float x,y;};
 std::vector<Infantry_Position> infantry;
 unsigned infantry_since=0;
 bool spread=false,spread_toggle=false,rocket=false;
 bool lure_approach=false,lure_foc=false,lure_click=false,lure_writer=false,lure_restart=false;
 std::vector<unsigned> cohort;
 std::vector<std::string> names;
 static constexpr unsigned none=0x3fffff;
 static unsigned Id(void* unit){return unit?Read<unsigned>(unit,0x50):none;}
 static void* Parent(void* unit){return unit?Read<void*>(unit,0x2b0):nullptr;}
 static const char* Name(void* unit){return unit?Ion_Escort::Name(Read<void*>(unit,0x298)):"";}
 static bool In_Mode(void* mode,engine::modes::Mode_Kind kind){
  return mode&&*static_cast<void***>(mode)==engine::modes::Native_Mode_Table(kind).data();
 }
 static void Order(unsigned planet,unsigned fleet,unsigned unit,int action){
  auto* order=new FleetManagementEventClass;
  leaf::Set_Object_Reference_Ids(order,planet,fleet,unit,action,0,none,none);
  if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),order))
   throw std::runtime_error("Arena fleet command rejected");
 }
 void Find(void* registry){
  const auto home=engine::development::Environment("EAW_FORK_ARENA_HOME");
  const auto dest=engine::development::Environment("EAW_FORK_ARENA_GOAL");
  const auto roster=engine::development::Environment("EAW_FORK_ARENA_UNITS");
  for(size_t at=0;at<roster.size();){
   const auto end=roster.find(',',at);
   names.emplace_back(roster.substr(at,end-at));
   if(end==std::string::npos)break;
   at=end+1;
  }
  if(names.empty()||names.size()>16||home.empty()||dest.empty()||home==dest)
   throw std::runtime_error("Invalid arena endpoints or roster");
  const int count=Read<int>(registry,0x68);
  std::vector<void*> all;
  for(int i=0;i<count;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||(Read<unsigned char>(u,0x3a0)&2))continue;
   if(home==Name(u))origin=Id(u);
   if(dest==Name(u))goal=Id(u);
   all.push_back(u);
  }
  std::fprintf(stderr,"Arena lane: home=%s origin=%u target=%s goal=%u local=%d objects=%zu\n",
      home.c_str(),origin,dest.c_str(),goal,owner,all.size());
  if(!origin||!goal||origin==goal)throw std::runtime_error("Missing arena planets");
  for(auto* u:all){
   auto* p=Parent(u);
   if(!p||(Id(p)!=origin&&Id(Parent(p))!=origin&&Id(p)!=goal&&Id(Parent(p))!=goal))continue;
   std::fprintf(stderr,"Arena staged: id=%u type=%s owner=%d parent=%u system=%u\n",
                Id(u),Name(u),Read<int>(u,0x58),Id(p),Id(Parent(p)));
  }
  for(const auto& name:names){
   auto match=std::find_if(all.begin(),all.end(),[&](void* u){
    auto* p=Parent(u);
    return Read<int>(u,0x58)==owner&&(Id(p)==origin||Id(Parent(p))==origin)
         &&(name==Name(u)||name==Ion_Escort::Name(leaf::GameObject_Get_Effective_Type_OV(u)))
         &&std::find(cohort.begin(),cohort.end(),Id(u))==cohort.end();
   });
   if(match==all.end()){
    std::fprintf(stderr,"Arena missing: type=%s\n",name.c_str());
    throw std::runtime_error("Missing local arena root");
   }
   cohort.push_back(Id(*match));
   std::fprintf(stderr,"Arena root: id=%u type=%s\n",cohort.back(),name.c_str());
  }
  if(engine::development::Environment("EAW_FORK_ARENA_INTERDICT")=="1"){
   if(land||defend||owner!=1||engine::development::Environment("EAW_FORK_CAMPAIGN")!="FORK_FOC_SPACE_EMPIRE")
    throw std::runtime_error("Wrong Interdict arena");
   for(size_t i=0;i<names.size();++i)if(names[i]=="INTERDICTOR_CRUISER"){
    if(gravity_source)throw std::runtime_error("Multiple Interdictor sources");
    gravity_source=cohort.at(i);
   }
   if(!gravity_source)throw std::runtime_error("No Interdictor source");
  }
  phase=Assemble;
 }
 void Move(void* registry,unsigned updates){
  auto get=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
  auto* src=get(origin);
  auto* dst=get(goal);
  if(!src||!dst||Read<int>(src,0x58)!=owner||Read<int>(dst,0x58)==owner)
   throw std::runtime_error("Arena ownership changed");
  if(updates<edge+5)return;
  if(phase==Assemble){
   for(unsigned id:cohort){
    auto* unit=get(id);
    auto* parent=Parent(unit);
    if(!unit||!parent||Read<int>(unit,0x58)!=owner)throw std::runtime_error("Arena assembly lost a unit");
    if(parent==src){
     if(!static_cast<GameObjectClass*>(unit)->Get_Interface(5))throw std::runtime_error("Arena unit cannot embark");
     Order(origin,origin,id,4);
     Order(origin,lead?lead:none,id,0);
     edge=updates;
     std::fprintf(stderr,"Arena board: id=%u lead=%u update=%u\n",id,lead,updates);
     return;
    }
    if(Parent(parent)!=src||!Read<void*>(parent,0xc0)||Read<int>(parent,0x58)!=owner)
     throw std::runtime_error("Unexpected arena unit parent");
    if(!lead)lead=Id(parent);
    if(Id(parent)!=lead){
     Order(origin,lead,Id(parent),3);
     edge=updates;
     std::fprintf(stderr,"Arena merge: fleet=%u into=%u update=%u\n",Id(parent),lead,updates);
     return;
    }
   }
   auto* fleet=get(lead);
   if(!fleet||::gameobject::Fleet_Target(nullptr,fleet))throw std::runtime_error("Arena fleet unavailable");
   auto* queue=events::Outgoing_Field<events::Event_Queue>();
   auto* previous=queue->Last;
   leaf::Queue_Fleet_Move_XA(nullptr,fleet,src,dst);
   // The native move is bracketed by selection and deselection events.
   int found=0;
   for(auto* item=previous?previous->Next:queue->First;item;item=item->Next){
    if(item->Type!=10||item->PlayerID!=owner)continue;
    const auto& route=*reinterpret_cast<const game_stl::Vector<unsigned>*>(reinterpret_cast<const char*>(item)+0x48);
    if(route.size()==2&&route.First[0]==origin&&route.First[1]==goal)++found;
   }
   if(found!=1)throw std::runtime_error("Arena route unavailable");
   std::fprintf(stderr,"Arena departure: fleet=%u units=%zu update=%u\n",lead,cohort.size(),updates);
   phase=Travel;edge=updates;return;
  }
  if(phase==Travel){
   auto* fleet=get(lead);
   if(!fleet||Parent(fleet)!=dst||::gameobject::Fleet_Target(nullptr,fleet))return;
   for(unsigned id:cohort)if(Parent(get(id))!=fleet)throw std::runtime_error("Arena arrival lost unit");
   if(land){
    if(Read<int>(registry,0x478)||Read<int>(registry,0x490)||Read<int>(registry,0x618)!=-1)
     throw std::runtime_error("Arena invasion blocked by a pending battle");
    auto* system=Read<void*>(dst,0xb8);
    if(!system||Read<int>(system,0xd0)!=1)
     throw std::runtime_error("Arena invasion requires an uncontested orbit");
    auto* event=events::Create_Single_Invasion(static_cast<GameObjectClass*>(get(cohort.front())),
                                             static_cast<GameObjectClass*>(dst));
    if(!event)throw std::runtime_error("Arena invasion unavailable");
    for(size_t i=1;i<cohort.size();++i)event->Entries_48[event->Field_244++]=cohort[i];
    if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),event))
     throw std::runtime_error("Arena invasion rejected");
   }
   phase=WaitBattle;edge=updates;
   std::fprintf(stderr,"Arena arrival: goal=%u land=%u update=%u\n",goal,unsigned(land),updates);
  }
 }
 void Decision(void* registry,unsigned updates,unsigned renders){
  if(phase<WaitBattle||phase>Press||updates<edge+10)return;
  if(Read<int>(registry,land?0x478:0x490))throw std::runtime_error("Conflicting arena battle");
  if(Read<int>(registry,land?0x490:0x478)!=1){
   if(phase==Press||updates>edge+300)throw std::runtime_error("Expected one pending arena battle");
   return;
  }
  auto* pending=land?Read<void*>(registry,0x488):leaf::Get_Item_470_If_Count_Positive_Entry(registry);
  if(!pending||Read<unsigned>(pending,0)!=goal||Read<int>(pending,4)!=owner||Read<int>(pending,8)==owner)
   throw std::runtime_error("Unrelated arena battle");
  auto* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
  auto* bar=engine::ui::Peek_Command_Bar();
  if(!bar||!button||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(button))){
   if(phase==Press)throw std::runtime_error("Lost arena Begin control");
   return;
  }
  float world[4]{},x=0,y=0;
  (*reinterpret_cast<void*(***)(void*,void*)>(button))[10](button,world);
  if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr)||!(x>0&&x<1&&y>0&&y<1))return;
  float pixel[]{float(int(x*1280)),float(int(y*720))};
  void* hit=nullptr;leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
  auto pos=MAKELPARAM(int(pixel[0]),int(pixel[1]));
  if(phase==Press){
   if(renders<=render0+2||GetTickCount()-tick<85)return;
   if(hit!=button||pos!=point)throw std::runtime_error("Arena Begin moved under cursor");
   if(gravity_source){
    gravity_defender=Read<int>(pending,8);
    if(gravity_defender<0)throw std::runtime_error("Missing Interdict defender");
    std::fprintf(stderr,"Arena gravity: fleet=%u source=%u goal=%u owner=%d defender=%d\n",
                 lead,gravity_source,goal,owner,gravity_defender);
   }
   SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
   phase=Loading;edge=updates;
   std::fprintf(stderr,"Arena Begin released: goal=%u update=%u\n",goal,updates);
   return;
  }
  if(hit!=button)return;
  if(phase==WaitBattle||pos!=point){
   phase=Hover;point=pos;tick=GetTickCount();render0=renders;
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
  }else if(renders>render0+2&&GetTickCount()-tick>=85){
   phase=Press;tick=GetTickCount();render0=renders;
   SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
  }
 }
 // Keep both teams in the same native slot. The standard convoy can still
 // be unloading its second team when the first becomes selectable.
 bool Infantry_Ready(void* registry,unsigned frame){
  if(frame>frame0+1300)throw std::runtime_error("Incomplete or moving Spread Out landing");
  std::vector<Infantry_Position> members;
  unsigned teams[2]{},counts[2]{},number=0;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||Read<int>(u,0x58)!=owner||(Read<unsigned char>(u,0x3a0)&2)||
      Read<unsigned>(u,0x54)!=cohort.at(0)||std::strcmp(Name(u),"SQUAD_STORMTROOPER"))continue;
   auto* team=Parent(u);
   if(!team||std::strcmp(Name(team),"STORMTROOPER_TEAM")||Read<int>(team,0x58)!=owner||
      !(Read<float>(u,0x5c)>0)||!leaf::Has_Unit_Ability_VO(u,7))continue;
   unsigned j=0;
   while(j<number&&teams[j]!=Id(team))++j;
   if(j==number){
    if(number==2)throw std::runtime_error("Extra infantry team");
    teams[number++]=Id(team);
   }
   ++counts[j];
   members.push_back({Id(u),Id(team),Read<float>(u,0x78),Read<float>(u,0x7c)});
  }
  if(frame==frame0+120||frame%60==0)
   std::fprintf(stderr,"Arena infantry landing: frame=%u source=%u counts=%u,%u\n",
                frame,cohort.at(0),counts[0],counts[1]);
  if(counts[0]!=9||counts[1]!=9){infantry.clear();return false;}
  std::sort(members.begin(),members.end(),[](const auto& a,const auto& b){return a.id<b.id;});
  // Require the same 18 positions for 30 updates, comparing to the first
  // sample so small per-frame displacements cannot accumulate unnoticed.
  if(infantry.size()!=members.size()||!std::equal(members.begin(),members.end(),infantry.begin(),
      [](const auto& a,const auto& b){
       return a.id==b.id&&a.team==b.team&&std::abs(a.x-b.x)<=0.01f&&std::abs(a.y-b.y)<=0.01f;
      })){
   infantry=members;infantry_since=frame;
   return false;
  }
  if(frame<infantry_since+30)return false;
  std::fprintf(stderr,"Arena infantry ready: frame=%u source=%u since=%u\n",frame,cohort.at(0),infantry_since);
  return true;
 }
 // The land engine deploys only the first company. Request reserves through
 // the normal event queue and wait for living passengers, not the dropship.
 bool Reinforce(void* mode,void* registry,unsigned frame){
  if(spread)return Infantry_Ready(registry,frame);
  // The single-company Deploy diagnostic uses the native initial landing.
  // Loading the first passenger is too early for a three-walker comparison.
  if(names.size()==1&&names[0]=="IMPERIAL_ARTILLERY_CORP"){
   if(frame>frame0+1300)throw std::runtime_error("Incomplete artillery landing");
   if(frame%15)return false;
   unsigned walkers=0;
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!u||Read<int>(u,0x58)!=owner||Read<unsigned>(u,0x54)!=cohort[0]||
       (Read<unsigned char>(u,0x3a0)&2)||std::strcmp(Name(u),"SPMAT_WALKER"))continue;
    if(Read<float>(u,0x5c)>0&&Read<void*>(u,0x3d0+16*2)&&leaf::Has_Unit_Ability_VO(u,2))++walkers;
   }
   if(walkers!=3)return false;
   std::fprintf(stderr,"Arena artillery: frame=%u source=%u walkers=%u\n",frame,cohort[0],walkers);
   return true;
  }
  // The initial invasion may put only the escort on the ground. Use
  // the same population, beacon and terrain checks as regular reserves.
  if(hero_landing){
   if(names.size()!=5||cohort.size()!=names.size()||names[0]!="DARTH_TEAM"||
      names[1]!="EMPEROR_PALPATINE_TEAM"||names[2]!="BOBA_FETT_TEAM"||
      names[3]!="GENERAL_VEERS_TEAM"||names[4]!="IMPERIAL_STORMTROOPER_SQUAD")
    throw std::runtime_error("Unexpected FoC ground hero roster");
  }else if(ground_scale){
   if(names.size()!=5||cohort.size()!=5)throw std::runtime_error("Expected five ground companies");
   for(unsigned i=0;i<5;++i)
    if(names[i]!=(i<3?"IMPERIAL_STORMTROOPER_SQUAD":"IMPERIAL_HEAVY_SCOUT_SQUAD"))
     throw std::runtime_error("Unexpected ground company");
  }else if(names.size()<3||names[0]!="IMPERIAL_HEAVY_SCOUT_SQUAD"||
           names[1]!="IMPERIAL_STORMTROOPER_SQUAD"||names[2]!="IMPERIAL_ARTILLERY_CORP")return true;
  const int required=ground_scale?5:hero_landing?2:3;
  if(frame==frame0+120||frame%15==0){
   void* beacon=nullptr;
   unsigned present[5]{};
   bool other=false;
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!u||Read<int>(u,0x58)!=owner||(Read<unsigned char>(u,0x3a0)&2))continue;
    const auto* name=Name(u);
    if(!std::strncmp(name,"REINFORCEMENT_POINT_",20))beacon=u;
    const auto source=Read<unsigned>(u,0x54);
    if(ground_scale){
     if(Read<float>(u,0x5c)>0)for(int j=0;j<required;++j)
      if(source==cohort[j]&&!std::strcmp(name,j<3?"SQUAD_STORMTROOPER":"AT_ST_WALKER"))++present[j];
     continue;
    }
    if(hero_landing){
     if(Read<float>(u,0x5c)<=0)continue;
     for(int j=0;j<required;++j){
      const int first=j==0?13:15,second=j==0?14:25;
      if(source==cohort[j]&&!std::strcmp(name,j==0?"DARTH_VADER":"EMPEROR_PALPATINE")&&
         Read<void*>(u,0x3d0+16*first)&&Read<void*>(u,0x3d0+16*second)&&
         leaf::Has_Unit_Ability_VO(u,first)&&leaf::Has_Unit_Ability_VO(u,second))++present[j];
     }
     continue;
    }
    if(std::find(cohort.begin()+3,cohort.end(),source)!=cohort.end())other=true;
    for(int j=0;j<required;++j){
     const int ability[]={5,7,2};
     if(Read<unsigned>(u,0x54)==cohort[j]&&Read<void*>(u,0x3d0+16*ability[j])&&
        leaf::Has_Unit_Ability_VO(u,ability[j]))++present[j];
    }
   }
   if(ground_scale){
    if(frame%120==0)std::fprintf(stderr,"Scale landing: frame=%u counts=%u,%u,%u,%u,%u\n",
        frame,present[0],present[1],present[2],present[3],present[4]);
    if(present[0]==18&&present[1]==18&&present[2]==18&&present[3]==4&&present[4]==4)return true;
    // Allow the opening dropship to identify its company before calling reserves.
    if(frame<frame0+240)return false;
   }else if(hero_landing){
    if(present[0]>1||present[1]>1)throw std::runtime_error("Duplicate ground hero");
    if(present[0]&&present[1]){
     std::fprintf(stderr,"Arena ground heroes: frame=%u vader=%u emperor=%u\n",frame,cohort[0],cohort[1]);
     return true;
    }
   }else if(int(other)+int(present[0]>0)+int(present[1]>0)+int(present[2]>0)>=3){
    std::fprintf(stderr,"Arena deployed: frame=%u scout=%u infantry=%u artillery=%u\n",
                 frame,present[0],present[1],present[2]);
    return true;
   }
   if(frame>frame0+(ground_scale?2700u:1300u))throw std::runtime_error("Arena reserves did not deploy");
   if(!beacon||frame<next_drop)return false;
   for(int j=0;j<required;++j)if(requested[j]&&!present[j])return false;
   auto** modes=*engine::modes::Manager_Field<void**,0x48>();
   if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||modes[0]!=mode||
      !In_Mode(modes[1],engine::modes::Mode_Kind::Galactic))throw std::runtime_error("Missing invasion roster");
   for(int j=0;j<required;++j){
    if(present[j]||requested[j])continue;
    auto* craft=collision::Find_Object_By_Id(Read<void*>(modes[1],0x18),cohort[j]);
    if(!craft||Read<int>(craft,0x58)!=owner)throw std::runtime_error("Lost reinforcement source");
    auto* type=leaf::GameObject_Get_Effective_Type_OV(craft);
    if(ground_scale && j==4 && frame%120==0)
     std::fprintf(stderr,"Scale reserve capacity: raw=%.9g used=%d limit=%d\n",
         double(leaf::Group_Float_Sum_JL(registry,owner)),leaf::Rounded_Group_Float_Sum_JL(registry,owner),
         leaf::Player_Population_Limit_PB(registry,owner));
    if(!type||!leaf::Has_Population_Headroom_PE(registry,owner,type))continue;
    using CanDrop=bool(*)(void*,int,const float*,void*,unsigned char,unsigned char);
    auto allowed=reinterpret_cast<CanDrop>((*static_cast<void***>(mode))[80]);
    for(int dx:{-64,64,-90,90,0})for(int dy:{44,-44,80,-80,0}){
     float pos[]{Read<float>(beacon,0x78)+dx,Read<float>(beacon,0x7c)+dy,Read<float>(beacon,0x80)};
     if(!allowed(mode,owner,pos,type,0,1))continue;
     auto* order=new ReinforceEventClass;
     order->Unknown_0x48=cohort[j];
     order->Unknown_0x4c=pos[0];order->Unknown_0x50=pos[1];order->Unknown_0x54=pos[2];
     if(!leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<events::Event_Queue>(),order))
      throw std::runtime_error("Arena reinforcement rejected");
     requested[j]=true;next_drop=frame+240;
     std::fprintf(stderr,"Arena reserve: frame=%u source=%u type=%s beacon=%u\n",frame,cohort[j],names[j].c_str(),Id(beacon));
     return false;
    }
   }
  }
  return false;
 }
 // A click reader saved live Lure state. Inspect the fixup in this process
 // by registry membership, without dereferencing a saved pointer as an object.
 std::vector<unsigned> lure_roster;
 std::string lure_cycle;
 unsigned lure_team=none,lure_original=none,lure_start=0;
 bool Observe_Lure_Restart(void* mode,bool loaded){
  auto* registry=Read<void*>(mode,0x18);
  const auto frame=Read<unsigned>(mode,0x10);
  unsigned members=0,fighters[5]{};
  if(loaded)lure_start=frame;
  // Track IDs only. A removed object may be freed between simulation updates.
  std::vector<unsigned> missing=lure_roster;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit)continue;
   const bool removed=(Read<unsigned char>(unit,0x3a0)&2)!=0;
   const auto id=Id(unit);
   if(!loaded){
    auto it=std::find(missing.begin(),missing.end(),id);
    if(it!=missing.end()){
     missing.erase(it);
     if(removed)std::fprintf(stderr,"Arena Lure roster: frame=%u id=%u state=removed hp=%.9g\n",
                             frame,id,Read<float>(unit,0x5c));
    }
   }
   if(removed||Read<int>(unit,0x58)!=owner||std::strcmp(Name(unit),"A-WING"))continue;
   if(loaded)lure_roster.push_back(id);
   std::fprintf(stderr,"Arena Lure roster: frame=%u id=%u state=live hp=%.9g\n",frame,id,Read<float>(unit,0x5c));
   auto* pack=Read<void*>(unit,0x1d8);
   auto* clock=Read<void*>(unit,0x1e8);
   if(!clock||!pack||!Parent(unit))throw std::runtime_error("Incomplete resumed Lure fighter");
   if(members>=5)throw std::runtime_error("Unexpected Lure fighter");
   fighters[members]=id;
   if(loaded&&lure_team==none)lure_team=Id(Parent(unit));
   if(lure_team!=Id(Parent(unit)))throw std::runtime_error("Changed Lure team");
   auto* effect=Read<void*>(pack,0x18);
   if(effect){
    bool resolved=false;
    for(int j=0;j<n;++j){
     if(leaf::Cached_List_Element_At_Entry(registry,j)!=effect)continue;
     resolved=Read<int>(effect,0x58)==owner&&!std::strcmp(Name(effect),"LURE_ABILITY_PARTICLE");
     break;
    }
    if(!resolved)throw std::runtime_error("Unresolved Lure effect object");
    if(loaded)lure_original=Id(effect);
   }
   std::fprintf(stderr,"Arena Lure restart: phase=%s frame=%u id=%u team=%u source=%u active=%u timer=%d total=%d pulses=%d next=%d extra=%u effect=%u\n",
                loaded?"load":"tick",frame,Id(unit),Id(Parent(unit)),Read<unsigned>(unit,0x54),
                unsigned(leaf::Is_Unit_Ability_Enabled_VU(unit,10,1)!=0),Read<int>(clock,8+4*10),
                Read<int>(clock,0x13c+4*10),Read<int>(pack,8),Read<int>(pack,0xc),Read<unsigned>(pack,0x10),Id(effect));
   ++members;
  }
  for(auto id:missing)std::fprintf(stderr,"Arena Lure roster: frame=%u id=%u state=absent hp=none\n",frame,id);
  if(!members)throw std::runtime_error("No surviving Lure fighters on restart");
  if(!loaded&&frame==frame0+15)engine::graphics::Request_Development_Stage_Capture();
  if(lure_cycle.empty())return true;
  if(lure_original==none)throw std::runtime_error("Missing original Lure particle");
  return Probe_Arena_Lure_Cycle(mode,frame-lure_start,lure_team,lure_original,fighters,members,lure_cycle.c_str());
 }
 // Read the active component independently of the caster and the input trace.
 // Its eleven micro chunks serialize the 19 contiguous words at +8 through +0x50.
 void Observe_Lift(void* mode,const char* label){
  auto* registry=Read<void*>(mode,0x18);
  void* vehicle=nullptr;
  void* component=nullptr;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!unit||Read<int>(unit,0x58)!=0||(Read<unsigned char>(unit,0x3a0)&2))continue;
   if(std::strcmp(Name(unit),"T2B_TANK")&&std::strcmp(Name(unit),"T4B_TANK"))continue;
   if(lift_target!=none&&Id(unit)!=lift_target)continue;
   auto* pack=Read<void*>(unit,0x160);
   if(!pack)throw std::runtime_error("Missing vehicle lift component");
   if(lift_target==none&&Read<int>(pack,8)!=2)continue;
   if(vehicle)throw std::runtime_error("Ambiguous lift component");
   vehicle=unit;component=pack;
  }
  if(!vehicle)throw std::runtime_error("Missing lifted vehicle");
  lift_target=Id(vehicle);
  std::fprintf(stderr,"Arena lift: phase=%s frame=%u target=%u type=%s hp=%.9g x=%.9g y=%.9g z=%.9g words=",
               label,Read<unsigned>(mode,0x10),lift_target,Name(vehicle),Read<float>(vehicle,0x5c),
               Read<float>(vehicle,0x78),Read<float>(vehicle,0x7c),Read<float>(vehicle,0x80));
  for(unsigned i=8;i<=0x50;i+=4)std::fprintf(stderr,"%08x",Read<unsigned>(component,i));
  std::fputc('\n',stderr);
 }
 // Only order movement. Let normal combat trigger Piett's energy weapon
 // so we exercise the pending attack path without forcing a cast.
 bool energy=false;
 unsigned energy_actor=none,energy_target=none,energy_move=0,energy_start=0,energy_end=0;
 bool Probe_Energy(void* registry,unsigned frame){
  if(frame<frame0+210||engine::ui::Input_Disable_Count())return false;
  if(energy_actor==none){
   for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
    auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
    if(!unit||(Read<unsigned char>(unit,0x3a0)&2)||!Read<void*>(unit,0x298))continue;
    if(Read<int>(unit,0x58)==owner&&!std::strcmp(Name(unit),"ACCUSER_STAR_DESTROYER"))energy_actor=Id(unit);
    if(Read<int>(unit,0x58)==0&&!std::strcmp(Name(unit),"NEBULON_B_FRIGATE"))energy_target=Id(unit);
   }
   if(energy_actor==none||energy_target==none)throw std::runtime_error("Missing Piett or opposing frigate");
  }
  auto* ship=collision::Find_Object_By_Id(registry,energy_actor);
  auto* target=collision::Find_Object_By_Id(registry,energy_target);
  if(!ship||Read<int>(ship,0x58)!=owner||std::strcmp(Name(ship),"ACCUSER_STAR_DESTROYER"))
   throw std::runtime_error("Lost Piett during energy weapon check");
  const bool active=leaf::Is_Unit_Ability_Enabled_VU(ship,31,1)!=0;
  auto* data=Read<void*>(ship,0x100);
  const bool line=data&&Read<void*>(data,0x248);
  const float distance=target?std::hypot(Read<float>(ship,0x78)-Read<float>(target,0x78),
                                         Read<float>(ship,0x7c)-Read<float>(target,0x7c)):-1.f;
  if(frame>frame0+2400)throw std::runtime_error("No complete energy weapon cycle");
  if(!energy_start){
   if(!target||Read<int>(target,0x58)!=0||std::strcmp(Name(target),"NEBULON_B_FRIGATE")||
      !std::isfinite(distance))throw std::runtime_error("Lost frigate during energy weapon approach");
   if(active&&line){
    if(!energy_move||!Read<void*>(ship,0x2a0))throw std::runtime_error("Missing approach or Accuser model");
    energy_start=frame;
    engine::graphics::Request_Development_Stage_Capture();
    std::fprintf(stderr,"Arena energy active: frame=%u actor=%u frigate=%u distance=%g\n",
                 frame,energy_actor,energy_target,distance);
   }else if(!active&&!line&&(!energy_move||frame>=energy_move+240)){
    auto approach=[](int player,unsigned unit,void* destination){
     auto* queue=events::Outgoing_Field<events::Event_Queue>();
     auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
     select->PlayerID=player;select->Entries_48[0]=unit;select->Field_244=1;
     if(!leaf::Add_Outgoing_Event_SL(queue,select))throw std::runtime_error("Energy approach selection rejected");
     auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
     move->PlayerID=player;move->PosX=Read<float>(destination,0x78);
     move->PosY=Read<float>(destination,0x7c);move->PosZ=0.f;
     if(!leaf::Add_Outgoing_Event_SL(queue,move))throw std::runtime_error("Energy approach rejected");
    };
    approach(owner,energy_actor,target);
    approach(0,energy_target,ship);
    energy_move=frame;
    std::fprintf(stderr,"Arena energy approach: frame=%u actor=%u frigate=%u distance=%g\n",
                 frame,energy_actor,energy_target,distance);
   }
  }
  if(energy_start&&!active&&!line&&!energy_end){
   energy_end=frame;
   std::fprintf(stderr,"Arena energy released: frame=%u elapsed=%u\n",frame,frame-energy_start);
  }
  if(!energy_end||frame<energy_end+30)return false;
  if(active||line)throw std::runtime_error("Energy weapon still attached");
  return true;
 }
 // Private Muunilinst invasion. Keep both the stock landing limit and the
 // ordinary reinforcement checks above. Order teams, never their transport.
 bool ground_scale=false;
 double landing_health=0;
 unsigned ground_ready=0,ground_contact=0;
 bool Ground_Battle(void* registry,unsigned frame){
  const auto elapsed=frame-frame0;
  if(!ground_ready){
   ground_ready=elapsed;
   std::fprintf(stderr,"Scale ground capacity: raw=%.9g used=%d limit=%d\n",
      double(leaf::Group_Float_Sum_JL(registry,owner)),leaf::Rounded_Group_Float_Sum_JL(registry,owner),
      leaf::Player_Population_Limit_PB(registry,owner));
  }
  if(elapsed%120||elapsed==scale_last)return false;
  scale_last=elapsed;
  unsigned soldiers=0,walkers=0,defenders=0,walker=none;
  std::vector<unsigned> units,opposition;
  double health=0;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||(Read<unsigned char>(u,0x3a0)&2)||!(Read<float>(u,0x5c)>0))continue;
   const auto side=Read<int>(u,0x58);
   if(side!=owner&&side!=0)continue;
   const auto* name=Name(u);
   if(!name)continue;
   const auto source=Read<unsigned>(u,0x54);
   const auto hp=Read<float>(u,0x5c);
   if(side==0){
    if(std::strcmp(name,"SQUAD_REBEL_TROOPER")&&std::strcmp(name,"SQUAD_PLEX_SOLDIER")&&
       std::strcmp(name,"T2B_TANK")&&std::strcmp(name,"T4B_TANK"))continue;
    ++defenders;
    auto* group=(!std::strcmp(name,"T2B_TANK")||!std::strcmp(name,"T4B_TANK"))?u:Parent(u);
    if(group&&Read<int>(group,0x58)==side&&!(Read<unsigned char>(group,0x3a0)&2)&&
       std::find(opposition.begin(),opposition.end(),Id(group))==opposition.end())opposition.push_back(Id(group));
   }else{
    if(std::find(cohort.begin(),cohort.end(),source)==cohort.end())continue;
    const bool foot=!std::strcmp(name,"SQUAD_STORMTROOPER");
    if(!foot&&std::strcmp(name,"AT_ST_WALKER"))continue;
    if(foot)++soldiers;else {++walkers;if(walker==none)walker=Id(u);}
    health+=hp;
    auto* group=foot?Parent(u):u;
    if(group&&Read<int>(group,0x58)==owner&&(!foot||!std::strcmp(Name(group),"STORMTROOPER_TEAM"))&&
       std::find(units.begin(),units.end(),Id(group))==units.end())units.push_back(Id(group));
   }
   std::fprintf(stderr,"Scale ground unit: frame=%u id=%u source=%u owner=%d type=%s hp=%.9g x=%.9g y=%.9g\n",
                frame,Id(u),source,side,name,hp,Read<float>(u,0x78),Read<float>(u,0x7c));
  }
  std::fprintf(stderr,"Scale ground: frame=%u elapsed=%u infantry=%u walkers=%u defenders=%u\n",
               frame,elapsed,soldiers,walkers,defenders);std::fflush(stderr);
  if(!landing_health)landing_health=health;
  if(!ground_contact&&ground_order&&(health<landing_health||soldiers<54||walkers<8))ground_contact=elapsed;
  // Sample to the end of a complete timing interval after contact. Actual
  // damage is verified independently against projectiles by the runner.
  if(elapsed%600==0&&((ground_contact&&elapsed>=ground_contact+3600&&elapsed>=7200)||elapsed>=8400))return true;
  if(elapsed<ground_ready+60||units.empty())return false;
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  // Controlled combat workload only. The strategic controller is passive
  // in this arena. Give the defenders an ordinary attack order, leaving
  // pathfinding, weapon range, targeting, damage and unit costs intact.
  if(walker!=none&&!opposition.empty()&&(!counter_order||elapsed>=counter_order+720)){
   if(opposition.size()>AttackEventClass::kMaxTargets)throw std::runtime_error("Ground attack overflow");
   auto* attack=static_cast<AttackEventClass*>(events::Create_Attack_Event());
   attack->PlayerID=0;
   attack->Target_ID=walker;
   for(auto id:opposition)attack->Target_List[attack->Target_Count++]=id;
   if(!leaf::Add_Outgoing_Event_SL(queue,attack))throw std::runtime_error("Ground counterattack rejected");
   std::fprintf(stderr,"Scale ground counterattack: frame=%u selection=%zu walker=%u\n",frame,opposition.size(),walker);
   counter_order=elapsed;
  }
  if(ground_order)return false;
  if(units.size()>127)throw std::runtime_error("Ground selection overflow");
  auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
  select->PlayerID=owner;
  for(auto id:units)select->Entries_48[select->Field_244++]=id;
  if(!leaf::Add_Outgoing_Event_SL(queue,select))throw std::runtime_error("Ground selection rejected");
  // Advance into the western approach. Neither visibility nor
  // targeting is overridden. Use ordinary acquisition after arrival.
  auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
  move->PlayerID=owner;move->PosX=2620.f;move->PosY=1650.f;move->PosZ=0.f;
  if(!leaf::Add_Outgoing_Event_SL(queue,move))throw std::runtime_error("Ground movement rejected");
  std::fprintf(stderr,"Scale ground advance: frame=%u selection=%zu x=%.0f y=%.0f\n",
               frame,units.size(),move->PosX,move->PosY);
  ground_order=elapsed;
  return false;
 }
 unsigned ground_order=0,counter_order=0;
 // The scale arena retains the normal AI, population costs and deployment.
 // Issue ordinary movement events and observe the registered combatants every
 // four seconds. The final native slot is written by the standard arena path.
 bool sustained=false;
 unsigned scale_last=0;
 void Scale_Battle(void* registry,unsigned frame){
  const auto elapsed=frame-frame0;
  if(elapsed%120||elapsed==scale_last)return;
  scale_last=elapsed;
  unsigned fighters=0,ships=0,enemies=0;
  std::vector<unsigned> units;
  auto add=[&](unsigned id){
   if(id!=none&&std::find(units.begin(),units.end(),id)==units.end())units.push_back(id);
  };
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||(Read<unsigned char>(u,0x3a0)&2)||!(Read<float>(u,0x5c)>0))continue;
   const auto side=Read<int>(u,0x58);
   if(side!=owner&&side!=1)continue;
   const auto* type=Name(u);
   if(!type)continue;
   if(side==1){
    if(!std::strcmp(type,"TIE_FIGHTER")||!std::strcmp(type,"TIE_BOMBER")||
       !std::strcmp(type,"TARTAN_PATROL_CRUISER")||!std::strcmp(type,"ACCLAMATOR_ASSAULT_SHIP"))++enemies;
    continue;
   }
   const unsigned source=Read<unsigned>(u,0x54);
   if(std::find(cohort.begin(),cohort.end(),source)==cohort.end())continue;
   const bool fighter=!std::strcmp(type,"X-WING")||!std::strcmp(type,"A-WING");
   if(!fighter&&std::strcmp(type,"CALAMARI_CRUISER"))continue;
   if(fighter)++fighters;else ++ships;
   if(elapsed==120||elapsed==2400)
    std::fprintf(stderr,"Scale combatant: frame=%u id=%u source=%u type=%s hp=%.9g x=%.9g y=%.9g\n",
     frame,Id(u),source,type,Read<float>(u,0x5c),Read<float>(u,0x78),Read<float>(u,0x7c));
   if(fighter&&elapsed==240){
    auto* team=Parent(u);
    if(!team||Read<int>(team,0x58)!=owner||std::strcmp(Name(team),"TEAM"))
     throw std::runtime_error("Missing scale fighter team");
    add(Id(team));add(Id(u));
   }
   if(!fighter&&elapsed==480)add(Id(u));
  }
  std::fprintf(stderr,"Scale battle: frame=%u elapsed=%u fighters=%u cruisers=%u imperial_mobile=%u\n",
   frame,elapsed,fighters,ships,enemies);std::fflush(stderr);
  if(units.empty())return;
  if(units.size()>127)throw std::runtime_error("Scale selection exceeds native command capacity");
  auto* queue=events::Outgoing_Field<events::Event_Queue>();
  auto* select=static_cast<SelectEventClass*>(events::Create_Select_Event());
  select->PlayerID=owner;
  for(auto id:units)select->Entries_48[select->Field_244++]=id;
  if(!leaf::Add_Outgoing_Event_SL(queue,select))throw std::runtime_error("Scale selection rejected");
  // Dantooine approach, west of the entry lane and short of the station.
  auto* move=static_cast<MoveToPositionEventClass*>(events::Create_Move_To_Position_Event());
  move->PlayerID=owner;move->PosX=-910.f;move->PosY=1190.f;move->PosZ=0.f;
  if(!leaf::Add_Outgoing_Event_SL(queue,move))throw std::runtime_error("Scale movement rejected");
  std::fprintf(stderr,"Scale advance: frame=%u selection=%zu\n",frame,units.size());
 }
 void Snapshot(void* mode,const char* label){
  auto* registry=Read<void*>(mode,0x18);
  unsigned actors=0;
  for(int i=0,n=Read<int>(registry,0x68);i<n;++i){
   auto* u=leaf::Cached_List_Element_At_Entry(registry,i);
   if(!u||Read<int>(u,0x58)!=owner||(Read<unsigned char>(u,0x3a0)&2))continue;
   // Direct records only. Avoid querying unrelated abilities on scenery, projectiles or effects.
   for(int a=1;a<=75;++a){
    if(!Read<void*>(u,0x3d0+16*a))continue;
    if(!leaf::Has_Unit_Ability_VO(u,a))continue;
    auto* behavior=static_cast<GameObjectClass*>(u)->Get_Interface(0x46);
    auto* clock=behavior?Read<void*>(behavior,0x28):nullptr;
    auto* timers=clock?Read<void*>(clock,0x1e8):nullptr;
    std::fprintf(stderr,"Arena ability: phase=%s id=%u source=%u type=%s ability=%d active=%u remaining=%d total=%d clock=%u hp=%.9g x=%.9g y=%.9g\n",
      label,Id(u),Read<unsigned>(u,0x54),Name(u),a,unsigned(leaf::Is_Unit_Ability_Enabled_VU(u,a,1)!=0),
      timers?Read<int>(timers,8+4*a):-1,timers?Read<int>(timers,0x13c+4*a):-1,Id(clock),
      Read<float>(u,0x5c),Read<float>(u,0x78),Read<float>(u,0x7c));
    // Probe the same live hierarchy lookup as the energy beam, without
    // activating a weapon or changing cooldowns in a snapshot.
    if(a==31&&!std::strcmp(Name(u),"ACCUSER_STAR_DESTROYER")){
     auto* render=Read<void*>(u,0x2a0);
     const bool model=render&&game::Get_Hierarchy_Model(render);
     std::uint32_t position[3]{};
     leaf::Read_Link_Bone_Position(u,position);
     float xyz[3];std::memcpy(xyz,position,sizeof(xyz));
     std::fprintf(stderr,"Arena energy origin: phase=%s id=%u model=%u xyz=%.9g,%.9g,%.9g\n",
                  label,Id(u),unsigned(model),xyz[0],xyz[1],xyz[2]);
    }
    if(spread&&a==7)
     std::fprintf(stderr,"Arena infantry link: phase=%s id=%u team=%u\n",label,Id(u),Id(Parent(u)));
    if(land&&a==2&&!std::strcmp(Name(u),"SPMAT_WALKER")&&
       engine::development::Environment("EAW_FORK_ARENA_UNITS")=="IMPERIAL_ARTILLERY_CORP"){
     // Update_Animation_Transition_YO and Walk locomotor slots 36-38 use this record.
     auto* motion=Read<void*>(u,0xa8);
     if(!motion)throw std::runtime_error("Missing artillery locomotor");
     std::fprintf(stderr,"Arena walker: phase=%s id=%u state=%u busy=%u\n",
                  label,Id(u),Read<unsigned>(motion,0x48),unsigned(Read<unsigned char>(motion,0x2b3)));
    }
    ++actors;
   }
  }
  std::fprintf(stderr,"Arena snapshot: phase=%s frame=%u owner=%d rows=%u\n",label,Read<unsigned>(mode,0x10),owner,actors);
  std::fflush(stderr);
  if(!actors)throw std::runtime_error("No arena ability owners");
 }
 void Run(const char* stage,unsigned updates,unsigned renders){
  if(phase==Done||updates<160)return;
  const bool update=!std::strcmp(stage,"UpdateReturned");
  if(!update&&std::strcmp(stage,"RenderReturned"))return;
  if(!Current().Windowed||Current().Active)throw std::runtime_error("Arena presentation changed");
  if(updates>update_limit)throw std::runtime_error("Arena update limit reached");
  auto* mode=*engine::modes::Manager_Field<void*,0x38>();
  if(!mode)return;
  auto* registry=Read<void*>(mode,0x18);
  if(!registry)return;
  if(phase==Discover){
   if(update||engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>()))return;
   const auto campaign=engine::development::Environment("EAW_FORK_CAMPAIGN");
   ground_scale=campaign=="FORK_FOC_SUSTAINED_GROUND";
   if(ground_scale&&(!engine::development::Background()||engine::development::Environment("EAW_FORK_SCALE_TIMING")!="1"||
      engine::development::Environment("EAW_FORK_ARENA")!="land"||engine::development::Environment("EAW_FORK_ARENA_READER")=="1"||
      engine::development::Environment("EAW_FORK_ARENA_GOAL")!="MUUNILINST"))
    throw std::runtime_error("Expected private FoC ground writer");
   sustained=campaign=="FORK_FOC_SUSTAINED_SPACE";
   if(sustained&&(!engine::development::Background()||engine::development::Environment("EAW_FORK_SCALE_TIMING")!="1"||
      engine::development::Environment("EAW_FORK_ARENA")!="space"||engine::development::Environment("EAW_FORK_ARENA_READER")=="1"))
    throw std::runtime_error("Expected private FoC sustained space writer");
   if(campaign.find("FORK_")!=0)throw std::runtime_error("Missing private arena");
   owner=leaf::Current_Pointer_Field_4C(players::Primary_Field<void>());
   land=engine::development::Environment("EAW_FORK_ARENA")=="land";
   reader=engine::development::Environment("EAW_FORK_ARENA_READER")=="1";
   defend=engine::development::Environment("EAW_FORK_ARENA_DEFEND")=="1";
   // Restored damage runs can still be waiting for contact after the
   // ordinary clock-only deadline. Probe_Defend_Cycle also bounds battle time.
   const bool contact=reader&&defend&&engine::development::Background()&&
       engine::development::Environment("EAW_FORK_DEFEND_CONTACT")=="1";
   barrage=engine::development::Environment("EAW_FORK_ARENA_BARRAGE")=="1";
   barrage_reader=engine::development::Environment("EAW_FORK_BARRAGE_RESTART")=="1";
   if((barrage||barrage_reader)&&(!land||(reader?barrage:barrage_reader)||defend||owner!=1||
       !engine::development::Background()||
       (campaign!="FORK_FOC_LAND_EMPIRE"&&campaign!="FORK_EAW_LAND_EMPIRE")))
    throw std::runtime_error("Wrong Barrage arena");
   energy=engine::development::Environment("EAW_FORK_ARENA_ENERGY")=="1";
   if(energy&&(campaign!="FORK_FOC_SPACE_EMPIRE_HEROES"||land||reader||owner!=1||defend||!engine::development::Background()))
    throw std::runtime_error("Energy check requires a private FoC Imperial hero arena");
   hero_landing=campaign=="FORK_FOC_LAND_EMPIRE_HEROES";
   if(hero_landing&&(!land||owner!=1||!engine::development::Background()||defend))
    throw std::runtime_error("Wrong FoC ground hero arena");
   hero_approach=engine::development::Environment("EAW_FORK_TELEKINESIS_APPROACH")=="1";
   hero_cast=engine::development::Environment("EAW_FORK_TELEKINESIS_CAST")=="1";
   lift_restart=engine::development::Environment("EAW_FORK_TELEKINESIS_RESTART")=="1";
   if(lift_restart&&(!hero_landing||!reader||hero_approach||hero_cast||
      engine::development::Environment("EAW_FORK_ABILITY_SUITE")!="1"||
      engine::development::Environment("EAW_FORK_ARENA_PAIR")=="1"))
    throw std::runtime_error("Wrong Telekinesis restart arena");
   if(hero_cast&&!hero_approach)throw std::runtime_error("Telekinesis cast without private reader");
   if(hero_approach&&(!hero_landing||!reader||engine::development::Environment("EAW_FORK_ABILITY_SUITE")!="1"||
                      engine::development::Environment("EAW_FORK_ARENA_PAIR")=="1"))
    throw std::runtime_error("Wrong Telekinesis approach arena");
   spread=campaign=="FORK_FOC_LAND_SPREAD"||campaign=="FORK_EAW_LAND_SPREAD";
   if(spread&&(!land||owner!=1||!engine::development::Background()||defend||
       engine::development::Environment("EAW_FORK_ARENA_UNITS")!="IMPERIAL_STORMTROOPER_SQUAD"))
    throw std::runtime_error("Wrong Spread Out arena");
   spread_toggle=engine::development::Environment("EAW_FORK_ARENA_SPREAD")=="1";
   if(spread_toggle&&(!spread||engine::development::Environment("EAW_FORK_ABILITY_SUITE")!="1"))
    throw std::runtime_error("Wrong Spread Out attempt");
   rocket=engine::development::Environment("EAW_FORK_ARENA_ROCKET")=="1";
   if(rocket&&(!land||owner!=0||defend||!engine::development::Background()||
       campaign!="FORK_FOC_LAND_ROCKET"||
       engine::development::Environment("EAW_FORK_ARENA_UNITS")!="REBEL_HEAVY_TANK_BRIGADE"||
       engine::development::Environment("EAW_FORK_ABILITY_SUITE")!="1"))
    throw std::runtime_error("Wrong Rocket Attack arena");
   const auto rocket_contact=engine::development::Environment("EAW_FORK_ROCKET_CONTACT");
   if(!rocket_contact.empty()&&(!rocket||!reader||(rocket_contact!="active"&&rocket_contact!="normal")))
    throw std::runtime_error("Wrong Rocket Attack reader");
   hunt=engine::development::Environment("EAW_FORK_ARENA_HUNT")=="1";
   if(hunt&&(!land||owner!=0||defend||!engine::development::Background()||
       (campaign!="FORK_FOC_LAND_HUNT"&&campaign!="FORK_EAW_LAND_HUNT")||
       engine::development::Environment("EAW_FORK_ARENA_UNITS")!="REBEL_LIGHT_TANK_BRIGADE"||
       engine::development::Environment("EAW_FORK_ABILITY_SUITE")!="1"))
    throw std::runtime_error("Wrong Hunt arena");
   recast=engine::development::Environment("EAW_FORK_BARRAGE_RECAST")=="1";
   if(recast&&(!barrage_reader||!reader||campaign!="FORK_FOC_LAND_EMPIRE"||
       engine::development::Environment("EAW_FORK_ABILITY_SUITE")!="1"))
    throw std::runtime_error("Wrong Barrage recast arena");
   if(engine::development::Environment("EAW_FORK_BARRAGE_INTERCEPT")=="1"&&!recast)
    throw std::runtime_error("Barrage intercept requires a private FoC recast reader");
   lure_approach=engine::development::Environment("EAW_FORK_LURE_APPROACH")=="1";
   lure_foc=campaign=="FORK_FOC_SPACE_LURE";
   lure_writer=engine::development::Environment("EAW_FORK_LURE_WRITER")=="1";
   if(lure_writer&&(reader||land||owner!=0||defend||!engine::development::Background()||
       (!lure_foc&&campaign!="FORK_EAW_SPACE_LURE")||engine::development::Environment("EAW_FORK_ARENA_PAIR")=="1"))
    throw std::runtime_error("Wrong Lure writer arena");
   lure_click=engine::development::Environment("EAW_FORK_LURE_CLICK")=="1";
   if(lure_click&&!lure_approach)throw std::runtime_error("Lure input requires a private approach");
   lure_restart=engine::development::Environment("EAW_FORK_LURE_RESTART")=="1";
   lure_cycle=engine::development::Environment("EAW_FORK_LURE_CYCLE");
   if(!lure_cycle.empty()&&(!lure_foc||
      (lure_cycle=="reserve"?!(lure_click||lure_restart):
       (!lure_restart||(lure_cycle!="return"&&lure_cycle!="west"&&lure_cycle!="hold")))))
    throw std::runtime_error("Invalid Lure cycle");
   if(lure_restart&&(lure_approach||lure_click||lure_writer))throw std::runtime_error("Mixed Lure reader");
   if((lure_approach||lure_restart)&&(!reader||land||owner!=0||defend||!engine::development::Background()||
       (!lure_foc&&campaign!="FORK_EAW_SPACE_LURE")||
       engine::development::Environment("EAW_FORK_ARENA_PAIR")=="1"||
       engine::development::Environment("EAW_FORK_ABILITY_SUITE")!="1"))
    throw std::runtime_error("Wrong Lure approach arena");
   update_limit=ground_scale||hero_approach||contact||barrage||recast||lure_approach||lure_restart?9800u:defend?5800u:3000u;
   if(reader){
    auto& metadata=engine::saves::Metadata();
    leaf::Enumerate_Save_Metadata_XQ(&metadata);
    const auto loaded=leaf::Load_Save_Game_ACV(&metadata,0,nullptr,defend?"Defend1":lure_restart?"Lure":lift_restart?"Lift":"Arena");
    std::fprintf(stderr,"Fork save load returned: result=%u\n",loaded);
    if(!loaded)throw std::runtime_error("Arena slot rejected");
    mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!In_Mode(mode,land?engine::modes::Mode_Kind::Land:engine::modes::Mode_Kind::Space))
     throw std::runtime_error("Wrong arena load mode");
    Snapshot(mode,"load");
    if(lift_restart)Observe_Lift(mode,"load");
    if(lure_restart)Observe_Lure_Restart(mode,true);
    if(lure_approach)Probe_Arena_Lure_Approach(mode,lure_foc,true);
    if(barrage_reader)Observe_Barrage_Restart(mode,true);
    if(defend){
     auto** modes=*engine::modes::Manager_Field<void**,0x48>();
     if(!modes||*engine::modes::Manager_Field<int,0x50>()!=2||modes[0]!=mode||
        !In_Mode(modes[1],engine::modes::Mode_Kind::Galactic))throw std::runtime_error("Wrong arena mode stack");
     defend_restore.Boundary(mode,Read<void*>(modes[1],0x18));
    }
    phase=Loading;edge=updates;return;
   }
   Find(registry);edge=updates;return;
  }
  if(phase<Loading){
   if(!In_Mode(mode,engine::modes::Mode_Kind::Galactic))throw std::runtime_error("Unexpected arena transition");
   if(phase<=Travel&&update)Move(registry,updates);
   if(!update)Decision(registry,updates,renders);
   return;
  }
  if(!update)Probe_Tactical_Load_Button(renders);
  if(!In_Mode(mode,land?engine::modes::Mode_Kind::Land:engine::modes::Mode_Kind::Space)){
   if(phase==Battle||updates>edge+600||!In_Mode(mode,engine::modes::Mode_Kind::Galactic))
    throw std::runtime_error("Arena entered the wrong tactical mode");
   return;
  }
  // The camera tracks the campaign hull on updates. The command bar
  // consumes both button edges on renders. Stop issuing orders after release.
  if(phase==Battle&&gravity_source&&!gravity_release&&!engine::ui::Dialog_Activity().Battle_Load){
   Probe_Space_Player_Orders(mode,stage,updates,renders,gravity_source,gravity_defender,&gravity_release);
   return;
  }
  if(!update||engine::ui::Dialog_Activity().Battle_Load)return;
  const auto frame=Read<unsigned>(mode,0x10);
  if(phase==Loading){
   if(leaf::Current_Pointer_Field_4C(players::Primary_Field<void>())!=owner)
    throw std::runtime_error("Arena switched local player");
   phase=Battle;frame0=frame;render0=renders;
   engine::graphics::Request_Development_Stage_Capture();
   std::fprintf(stderr,"Arena tactical: mode=%s start=%u owner=%d\n",land?"land":"space",frame,owner);
   if(defend&&reader)std::fprintf(stderr,"Fork space tactical observed: restored arena frame=%u\n",frame);
  }
  if(sustained){
   if(owner!=0)throw std::runtime_error("Unexpected sustained battle player");
   Scale_Battle(registry,frame);
   if(frame<frame0+2400)return;
  }
  if(defend&&reader){
   if(frame==frame0+120)std::fprintf(stderr,"Fork space tactical complete: restored arena frame=%u advanced_frames=%u\n",frame,frame-frame0);
   defend_restore.Advance(mode,updates,renders);
   return;
  }
  if(lift_restart){
   if(frame==frame0)Observe_Lift(mode,"first");
   if(frame==frame0+15)Observe_Lift(mode,"progress");
   if(frame==frame0+120)Observe_Lift(mode,"resumed");
  }
  if(lure_restart&&!Observe_Lure_Restart(mode,false))return;
  if(barrage_reader&&!recasting){
   if(!Observe_Barrage_Restart(mode,false))return;
   if(recast){
    // Retain the full passive observation window before permitting any new input.
    Snapshot(mode,"resumed");
    recasting=true;
   }
  }
  if(recasting&&!Probe_Arena_Barrage(mode,renders,0))return;
  if(gravity_source&&(!gravity_release||frame<gravity_release+30))return;
  // EaW needs the earlier cruiser order. The donor has already advanced
  // beyond the opening and the battle load dialog has closed.
  if(!(lure_approach&&!lure_foc)&&(frame<frame0+120||renders<render0+120))return;
  if(defend){
   if(!started){
    started=true;
    defend_encounter.Ships={cohort.at(0),cohort.at(1)};
    defend_encounter.Target=goal;
    Observe_Defend_Roster(registry,frame);
    std::fprintf(stderr,"Fork space tactical complete: arena frame=%u advanced_frames=%u renders=%u\n",
                 frame,frame-frame0,renders-render0);
   }
   Probe_Defend_Cycle(mode,updates,renders,cohort.at(0),cohort.at(1));
   return;
  }
  if(!reader&&land&&!started){
   if(!Reinforce(mode,registry,frame))return;
   started=true;
  }
  if(ground_scale){
   if(owner!=1)throw std::runtime_error("Unexpected ground invasion player");
   if(!Ground_Battle(registry,frame))return;
  }
  if(barrage){
   if(names.at(0)!="IMPERIAL_HEAVY_SCOUT_SQUAD")throw std::runtime_error("Missing Barrage company");
   if(!Probe_Arena_Barrage(mode,renders,cohort.at(0)))return;
  }
  if(land&&engine::development::Background()&&engine::development::Environment("EAW_FORK_ARENA_DEPLOY")=="1"){
   if(engine::development::Environment("EAW_FORK_ARENA_UNITS")!="IMPERIAL_ARTILLERY_CORP"||owner!=1)
    throw std::runtime_error("Deploy requires a private Imperial artillery landing");
   if(!Probe_Arena_Land_Toggle(mode,renders,reader,2))return;
  }
  // The opening view can still be letterboxed at +120. Let the battle
  // advance normally before saving a matched Lure donor.
  if(lure_writer&&frame<frame0+(lure_foc?360u:240u)){
   if(frame==frame0+120||frame==frame0+240){
    engine::graphics::Request_Development_Stage_Capture();
    std::fprintf(stderr,"Arena Lure opening: frame=%u elapsed=%u\n",frame,frame-frame0);
   }
   return;
  }
  if(lure_approach&&!Probe_Arena_Lure_Approach(mode,lure_foc))return;
  if(hero_approach&&!hero_contact){
   if(!Probe_Arena_Land_Toggle(mode,renders,reader,13))return;
   if(hero_cast){
    Snapshot(mode,"resumed");
    hero_contact=true;
    return;
   }
  }
  if(energy&&!Probe_Energy(registry,frame))return;
  if(hero_cast&&!Probe_Arena_Telekinesis_Cast(mode,renders))return;
  if(rocket&&!Probe_Arena_Land_Toggle(mode,renders,reader,11))return;
  if(hunt&&!Probe_Arena_Land_Toggle(mode,renders,reader,6))return;
  if(spread_toggle&&!Probe_Arena_Land_Toggle(mode,renders,reader,7))return;
  if(!reader&&engine::development::Environment("EAW_FORK_ARENA_PAIR")=="1"&&
     !Probe_Arena_Pair(mode,updates,renders,cohort.at(2),cohort.at(0)))return;
  if(!recasting&&!hero_contact)Snapshot(mode,reader?"resumed":"save");
  if(hero_cast){
   Snapshot(mode,"lift");
   Observe_Lift(mode,"save");
  }
  if(!reader||lure_click||hero_cast){
   // Preserve the input slot for the matched reader and a byte-level comparison.
   game_stl::WString title{};
   title.Capacity=7;
   if(hero_cast){title.Size=4;std::memcpy(title.Buffer,L"Lift",sizeof(L"Lift"));}
   else if(lure_click){title.Size=4;std::memcpy(title.Buffer,L"Lure",sizeof(L"Lure"));}
   else{title.Size=5;std::memcpy(title.Buffer,L"Arena",sizeof(L"Arena"));}
   auto& metadata=engine::saves::Metadata();
   leaf::Enumerate_Save_Metadata_XQ(&metadata);
   if(!leaf::Save_Game_ABH(&metadata,nullptr,&title))throw std::runtime_error("Arena slot write failed");
  }
  phase=Done;
  engine::graphics::Request_Development_Stage_Capture();
  std::fprintf(stderr,"Arena complete: frame=%u reader=%u\n",frame,unsigned(reader));std::fflush(stderr);
 }
};
}
