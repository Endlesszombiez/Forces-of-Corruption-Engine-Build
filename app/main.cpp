#include "game/io/verbose_log.hpp"
#include "game/modes/manager.hpp"
#include "game/application/native_routine_dispatch.hpp"
#include "game/application/development_session.hpp"
#include "game/camera/motion_runtime.hpp"
#include "startup_log.hpp"
#include "game/io/logging.hpp"
#include "game/profile/player_profile.hpp"
#include "game/profile/enhancements.hpp"
#include "game/application/runtime.hpp"
#include "game/application/restart.hpp"
#include "game/application/update_check.hpp"
#include "game/application/background_cursor.hpp"
#include "game/application/native_debugger_query.hpp"
#include "game/application/native_client_coordinates.hpp"
#include "game/application/native_ui_activity.hpp"
#include "game/application/native_menu_control_names.hpp"
#include "game/application/native_cycle_log.hpp"
#include "game/application/startup_settings.hpp"
#include "game/leaf/leaf_act/leaf_api_act.hpp"
#include "game/platform/steam_identity.hpp"
#include <windows.h>
#include <cstdio>
#include <exception>
#include <stdexcept>
namespace {
// The installed executable has no launcher to set the working directory or
// supply a profile. Resolve both before Steam or the archive manager starts.
void Open_Installed_Profile() {
    namespace fs = std::filesystem;
    using namespace engine::development;
    if (!engine::logging::Set_Executable_Working_Directory())
        throw std::runtime_error("Cannot open the FoC installation folder.");
    if (!fs::is_regular_file("Data/megafiles.xml") || !fs::is_regular_file("../GameData/Data/megafiles.xml"))
        throw std::runtime_error("Place StarWarsG.exe in the Forces of Corruption folder beside Data, with GameData in the parent folder.");

    const auto* local = _wgetenv(L"LOCALAPPDATA");
    if (!local || !fs::path(local).is_absolute())
        throw std::runtime_error("Cannot locate Local AppData for the EngineFork profile.");
    const bool background = Environment("EAW_DEV_BACKGROUND") == "1";
    const auto root = fs::weakly_canonical(fs::path(local)/"EngineFork"/"FoC");
    std::string identity = "EngineFork-FoC";
    if (background) {
        // A probe must own its temporary profile, including its registry keys.
        const auto test = fs::path(local).filename().string();
        if (!test.starts_with("check-") || test.size()>48 ||
            test.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_")!=std::string::npos)
            throw std::runtime_error("Hidden install checks require a private check-* profile.");
        identity = test;
    }
    fs::create_directories(root);
    Open_Session(root,identity,33520,background);
    Current().Installed = true;
}
}

int WINAPI WinMain(HINSTANCE instance,HINSTANCE previous,LPSTR command_line,int show){
    try {
        engine::restart::Wait_For_Parent();
        engine::development::Configure(command_line);
        if (!engine::development::Current().Enabled) Open_Installed_Profile();
        engine::enhancements::Load(engine::development::Current().Root);
    } catch (const std::exception& error) {
        OutputDebugStringA(error.what());
        std::fprintf(stderr,"Engine profile configuration failed: %s\n",error.what());
        if (!GetEnvironmentVariableW(L"EAW_DEV_BACKGROUND",nullptr,0))
            MessageBoxA(nullptr,error.what(),"EngineFork - Forces of Corruption",MB_OK|MB_ICONERROR);
        return 2;
    }
    engine::updates::Start_Check();
    if(engine::development::Current().Enabled)SetUnhandledExceptionFilter(+[](EXCEPTION_POINTERS* exception)->LONG{engine::standalone::Capture_Crash(exception);return EXCEPTION_EXECUTE_HANDLER;});
    engine::standalone::Startup_Log("EngineFork: entering application startup; campaign playability remains under development.\r\n");
    try {
        reimpl::native_entry::Enable_Routine_Dispatch();
        const auto routines=reimpl::native_entry::Routine_Dispatch_Statistics();
        char routine_log[160];std::snprintf(routine_log,sizeof routine_log,"Fork native routine dispatch: registered=%zu ambiguous=%zu.\r\n",routines.Registered,routines.Ambiguous);
        engine::standalone::Startup_Log(routine_log);
        engine::verbose::Log("startup", "%s", routine_log);
        engine::application::Background_Startup_Cursor_Scope background_cursor;
        engine::application::Background_Mouse_Input_Scope background_mouse;
        engine::application::Native_Debugger_Query_Scope native_debugger_query;
        engine::application::Native_Client_Coordinate_Scope native_client_coordinates;
        engine::application::Native_UI_Activity_Scope native_ui_activity;
        engine::application::Native_Menu_Control_Name_Scope native_menu_control_names;
        engine::application::Native_Cycle_Log_Clear_Scope native_cycle_log;
        if(engine::development::Current().Enabled){
            const auto& session=engine::development::Current();
            auto& settings=engine::application::Startup();settings.Local_Port=static_cast<std::uint16_t>(session.Port);settings.Network_Port=session.Port;
            settings.Broadcast2=static_cast<std::uint16_t>(session.Port+1);settings.Broadcast3=static_cast<std::uint16_t>(session.Port+2);settings.Broadcast4=static_cast<std::uint16_t>(session.Port+3);
            if (session.Installed) {
                // Registry preferences and explicit display options take precedence.
                player_profile::Global().WindowWidth=1280;
                player_profile::Global().WindowHeight=720;
            }
            const std::string label=session.Installed?"Installed FoC profile ":"Development session ";
            engine::standalone::Startup_Log((label+session.ID+"; root="+session.Root.string()+"; port="+std::to_string(session.Port)+"\r\n").c_str());
        }
        // The fork starts at the menu; the shipped movie runtime remains available
        // for in-game cinematics. No readiness, Steam or gameplay gates change.
        engine::application::Startup().Skip_Intro_Movie=1;
        engine::standalone::Startup_Log("EngineFork startup: skip intro logos and open the main menu.\r\n");
        engine::application::Current().Windowed=1;
        engine::application::Startup().Window_Mode_Override=1;
        engine::standalone::Startup_Log("Independent executable default: windowed; explicit command-line mode still applies.\r\n");
        // Original QD static initialization ran before WinMain. Stable aliases
        // share this owner and never recreate it during teardown.
        engine::camera::Initialize_Motion_System();
        // The standalone executable must run this former CRT initializer before
        // any menu/campaign path borrows manager fields and owned containers.
        if(engine::modes::Initialize_Manager()!=0)throw std::runtime_error("Mode manager initialization failed");
        const auto result=leaf::Run_Game_ACT(instance,reinterpret_cast<std::uintptr_t>(previous),command_line,show);
        const auto& identity=engine::steam::Shared_Identity();
        char message[256];std::snprintf(message,sizeof message,"Run_Game_ACT returned %d; Steam enabled=%u account=%u; window=%p.\r\n",result,static_cast<unsigned>(identity.Enabled),identity.Account,static_cast<void*>(engine::application::Current().Window));
        engine::standalone::Startup_Log(message);
        const auto dispatch = reimpl::native_entry::Routine_Dispatch_Statistics();
        engine::verbose::Log("exit", "result=%d steam=%u resolved=%llu missing=%llu", result,
                             unsigned(identity.Enabled), dispatch.Resolved, dispatch.Missing);
        if (!result && !engine::restart::Launch_If_Requested()) {
            engine::standalone::Startup_Log("Restart failed. Start StarWarsG.exe manually.\r\n");
            if (!engine::development::Background())
                MessageBoxW(nullptr,L"Could not restart the game. Please start StarWarsG.exe manually.",
                            L"Forces of Corruption",MB_OK | MB_ICONERROR);
            return 3;
        }
        return result;
    }catch(const std::exception& error){
        engine::verbose::Log("exception", "%s", error.what());
        engine::standalone::Startup_Log("Independent startup exception: ");engine::standalone::Startup_Log(error.what());engine::standalone::Startup_Log("\r\n");
    }catch(...){engine::verbose::Log("exception", "unknown");engine::standalone::Startup_Log("Independent startup: unknown exception.\r\n");}
    return 1;
}
