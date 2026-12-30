// Private cold reader only. Both Begin clicks use the ordinary load stages below.
// A unique bad filename keeps the staged donor and its recorded hash unchanged.
 static const bool late_retry=engine::development::Background() &&
     engine::development::Environment("EAW_FORK_LOAD_RETRY")=="late_player";
 static const bool player_retry=late_retry || (engine::development::Background() &&
     engine::development::Environment("EAW_FORK_LOAD_RETRY")=="player");
 static const bool load_retry=player_retry || (engine::development::Background() &&
     engine::development::Environment("EAW_FORK_LOAD_RETRY")=="1");
 if(load_retry && stage>=11 && stage<=17) {
  namespace fs=std::filesystem;
  if(!restore_existing || write_game || !load_game || ground_save || overwrite || tactical_restore ||
     std::strcmp(save_name,"ForkCampaignProbe") || saved_units.size()!=6 ||
     engine::development::Environment("EAW_FORK_QUICK_SLOT")=="1")
   throw std::runtime_error("Load retry requires an isolated opening campaign reader");
  static bool staged=false,retry=false;
  static int dialog_id=-1,bad_row=-1,bad_slot=-1,popup_id=-1;
  static bool waiting_for_popup=false;
  static unsigned before=0;
  static std::uint64_t boundary=0;
  static void *active=nullptr,*registry=nullptr,*owner=nullptr;
  static float before_credits=0;
  auto& load=engine::saves::Load_Dialog();
  const auto root=engine::development::Current().Root;
  const auto dir=root/"userdata"/"Save";
  const auto donor=dir/"ForkCampaignProbe.PetroglyphFoC64Save";
  const auto damaged=dir/"ForkIncomplete.PetroglyphFoC64Save";
  if(!staged && player_retry) {
   // The installed test harness stages both files before launch. Never
   // create, resize or replace a file in an installed profile here.
   const auto* local=_wgetenv(L"LOCALAPPDATA");
   const auto profile=local?fs::path(local):fs::path{};
   auto isolated=[](const fs::path& path) {
    return fs::is_regular_file(path) && fs::canonical(path)==path && fs::hard_link_count(path)==1;
   };
   if(stage!=11 || observed_save_load!=-1 || !engine::development::Current().Installed ||
      !profile.is_absolute() || !profile.filename().string().starts_with("check-") ||
      root!=profile/"EngineFork"/"FoC" || fs::canonical(dir)!=dir ||
      !isolated(donor) || !isolated(damaged) || fs::equivalent(damaged,donor) ||
      fs::file_size(donor)<=0x2028 || fs::file_size(damaged)!=fs::file_size(donor))
    throw std::runtime_error("Unsafe installed player retry inputs");
   for(const auto& item:fs::directory_iterator(dir))if(item.path()!=donor && item.path()!=damaged)
    throw std::runtime_error("Unexpected installed player retry slot");
   staged=true;
  }
  if(!staged) {
   if(stage!=11 || root.parent_path().filename()!="sessions" || fs::canonical(dir)!=dir ||
      !fs::is_regular_file(donor) || fs::canonical(donor)!=donor || fs::hard_link_count(donor)!=1 ||
      fs::file_size(donor)<=0x2028 || fs::exists(damaged) || observed_save_load!=-1)
    throw std::runtime_error("Unsafe manual load retry directory or initial state");
   for(const auto& item:fs::directory_iterator(dir))if(item.path()!=donor)
    throw std::runtime_error("Unexpected private save before manual retry");
   if(!CopyFileW(donor.c_str(),damaged.c_str(),TRUE) || fs::canonical(damaged)!=damaged ||
      fs::hard_link_count(damaged)!=1 || fs::equivalent(damaged,donor))
    throw std::runtime_error("Cannot create independent damaged save copy");
   fs::resize_file(damaged,fs::file_size(donor)-1);
   std::fprintf(stderr,"Fork retry copy: good=%llu short=%llu\n",
       static_cast<unsigned long long>(fs::file_size(donor)),static_cast<unsigned long long>(fs::file_size(damaged)));
   std::fflush(stderr);staged=true;
  }
  if(!retry) {save_title=L"ForkIncomplete";save_name="ForkIncomplete";}
  auto selected=[&] {
   if(!load.Active || !ready(load.Dialog) || !leaf::Back_Entry_Has_Id(gui,load.Dialog) ||
      load.Recordings || load.Confirmation || engine::ui::Deferred_Dialog().Active)
    throw std::runtime_error("Manual load list unavailable for retry");
   auto* list=reinterpret_cast<engine::ui::Listbox*>(control(load.Dialog,"IDC_SAVE_GAME_LIST"));
   if(list->Rows.size()!=2 || !list->Active || !list->SelectedEnabled || load_row<0 ||
      load_row>1 || list->Selected!=load_row || !list->Rows.First[load_row])
    throw std::runtime_error("Unexpected retry list selection");
   const int index=list->Rows.First[load_row]->Id;
   if(index<0 || index>1)throw std::runtime_error("Invalid retry metadata ID");
   game_stl::String basename;
   reimpl::original<void*(*)(void*,void*,int)>(0x140054c60)(&engine::saves::Metadata(),&basename,index);
   const bool match=std::strcmp(basename.c_str(),save_name)==0;
   game_stl::Tidy(&basename);
   if(!match)throw std::runtime_error("Retry row does not refer to the expected filename");
   return index;
  };
  if(stage==16 && renders>at_render+1) {
   const int slot=selected();
   control(load.Dialog,"IDC_LOAD_GAME_BUTTON");
   if(observed_save_load!=-1 || fs::file_size(damaged)+(player_retry?0:1)!=fs::file_size(donor))
    throw std::runtime_error("Unexpected retry result or save size before Begin");
   if(!retry) {
    dialog_id=load.Dialog;bad_row=load_row;bad_slot=slot;
    active=mode_now();
    owner=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());
    if(!active || !owner || *static_cast<void***>(active)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
     throw std::runtime_error("No running galaxy before retry");
    registry=Read<void*>(active,0x18);
    if(!registry)throw std::runtime_error("Missing live campaign object registry");
    before=Read<unsigned>(active,0x10);before_credits=Read<float>(owner,0x70);
    if(late_retry) {
     boundary=engine::timing::load_sequence;
     // The first load can destroy the complete campaign before returning.
     active=registry=owner=nullptr;
     std::fprintf(stderr,"Fork late begin: sequence=%llu\n",boundary);
    }
   } else if(late_retry) {
    if(!load.From_Menu || engine::timing::load_sequence!=boundary+1)
     throw std::runtime_error("Retry did not enter the menu load dialog");
   } else if(load.Dialog!=dialog_id || load_row==bad_row || slot==bad_slot)
    throw std::runtime_error("Retry did not choose the other file in the same dialog");
   std::fprintf(stderr,"Fork retry Begin: dialog=%d row=%d slot=%d name=%s frame=%u render=%u\n",
                load.Dialog,load_row,slot,save_name,mode_now()?Read<unsigned>(mode_now(),0x10):0u,renders);
   std::fflush(stderr);
  }
  if(stage==17 && !retry && load.Confirmation && engine::ui::Deferred_Dialog().Active)
   popup_id=engine::ui::Deferred_Dialog().Id;
  if(stage==17 && late_retry && observed_save_load>=0) {
   if(retry) {
    if(observed_save_load!=1 || engine::timing::load_sequence!=boundary+2)
     throw std::runtime_error("Expected one intact campaign restore after rejection");
    std::fprintf(stderr,"Fork late restored: sequence=%llu\n",engine::timing::load_sequence);
   } else {
    if(observed_save_load || load.Active || engine::timing::load_sequence!=boundary+1)
     throw std::runtime_error("Damaged player key failed outside destructive restore");
    const auto menu=engine::ui::Main_Menu_Dialog_Id();
    if(!engine::ui::Main_Menu_Active() || engine::ui::Deferred_Dialog().Active ||
       !Current().Input_Enabled || !ready(menu) || !leaf::Back_Entry_Has_Id(gui,menu)) return;
    if(engine::ui::Ingame_Options().Audio_Paused)
     throw std::runtime_error("Campaign rejection left menu sound paused");
    std::fprintf(stderr,"Fork late menu: sequence=%llu ready=1 audio_paused=0 render=%u\n",
                 engine::timing::load_sequence,renders);
    std::fflush(stderr);
    approach(menu,"IDC_LOAD_GAME_MAIN");
    retry=true;observed_save_load=-1;load_row=-1;at_render=renders;stage=12;return;
   }
  }
  if(stage==17 && !retry && observed_save_load>=0) {
   if(observed_save_load!=0 || !load.Active || load.Dialog!=dialog_id || mode_now()!=active ||
      Read<unsigned>(active,0x10)!=before || Read<void*>(active,0x18)!=registry ||
      leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>())!=owner || Read<float>(owner,0x70)!=before_credits)
    throw std::runtime_error("Incomplete manual load disturbed the live campaign or closed the list");
   if(engine::ui::Deferred_Dialog().Active || !ready(load.Dialog))return;
   // Cancel clears the deferred state before the fading popup leaves the stack.
   // Keep the original timeout and wait for the same gate as Handle_Load_Dialog_ACV.
   const bool top=leaf::Back_Entry_Has_Id(gui,load.Dialog);
   if(!waiting_for_popup || top) {
    std::fprintf(stderr,"Fork load stack: dialog=%d top=%u popup=%d popup_top=%u render=%u\n",
                 load.Dialog,unsigned(top),popup_id,
                 unsigned(popup_id>=0 && leaf::Back_Entry_Has_Id(gui,popup_id)),renders);
    std::fflush(stderr);
   }
   if(!top) {waiting_for_popup=true;return;}
   if(selected()!=bad_slot)throw std::runtime_error("Rejected slot selection changed");
   std::fprintf(stderr,"Fork retry rejected: dialog=%d frame=%u same_mode=1 same_registry=1 same_owner=1 same_credits=1 render=%u\n",
                load.Dialog,before,renders);
   std::fflush(stderr);
   retry=true;observed_save_load=-1;load_row=-1;at_render=renders;stage=13;return;
  }
 }
