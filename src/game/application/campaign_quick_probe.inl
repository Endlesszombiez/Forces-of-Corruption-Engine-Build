// Run only before the ordinary new-campaign save/load. Leave both its
// observations and its slot independent of the handler-level round trip.
 static const bool quick_slot=engine::development::Background() &&
     engine::development::Environment("EAW_FORK_QUICK_SLOT")=="1";
 static unsigned quick_phase=0;
 if(quick_slot && quick_phase<6) {
  namespace fs=std::filesystem;
  if(stage || overwrite || !write_game || !load_game || restore_existing || ground_save ||
     std::strcmp(save_name,"ForkCampaignProbe") || !engine::application::Startup().Save_Extension || std::strcmp(engine::application::Startup().Save_Extension,"PetroglyphFoC64Save"))
   throw std::runtime_error("Quick slot requires a fresh standalone FoC save/load");
  const auto root=engine::development::Current().Root;
  const auto dir=root/"userdata"/"Save";
  const auto slot=dir/"[QuickSave].PetroglyphFoC64Save";
  const auto original=root/"quick-original.save",damaged=root/"quick-truncated.save";
  static unsigned saved=0,failed_frame=0,restored=0,last=0,watch=0;
  static float credits=0;
  static std::vector<Saved_Unit> ships;
  auto* mode=mode_now();
  if(!mode || *static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
   throw std::runtime_error("Expected galaxy during quick slot check");
  auto* player=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());
  auto* registry=Read<void*>(mode,0x18);
  if(!player || !registry)throw std::runtime_error("Missing quick slot player or registry");
  const unsigned frame=Read<unsigned>(mode,0x10);
  auto& dialog=engine::ui::Deferred_Dialog();
  auto invoke=[&](int action) {
   auto* settings=player_profile::Field<void>(&PlayerProfileClass::KeySettings);
   int code=1;
   for(;code<256;++code)if(leaf::Find_Key_Binding_BZ(settings,code)==action)break;
   if(code==256 || code==VK_ESCAPE || !leaf::Handle_Game_Hotkey_ACV(code))
    throw std::runtime_error("Quick slot handler unavailable");
   return code;
  };
  auto observe=[&](bool capture) {
   auto* loaded=mode_now();
   auto* objects=loaded?Read<void*>(loaded,0x18):nullptr;
   if(!objects || *static_cast<void***>(loaded)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
    throw std::runtime_error("Quick slot lost the galaxy");
   auto ids=Drag_Probe_Units();
   std::sort(ids.begin(),ids.end());
   ids.erase(std::unique(ids.begin(),ids.end()),ids.end());
   if(ids.size()!=6 || (!capture && ships.size()!=ids.size()))throw std::runtime_error("Unexpected starter fleet");
   for(std::size_t i=0;i<ids.size();++i) {
    auto* unit=collision::Find_Object_By_Id(objects,ids[i]);
    auto* type=unit?Read<void*>(unit,0x298):nullptr;
    if(!type || planet_of(unit)==0x3fffff)throw std::runtime_error("Quick slot lost a docked ship");
    Saved_Unit row{ids[i],Read<unsigned>(type,0x11c),planet_of(unit),Read<int>(unit,0x58)};
    if(capture)ships.push_back(row);
    else if(row.Id!=ships[i].Id || row.Type!=ships[i].Type || row.Planet!=ships[i].Planet || row.Owner!=ships[i].Owner)
     throw std::runtime_error("Quick slot fleet mismatch");
   }
  };
  if(!quick_phase) {
   const auto* directory=engine::saves::Path_Text(engine::saves::Path_Kind::Directory);
   if(directory && directory->Size && fs::weakly_canonical(fs::u8path(directory->c_str()))!=dir)
    throw std::runtime_error("Quick save path differs from private directory");
   if(engine::ui::Has_Dialogs(gui) || dialog.Active)return;
   if(!engine::development::Within(dir,root) || root.parent_path().filename()!="sessions" ||
      fs::weakly_canonical(dir)!=dir || (fs::exists(dir) && !fs::is_empty(dir)) ||
      fs::exists(original) || fs::exists(damaged) || fs::exists(root/"quick-reloaded.save") || observed_save_load!=-1 || observed_save_write!=-1)
    throw std::runtime_error("Quick slot requires an isolated empty session directory");
   saved=last=frame;watch=renders;credits=Read<float>(player,0x70);
   observe(true);
   const int code=invoke(0x51);
   if(!dialog.Active || !fs::is_regular_file(slot) || fs::canonical(slot)!=slot ||
      fs::hard_link_count(slot)!=1 || fs::file_size(slot)<=0x2028)
    throw std::runtime_error("Quick save did not publish a private slot");
   std::fprintf(stderr,"Fork quick saved: key=%d frame=%u credits=%.2f units=6 update=%u render=%u\n",code,saved,credits,updates,renders);
   std::fflush(stderr);quick_phase=1;return;
  }
  if(renders-watch>300)throw std::runtime_error("Quick slot stalled");
  if(quick_phase==1 || quick_phase==2) {
   if(!dialog.Active || !ready(dialog.Id))return;
   if(dialog.Callback!=reinterpret_cast<std::uintptr_t>(&engine::saves::Quick_Save_Acknowledged))
    throw std::runtime_error("Unexpected quick save popup");
   if(quick_phase==1){approach(dialog.Id,"IDC_DIALOG_BOX_BUTTON_LEFT");quick_phase=2;return;}
   if(renders<=at_render+1)return;
   SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
   SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
   std::fprintf(stderr,"Fork quick OK clicked: update=%u render=%u\n",updates,renders);
   std::fflush(stderr);quick_phase=3;watch=renders;return;
  }
  if(dialog.Active || engine::ui::Has_Dialogs(gui))return;
  if(frame>last){last=frame;watch=renders;}
  if(quick_phase==5) {
   if(frame<restored+5)return;
   observe(false);
   if(!MoveFileW(slot.c_str(),(root/"quick-reloaded.save").c_str()))
    throw std::runtime_error("Cannot preserve verified quick save outside manual list");
   std::fprintf(stderr,"Fork quick resumed: frame=%u update=%u\n",frame,updates);
   std::fflush(stderr);quick_phase=6;return;
  }
  if(quick_phase==3) {
   if(frame<saved+20)return;
   // Only a session-created copy is shortened. Keep the actual published
   // file intact outside enumeration, even on an unexpected early exit.
   if(fs::canonical(slot)!=slot || fs::hard_link_count(slot)!=1 ||
      !MoveFileW(slot.c_str(),original.c_str()) || !CopyFileW(original.c_str(),slot.c_str(),TRUE))
    throw std::runtime_error("Cannot isolate quick save copy");
   fs::resize_file(slot,fs::file_size(original)-1);
   const auto before=Read<float>(player,0x70);
   const int code=invoke(0x52);
   if(observed_save_load!=0 || mode_now()!=mode || Read<void*>(mode,0x18)!=registry ||
      leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>())!=player ||
      Read<unsigned>(mode,0x10)!=frame || Read<float>(player,0x70)!=before)
    throw std::runtime_error("Truncated quick load changed the live campaign");
   observe(false);
   if(!MoveFileW(slot.c_str(),damaged.c_str()) || !CopyFileW(original.c_str(),slot.c_str(),TRUE))
    throw std::runtime_error("Cannot restore private quick save copy");
   std::fprintf(stderr,"Fork quick rejected: key=%d frame=%u mode_same=1 registry_same=1 player_same=1 units=6 update=%u\n",code,frame,updates);
   std::fflush(stderr);observed_save_load=-1;failed_frame=frame;quick_phase=4;return;
  }
  if(frame<failed_frame+5)return;
  const int code=invoke(0x52);
  if(observed_save_load!=1)throw std::runtime_error("Intact quick load failed");
  observe(false);
  restored=Read<unsigned>(mode_now(),0x10);
  auto* owner=leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>());
  if(!owner || Read<float>(owner,0x70)!=credits || restored<saved || restored>saved+5 || restored>=failed_frame)
   throw std::runtime_error("Quick slot failed to restore its original state");
  std::fprintf(stderr,"Fork quick restored: key=%d before=%u frame=%u credits=%.2f units=6 update=%u\n",
               code,frame,restored,credits,updates);
  std::fflush(stderr);observed_save_load=-1;watch=renders;last=restored;quick_phase=5;return;
 }
