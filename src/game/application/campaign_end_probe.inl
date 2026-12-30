// Included in campaign_commands.cpp to share the existing private battle input.
// Separate opt-in for the stock Origin continuation. Never replace the donor.
namespace {
void Check_Origin_Role(bool loading) {
    const auto env=[](const char* key){return engine::development::Environment(key);};
    if(!engine::development::Background() || Base_Title() || !Current().Windowed || Current().Active ||
       env("EAW_FORK_CAMPAIGN")!="SANDBOX_ORIGIN_EMPIRE" || env("EAW_FORK_CAMPAIGN_FRAMES")!="0" ||
       env("EAW_FORK_ORIGIN_CHECKPOINT")!=(loading?"load":"write") ||
       Captured_Continuation_Active()==loading || origin_post_verified==loading)
        throw std::runtime_error("Unexpected Origin checkpoint role");
    for(const char* key:{"EAW_FORK_MANUAL_CAMPAIGN","EAW_FORK_AUDIO_UPDATES","EAW_FORK_MOUSE_INPUT",
                         "EAW_FORK_CAMPAIGN_END","EAW_FORK_STORY_UPDATES","EAW_FORK_LOAD_GAME"})
        if(env(key)!="1") throw std::runtime_error("Incomplete Origin checkpoint role");
    for(const char* key:{"EAW_FORK_RESTORE_EXISTING","EAW_FORK_SAVE_DIALOG",
                         "EAW_FORK_POSTBATTLE_SAVE","EAW_FORK_POSTBATTLE_CONTINUE"})
        if(loading?!env(key).empty():env(key)!="1") throw std::runtime_error("Mixed Origin input");
    const bool deploying=Origin_Deployment_Mode();
    if(deploying ? (!loading || env("EAW_FORK_LAND_TACTICAL")!="1") : !env("EAW_FORK_LAND_TACTICAL").empty())
        throw std::runtime_error("Mixed Origin tactical continuation");
    for(const char* key:{"EAW_FORK_SAVE_GAME","EAW_FORK_HEART_CHECKPOINT","EAW_FORK_HEART_CYCLE",
                         "EAW_FORK_CAPTURED_CONTINUE","EAW_FORK_POSTBATTLE_TRAVEL","EAW_FORK_BATTLE_AUTOSAVE",
                         "EAW_FORK_TACTICAL_RESTORE","EAW_FORK_SPACE_TACTICAL",
                         "EAW_FORK_BOTHAWUI_LAND_CROSSING","EAW_FORK_BOTHAWUI_LAND_REPLAY","EAW_FORK_ESCORT_LEG"})
        if(!env(key).empty()) throw std::runtime_error("Conflicting Origin checkpoint probe");
}

bool Quiet_Campaign_Map(void* mode) {
    if(!mode || *static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data() ||
       *engine::modes::Manager_Field<int,0x50>()!=1 || !Current().Input_Enabled ||
       Current().Active || !Current().Windowed || !engine::ui::Peek_Command_Bar() ||
       engine::ui::Dialog_Input_Activity().Story_Summary || engine::ui::Menu_Dialogs().Campaign_Score ||
       engine::ui::Deferred_Dialog().Active || engine::ui::Dialog_Activity().Battle_End ||
       engine::ui::Dialog_Activity().Battle_Load || engine::ui::Space_Auto_Resolve().Active ||
       engine::ui::Land_Auto_Resolve().Active || *engine::modes::Manager_Field<int,0x2c>() ||
       engine::modes::Pending_Campaign_Result()) return false;
    auto* gui=engine::ui::Primary_GUI_Field<void,0>();
    auto* registry=Read<void*>(mode,0x18);
    auto* state=Read<engine::modes::Victory_State*>(mode,0x28);
    return gui && !engine::ui::Has_Dialogs(gui) && registry && !Read<int>(registry,0x478) &&
        !Read<int>(registry,0x490) && Read<int>(registry,0x618)==-1 && state && state->Owner==mode &&
        !state->Enabled && !state->State && !state->Field5c && !state->Awaiting.ActiveCount &&
        state->Id==-1 && !Read<unsigned char>(state,0x79);
}

bool Origin_Quiet(void* mode) {
    return story_map_resumed && Quiet_Campaign_Map(mode);
}

// One reader and one ordinary fleet drag. Stop at the decision unless deployment is enabled.
namespace origin_landing {
enum class Phase { Idle, Settle, Source, Held, Target, Released, Pending, Decision, Done };
struct Probe {
    Phase Step=Phase::Idle;
    unsigned Started=0, At=0, Frame=0, Render=0, Stable=0, Arrow=0;
    int Row=-1, Ground=-1;
    LPARAM Point=0;
    DWORD Tick=0;
    std::vector<unsigned> Order;
} probe;

void Require(bool ok,const char* why) { if(!ok) throw std::runtime_error(why); }

void Arm(void* mode,unsigned updates) {
    if(!Origin_Landing_Mode()) return;
    Require(probe.Step==Phase::Idle && mode && Read<unsigned>(mode,0x10)==8938 &&
            Read<unsigned>(mode,0x370)==7 && Read<unsigned>(mode,0x36c)==9450 &&
            *engine::modes::Manager_Field<unsigned,0x80>()==89307 &&
            engine::simulation::Random_State()==1754928954u,"Wrong Origin landing checkpoint");
    probe.Started=updates;
    probe.Step=Phase::Settle;
    std::fprintf(stderr,"Fork Origin landing armed: frame=8938 cycle=7 update=%u\n",updates);
    std::fflush(stderr);
}

// Verify both local orbits, including every transport the native group handler may examine.
// The stock surface has six defending groups and three buildings at this checkpoint.
void Inventory(void* registry,void* planet) {
    auto get=[&](unsigned id){return collision::Find_Object_By_Id(registry,id);};
    auto match=[&](void* unit,unsigned id,unsigned kind,int owner,void* parent) {
        Require(unit && get(id)==unit && Read<unsigned>(unit,0x50)==id && !(Read<unsigned>(unit,0x3a0)&2) &&
                Read<int>(unit,0x58)==owner && Read<void*>(unit,0x2b0)==parent && Read<void*>(unit,0x298) &&
                Read<unsigned>(Read<void*>(unit,0x298),0x11c)==kind,"Origin landing registry changed");
    };
    match(planet,3,3251769672u,6,nullptr);
    auto* data=Read<void*>(planet,0xb8);
    Require(data && Read<int>(data,0xd0)==2 && Read<int>(data,0xe8)==6 && Read<int>(data,0x160)==3,
            "Changed Origin landing collections");
    auto** orbit=Read<void**>(data,0xc8);
    auto** surface=Read<void**>(data,0xe0);
    auto** buildings=Read<void**>(data,0x158);
    Require(orbit && surface && buildings,"Missing Origin landing collection");
    struct Group { unsigned Id,Kind,Child; int Count; };
    auto family=[&](void* root,const Group& g,int owner,void* parent) {
        match(root,g.Id,g.Kind,owner,parent);
        if(!g.Count) return;
        auto* cargo=::gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(root));
        Require(cargo && cargo->Vector && cargo->Count()==g.Count,"Unexpected Origin landing cargo");
        for(int j=0;j<g.Count;++j) match((*cargo)[j],g.Id+1+j,g.Child,owner,root);
    };
    const Group defenders[]={{31,3090435141u,2373971473u,12},{44,3090435141u,1218454543u,9},
        {54,3090435141u,2276818401u,3},{89148,3009023440u,2063347311u,1},
        {89151,3009023440u,2063347311u,1},{89191,3090435141u,2276818401u,3}};
    for(int i=0;i<6;++i) family(surface[i],defenders[i],6,planet);
    match(buildings[0],30,470897644u,6,planet);
    match(buildings[1],89159,3955865057u,6,planet);
    match(buildings[2],89204,1797163017u,6,planet);
    const Group fleet[]={{72,2587288734u,0,0},{66,1478692033u,0,0},{778,944517184u,838619034u,1},
        {96,2381035564u,2319295724u,18},{115,2381035564u,2319295724u,18},
        {134,2381035564u,3459977416u,4},{139,2381035564u,3459977416u,4},
        {811,3867278199u,2334727958u,1},{813,3867278199u,1642577531u,1},{77,2381035564u,2319295724u,18}};
    for(int i=0;i<2;++i) {
        match(orbit[i],i?89110:780,3263814581u,1,planet);
        auto* pack=static_cast<GameObjectClass*>(orbit[i])->FleetData;
        Require(pack && pack->Saved_48==(i?1:2) && !pack->Saved_80 && !::gameobject::Fleet_Target(nullptr,orbit[i]) &&
                pack->Objects.Vector && pack->Objects.Count()==(i?1:9),"Origin landing fleet unavailable");
        for(int j=0;j<pack->Objects.Count();++j) family(pack->Objects[j],fleet[i?9:j],1,orbit[i]);
    }
}

bool Hit(void* bar,void* widget,LPARAM point) {
    if(!widget || leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))) return false;
    float pixel[]{float(LOWORD(point)),float(HIWORD(point))};
    if(pixel[0]<1 || pixel[1]<1 || pixel[0]>=1279 || pixel[1]>=719) return false;
    void* hit=nullptr;
    leaf::Select_Mouse_Widget_XP(bar,pixel,&hit);
    return hit==widget;
}
void Move(LPARAM point,WPARAM held) {
    SendMessageA(Current().Window,WM_MOUSEMOVE,held,point);
    leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
}

void Order(events::Event_Queue* queue) {
    Require(queue->Count>=1 && queue->Count<=2,"Origin landing emitted no order or extra events");
    auto* event=queue->First;
    const EventClass* previous=nullptr;
    for(int n=0;n<queue->Count;++n) {
        Require(event && event->Previous==previous,"Broken Origin landing event queue");
        std::fprintf(stderr,"Fork Origin landing event: index=%d type=%d player=%d\n",n,event->Type,event->PlayerID);
        Require(event->PlayerID==1,"Foreign Origin landing event");
        if(event->Type==9) {
            auto* order=static_cast<InvadeEventClass*>(event);
            const int count=order->Field_244;
            std::fprintf(stderr,"Fork Origin landing order: planet=%d notify=%u count=%d\n",
                         order->Mask_248,unsigned(order->Flag_24c),count);
            Require(probe.Order.empty() && count>0 && count<=127,"Invalid Origin landing event size");
            for(int j=0;j<count;++j) {
                probe.Order.push_back(order->Entries_48[j]);
                std::fprintf(stderr,"Fork Origin landing member: phase=issued index=%d id=%u\n",j,probe.Order.back());
            }
            Require(order->Mask_248==3 && order->Flag_24c==1,"Wrong Origin landing target");
        } else Require(event->Type==5,"Unexpected Origin landing event");
        previous=event;
        event=event->Next;
    }
    std::fflush(stderr);
    auto sorted=probe.Order;
    std::sort(sorted.begin(),sorted.end());
    Require(!event && previous==queue->Last && sorted==std::vector<unsigned>{77,96,115,134,139,778,813},
            "Origin invasion differs from reviewed seven-root group");
}

// The ordinary decision and loading-screen controls are two separate actions.
// No command is issued by the deployment observer after either Begin.
struct Deployment {
    unsigned Prompt=0, Hover=0, Render=0, FirstFrame=0, FirstUpdate=0, FirstRender=0;
    unsigned Source=0, Capture=0;
    DWORD Tick=0;
    bool Pressed=false, Observed=false, Verified=false, Ready=false;
} deployment;

void Reinforcement(void* mode,unsigned updates,unsigned renders,unsigned source) {
    if(engine::development::Environment("EAW_FORK_ORIGIN_REINFORCE")=="1")
        ::engine::application::Probe_Origin_Reinforcement(mode,updates,renders,source);
}

void Check_Target(void* registry) {
    Require(registry && Read<int>(registry,0x478)==0 && Read<int>(registry,0x490)==1,
            "Expected one Origin ground battle");
    auto* record=Read<void*>(registry,0x488);
    Require(record && Read<unsigned>(record,0)==3 && Read<int>(record,4)==1 && Read<int>(record,8)==6 &&
            Read<int>(record,0x20)==7 && probe.Order.size()==7,"Origin battle changed");
    const auto* ids=Read<unsigned*>(record,0x18);
    Require(ids && std::equal(probe.Order.begin(),probe.Order.end(),ids),"Origin deployment order changed");
    auto* planet=collision::Find_Object_By_Id(registry,3);
    Require(planet && Read<int>(planet,0x58)==6,"Origin deployment target changed owner");
}

unsigned Deployed_Source(void* galaxy) {
    auto* registry=Read<void*>(galaxy,0x18);
    Check_Target(registry);
    auto* planet=collision::Find_Object_By_Id(registry,3);
    auto* data=Read<void*>(planet,0xb8);
    Require(data && Read<int>(data,0xe8)==7 && Read<int>(data,0x160)==3,"Unexpected Origin surface size");
    auto** surface=Read<void**>(data,0xe0);
    Require(surface!=nullptr,"Missing Origin surface");
    unsigned source=0;
    for(unsigned id:{778u,96u,115u,134u,139u,811u,813u,77u}) {
        auto* unit=collision::Find_Object_By_Id(registry,id);
        Require(unit && Read<int>(unit,0x58)==1 && !(Read<unsigned>(unit,0x3a0)&2),"Lost Origin transport");
        auto* parent=Read<void*>(unit,0x2b0);
        const bool landed=parent==planet;
        Require(std::count(surface,surface+7,unit)==int(landed),"Origin surface and transport parent disagree");
        if(!landed) {
            Require(parent && parent==collision::Find_Object_By_Id(registry,id==77?89110:780),
                    "Unexpected Origin reserve movement");
            continue;
        }
        Require(!source && (id==77 || id==96 || id==115 || id==134 || id==139) &&
                std::find(probe.Order.begin(),probe.Order.end(),id)!=probe.Order.end(),"Unexpected Origin deployment");
        source=id;
        auto* cargo=::gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(unit));
        const bool infantry=id==77 || id==96 || id==115;
        Require(cargo && cargo->Vector && cargo->Count()==(infantry?18:4),"Missing Origin deployed passengers");
        for(int j=0;j<cargo->Count();++j) {
            auto* passenger=(*cargo)[j];
            Require(passenger && collision::Find_Object_By_Id(registry,id+1+j)==passenger &&
                    Read<void*>(passenger,0x2b0)==unit && Read<int>(passenger,0x58)==1 &&
                    !(Read<unsigned>(passenger,0x3a0)&2) && Read<void*>(passenger,0x298) &&
                    Read<unsigned>(Read<void*>(passenger,0x298),0x11c)==(infantry?2319295724u:3459977416u),
                    "Wrong Origin deployed passenger");
        }
    }
    Require(source!=0,"Origin deployment missing");
    return source;
}

void Land_Roster(void* mode,unsigned source,unsigned updates) {
    auto* registry=Read<void*>(mode,0x18);
    const bool infantry=source==77 || source==96 || source==115;
    Require(registry && leaf::Current_Pointer_Field_4C(players::Primary_Field<void>())==1 &&
            engine::ui::Peek_Command_Bar() && Current().Input_Enabled,"Origin land controls unavailable");
    std::vector<unsigned> teams,members,parents;
    unsigned beacon=0;
    for(int i=0,n=Read<int>(registry,0x68);i<n;++i) {
        auto* unit=leaf::Cached_List_Element_At_Entry(registry,i);
        if(!unit || (Read<unsigned>(unit,0x3a0)&2) || Read<int>(unit,0x58)!=1) continue;
        const auto id=Read<unsigned>(unit,0x50), origin=Read<unsigned>(unit,0x54);
        auto* type=Read<void*>(unit,0x298);
        auto* parent=Read<void*>(unit,0x2b0);
        const auto parent_id=parent?Read<unsigned>(parent,0x50):0x3fffffu;
        Require(type && collision::Find_Object_By_Id(registry,id)==unit,"Unresolved Origin land unit");
        const auto kind=Read<unsigned>(type,0x11c);
        std::fprintf(stderr,"Fork Origin deploy member: id=%u owner=1 crc=%u parent=%u source=%u update=%u\n",
                     id,kind,parent_id,origin,updates);
        if(kind==626418869u) {
            Require(!beacon && !parent,"Unrecognized Origin landing zone");
            beacon=id;
        } else if(kind==1957285234u) {
            Require(infantry && !parent && origin==0x3fffff,"Unrecognized Origin infantry team");
            teams.push_back(id);
        } else if(kind==2319295724u || kind==3459977416u) {
            Require(origin==source && (kind==2319295724u)==infantry &&
                    (infantry?(parent && collision::Find_Object_By_Id(registry,parent_id)==parent):!parent),
                    "Origin tactical company differs from the deployed transport");
            members.push_back(id);
            if(parent) parents.push_back(parent_id);
        } else Require(std::find(probe.Order.begin(),probe.Order.end(),origin)==probe.Order.end(),
                       "Unexpected second Origin company");
    }
    std::fflush(stderr);
    std::sort(members.begin(),members.end());
    Require(beacon && members.size()==(infantry?18u:4u) && teams.size()==(infantry?2u:0u) &&
            std::adjacent_find(members.begin(),members.end())==members.end(),"Origin deployment incomplete");
    if(infantry) Require(teams[0]!=teams[1] && std::count(parents.begin(),parents.end(),teams[0])==9 &&
                         std::count(parents.begin(),parents.end(),teams[1])==9,"Origin team membership changed");
    std::fprintf(stderr,"Fork Origin deploy roster: planet=3 source=%u members=%u teams=%u beacon=%u update=%u\n",
                 source,unsigned(members.size()),unsigned(teams.size()),beacon,updates);
    std::fflush(stderr);
}

void Require_Capture(unsigned frame,bool tactical) {
    auto path=engine::development::Current().Root/
        (std::string(tactical?"land-tactical-frame-":"campaign-frame-")+std::to_string(frame)+".bmp");
    Require(frame && engine::graphics::Completed_Render_Frames()>=frame &&
            std::filesystem::is_regular_file(path) && std::filesystem::file_size(path)==54u+1280u*720u*4u,
            "Missing Origin deployment backbuffer");
}

void Deploy(void* mode,unsigned updates,unsigned renders) {
    auto& d=deployment;
    RECT client{};
    Require(Current().Windowed && !Current().Active && engine::development::Background() &&
            GetClientRect(Current().Window,&client) && client.right==1280 && client.bottom==720 &&
            captured_continuation && !origin_post_verified && !engine::modes::Pending_Campaign_Result() &&
            !engine::ui::Menu_Dialogs().Campaign_Score && !engine::ui::Dialog_Activity().Battle_End &&
            !engine::ui::Space_Auto_Resolve().Active && !engine::ui::Land_Auto_Resolve().Active,
            "Interrupted Origin deployment");
    if(!d.Pressed) {
        Require(mode && *static_cast<void***>(mode)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data() &&
                !tactical_begin_requested && !tactical_button_held && Current().Input_Enabled &&
                !engine::ui::Dialog_Activity().Battle_Load && updates-probe.At<300,"Origin Begin unavailable");
        Check_Target(Read<void*>(mode,0x18));
        auto* bar=engine::ui::Peek_Command_Bar();
        auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
        Require(bar && Hit(bar,widget,probe.Point),"Lost Origin Begin hit");
        if(!d.Hover) {
            Require_Capture(d.Prompt,false);
            Move(probe.Point,0);
            d.Hover=updates;d.Render=renders;d.Tick=GetTickCount();
            std::fprintf(stderr,"Fork Origin deploy hover: planet=3 widget=565 prompt=%u x=%u y=%u update=%u render=%u\n",
                         d.Prompt,unsigned(LOWORD(probe.Point)),unsigned(HIWORD(probe.Point)),updates,renders);
            std::fflush(stderr);
            return;
        }
        if(updates<=d.Hover || renders<=d.Render+1 || GetTickCount()-d.Tick<100) return;
        tactical_target=3;tactical_campaign=mode;tactical_requested_at=updates;
        tactical_begin_requested=tactical_button_held=true;
        tactical_point=probe.Point;tactical_down_render=renders;tactical_down_tick=GetTickCount();
        d.Pressed=true;
        std::fprintf(stderr,"Fork land tactical begin input issued: planet=3 widget=565 native_picker=1 update=%u\n",updates);
        std::fflush(stderr);
        SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,tactical_point);
        return;
    }
    Require(tactical_begin_requested && tactical_target==3 && (d.Ready || updates-tactical_requested_at<1200),
            "Origin deployment exceeded its observation window");
    // Reuse the native UI release, loading dialog Begin and tactical simulation monitor.
    Require(Observe_Fork_Tactical("RenderReturned",updates,renders),"Origin tactical observer did not run");
    mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode || *static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data()) {
        Require(!d.Observed,"Origin campaign returned before deployment");
        return;
    }
    const auto frame=Read<unsigned>(mode,0x10);
    if(!d.Observed) {
        d.Observed=true;d.FirstFrame=frame;d.FirstUpdate=updates;d.FirstRender=renders;
    }
    if(engine::ui::Dialog_Activity().Battle_Load || frame<=d.FirstFrame) return;
    auto** modes=*engine::modes::Manager_Field<void**,0x48>();
    Require(modes && *engine::modes::Manager_Field<int,0x50>()==2 && modes[0]==mode &&
            modes[1] && modes[1]==tactical_campaign &&
            *static_cast<void***>(modes[1])==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data() &&
            !tactical_button_held,"Missing Origin campaign beneath LandMode");
    if(!d.Source) {
        d.Source=Deployed_Source(modes[1]);
        std::fprintf(stderr,"Fork Origin deploy first: planet=3 source=%u queue=7 suspended=1 frame=%u update=%u render=%u\n",
                     d.Source,frame,updates,renders);
        std::fflush(stderr);
    }
    if(!d.Verified) {
        if(frame<d.FirstFrame+120 || updates<d.FirstUpdate+120 || renders<d.FirstRender+120) return;
        Require(Deployed_Source(modes[1])==d.Source,"Origin first company changed");
        Land_Roster(mode,d.Source,updates);
        d.Verified=true;d.Render=renders;
        // Observe_Land_Battle requested its completion capture on this render.
        d.Capture=engine::graphics::Completed_Render_Frames()+1;
        return;
    }
    if(!d.Ready) {
        if(renders<=d.Render+1 || frame<d.FirstFrame+130) return;
        Require_Capture(d.Capture,true);
        d.Ready=true;
        std::fprintf(stderr,"Fork Origin deploy ready: planet=3 source=%u capture=%u frame=%u update=%u render=%u\n",
                     d.Source,d.Capture,frame,updates,renders);
        std::fflush(stderr);
        return;
    }
    Reinforcement(mode,updates,renders,d.Source);
}

void Advance(void* mode,unsigned updates,unsigned renders) {
    auto& p=probe;
    if(p.Step==Phase::Done) {
        if(Origin_Deployment_Mode()) Deploy(mode,updates,renders);
        return;
    }
    Require(captured_continuation && !origin_post_verified && !Current().Active && Current().Windowed &&
            engine::development::Background() && mode &&
            *static_cast<void***>(mode)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data() &&
            !engine::modes::Pending_Campaign_Result() && !engine::ui::Menu_Dialogs().Campaign_Score &&
            !engine::ui::Dialog_Activity().Battle_Load && !engine::ui::Dialog_Activity().Battle_End &&
            !engine::ui::Space_Auto_Resolve().Active && !engine::ui::Land_Auto_Resolve().Active &&
            updates>=p.Started && updates-p.Started<900,"Interrupted Origin landing");
    auto* registry=Read<void*>(mode,0x18);
    auto* bar=engine::ui::Peek_Command_Bar();
    auto* player=leaf::Current_Pointer(players::Primary_Field<void>());
    const unsigned frame=Read<unsigned>(mode,0x10);
    Require(registry && !Read<int>(registry,0x478) && player && Read<int>(player,0x4c)==1 &&
            Read<int*>(player,0x370) && Read<int*>(player,0x370)[6]==1 && frame>=8938 && frame<9450,
            "Lost Origin landing player, time or orbit");
    const int land=Read<int>(registry,0x490);
    auto trace=[&](Phase next,const char* phase) {
        p.Step=next;p.At=updates;p.Frame=frame;p.Render=renders;
        std::fprintf(stderr,"Fork Origin landing: phase=%s frame=%u update=%u render=%u x=%u y=%u\n",
                     phase,frame,updates,renders,unsigned(LOWORD(p.Point)),unsigned(HIWORD(p.Point)));
        std::fflush(stderr);
    };
    if(p.Step>=Phase::Released) {
        if(!land && p.Step==Phase::Released) return;
        auto* record=Read<void*>(registry,0x488);
        Require(land==1 && record,"Origin invasion queue changed");
        const auto* ids=Read<unsigned*>(record,0x18);
        const int count=Read<int>(record,0x20);
        Require(ids && count>0 && count<=127,"Invalid Origin pending list");
        if(p.Step==Phase::Released) {
            std::fprintf(stderr,"Fork Origin landing queued: planet=%u attacker=%d defender=%d count=%d\n",
                         Read<unsigned>(record,0),Read<int>(record,4),Read<int>(record,8),count);
            for(int j=0;j<count;++j)
                std::fprintf(stderr,"Fork Origin landing member: phase=pending index=%d id=%u\n",j,ids[j]);
            std::fflush(stderr);
            trace(Phase::Pending,"pending");
        }
        Require(Read<unsigned>(record,0)==3 && Read<int>(record,4)==1 && Read<int>(record,8)==6 &&
                count==int(p.Order.size()) && std::equal(p.Order.begin(),p.Order.end(),ids),
                "Origin pending invasion differs from issued order");
        auto* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x235));
        auto* planet=collision::Find_Object_By_Id(registry,3);
        Require(planet && Read<int>(planet,0x58)==6,"Origin target changed before decision");
        if(!bar || !Read<void*>(bar,0xfc0) || !widget ||
           leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))) {
            Require(p.Step!=Phase::Decision,"Origin decision disappeared");p.Stable=0;return;
        }
        float world[4]{},x=0,y=0;
        (*reinterpret_cast<void*(***)(void*,void*)>(widget))[10](widget,world);
        if(!leaf::Project_World_Point_BW(Read<void*>(bar,0xfc0),world,&x,&y,nullptr) ||
           !(x>0 && y>0 && x<1 && y<1)) {
            Require(p.Step!=Phase::Decision,"Origin decision no longer visible");p.Stable=0;return;
        }
        const auto point=MAKELPARAM(int(x*1280),int(y*720));
        const bool hit=Hit(bar,widget,point);
        if(!hit || p.Point!=point || !p.Stable) {
            Require(p.Step!=Phase::Decision,"Origin decision lost its hit");
            p.Point=point;p.Stable=hit?renders:0;p.Tick=GetTickCount();return;
        }
        if(p.Step==Phase::Pending && renders>=p.Stable+2 && GetTickCount()-p.Tick>=100) {
            std::fprintf(stderr,"Fork Origin landing ready: planet=3 widget=565 native_picker=1 begin_pressed=0\n");
            trace(Phase::Decision,"decision");
            if(Origin_Deployment_Mode()) deployment.Prompt=engine::graphics::Completed_Render_Frames()+1;
            engine::graphics::Request_Development_Stage_Capture();
        } else if(p.Step==Phase::Decision && renders>p.Render+1) trace(Phase::Done,"complete");
        return;
    }
    Require(!land && !Read<int>(registry,0x478),"Conflicting encounter before Origin drop");
    if(p.Step==Phase::Settle && frame<8998) return;
    RECT client{};
    Require(Origin_Quiet(mode) && bar && Read<int>(bar,0x211c)==1 && Read<void*>(bar,0xfc0) &&
            !Read<void*>(bar,0x28e0) && !Read<void*>(bar,0x2908) && !Read<void*>(bar,0x2930) &&
            GetClientRect(Current().Window,&client) && client.right==1280 && client.bottom==720,
            "Restored Origin galaxy not interactive");
    if(renders<=p.Render+2 || updates<=p.At || frame<=p.Frame) return;
    auto* planet=collision::Find_Object_By_Id(registry,3);
    Inventory(registry,planet);
    auto* rows=Read<Planet_Record*>(bar,0xde0);
    Require(rows && Read<int>(bar,0xde8)==21,"Unexpected Origin command bar");
    int row=0;
    while(row<21 && rows[row].Object!=planet) ++row;
    Require(row<21 && (p.Row<0 || p.Row==row),"Missing Origin landing row");
    auto* source=Read<void*>(&rows[row],0x30);
    auto valid=[&](void* widget,int kind) {
        return widget && Read<int>(widget,0xa8)==kind &&
            leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0)==unsigned(row);
    };
    if(p.Step==Phase::Settle) {
        auto* camera=Read<void*>(mode,0x90);
        Require(camera,"Missing Origin camera");
        // The projection returns viewport membership. Its coordinates also
        // tell us which normal arrow to hold when Bothawui starts offscreen.
        float x=0,y=0;
        const bool visible=leaf::Project_World_Point_BW(camera,static_cast<char*>(planet)+0x78,&x,&y,nullptr);
        if(!std::isfinite(x) || !std::isfinite(y) || frame>=9300) {
            if(p.Arrow) SendMessageA(Current().Window,WM_KEYUP,p.Arrow,0xc0000001);
            throw std::runtime_error("Origin landing camera did not settle");
        }
        const unsigned key=y*720<125?VK_UP:y*720>445?VK_DOWN:x*1280<310?VK_LEFT:x*1280>1135?VK_RIGHT:0;
        if(key!=p.Arrow) {
            std::fprintf(stderr,"Fork landing camera: x=%.6f y=%.6f visible=%u key=%u update=%u\n",
                         double(x),double(y),unsigned(visible),key,updates);
            std::fflush(stderr);
            if(p.Arrow) SendMessageA(Current().Window,WM_KEYUP,p.Arrow,0xc0000001);
            p.Arrow=key;p.Stable=0;
            if(key) {
                auto binding=leaf::Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),key);
                Require(binding>=0x45 && binding<=0x48,"Origin landing camera lacks normal arrow binding");
            }
        }
        if(key) {
            if(updates!=p.At) SendMessageA(Current().Window,WM_KEYDOWN,key,1);
            p.At=updates;
            return;
        }
        Require(visible,"Origin landing target remains offscreen");
        if(!p.Stable) p.Stable=updates;
        if(updates<p.Stable+6) return;
    }
    Require(Read<void*>(&rows[row],0x18)==collision::Find_Object_By_Id(registry,780) &&
            Read<void*>(&rows[row],0x10)==collision::Find_Object_By_Id(registry,89110) &&
            valid(source,0x1f2) && leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(source),1)==2,
            "Origin side slots changed");
    if(p.Step==Phase::Settle) {
        float pixel[2]{};
        Require(!Read<void*>(bar,0x2160) && Pick_Galactic_Widget(bar,source,pixel),"No pickable Origin fleet");
        p.Point=MAKELPARAM(int(pixel[0]),int(pixel[1]));p.Row=row;
        Require(Hit(bar,source,p.Point),"Origin fleet pixel mismatch");
        Move(p.Point,0);
        std::fprintf(stderr,"Fork Origin landing source: planet=3 row=%d slot=2 fleet=780 other=89110 transports=8 cargo=65 surface=6 buildings=3\n",row);
        trace(Phase::Source,"source");
        engine::graphics::Request_Development_Stage_Capture();
        return;
    }
    if(p.Step==Phase::Source) {
        Require(!Read<void*>(bar,0x2160) && Hit(bar,source,p.Point) && LOWORD(p.Point)<1259 && HIWORD(p.Point)<699,
                "Lost Origin fleet hover");
        SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,p.Point);
        Require(Read<void*>(bar,0x2160)==source,"Origin fleet press selected another widget");
        Move(MAKELPARAM(LOWORD(p.Point)+20,HIWORD(p.Point)+20),MK_LBUTTON);
        trace(Phase::Held,"held");return;
    }
    Require(Read<void*>(bar,0x2160)==source,"Origin drag lost source");
    if(p.Step==Phase::Held) {
        for(int j=0;j<19;++j) {
            auto* widget=Read<void*>(&rows[row],0xe8+j*8);
            float pixel[2]{};
            if(!valid(widget,0x202) || !Pick_Galactic_Widget(bar,widget,pixel)) continue;
            const auto point=MAKELPARAM(int(pixel[0]),int(pixel[1]));
            if(!Hit(bar,widget,point)) continue;
            p.Ground=j;p.Point=point;Move(point,MK_LBUTTON);
            std::fprintf(stderr,"Fork Origin landing target: planet=3 row=%d index=%d\n",row,j);
            trace(Phase::Target,"target");
            engine::graphics::Request_Development_Stage_Capture();
            return;
        }
        Require(renders-p.Render<150,"No pickable Origin ground target");return;
    }
    auto* target=Read<void*>(&rows[row],0xe8+p.Ground*8);
    Require(p.Step==Phase::Target && valid(target,0x202) && Read<void*>(bar,0x21a0)==target &&
            Hit(bar,target,p.Point),"Wrong Origin drop target");
    auto* queue=events::Outgoing_Field<events::Event_Queue>();
    Require(queue && !queue->Count && !queue->First && !queue->Last,"Prior Origin events at release");
    SendMessageA(Current().Window,WM_LBUTTONUP,0,p.Point);
    Order(queue);
    p.Stable=0;
    trace(Phase::Released,"released");
}
} // namespace origin_landing

void Transfer_Origin_Checkpoint(unsigned updates,bool loading,unsigned processed) {
    Check_Origin_Role(loading);
    auto& metadata=engine::saves::Metadata();
    leaf::Enumerate_Save_Metadata_XQ(&metadata);
    const auto* directory=engine::saves::Path_Text(engine::saves::Path_Kind::Directory);
    if(!directory || !directory->Size) throw std::runtime_error("Missing Origin save directory");
    const auto root=engine::development::Current().Root/"userdata"/"Save";
    const auto path=std::filesystem::u8path(directory->c_str())/
        (std::string("ForkOGC.")+engine::application::Startup().Save_Extension);
    if(path.filename()!="ForkOGC.PetroglyphFoC64Save" || path.u8string().size()>=272 ||
       !engine::development::Within(path,root) || path.parent_path()!=root ||
       std::filesystem::weakly_canonical(path)!=path ||
       (loading?!std::filesystem::is_regular_file(path):std::filesystem::exists(path)))
        throw std::runtime_error("Expected an isolated Origin checkpoint slot");
    if(!Origin_Quiet(*engine::modes::Manager_Field<void*,0x38>()))
        throw std::runtime_error("Origin checkpoint lost interactive galaxy");
    if(loading) {
        observed_save_load=-1;
        if(!leaf::Load_Save_Game_ACV(&metadata,0,nullptr,"ForkOGC") || observed_save_load!=1)
            throw std::runtime_error("Native Origin checkpoint load failed");
    }
    // The bootstrap mode was destroyed by a load. Resolve every handle now.
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    auto* local=leaf::Current_Pointer(players::Primary_Field<void>());
    if(!mode || *static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data() ||
       !local || Read<int>(local,0x4c)!=1 || *engine::modes::Manager_Field<int,0x50>()!=1)
        throw std::runtime_error("Origin checkpoint changed mode or player");
    const auto cycle=Read<unsigned>(mode,0x370), frame=Read<unsigned>(mode,0x10);
    const auto previous=Read<unsigned>(mode,0x368), due=Read<unsigned>(mode,0x36c);
    if(cycle<6 || cycle>10 || frame<previous || frame-previous<90 || due<=frame || due-frame<=120)
        throw std::runtime_error("Origin checkpoint outside fiscal boundary");
    std::fprintf(stderr,"Fork Origin boundary: action=%s player=1 cycle=%u previous=%u next=%u frame=%u credits=%.9g random=%u counter=%u processed=%u update=%u\n",
        loading?"load":"write",cycle,previous,due,frame,double(Read<float>(local,0x70)),
        engine::simulation::Random_State(),*engine::modes::Manager_Field<unsigned,0x80>(),processed,updates);
    std::fflush(stderr);
    Trace_Assault_Galaxy(mode,loading?"origin_loaded":"origin_saved");
    if(!loading) {
        // SAVE_GAME stays absent. The initial postbattle reader must remain read-only.
        game_stl::WString title{};
        title.Capacity=7;title.Size=7;
        std::memcpy(title.Buffer,L"ForkOGC",8*sizeof(wchar_t));
        if(std::filesystem::exists(path) || !leaf::Save_Game_ABH(&metadata,nullptr,&title))
            throw std::runtime_error("Native Origin checkpoint write failed");
    }
    if(!std::filesystem::is_regular_file(path) || std::filesystem::file_size(path)<0x2028)
        throw std::runtime_error("Missing native Origin checkpoint");
    std::fprintf(stderr,"Fork Origin checkpoint: action=%s native_result=1 bytes=%llu update=%u\n",
        loading?"load":"write",static_cast<unsigned long long>(std::filesystem::file_size(path)),updates);
    std::fflush(stderr);
}
}

static void Load_Origin_Checkpoint(unsigned updates) {
    if(updates<300 || !Origin_Quiet(*engine::modes::Manager_Field<void*,0x38>())) return;
    Transfer_Origin_Checkpoint(updates,true,0);
    captured_continuation=true; // subsequent renders use the ordinary campaign observer
    if(Origin_Landing_Mode())
        origin_landing::Arm(*engine::modes::Manager_Field<void*,0x38>(),updates);
}

void Probe_Campaign_End(unsigned updates, unsigned renders) {
    if(origin_landing::probe.Step!=origin_landing::Phase::Idle) {
        origin_landing::Advance(*engine::modes::Manager_Field<void*,0x38>(),updates,renders);
        return;
    }
    static unsigned stage=0, at=0, last_cycle=~0u, last_fast=0, last_advance=0, last_frame=0;
    static int score_id=-1;
    static LPARAM point=0;
    auto* gui=engine::ui::Primary_GUI_Field<void,0>();
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    auto ready=[&](int id) -> engine::ui::Dialog* {
        if (id<0) return nullptr;
        auto* dialog=static_cast<engine::ui::Dialog*>(engine::ui::Find_Visible_Dialog_By_Id(gui,id));
        return dialog && dialog->Fade==1.f && dialog->Enabled && !dialog->Closed ? dialog : nullptr;
    };

    // Presenting the score clears the galaxy and the players. Never drive the
    // campaign or read its objects again once the score has appeared.
    if (stage || engine::ui::Menu_Dialogs().Campaign_Score) {
        if (stage==4) return;
        static unsigned begin=renders, skip_at=renders, skips=0;
        // A skippable ending (including looping credits) can own input after
        // the galaxy is gone. Use the normal key handler, retaining its checks.
        if (!stage && *engine::video::Field<void*,0x140b30690>()) {
            if (renders>=skip_at+180 && skips<6) {
                std::fprintf(stderr,"Fork ending skip: render=%u\n",renders);
                std::fflush(stderr);
                SendMessageA(Current().Window,WM_KEYDOWN,VK_ESCAPE,1);
                SendMessageA(Current().Window,WM_KEYUP,VK_ESCAPE,0xc0000001);
                skip_at=renders;
                ++skips;
            }
            return;
        }
        if (stage>=3) {
            // An enabled control on the first black transition frame does not
            // prove the menu accepts input. Open Single Player, then return.
            if (renders>begin+1800) throw std::runtime_error("Unresponsive menu after campaign result");
            if (!Current().Input_Enabled || engine::ui::Menu_Dialogs().Campaign_Score ||
                engine::ui::Find_Visible_Dialog_By_Id(gui,score_id)) return;
            auto& single=engine::ui::Single_Player();
            const bool back=stage==5;
            if (back ? (!single.Active || engine::ui::Main_Menu_Active())
                     : (single.Active || !engine::ui::Main_Menu_Active())) return;
            const int id=back ? single.Dialog : engine::ui::Main_Menu_Dialog_Id();
            auto* dialog=ready(id);
            if (!dialog || renders<at+90) return;
            const std::string name=back ? "IDC_BACK_BUTTON_MAIN" : "IDC_MAIN_MENU_SINGLE_PLAYER_GAMES";
            auto* button=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,id,&name));
            if (!button || !button->Active || !button->Enabled) return;
            if (stage==6) {
                engine::graphics::Request_Development_Stage_Capture();
                std::fprintf(stderr,"Fork ending menu: dialog=%d render=%u\n",id,renders);
                std::fflush(stderr);
                stage=4;
                return;
            }
            RECT client{};
            GetClientRect(Current().Window,&client);
            const float x=(dialog->X+button->Geometry[0]+button->Geometry[2]*.5f)*client.right;
            const float y=(dialog->Y+button->Geometry[1]+button->Geometry[3]*.5f)*client.bottom;
            if (!(x>=1 && x<client.right-1 && y>=1 && y<client.bottom-1))
                throw std::runtime_error("Post-campaign control outside client");
            const auto where=MAKELPARAM(static_cast<short>(x),static_cast<short>(y));
            SendMessageA(Current().Window,WM_MOUSEMOVE,0,where);
            leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(where));
            if (back) {
                std::fprintf(stderr,"Fork ending single: dialog=%d render=%u\n",id,renders);
                std::fflush(stderr);
            }
            SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,where);
            SendMessageA(Current().Window,WM_LBUTTONUP,0,where);
            stage=back?6:5;
            at=renders;
            return;
        }
        const int id=engine::ui::Campaign_Score().Dialog;
        auto* dialog=ready(id);
        if (!dialog || !Current().Input_Enabled || *engine::video::Field<void*,0x140b30690>()) return;
        const std::string name="IDC_QUIT_BUTTON";
        auto* button=static_cast<engine::ui::Gadget*>(engine::ui::Find_Named_Control(gui,id,&name));
        if (!button || !button->Active || !button->Enabled) return;
        if (!stage) {
            RECT client{};
            GetClientRect(Current().Window,&client);
            const float x=(dialog->X+button->Geometry[0]+button->Geometry[2]*.5f)*client.right;
            const float y=(dialog->Y+button->Geometry[1]+button->Geometry[3]*.5f)*client.bottom;
            if (!(x>=1 && x<client.right-1 && y>=1 && y<client.bottom-1))
                throw std::runtime_error("Campaign score button outside client");
            score_id=id;
            point=MAKELPARAM(static_cast<short>(x),static_cast<short>(y));
            engine::graphics::Request_Development_Stage_Capture();
            SendMessageA(Current().Window,WM_MOUSEMOVE,0,point);
            leaf::Dispatch_Mouse_Position_AAI(WM_MOUSEMOVE,static_cast<unsigned>(point));
            std::fprintf(stderr,"Fork ending visible: dialog=%d render=%u\n",id,renders);
            std::fflush(stderr);
            at=renders;
            stage=1;
        } else if (id!=score_id) {
            throw std::runtime_error("Campaign score changed during input");
        } else if (stage==1 && renders>at+10) {
            SendMessageA(Current().Window,WM_LBUTTONDOWN,MK_LBUTTON,point);
            at=renders;
            stage=2;
        } else if (stage==2 && renders>at+3) {
            SendMessageA(Current().Window,WM_LBUTTONUP,0,point);
            std::fprintf(stderr,"Fork ending quit: dialog=%d render=%u\n",id,renders);
            std::fflush(stderr);
            begin=at=renders;
            stage=3;
        }
        return;
    }
    if (!mode || !updates) return;
    using Kind=int(*)(void*);
    if (reinterpret_cast<Kind>((*static_cast<void***>(mode))[28])(mode)!=0)
        throw std::runtime_error("Unexpected tactical transition during campaign defense");
    Probe_Fork_Story_Dialog(renders);
    static unsigned quiet_since=0, quiet_cycle=0;
    static bool origin_done=false;
    if (!story_map_resumed || engine::ui::Dialog_Input_Activity().Story_Summary) {
        quiet_since=0;
        return;
    }
    if(origin_done) return;
    // The diagnostic can write a private named save or resume it in a
    // second process. Neither action changes time, pause, rules or ownership.
    static const auto checkpoint=engine::development::Environment("EAW_FORK_HEART_CHECKPOINT");
    static const unsigned checkpoint_cycle=[] {
        if(checkpoint.empty()) return 0u;
        const auto value=engine::development::Environment("EAW_FORK_HEART_CYCLE");
        if(!engine::development::Background() || (checkpoint!="write" && checkpoint!="load") ||
           value.empty() || value.size()>2 || value.find_first_not_of("0123456789")!=std::string::npos)
            throw std::runtime_error("Invalid Heart checkpoint request");
        const auto cycle=std::stoul(value);
        if(cycle<2 || cycle>60) throw std::runtime_error("Heart checkpoint cycle outside 2..60");
        return static_cast<unsigned>(cycle);
    }();
    static bool consumed=false;
    auto settled=[&] {
        auto* objects=Read<void*>(mode,0x18);
        return objects && Current().Input_Enabled && engine::ui::Peek_Command_Bar() &&
            !engine::ui::Has_Dialogs(gui) && !*engine::modes::Manager_Field<int,0x2c>() &&
            !Read<int>(objects,0x478) && !Read<int>(objects,0x490) && Read<int>(objects,0x618)==-1;
    };
    auto transfer=[&](bool loading) {
        auto& metadata=engine::saves::Metadata();
        leaf::Enumerate_Save_Metadata_XQ(&metadata);
        auto path=std::filesystem::path(engine::saves::Path_Text(engine::saves::Path_Kind::Directory)->c_str())/
                  (std::string("HeartGC.")+engine::application::Startup().Save_Extension);
        if(!engine::development::Within(path,engine::development::Current().Root/"userdata"/"Save") ||
           path.filename()!="HeartGC.PetroglyphFoC64Save" || path.string().size()>=272 ||
           (loading?!std::filesystem::is_regular_file(path):std::filesystem::exists(path)))
            throw std::runtime_error("Expected a private, unique FoC Heart save slot");
        if(loading) {
            observed_save_load=-1;
            if(!leaf::Load_Save_Game_ACV(&metadata,0,nullptr,"HeartGC") || observed_save_load!=1)
                throw std::runtime_error("Native Heart checkpoint load failed");
            // The load destroys the bootstrap galaxy. Acquire every pointer again.
            mode=*engine::modes::Manager_Field<void*,0x38>();
            if(!mode || *static_cast<void***>(mode)!=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Galactic).data())
                throw std::runtime_error("Heart checkpoint did not restore a galaxy");
        }
        auto* local=leaf::Current_Pointer(players::Primary_Field<void>());
        if(!local || Read<int>(local,0x4c)!=0 || Read<unsigned>(mode,0x370)!=checkpoint_cycle)
            throw std::runtime_error("Heart checkpoint changed player or cycle");
        std::fprintf(stderr,"Fork ending boundary: action=%s cycle=%u previous=%u next=%u frame=%u credits=%.9g random=%u update=%u\n",
            checkpoint.c_str(),checkpoint_cycle,Read<unsigned>(mode,0x368),Read<unsigned>(mode,0x36c),
            Read<unsigned>(mode,0x10),double(Read<float>(local,0x70)),engine::simulation::Random_State(),updates);
        std::fflush(stderr);
        Trace_Assault_Galaxy(mode,loading?"heart_loaded":"heart_saved");
        if(!loading) {
            game_stl::WString title{};
            title.Capacity=7;title.Size=7;
            std::memcpy(title.Buffer,L"HeartGC",8*sizeof(wchar_t));
            observed_save_write=-1;
            if(!leaf::Save_Game_ABH(&metadata,nullptr,&title) || observed_save_write!=1)
                throw std::runtime_error("Native Heart checkpoint write failed");
        }
        if(!std::filesystem::is_regular_file(path) || std::filesystem::file_size(path)<0x2028)
            throw std::runtime_error("Missing Heart checkpoint file");
        consumed=true;
        std::fprintf(stderr,"Fork ending checkpoint: action=%s bytes=%llu update=%u\n",checkpoint.c_str(),
            static_cast<unsigned long long>(std::filesystem::file_size(path)),updates);
        std::fflush(stderr);
    };
    if(checkpoint=="load" && !consumed) {
        if(updates<300 || !settled()) return;
        transfer(true);
        return; // never use the pre-load dialog or registry on this render
    }
    if(checkpoint=="write" && consumed) return;
    const unsigned frame=Read<unsigned>(mode,0x10), cycle=Read<unsigned>(mode,0x370);
    // Observe the same state used by the native victory evaluator and score
    // handoff. A save can restore the rules while later dispatch is blocked.
    static unsigned observed_cycle=0;
    static bool observed_countdown=false;
    if (observed_cycle!=cycle || (cycle>60 && !observed_countdown &&
            frame>=Read<unsigned>(mode,0x368)+60)) {
        auto* state=Read<engine::modes::Victory_State*>(mode,0x28);
        if (!state) throw std::runtime_error("Missing campaign victory state");
        if (observed_cycle==cycle) observed_countdown=true;
        observed_cycle=cycle;
        std::fprintf(stderr,"Fork victory state: cycle=%u frame=%u kind=%d owner_match=%d tutorial=%u depth=%d queued=%d result=%u winner=%d rule=%d remaining=%d tick=%u retry=%u deferred=%u movie=%d auxiliary=%u update=%u\n",
            cycle,frame,Read<int>(mode,0xc),state->Owner==mode,
            unsigned(*engine::tutorial::Field<unsigned char>(0x71)),Read<int>(state,0x5c),
            state->Awaiting.ActiveCount,unsigned(state->Enabled),Read<int>(state,0x2c),Read<int>(state,0x28),
            Read<int>(state,0x24),state->Field58,unsigned(Read<unsigned char>(state,0x79)),
            unsigned(engine::ui::Deferred_Dialog().Active),*engine::video::Field<void*,0x140b30690>()!=nullptr,
            unsigned(*engine::modes::Manager_Field<unsigned char,0xb0>()),updates);
        std::fflush(stderr);
    }
    if (frame!=last_frame) { last_advance=updates; last_frame=frame; }
    if (updates>last_advance+1800) throw std::runtime_error("Campaign stopped advancing for 1800 updates");
    if (last_cycle!=cycle) {
        if (last_cycle==~0u) {
            auto* victory=Read<engine::modes::Victory_State*>(mode,0x28);
            if (!victory) throw std::runtime_error("Campaign has no victory state");
            for (auto* rule=victory->Records.First; rule!=victory->Records.Last; ++rule)
                std::fprintf(stderr,"Fork ending rule: kind=%d player=%d duration=%d value=%d names=%llu\n",
                    Read<int>(rule,0),Read<int>(rule,4),Read<int>(rule,8),Read<int>(rule,12),
                    static_cast<unsigned long long>(rule->Names.First ? rule->Names.size() : 0));
        }
        std::fprintf(stderr,"Fork ending cycle: cycle=%u next=%u frame=%u local=%d update=%u\n",cycle,
            Read<unsigned>(mode,0x36c),frame,leaf::Current_Pointer_Field_4C(players::Primary_Field<void>()),updates);
        std::fflush(stderr);
        last_cycle=cycle;
    }
    if (Handle_Production_Defense(updates,renders) || engine::ui::Has_Dialogs(gui)) {
        quiet_since=0;
        return;
    }
    if(origin_post_verified) {
        // Count only complete, continued native encounters. A quiet fallback is cycle ten.
        if(cycle>10) throw std::runtime_error("No settled Origin checkpoint by cycle ten");
        const unsigned target=origin_processed?6u:10u;
        if(quiet_cycle!=cycle || cycle<target || !Origin_Quiet(mode)) {
            quiet_since=0;
            quiet_cycle=cycle;
        } else if(!quiet_since) {
            quiet_since=frame;
        } else if(frame>=quiet_since && frame-quiet_since>=60) {
            const auto previous=Read<unsigned>(mode,0x368), due=Read<unsigned>(mode,0x36c);
            if(frame>=previous && frame-previous>=90 && due>frame && due-frame>120) {
                Transfer_Origin_Checkpoint(updates,false,origin_processed);
                origin_done=true;
                return;
            }
        }
    }
    if(checkpoint=="write") {
        if(cycle>checkpoint_cycle) throw std::runtime_error("No quiet frame in requested Heart cycle");
        if(cycle==checkpoint_cycle && frame>=Read<unsigned>(mode,0x368)+90 &&
           frame+120<Read<unsigned>(mode,0x36c) && settled()) {
            transfer(false);
            return;
        }
    }
    auto* fast=engine::simulation::Synchronizer_Field<unsigned char,0xb0b5>();
    if (!*fast && updates>=last_fast+90 && engine::ui::Peek_Command_Bar() && Current().Input_Enabled) {
        // Use the normal fast-forward handler, including its eligibility checks.
        engine::ui::Named_Callback_1403477d0(nullptr);
        std::fprintf(stderr,"Fork ending speed: fast=%u frame=%u update=%u\n",unsigned(*fast),frame,updates);
        std::fflush(stderr);
        last_fast=updates;
    }
}
