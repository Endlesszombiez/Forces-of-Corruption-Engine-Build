#include "game/application/content_title.hpp"
#include "game/io/script_probe_scope.hpp"
#include "game/render/texture_conversion.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/reference_batch.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/application/development_session.hpp"
#include "game/players/default_registry.hpp"
#include "game/ui/notifications.hpp"
#include "game/maps/catalog.hpp"
namespace leaf {void Flush_Global_Entry_List();}
#include "game/ui/game_callbacks.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/render/lens_flare_database.hpp"
#include "game/render/light_database.hpp"
#include "game/render/weather_system.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/render/weather.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/ability/callbacks.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/render/lightning.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/render/trade_routes.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/command_callbacks.hpp"
#include "game/audio/animation_database.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/text/text_crawl.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/leaf/leaf_acx/leaf_api_acx.hpp"
#include "game/application/startup_settings.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_ep/diagnostics_access.hpp"
#include "game/leaf/leaf_eq/debug_access.hpp"
#include "game/leaf/leaf_abv/leaf_api_abv.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/process_memory.hpp"
#include "game/ai/difficulty_manager.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/ai/data_manager.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/config/modal.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/config/production.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/config/damage.hpp"
#include "game/ability/registry.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/console/storage.hpp"
#include "game/config/multiplayer.hpp"
#include "game/application/launch_display.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/input/cursor_database.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/text/embedded_fonts.hpp"
#include "game/text/font_manager.hpp"
#include "game/application/window_lifecycle.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/application/runtime.hpp"
#include "game/input/ime_state.hpp"
#include "game/render/window_platform.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/graphics_profiles.hpp"
#include "game/render/terrain_track_definitions.hpp"
#include "game/localization/database.hpp"
// Original name unknown: ordered startup of the game's databases and UI resources.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aby/leaf_api_aby.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// MousePointerData: the two strings and dimensions consumed at 0x14004b9d6..ba11.
struct Mouse_Pointer_Data_ABY {
    game_stl::String Key;
    std::uint8_t Unknown20[8];
    game_stl::String Texture;
    std::int32_t Mode;
    std::int32_t Width;
    std::int32_t Height;
};
static_assert(offsetof(Mouse_Pointer_Data_ABY, Key) == 0);
static_assert(offsetof(Mouse_Pointer_Data_ABY, Texture) == 0x28);
static_assert(offsetof(Mouse_Pointer_Data_ABY, Mode) == 0x48);
static_assert(offsetof(Mouse_Pointer_Data_ABY, Width) == 0x4c);
static_assert(offsetof(Mouse_Pointer_Data_ABY, Height) == 0x50);

// MouseClass singleton: only its first initialization byte is inspected here.
struct Mouse_State_ABY { std::uint8_t Initialized; };
static_assert(offsetof(Mouse_State_ABY, Initialized) == 0);

void Log_Stage_ABY(const char* label) {
    engine::development::Trace_Startup_Stage(label);
    // RIP targets checked against the image; IAT 0x1407fd900 is timeGetTime.
    const auto time = engine::timing::Clock_Ticks();
    const auto working_set = foundation::Process_Working_Set();
    const auto pagefile = foundation::Process_Pagefile_Usage();
    leaf::Log_To_File_TZ("_MemLog.txt",
                         "%s,%d,%d,%d\015\012",
                         label, pagefile, working_set, time);
}

bool Fail_Initialization_ABY(const char* error) {
    if (error != 0) {
        // CODEX_INDIRECT rule 8: unused popup format registers are don't-care.
        leaf::Log_Warn_Message_Popup(error, 0, 0);
    }
    leaf::Shutdown_Game_Resources_AAB();
    return false;
}

template <class Result>
bool Check_Stage_ABY(Result result, const char* label, const char* error) {
    Log_Stage_ABY(label);
    if (static_cast<std::uint8_t>(result) == 0) return Fail_Initialization_ABY(error);
    return true;
}

void Construct_Filename_ABY(game_stl::String* filename, std::uintptr_t source_slot) {
    filename->Pointer = nullptr;
    filename->Size = 0;
    filename->Capacity = 15;
    const char* text = *reimpl::at<const char*>(source_slot);
    leaf::Assign_String_TA(filename, text, std::strlen(text));
}

void Free_Filename_ABY(game_stl::String* filename) {
    if (filename->Capacity >= 16) {
        game_stl::Deallocate_Bytes(filename->Pointer, filename->Capacity + 1);
    }
}

template <class Loader>
auto Load_Database_ABY(const char* path, Loader loader) {
    struct Filename {
        game_stl::String Value;
        Filename(){game_stl::Construct_Empty(&Value);}
        ~Filename(){game_stl::Tidy(&Value);}
    } filename;
    leaf::Assign_String_TA(&filename.Value,path,std::strlen(path));
    return loader(&filename.Value);
}

template <class Loader>
auto Load_Database_ABY(std::uintptr_t source_slot, Loader loader) {
    game_stl::String filename;
    Construct_Filename_ABY(&filename, source_slot);
    const auto result = loader(&filename);
    Free_Filename_ABY(&filename);
    return result;
}

} // namespace

namespace leaf {
bool Initialize_Game_Resources_ABY() {
    Initialize_Processor_Power_SS();
    engine::ime::Set_Shared_Window(engine::application::Current().Window);
    Load_Uniscribe_PS();
    Load_Input_Method_Exports_OX();
    Capture_Input_Context_OD(engine::application::Current().Window);
    Get_Byte_Singleton_TZ();
    if (!Check_Stage_ABY(Initialize_Enum_Managers_XV(), "DatabaseConversionSystemClass::Get().System_Initialize", "Error: Unable to initialize DatabaseConversionSystem.")) return false;
    auto* constants=engine::config::Game_Constants_Field<void,0x0>();
    engine::text::Bind_Startup_Font_Configuration(constants);
    engine::config::Bind_Multiplayer_Configuration(constants);
    engine::config::Bind_Perception_Configuration(constants);
    engine::factions::Bind_Configuration(constants);
    engine::config::Bind_Modal_Configuration(constants);
    engine::config::Bind_Production_Configuration(constants);
    engine::config::Bind_Damage_Configuration(constants);
    if (!Check_Stage_ABY(Load_Game_Constants_WR(constants, (&engine::config::Game_Constants_Filename())),
                         "TheGameConstants.System_Initialize", "Error: Unable to initialize TheGameConstants.")) return false;
    if (!Check_Stage_ABY(Load_Audio_Database_WK(audio::Audio_Constants_Field<void,0x0>(), &audio::Audio_Constants_Filename()),
                         "TheAudioConstants.System_Initialize", "Error: Unable to initialize TheAudioConstants.")) return false;
    if (Load_Mouse_Database_WQ(&engine::input::Mouse_Database(), &engine::input::Mouse_Database_Filename()) == 0) {
        return Fail_Initialization_ABY("Error: Unable to initialize TheMousePointerDataManager.");
    }
    if (!Check_Stage_ABY(Initialize_Font_Manager_WT(engine::text::Font_Manager()),
                         "FontManager.System_Initialize", "Error: Unable to initialize FontManager.")) return false;

    void* diagnostics = engine::ai::Get_Diagnostics_Manager();
    leaf_ep::Initialize_Diagnostics_Font(diagnostics);
    engine::application::Set_Diagnostics_Activity(reinterpret_cast<std::uint64_t>(&engine::application::Current().Active));
    engine::application::Set_Debug_Command(reinterpret_cast<std::uint64_t>(Execute_Global_Console_Command_ABV));
    void* debug_windows = engine::application::Get_Debug_Window_Manager();
    const auto debug_ok = leaf_eq::Initialize_Debug_Controls(
        debug_windows, engine::application::Current().Instance, engine::application::Current().Window);
    Log_Stage_ABY("TheDebugWindowManagerClass::Get().System_Initialize");
    // Unlike most startup failures, debug-window failure only warns.
    if (!debug_ok) Log_Warn_Message_Popup("Error: Unable to initialize DebugWindowManager.", 0, 0);

    if (!Check_Stage_ABY([] {
            engine::graphics::Profile_Text filename(".\\Data\\XML\\GraphicDetails.xml");
            return Load_Graphic_Detail_WM(&engine::graphics::Graphics_Profiles(), &filename, 0);
        }(), "TheGraphicDetailManager.System_Initialize", "Error: Unable to initialize GraphicDetailManager.")) return false;

    if (!engine::text::Initialize_Embedded_Fonts()) {
        OutputDebugStringA("Engine embedded font initialization failed.\n");
        return false;
    }
    Log_Stage_ABY("EAW Fonts Loaded");
    if (!Check_Stage_ABY(Initialize_Display_And_UI_ABC(engine::application::Current().Windowed,
            static_cast<std::uint32_t>(engine::application::Launch_Display().Mode.Width), static_cast<std::uint32_t>(engine::application::Launch_Display().Mode.Height),
            static_cast<std::uint32_t>(engine::application::Launch_Display().Mode.Refresh), engine::graphics::Monitor_Selection().Selected_Monitor),
            "Init_3D_Game", "Error: Unable to initialize via Init_3D_Game().")) return false;

    struct Splash_Text {game_stl::String Value{};~Splash_Text(){game_stl::Tidy(&Value);}} splash_owner;
    auto& splash=splash_owner.Value;
    Copy_String_Construct(&splash, &engine::config::Splash_Name(
        engine::config::Game_Constants(),localization::Current_As<std::uint32_t>(),localization::Region_As<std::int32_t>()));
    if (splash.Size == 0) Assign_String_TA(&splash,"Splash.TGA",10);
    Debug_Printf_RZ("Loading splash screen %s\012", splash.c_str());
    void* texture = Load_Texture_Wrapper_BT(splash.c_str(), 1, 0);
    if (texture != nullptr) {
        engine::ui::Create_Splash_Rectangle(texture);
    } else {
        Debug_Printf_RZ("Failed to load splash screen %s\012", splash.c_str());
    }
    leaf::Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0);
    Draw_All_Group_Members_UB(engine::ui::Primary_UI_Scene<void*>());
    End_Scene_Forward_RW();
    Advance_Frame_Time_AAK();
    leaf::Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0);
    Draw_All_Group_Members_UB(engine::ui::Primary_UI_Scene<void*>());
    End_Scene_Forward_RW();
    Advance_Frame_Time_AAK();


    engine::input::Initialize_Configured_Cursors(engine::input::Mouse_Database(),engine::input::Get_Cursor_Manager());
    Clear_Global_Byte_Table_SA();
    Log_Stage_ABY("KeyboardClass::Init");
    Add_Lua_Search_Directory_UA("Data/Scripts/Library/");
    Add_Lua_Search_Directory_UA("Data/Scripts/GameObject/");
    Add_Lua_Search_Directory_UA("Data/Scripts/FreeStore/");
    Add_Lua_Search_Directory_UA("Data/Scripts/Miscellaneous/");
    Add_Lua_Search_Directory_UA("Data/Scripts/Story/");
    if (!Check_Stage_ABY(Initialize_Console_WT(engine::console::Get()),
                         "TheConsole::Get().System_Initialize", "Error: Unable to initialize TheConsole.")) return false;
    audio::Trace_Audio_Startup("owner");
    const auto audio_ok = Initialize_Audio_VB(audio::Primary_Audio_Field<void,0x0>(),
        localization::Current_As<std::int32_t>(), engine::application::Startup().Audio_Option);
    Log_Stage_ABY("TheAudio.System_Initialize");
    if (!audio_ok) Log_Warn_Message_Popup("Error: Unable to successfully initialize the TheAudio system.", 0, 0);
    if (!Check_Stage_ABY(localization::Load_Configured_Master_Text(),
            "TheGameText.System_Initialize", "Error: Unable to initialize TheGameText.")) return false;
    Ensure_Mod_Labels_UK();
    if (!Check_Stage_ABY(localization::Load_Configured_Credits_Text(),
            "TheCreditsText.System_Initialize", "Error: Unable to initialize TheCreditsText.")) return false;
    // The fifth slot is ignored by 0x1401c7bb0; its original byte is zero.
    if (!Check_Stage_ABY(Load_GUI_Definition_XK(engine::ui::Primary_GUI_Field<void,0>(),
            ".\\Data\\Resources\\GUIDialog\\GUIDialogs.rc", ".\\Data\\Resources\\GUIDialog\\Resource.h",
            ".\\Data\\XML\\GUIDialogs.xml", 0,
            reinterpret_cast<std::uint64_t>(&Reset_Command_Selection_AAB)),
            "TheGUIDialogManager.System_Initialize", "Error: Unable to initialize TheGUIDialogManager.")) return false;
    engine::ui::Encyclopedia_Help_Callback() = &Update_Encyclopedia_Help_ACX;

    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\SFXEventFiles.xml", [](auto* f) {
            return Load_SFX_Event_Database_WU(audio::Primary_Sound_Manager_Field<void,0x0>(), f, 0);
        }), "TheSFXEventManager.System_Initialize", "Error: Unable to initialize TheSFXEventManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\TerrainDecalFX.xml", [](auto* f) {
            return Load_Decal_Database_WQ(&engine::graphics::Terrain_Decal_Database(), f);
        }), "TheTerrainDecalFXManager.System_Initialize", "Error: Unable to initialize TheTerrainDecalFXManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\DynamicTrackFX.xml", [](auto* f) {
            return Load_Dynamic_Track_Fx_WR(&engine::graphics::Track_Effects(), f);
        }), "TheDynamicTrackFXManager.System_Initialize", "Error: Unable to initialize TheDynamicTrackFXManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\StarWars3DTextCrawl.xml", [](auto* f) {
            return Load_Text_Crawl_Database_WO(&engine::text::Text_Crawl_Database(), f);
        }), "TheDraw3DTextCrawlManager.System_Initialize", "Error: Unable to initialize TheDraw3DTextCrawlManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\SurfaceFX.xml", [](auto* f) {
            return Load_Surface_Effects_WO(&engine::graphics::Surface_FX_Database(), f, 0);
        }), "TheSurfaceFXEventManager.System_Initialize", "Error: Unable to initialize TheSurfaceFXEventManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\ShadowBlobMaterials.xml", [](auto* f) {
            return Load_Shadow_Blobs_WM(engine::graphics::Shadow_Materials(), f);
        }), "TheShadowBlobManager.System_Initialize", "Error: Unable to initialize TheShadowBlobManager.")) return false;
    Load_Texture_Bindings_YT(engine::graphics::Shadow_Materials());
    if (!Check_Stage_ABY(Load_Tactical_Cameras_WK(".\\Data\\XML\\TacticalCameras.xml"),
                         "TacticalCameraConstantsManager::System_Initialize", "Error: Unable to initialize TacticalCameraConstantsManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\RadarMap.xml", [](auto* f) {
            return Load_Radar_Database_YU(engine::graphics::Radar_Field<void,0x0>(), f, 0);
        }), "TheRadarMap.System_Initialize", "Error: Unable to initialize TheRadarMap.")) return false;
    const auto ability_ok = Load_Database_ABY(".\\Data\\XML\\UnitAbilityTypes.xml", [](auto*) {
        return Initialize_Ability_Icons_TV(engine::ability::Table_As<void>());
    });
    Log_Stage_ABY("TheUnitAbilityTypeManager.System_Initialize");
    if (ability_ok == 0) Log_Warn_Message_Popup("Error: Unable to successfully initialize the TheUnitAbilityTypeManager system.", 0, 0);
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\MusicEvents.xml", [](auto* f) {
            return Load_Music_Event_Database_WU(audio::Music_Field<void,0x0>(), f);
        }), "TheMusicEventManager.System_Initialize", "Error: Unable to initialize TheMusicEventManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\SpeechEvents.xml", [](auto* f) {
            return Load_Speech_Events_WM(audio::Speech_Field<void,0x0>(), f);
        }), "TheSpeechEventManager.System_Initialize", "Error: Unable to initialize TheSpeechEventManager.")) return false;
    if (!Check_Stage_ABY(leaf::Initialize_Speech_Conversation_IN(audio::Speech_Conversation_Field<std::uint16_t,0x10>()),
                         "TheSpeechConversationManager.System_Initialize", "Error: Unable to initialize TheSpeechConversationManager.")) return false;
    if (!Check_Stage_ABY(audio::Initialize_SFX_Conversation(audio::SFX_Conversation_Field<void,0x10>()),
                         "TheSFXConversationManager.System_Initialize", "Error: Unable to initialize TheSFXConversationManager.")) return false;
    void* callback = reinterpret_cast<void*>(&leaf::Notify_Speech_Done_XO);
    Add_Vector_Pointer_BV(audio::Speech_Field<void,0x78>(), &callback);
    callback = reinterpret_cast<void*>(&leaf::Speech_Finished_IO);
    Add_Vector_Pointer_BV(audio::Speech_Field<void,0x78>(), &callback);
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\AnimationSFXMaps.txt", [](auto* f) {
            return Load_Animation_Sounds_XO(audio::Animation_Field<void,0x0>(), f, 0);
        }), "TheAnimSFXMapper.System_Initialize", "Error: Unable to initialize TheAnimSFXMapper.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\CommandBarComponentFiles.xml", [](auto* f) {
            // Models repeatedly probe the same absent fallback shaders and animations.
            engine::io::ScriptProbeScope probes(engine::io::ScriptProbeScope::Pass::CommandBar);
            const auto& callbacks=engine::ui::Command_Callbacks();
            engine::graphics::CommandTextureScope textures(engine::development::Current().Root);
            const auto initialized = Initialize_Command_Bar_AAB(engine::ui::Command_Bar(), f,
                engine::ui::Primary_UI_Scene<std::uintptr_t>(),
                callbacks[0],callbacks[1],callbacks[2],callbacks[3],callbacks[4],callbacks[5],
                callbacks[6],callbacks[7],callbacks[8],callbacks[9],callbacks[10],callbacks[11],
                callbacks[12],callbacks[13],callbacks[14],callbacks[15],callbacks[16],callbacks[17],
                callbacks[18],callbacks[19],callbacks[20],callbacks[21],callbacks[22],callbacks[23],
                callbacks[24],callbacks[25],callbacks[26],callbacks[27],callbacks[28],callbacks[29],
                callbacks[30], 0);
            engine::verbose::Log("command bar", "texture conversions reused=%u written=%u", textures.Hits(), textures.Writes());
            return initialized;
        }), "TheCommandBar.System_Initialize", "Error: Unable to initialize TheCommandBar.")) return false;
    if (!Check_Stage_ABY(engine::tutorial::Initialize(engine::tutorial::Field<void>(0),leaf::Show_Tutorial_VC,
            leaf::Process_Leaving_Players_ABX,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name)),
            "TheTutorial.Init", "Error: Unable to initialize TheTutorial.")) return false;
    if (!Check_Stage_ABY(Initialize_Modal_Rectangles_PI(engine::ui::Modal_State(), engine::ui::Primary_UI_Scene<void*>()),
                         "CameraFXManager.System_Initialize", "Error: Unable to initialize CameraFXManager.")) return false;
    Load_Database_ABY(".\\Data\\XML\\FactionFiles.xml", [](auto* f) { return Load_Faction_Database_WQ(&engine::factions::Primary(), f); });
    Log_Stage_ABY("FactionList.Initialize");
    // Original's error text says FactionList even though this is the line manager.
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\TradeRouteLines.xml", [](auto* f) {
            return Load_Trade_Route_Database_WQ(&engine::graphics::Trade_Line_Database(), f, 0);
        }), "TheTradeRouteLineManager.System_Initialize", "Error: Unable to initialize FactionList.")) return false;
    bool targeting_ok = false;
    if (*&engine::ai::Targeting_Priority_Registry_Slot() != nullptr) {
        targeting_ok = Load_Database_ABY(".\\Data\\XML\\TargetingPrioritySetFiles.xml", [](auto* f) {
            return Load_Targeting_Priority_Database_XB(*&engine::ai::Targeting_Priority_Registry_Slot(), f, 0);
        });
    }
    if (!Check_Stage_ABY(targeting_ok, "TheTargetingPrioritySetManagerPtr->System_Initialize", "Error: Unable to initialize TargetingPrioritySetManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(".\\Data\\XML\\HardPointDataFiles.xml", [](auto* f) {
            return Load_Hardpoint_Database_WV(engine::resources::Hardpoints(), f, 0);
        }), "HardPointDataManager.System_Initialize", "Error: Unable to initialize HardPointDataManager.")) return false;
    if (!Check_Stage_ABY(Load_Hero_Clash_Types_WM(".\\Data\\XML\\HeroClash.xml"),
                         "HeroClashTypeClass::System_Initialize", "Error: Unable to initialize HeroClashTypeClass.")) return false;
    if (!Check_Stage_ABY(Read_Parse_Game_Object_Databases_ABX(foundation::Type_Directory_Field<void,0x0>(), ".\\Data\\XML\\GameObjectFiles.xml"),
                         "GameObjectTypeManager.Read_Parse_Game_Object_Databases", "Error: Unable to initialize GameObjectTypeManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(engine::resources::Trade_Route_Manifest, [](auto* f) {
            return Load_Trade_Routes_WW(engine::resources::Trade_Routes(), f, 0);
        }), "TradeRouteManager.System_Initialize", "Error: Unable to initialize TradeRouteManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(engine::resources::Campaign_Manifest, [](auto* f) {
            auto* campaigns=engine::resources::Campaigns();
            foundation::ReferenceBatch names(foundation::Name_Entry_Registry());
            foundation::ReferenceBatch vectors(foundation::Name_Vector_Registry());
            return Load_Campaign_Database_WU(campaigns, f, 0);
        }), "CampaignDataManager.System_Initialize", "Error: Unable to initialize CampaignDataManager.")) return false;
    if (!Check_Stage_ABY(engine::abilities::Initialize_Production_Callbacks(), "SpecialAbilityClass::System_Initialize", 0)) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(engine::resources::Movie_Filename, [](auto* f) {
            return Load_Bink_Movie_Database_WL(&engine::resources::Movies(), f);
        }), "MovieManager.System_Initialize", 0)) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(engine::graphics::Lightning_Filename, [](auto* f) {
            return Load_Lightning_Types_WV(&engine::graphics::Lightning_Templates(), f, 0);
        }), "TheLightningTypeManager.System_Initialize", 0)) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(engine::graphics::Weather_Filename, [](auto* f) {
            return Load_Weather_Scenarios_WP(&engine::graphics::Weather_Scenarios(), f, 0);
        }), "TheWeatherScenarioManager.System_Initialize", 0)) return false;
    if (!Check_Stage_ABY(Load_Movement_Class_Types_WL(foundation::Get_Movement_Class_Manager()),
                         "TheMovementClassManagerClass::Get().System_Initialize", "Error: Unable to initialize TheMovementClassManager.")) return false;
    Shutdown_Script_Globals_ZB();
    Reset_Lua_Debugger_RB();
    *engine::lua::Debugger_Field<std::uint8_t,0x140b09d30>() = 0;
    bool difficulty_ok = false;
    if (*&engine::ai::Difficulty_Registry_Slot() != nullptr) {
        difficulty_ok = Load_Database_ABY("./Data/XML/DifficultyAdjustments.xml", [](auto* f) {
            return Load_Difficulty_Adjustments_WV(*&engine::ai::Difficulty_Registry_Slot(), f, 0);
        });
    }
    if (!Check_Stage_ABY(difficulty_ok, "TheDifficultyAdjustmentManagerPtr->System_Initialize", 0)) return false;
    engine::ai::Get_Data_Manager();
    const auto ai_ok = Initialize_Perception_System_AAI();
    Log_Stage_ABY("TheAIDataManagerClass::Get().System_Initialize");
    if (static_cast<std::uint8_t>(ai_ok) == 0) Log_Warn_Message_Popup("Error: Unable to initialize TheAIDataManager.", 0, 0);
    if (!Check_Stage_ABY(Initialize_Scoring_Script_AAH(engine::ai::Get_Scoring_Manager()),
                         "TheGameScoringManagerClass::Get().System_Initialize", "Error: Unable to initialize TheGameScoringManagerClass.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(engine::graphics::Weather_Modifier_Filename, [](auto* f) {
            return Load_Weather_Modifiers_WN(static_cast<void*>(&engine::graphics::Weather_System()), f);
        }), "TheWeatherSystem.System_Initialize", "Error: Unable to initialize TheWeatherSystem.")) return false;
    if (!Check_Stage_ABY(Load_Light_Database_WP(engine::graphics::Light_Database_Filename),
                         "LightTypeManager::System_Initialize", "Error: Unable to initialize LightTypeManager.")) return false;
    if (!engine::application::Base_Title() && !Check_Stage_ABY(Load_Lens_Flares_WN(engine::graphics::Lens_Flare_Filename),
                         "LensFlareTypeManager::System_Initialize", "Error: Unable to initialize LensFlareTypeManager.")) return false;
    if (!Check_Stage_ABY(Load_Database_ABY(audio::Weather_Audio_Filename, [](auto* f) {
            return Load_Weather_Audio_WM(static_cast<void*>(&audio::Weather_Audio()), f);
        }), "TheWeatherAudioManager.System_Initialize", "Error: Unable to initialize the TheWeatherAudioManager.")) return false;
    if (!engine::application::Base_Title()) {
        Load_Database_ABY(engine::resources::Black_Market_Filename, [](auto* f) { return Load_Black_Market_Items_WT(static_cast<void*>(&engine::resources::Black_Market_Items()), f); });
        Log_Stage_ABY("BlackMarketItemList.Initialize");
    }

    Populate_Story_Type_Map_SX();
    engine::application::Current().Story_Activity = &engine::application::Current().Active;
    engine::resources::Refresh_Hardpoint_References(engine::resources::Hardpoints());
    Resolve_Object_Definitions_TK(engine::resources::Campaigns());
    Resolve_Type_References_OC(&engine::factions::Primary());
    Resolve_Type_Names_TH(engine::config::Game_Constants_Field<void,0x0>());
    tiny::Do_Nothing(); // 0x14001fa90 is the folded empty body; rcx is unused.
    engine::ai::Refresh_Targeting_Priority_References(*&engine::ai::Targeting_Priority_Registry_Slot());
    Rebuild_Weather_Groups_NU(static_cast<void*>(&audio::Weather_Audio()));
    engine::ui::Install_Land_Battle_Callbacks();
    engine::ui::Install_Space_Battle_Callbacks();
    engine::ui::Install_Auto_Resolve_Vote_Callbacks();
    engine::ui::Install_Story_Payload_Callbacks();
    engine::ui::Install_Story_Summary_Callbacks();
    engine::ui::Install_Battle_Load_Callbacks();
    engine::ui::Install_Battle_Result_Callbacks();
    Set_Global_Pointer_Pair_RX(reinterpret_cast<std::uintptr_t>(leaf::Initialize_Retry_Dialog_VG),
                               reinterpret_cast<std::uintptr_t>(&tiny::Get_Global_Byte<0x140a62152>));
    Enumerate_Map_Headers_VB(engine::maps::Get());
    leaf::Flush_Global_Entry_List();
    engine::modes::Install_Map_Load_Callback();
    std::uint32_t extent[2] = {0x3c23d70a, 0x3d99999a};
    std::uint32_t position[2] = {0x3c23d70a, 0x3d99999a};
    Configure_Font_WO(engine::ui::Notifications(engine::ui::Notification_Kind::Chat), position, extent, 0, 0, 1,
                      "Arial Bold", 9);
    position[1] = 0x3f147ae1; // recovered0.58f
    extent[0] = 0x3ccccccd;
    extent[1] = 0x3c23d70a;
    position[0] = 0x3ccccccd;
    Configure_Font_WO(engine::ui::Notifications(engine::ui::Notification_Kind::Status), position, extent, 1, 1, 0,
                      "Arial", 7);
    engine::ui::Set_Notification_Parameters(*engine::ui::Notifications(engine::ui::Notification_Kind::Status),0.1f,0.003f,30000,24);
    ::players::Install_Current_Selection_Callback();
    Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(), 0);
    Reset_Players_And_Colors_AAP(::players::Default_Field<void>(), 0);
    Create_Default_Players_AAP(::players::Default_Field<void>(), 1);
    Load_Planet_Map_Markers_VF(engine::ui::Command_Bar_At<void,0x140b27f60>());
    return true;
}
REIMPL_REPLACE(0x14004b250, leaf::Initialize_Game_Resources_ABY);
} // namespace leaf
