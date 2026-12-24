// Included by campaign_commands.cpp. Only the private Equal Footing overlay
// uses these slots. Take snapshots at one render boundary with no intervening
// simulation, and never carry native pointers across Load_Save_Game_ACV.
namespace scale_campaign {
struct Settings {
    bool Reader;
    unsigned Frames;
    unsigned TargetCycle;
};

Settings Request() {
    const auto env=[](const char* key){return engine::development::Environment(key);};
    const auto role=env("EAW_FORK_SCALE_CHECKPOINT");
    const auto frames=env("EAW_FORK_SCALE_FRAMES");
    if(!engine::development::Background() || engine::development::Current().Installed || Base_Title() ||
       !Current().Windowed || Current().Active || (role!="write" && role!="load") ||
       env("EAW_FORK_CAMPAIGN")!="SANDBOX_EQUAL_FOOTING_EMPIRE" || env("EAW_FORK_CAMPAIGN_FRAMES")!="0" ||
       env("EAW_FORK_SCALE_TIMING")!="1" || env("EAW_FORK_STORY_UPDATES")!="1" ||
       env("EAW_FORK_SAVE_GAME")!="1" || (role=="load" ? env("EAW_FORK_LOAD_GAME")!="1" : !env("EAW_FORK_LOAD_GAME").empty()) ||
       frames.size()>5 || frames.find_first_not_of("0123456789")!=std::string::npos)
        throw std::runtime_error("Invalid hidden FoC scale checkpoint request");
    for(const char* key:{"EAW_FORK_MANUAL_CAMPAIGN","EAW_FORK_SAVE_DIALOG","EAW_FORK_SELECT_PLANETS",
                         "EAW_FORK_ARENA","EAW_FORK_TACTICAL_RESTORE","EAW_FORK_RESTORE_EXISTING",
                         "EAW_FORK_ORIGIN_CHECKPOINT","EAW_FORK_HEART_CHECKPOINT","EAW_FORK_BATTLE_AUTOSAVE"})
        if(!env(key).empty()) throw std::runtime_error("Mixed campaign checkpoint controls");
    const auto interval=frames.empty()?900ul:std::stoul(frames);
    if(interval<180 || interval>50000)throw std::runtime_error("Scale frames outside 180..50000");
    engine::ai::Travel_Weights().audit=env("EAW_FORK_SCALE_WEIGHT_AUDIT")=="1";
    const auto target=env("EAW_FORK_SCALE_AI_CYCLE");
    if(target.empty())return {role=="load",static_cast<unsigned>(interval),0};
    if(role!="load" || env("EAW_FORK_CAMPAIGN_END")!="1" || env("EAW_FORK_PLAN_INPUTS")!="1" ||
       target.size()>2 || target.find_first_not_of("0123456789")!=std::string::npos ||
       std::stoul(target)<5 || std::stoul(target)>35)
        throw std::runtime_error("Invalid expanded AI continuation");
    return {true,static_cast<unsigned>(interval),static_cast<unsigned>(std::stoul(target))};
}

void* Galaxy() {
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode || *engine::modes::Manager_Field<int,0x50>()!=1 ||
       *static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data() ||
       !Read<void*>(mode,0x18) || Current().Active || !Current().Windowed)
        throw std::runtime_error("Scale checkpoint lost hidden galactic mode");
    return mode;
}

std::filesystem::path Slot(const char* name,bool loading) {
    leaf::Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
    const auto* directory=engine::saves::Path_Text(engine::saves::Path_Kind::Directory);
    if(!directory || !directory->Size)throw std::runtime_error("No scale save directory");
    const auto root=engine::development::Current().Root/"userdata"/"Save";
    const auto path=std::filesystem::u8path(directory->c_str())/
        (std::string(name)+"."+engine::application::Startup().Save_Extension);
    if(path.parent_path()!=root || std::filesystem::weakly_canonical(path)!=path || path.u8string().size()>=272 ||
       path.filename()!=std::string(name)+".PetroglyphFoC64Save" ||
       (loading?!std::filesystem::is_regular_file(path):std::filesystem::exists(path)))
        throw std::runtime_error("Expected an isolated scale save slot");
    return path;
}

void Write(const char* name,unsigned frame,unsigned updates) {
    const auto path=Slot(name,false);
    game_stl::WString title{};
    title.Size=std::strlen(name);
    title.Capacity=7;
    if(title.Size>title.Capacity)throw std::runtime_error("Scale slot title exceeds inline storage");
    for(std::size_t i=0;i<=title.Size;++i)title.Buffer[i]=name[i];
    observed_save_write=-1;
    if(!leaf::Save_Game_ABH(&engine::saves::Metadata(),nullptr,&title) || observed_save_write!=1 ||
       !std::filesystem::is_regular_file(path) || std::filesystem::file_size(path)<0x2028 ||
       Read<unsigned>(Galaxy(),0x10)!=frame)
        throw std::runtime_error("Native scale save failed or advanced the simulation");
    std::fprintf(stderr,"Fork scale slot: name=%s bytes=%llu frame=%u update=%u\n",
        name,static_cast<unsigned long long>(std::filesystem::file_size(path)),frame,updates);
    std::fflush(stderr);
}

unsigned Snapshot(const char* phase,unsigned updates) {
    auto* mode=Galaxy();
    auto* local=leaf::Current_Pointer(players::Primary_Field<void>());
    auto* objects=Read<void*>(mode,0x18);
    if(!local || Read<int>(local,0x4c)!=1)throw std::runtime_error("Scale checkpoint lost Empire player");
    unsigned planets=0;
    for(int i=0,n=Read<int>(objects,0x68);i<n;++i) {
        auto* unit=leaf::Cached_List_Element_At_Entry(objects,i);
        if(unit && !(Read<unsigned char>(unit,0x3a0)&2) && Read<unsigned char>(unit,0x335)!=0xff)++planets;
    }
    if(planets!=275)throw std::runtime_error("Expected all 275 scale planets in the live registry");
    // The restored pathfinder may be lazy. Never run a query to warm it up.
    auto* graph=engine::modes::Peek_Galactic_Pathfinder();
    unsigned long long edges=0;
    if(graph && Read<unsigned char>(graph,0x12c)) {
        const auto nodes=Read<game_stl::Vector<void*>>(graph,0x40);
        if(nodes.size()!=planets)throw std::runtime_error("Scale graph disagrees with the registry");
        for(auto** node=nodes.First;node!=nodes.Last;++node) {
            if(!*node || !Read<void*>(*node,0))throw std::runtime_error("Missing scale planet node");
            const auto links=Read<game_stl::Vector<Graph_Edge>>(*node,8);
            for(auto* edge=links.First;edge!=links.Last;++edge)
                if(edge->Index>=planets)throw std::runtime_error("Invalid scale graph edge");
            edges+=links.size();
        }
    }
    const auto frame=Read<unsigned>(mode,0x10);
    std::fprintf(stderr,"Fork scale boundary: phase=%s player=%d cycle=%u previous=%u next=%u frame=%u credits=%.9g random=%u counter=%u nodes=%u edges=%llu update=%u\n",
        phase,Read<int>(local,0x4c),Read<unsigned>(mode,0x370),Read<unsigned>(mode,0x368),Read<unsigned>(mode,0x36c),
        frame,double(Read<float>(local,0x70)),engine::simulation::Random_State(),
        *engine::modes::Manager_Field<unsigned,0x80>(),planets,edges,updates);
    const auto& cache=engine::ai::Travel_Weights();
    std::fprintf(stderr,"Fork travel weights: phase=%s reused=%llu calculated=%llu verified=%llu\n",
        phase,cache.reused,cache.calculated,cache.verified);
    Trace_Assault_Galaxy(mode,(std::string("scale_")+phase).c_str());
    std::fflush(stderr);
    return frame;
}

// Sample native planet production queues without querying AI or changing the simulation.
// No pointers survive a render. One observation per 150 advancing frames plus each payment.
void Observe_AI(void* mode,unsigned updates) {
    static unsigned last_cycle=0,last_sample=0;
    const auto cycle=Read<unsigned>(mode,0x370),frame=Read<unsigned>(mode,0x10);
    if(cycle==last_cycle && frame<last_sample+150)return;
    if(cycle!=last_cycle) {
        std::fprintf(stderr,"Fork scale cycle: cycle=%u previous=%u next=%u frame=%u update=%u\n",
            cycle,Read<unsigned>(mode,0x368),Read<unsigned>(mode,0x36c),frame,updates);
        last_cycle=cycle;
    }
    last_sample=frame;
    auto* objects=Read<void*>(mode,0x18);
    unsigned planets=0,orders=0;
    for(int i=0,n=Read<int>(objects,0x68);i<n;++i) {
        auto* unit=leaf::Cached_List_Element_At_Entry(objects,i);
        if(!unit || (Read<unsigned char>(unit,0x3a0)&2) || Read<unsigned char>(unit,0x335)==0xff)continue;
        ++planets;
        auto* production=Read<char*>(unit,0xd0);
        if(!production)continue;
        auto* sets=reinterpret_cast<DynamicVectorClass<engine::production::Construction_Record*>*>(production+8);
        for(int column=0;column<2;++column) {
            const auto& list=sets[column];
            for(int j=0;j<list.ActiveCount;++j) {
                const auto* order=list.Vector[j];
                if(!order || !order->Type || order->Player==1)continue;
                ++orders;
                std::fprintf(stderr,"Fork scale order: player=%u planet=%u column=%d type=%u\n",
                    order->Player,Read<unsigned>(unit,0x50),column,Read<unsigned>(order->Type,0x11c));
            }
        }
    }
    std::fprintf(stderr,"Fork scale activity: cycle=%u frame=%u planets=%u orders=%u counter=%u update=%u\n",
        cycle,frame,planets,orders,*engine::modes::Manager_Field<unsigned,0x80>(),updates);
    std::fflush(stderr);
}

// Normal UI fast-forward retains every simulation step. FrameTiming_Should_Update
// throttles rendering, and the normal defense handler still services native dialogs.
bool Continue_AI(void* mode,unsigned updates,unsigned target) {
    static unsigned last_fast=0,last_save=0;
    const auto frame=Read<unsigned>(mode,0x10),cycle=Read<unsigned>(mode,0x370);
    if(!last_save)last_save=cycle;
    if(cycle>=target && frame>=Read<unsigned>(mode,0x368)+150)return false;
    if(cycle%5==0 && cycle>last_save && cycle<target && frame>=Read<unsigned>(mode,0x368)+150) {
        const auto name=std::string("Scale")+(cycle<10?"0":"")+std::to_string(cycle);
        Write(name.c_str(),frame,updates);
        last_save=cycle;
    }
    const auto* fast=engine::simulation::Synchronizer_Field<unsigned char,0xb0b5>();
    if(!*fast && updates>=last_fast+90) {
        engine::ui::Named_Callback_1403477d0(nullptr);
        std::fprintf(stderr,"Fork scale speed: fast=%u frame=%u update=%u\n",unsigned(*fast),frame,updates);
        std::fflush(stderr);
        last_fast=updates;
    }
    return true;
}
} // namespace scale_campaign

static void Probe_Scale_Checkpoint(unsigned updates,unsigned renders) {
    static const auto request=scale_campaign::Request();
    static bool restored=false,done=false;
    static unsigned start=0,last=0,progress=0;
    if(done || !updates)return;
    auto* mode=scale_campaign::Galaxy();
    const auto frame=Read<unsigned>(mode,0x10);
    if(frame!=last){last=frame;progress=updates;}
    if(updates-progress>1800)throw std::runtime_error("Scale campaign stopped advancing for 1800 updates");
    if(!story_map_resumed || engine::ui::Dialog_Input_Activity().Story_Summary)return;
    if(request.TargetCycle && restored)scale_campaign::Observe_AI(mode,updates);
    if(Handle_Production_Defense(updates,renders))return;
    if(request.Reader && !restored) {
        if(updates<120)return;
    } else if(!request.TargetCycle && (frame<start || frame-start<request.Frames))return;
    auto* registry=Read<void*>(mode,0x18);
    auto* gui=engine::ui::Primary_GUI_Field<void,0>();
    if(!gui || !Current().Input_Enabled || !engine::ui::Peek_Command_Bar() || engine::ui::Has_Dialogs(gui) ||
       *engine::modes::Manager_Field<int,0x2c>() || Read<int>(registry,0x478) || Read<int>(registry,0x490) ||
       Read<int>(registry,0x618)!=-1 || engine::ui::Dialog_Activity().Battle_Load ||
       engine::ui::Dialog_Activity().Battle_End || engine::modes::Pending_Campaign_Result())return;
    if(request.Reader && !restored) {
        scale_campaign::Slot("ScaleGC",true);
        observed_save_load=-1;
        if(!leaf::Load_Save_Game_ACV(&engine::saves::Metadata(),0,nullptr,"ScaleGC") || observed_save_load!=1)
            throw std::runtime_error("Native scale campaign load failed");
        start=scale_campaign::Snapshot("load",updates);
        scale_campaign::Write("ScaleL",start,updates);
        restored=true;
        engine::graphics::Request_Development_Stage_Capture();
        return;
    }
    if(request.TargetCycle && scale_campaign::Continue_AI(mode,updates,request.TargetCycle))return;
    const auto saved=scale_campaign::Snapshot(request.Reader?"resumed":"write",updates);
    scale_campaign::Write(request.Reader?"ScaleR":"ScaleGC",saved,updates);
    done=true;
    std::fprintf(stderr,"Fork scale checkpoint complete: action=%s frame=%u update=%u\n",
        request.Reader?"load":"write",saved,updates);
    std::fflush(stderr);
}
