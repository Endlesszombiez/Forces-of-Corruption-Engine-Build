// This private check revisits only the slot just created by this process.
 // Keep the first save and its independent snapshot outside the save directory.
 static const bool overwrite=engine::development::Background() &&
     engine::development::Environment("EAW_FORK_OVERWRITE_SAVE")=="1";
#include "campaign_quick_probe.inl"
 static unsigned first_frame=0;
 static int overwrite_row=-1;
 if(overwrite) {
  if(!write_game || !load_game || restore_existing || std::strcmp(save_name,"ForkCampaignProbe")!=0)
   throw std::runtime_error("Overwrite requires an isolated new campaign slot");
  if(stage==6 && !first_frame) {
   if(!saved_frame || !mode_now())throw std::runtime_error("Missing initial campaign snapshot");
   // Stage 6 normally takes two updates. This first overwrite wait needs 60
   // campaign frames, often more than the shared 300-render dialog timeout.
   // Refresh only on progress. Paused or stalled simulations still time out.
   static unsigned advanced_frame=0;
   const unsigned frame=Read<unsigned>(mode_now(),0x10);
   if(frame<saved_frame+60){
    if(frame>advanced_frame){advanced_frame=frame;at_render=renders;}
    return;
   }
   auto root=engine::development::Current().Root;
   auto slot=root/"userdata"/"Save"/"ForkCampaignProbe.PetroglyphFoC64Save";
   if(!engine::development::Within(slot,root/"userdata") ||
      !std::filesystem::copy_file(slot,root/"overwrite-first.save") ||
      !std::filesystem::copy_file(root/"save-probe-state.bin",root/"overwrite-first.bin"))
    throw std::runtime_error("Cannot preserve original private slot");
   first_frame=saved_frame;
   observed_save_write=-1;
   std::fprintf(stderr,"Fork overwrite original: frame=%u update=%u\n",first_frame,updates);
   std::fflush(stderr);
   stage=0;
   return;
  }
  auto click=[&] {
   SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
   SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
   at_render=renders;
  };
  auto& save=engine::saves::Save_Dialog();
  if(stage==3 && first_frame && save.Active && ready(save.Dialog)) {
   auto* d=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,save.Dialog));
   auto* list=reinterpret_cast<engine::ui::Listbox*>(control(save.Dialog,"IDC_SAVE_GAME_LIST"));
   for(int i=0;i<static_cast<int>(list->Rows.size());++i) {
    auto* row=list->Rows.First[i];
    bool match=false;
    for(auto* c=row->Columns.First;c!=row->Columns.Last;++c)match|=std::wcscmp(c->Text.c_str(),save_title)==0;
    if(!match)continue;
    if(overwrite_row!=-1)throw std::runtime_error("Duplicate overwrite title");
    overwrite_row=i;
   }
   if(overwrite_row<0 || overwrite_row<list->FirstVisible ||
      overwrite_row>=list->FirstVisible+list->VisibleCount || list->RowHeight<=0)
    throw std::runtime_error("Original save row not visible");
   RECT client{};GetClientRect(Current().Window,&client);
   point=MAKELPARAM(static_cast<short>((d->X+list->Base.Geometry[0]+list->Base.Geometry[2]*.5f)*client.right),
                    static_cast<short>((d->Y+list->Base.Geometry[1]+list->MarginY+
                       list->RowHeight*(overwrite_row-list->FirstVisible+.5f))*client.bottom));
   SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
   leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
   stage=51;at_render=renders;
   return;
  }
  if(stage==51 && renders>at_render+1) {click();stage=52;return;}
  if(stage==52 && renders>at_render+1) {
   auto* list=reinterpret_cast<engine::ui::Listbox*>(control(save.Dialog,"IDC_SAVE_GAME_LIST"));
   if(!list->Active || !list->SelectedEnabled || list->Selected!=overwrite_row ||
      !leaf::Save_Game_Name_Unchanged_UL() || observed_save_write!=-1)
    throw std::runtime_error("Save list did not select the unchanged title");
   approach(save.Dialog,"IDC_SAVE_GAME_BUTTON");
   std::fprintf(stderr,"Fork overwrite selected: row=%d title=%s update=%u\n",overwrite_row,save_name,updates);
   std::fflush(stderr);
   stage=8;
   return;
  }
  if(stage==9 && first_frame && observed_save_write<0) {
   auto& prompt=engine::ui::Deferred_Dialog();
   if(!prompt.Active || !ready(prompt.Id))return;
   if(prompt.Callback!=reinterpret_cast<std::uintptr_t>(&leaf::Save_Game_Confirmed_YD) ||
      save.Replace_Slot<0 || save.Replace_Slot==save.New_Slot || saved_frame<first_frame+60)
    throw std::runtime_error("Unexpected overwrite confirmation");
   approach(prompt.Id,"IDC_DIALOG_BOX_BUTTON_LEFT");
   stage=53;
   return;
  }
  if(stage==53 && renders>at_render+1) {
   const auto& prompt=engine::ui::Deferred_Dialog();
   if(observed_save_write!=-1 || !prompt.Active || !ready(prompt.Id) ||
      prompt.Callback!=reinterpret_cast<std::uintptr_t>(&leaf::Save_Game_Confirmed_YD))
    throw std::runtime_error("Overwrite prompt changed before Yes");
   std::fprintf(stderr,"Fork overwrite yes: slot=%d frame=%u update=%u\n",save.Replace_Slot,saved_frame,updates);
   std::fflush(stderr);
   click();stage=54;return;
  }
  if(stage==54 && observed_save_write>=0)stage=9;
 }
