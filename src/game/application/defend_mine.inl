// Private Alderaan's Demise cycle only. Build on the initially selected
// ground panel before moving to orbital production. Never grant credits.
struct Defend_Mine {
 enum Phase {Offer,Click,Queue,Building,Income,Done} Step=Offer;
 unsigned Started=0,Render=0,Button=0,Home=0,Due=0,Built=0;
 int Index=-1;
 float Balance=0,Cost=0;
 void* Type=nullptr;
 engine::production::Construction_Record* Record=nullptr;
 std::vector<unsigned> Prior;

 template<class Aim>
 bool Advance(void* mode,void* bar,void* player,void* home,unsigned updates,unsigned renders,LPARAM point,Aim& aim){
  if(Step==Done)return true;
  if(!Started)Started=updates;
  auto* registry=Read<void*>(mode,0x18);
  const auto frame=Read<unsigned>(mode,0x10),id=Read<unsigned>(home,0x50);
  auto* pack=Read<void*>(home,0xb8);
  auto* production=Read<void*>(home,0xd0);
  if(!pack||!production||updates>Started+3200||(Home&&id!=Home)||Read<int>(home,0x58)||
     Read<int>(player,0x4c)||Read<unsigned char>(bar,0x21ac)||Read<int>(pack,0x13c))
   throw std::runtime_error("Defend mine lost its ground panel or income window");
  auto& sites=*reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(pack)+0x150);
  auto& queue=*reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(static_cast<char*>(production)+8);
  const auto balance=Read<float>(player,0x70);
  // Compare two ordinary paydays on the same world, before and after
  // the new facility. Leave the real simulation and credit ledger alone.
  if(Step==Offer&&frame<=1351)return false;
  if(Step==Offer){
   if(sites.ActiveCount!=2||queue.ActiveCount)throw std::runtime_error("Unexpected Defend mine starting inventory");
   Home=id;
   for(int i=0;i<sites.ActiveCount;++i)Prior.push_back(Read<unsigned>(sites.Vector[i],0x50));
   auto* directory=foundation::Type_Directory_Data();
   const auto last=*engine::config::Game_Constants_Field<unsigned,0x121f4>()+9;
   for(unsigned button=10;button<=last;++button){
    auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(button));
    if(!widget||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget)))continue;
    const int index=int(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));
    if(index<0||index>=foundation::Type_Directory_Count(directory))continue;
    auto* type=foundation::Type_Directory_Element(directory,index);
    if(!type||std::strcmp(Defend_Name(type),"REBEL_GROUND_MINING_FACILITY"))continue;
    Cost=float(leaf::Get_Type_Cost_VS(type,home));
    if(Type||Read<unsigned>(type,0x11c)!=1079873996u||!(Cost>0&&balance>=Cost)||
       Read<int>(widget,0x5f0)!=1||!leaf::Can_Produce_Type_WC(player,type,home,1,0,nullptr,nullptr)||!aim(button))
     throw std::runtime_error("Defend mine unavailable on ground panel");
    Type=type;Index=index;Button=button;
   }
   if(!Type)throw std::runtime_error("Defend mine not offered");
   Balance=balance;Render=renders;Step=Click;
   std::fprintf(stderr,"Fork facility quote: frame=%u planet=%u index=%d button=%u crc=1079873996 credits=%.2f cost=%.2f prior=%u,%u\n",
                frame,Home,Index,Button,Balance,Cost,Prior[0],Prior[1]);
   engine::graphics::Request_Development_Stage_Capture();return false;
  }
  if(Step==Click){
   if(renders<=Render+3)return false;
   auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(Button));
   float pixel[]{float(LOWORD(point)),float(HIWORD(point))};void* hit=nullptr;
   leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
   if(!widget||hit!=widget||int(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0))!=Index||
      queue.ActiveCount||balance!=Balance)throw std::runtime_error("Defend mine widget changed");
   auto* outgoing=events::Outgoing_Field<events::Event_Queue>();
   auto* before=outgoing->Last;
   SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
   SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
   unsigned matches=0;
   for(auto* e=before?before->Next:outgoing->First;e;e=e->Next)if(e->Type==7&&e->PlayerID==0){
    auto* event=static_cast<ProductionEventClass*>(e);
    if(event->Field_0x48==Index&&event->Field_0x4c==int(Home)&&!event->Flag_0x54)++matches;
   }
   if(matches!=1)throw std::runtime_error("Expected one local Defend mine order");
   std::fprintf(stderr,"Fork facility input: frame=%u planet=%u index=%d button=%u x=%u y=%u player=0 event=7 count=1\n",
                frame,Home,Index,Button,unsigned(LOWORD(point)),unsigned(HIWORD(point)));
   Step=Queue;return false;
  }
  if(queue.ActiveCount){
   auto* item=queue.Vector[0];
   if(queue.ActiveCount!=1||!item||item->Type!=Type||item->Player||item->Building!=int(Home)||
      item->Result||item->Cost!=Cost||item->Time!=30.f||item->Clock[1]!=900||sites.ActiveCount!=2)
    throw std::runtime_error("Defend mine construction changed");
   if(Step==Queue){
    if(Balance-balance!=Cost)throw std::runtime_error("Defend mine debit mismatch");
    Due=item->Clock[0]+item->Clock[1]+1;
    Record=item;Step=Building;
    std::fprintf(stderr,"Fork facility debit: frame=%u planet=%u credits=%.2f base=%u ticks=%u\n",
                 frame,Home,balance,item->Clock[0],item->Clock[1]);
   }
   if(Step!=Building||Record!=item||frame>=Due)throw std::runtime_error("Defend mine queue changed");
   return false;
  }
  if(Step==Queue){
   if(updates>Started+60)throw std::runtime_error("Defend mine never queued");
   return false;
  }
  if(sites.ActiveCount!=3)throw std::runtime_error("Defend mine delivery missing");
  unsigned added=0;
  for(int i=0;i<sites.ActiveCount;++i){
   auto* site=sites.Vector[i];
   const auto key=Read<unsigned>(site,0x50);
   if(std::find(Prior.begin(),Prior.end(),key)!=Prior.end())continue;
   if(added||Read<void*>(site,0x298)!=Type||Read<int>(site,0x58)||Read<void*>(site,0x2b0)!=home||
      collision::Find_Object_By_Id(registry,key)!=site)throw std::runtime_error("Defend mine owner changed");
   added=key;
  }
  if(!added||(Built&&added!=Built))throw std::runtime_error("Defend mine identity changed");
  if(Step==Building){
   if(frame!=Due||Balance-balance!=Cost)throw std::runtime_error("Defend mine completion mismatch");
   Built=added;Step=Income;
   std::fprintf(stderr,"Fork facility built: frame=%u planet=%u unit=%u buildings=3 owner=0 credits=%.2f\n",frame,Home,Built,balance);
   engine::graphics::Request_Development_Stage_Capture();
  }
  if(balance<=Balance-Cost)return false;
  std::fprintf(stderr,"Fork facility income: frame=%u planet=%u unit=%u credits=%.2f update=%u\n",frame,Home,Built,balance,updates);
  std::fflush(stderr);Step=Done;return true;
 }
};
