#include "component_tables.hpp"
#include <stdexcept>
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_ma/leaf_api_ma.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_mn/leaf_api_mn.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_on/leaf_api_on.hpp"
#include "game/leaf/leaf_qv/leaf_api_qv.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rk/leaf_api_rk.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

extern "C" void* Owned_Component_Method_14001fa90() noexcept;
extern "C" void* Owned_Component_Method_14006c530() noexcept;
extern "C" void* Owned_Component_Method_14013b7d0() noexcept;
extern "C" void* Owned_Component_Method_14017d070() noexcept;
extern "C" void* Owned_Component_Method_14017dc70() noexcept;
extern "C" void* Owned_Component_Method_14034b8b0() noexcept;
extern "C" void* Owned_Component_Method_14034ba50() noexcept;
extern "C" void* Owned_Component_Method_14034bc30() noexcept;
extern "C" void* Owned_Component_Method_14034bd20() noexcept;
extern "C" void* Owned_Component_Method_14034bd60() noexcept;
extern "C" void* Owned_Component_Method_14034bec0() noexcept;
extern "C" void* Owned_Component_Method_14034bf60() noexcept;
extern "C" void* Owned_Component_Method_14034bf90() noexcept;
extern "C" void* Owned_Component_Method_14034c250() noexcept;
extern "C" void* Owned_Component_Method_14034c2a0() noexcept;
extern "C" void* Owned_Component_Method_14034ca00() noexcept;
extern "C" void* Owned_Component_Method_14034ca80() noexcept;
extern "C" void* Owned_Component_Method_14034cdb0() noexcept;
extern "C" void* Owned_Component_Method_14034d900() noexcept;
extern "C" void* Owned_Component_Method_14034da70() noexcept;
extern "C" void* Owned_Component_Method_14034f140() noexcept;
extern "C" void* Owned_Component_Method_14034fd20() noexcept;
extern "C" void* Owned_Component_Method_14034fd80() noexcept;
extern "C" void* Owned_Component_Method_140350910() noexcept;
extern "C" void* Owned_Component_Method_140350c10() noexcept;
extern "C" void* Owned_Component_Method_140350e90() noexcept;
extern "C" void* Owned_Component_Method_140351140() noexcept;
extern "C" void* Owned_Component_Method_1403515d0() noexcept;
extern "C" void* Owned_Component_Method_140351600() noexcept;
extern "C" void* Owned_Component_Method_140351930() noexcept;
extern "C" void* Owned_Component_Method_140351b90() noexcept;
extern "C" void* Owned_Component_Method_140353300() noexcept;
extern "C" void* Owned_Component_Method_1403536f0() noexcept;
extern "C" void* Owned_Component_Method_140354530() noexcept;
extern "C" void* Owned_Component_Method_140354570() noexcept;
extern "C" void* Owned_Component_Method_140354760() noexcept;
extern "C" void* Owned_Component_Method_140354880() noexcept;
extern "C" void* Owned_Component_Method_1403549a0() noexcept;
extern "C" void* Owned_Component_Method_140354a00() noexcept;
extern "C" void* Owned_Component_Method_140354a60() noexcept;
extern "C" void* Owned_Component_Method_140354af0() noexcept;
extern "C" void* Owned_Component_Method_140354b20() noexcept;
extern "C" void* Owned_Component_Method_140354b40() noexcept;
extern "C" void* Owned_Component_Method_140354e50() noexcept;
extern "C" void* Owned_Component_Method_140354e80() noexcept;
namespace engine::ui {
namespace {
void** Base_Table() noexcept {static void* table[]={
 Owned_Component_Method_14001fa90(), // 0; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Qword_Field<0x88>)), // 1; recovered 0x140353f30
 Owned_Component_Method_14001fa90(), // 2; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 3; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 4; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 5; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 6; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 7; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 8; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 9; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 Owned_Component_Method_14001fa90(), // 11; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 12; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 13; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 14; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Shifted_Flag_SC), // 15; recovered 0x14034cda0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 2>)), // 16; recovered 0x14034b7c0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 3>)), // 17; recovered 0x1403527b0
 Owned_Component_Method_14013b7d0(), // 18; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 19; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 20; recovered 0x14013b7d0
 Owned_Component_Method_140351b90(), // 21; recovered 0x140351b90
 Owned_Component_Method_14013b7d0(), // 22; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 23; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 24; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 25; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 26; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 27; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 28; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 29; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 30; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 31; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 32; recovered 0x14017d070
 Owned_Component_Method_14013b7d0(), // 33; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 34; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 35; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 36; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 37; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 38; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 39; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 40; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 41; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 42; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 43; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 44; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 45; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 46; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 47; recovered 0x14013b7d0
 Owned_Component_Method_14017d070(), // 48; recovered 0x14017d070
 Owned_Component_Method_14017dc70(), // 49; recovered 0x14017dc70
 Owned_Component_Method_14001fa90(), // 50; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 51; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 52; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 53; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 54; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 55; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xb8>)), // 56; recovered 0x140350ec0
 Owned_Component_Method_14001fa90(), // 57; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 58; recovered 0x14001fa90
 Owned_Component_Method_14006c530(), // 59; recovered 0x14006c530
 Owned_Component_Method_14017d070(), // 60; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 61; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 62; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 63; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 64; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 65; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 66; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 67; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 68; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_14001fa90(), // 70; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 71; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 72; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 73; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 74; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 75; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 76; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 77; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 78; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 79; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 80; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 81; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 82; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 83; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 84; recovered 0x14017d070
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 85; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 86; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 87; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 88; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 89; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 90; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 91; recovered 0x14034bdb0
 Owned_Component_Method_14017d070(), // 92; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 93; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 94; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 95; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 96; recovered 0x14001fa90
 };return table;}
void** Shell_Table() noexcept {static void* table[]={
 reinterpret_cast<void*>(&leaf::ShellComponent_Release_Track_RD), // 0; recovered 0x140354ee0
 reinterpret_cast<void*>(&(tiny::Set_Qword_Field<0x88>)), // 1; recovered 0x140353f30
 Owned_Component_Method_14001fa90(), // 2; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 3; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 4; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 5; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 6; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 7; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 8; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 9; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 reinterpret_cast<void*>(&leaf::ShellComponent_Advance_MN), // 11; recovered 0x140350780
 Owned_Component_Method_14034fd20(), // 12; recovered 0x14034fd20
 Owned_Component_Method_14001fa90(), // 13; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 14; recovered 0x14001fa90
 Owned_Component_Method_14034cdb0(), // 15; recovered 0x14034cdb0
 Owned_Component_Method_14034b8b0(), // 16; recovered 0x14034b8b0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 3>)), // 17; recovered 0x1403527b0
 Owned_Component_Method_14013b7d0(), // 18; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 19; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 20; recovered 0x14013b7d0
 Owned_Component_Method_140351b90(), // 21; recovered 0x140351b90
 Owned_Component_Method_14013b7d0(), // 22; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 23; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 24; recovered 0x14013b7d0
 reinterpret_cast<void*>(&leaf::ShellComponentClass_Update_Transform_MI), // 25; recovered 0x140353730
 Owned_Component_Method_14013b7d0(), // 26; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 27; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 28; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 29; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 30; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 31; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 32; recovered 0x14017d070
 Owned_Component_Method_14013b7d0(), // 33; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 34; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 35; recovered 0x14001fa90
 Owned_Component_Method_14034bc30(), // 36; recovered 0x14034bc30
 Owned_Component_Method_14001fa90(), // 37; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 38; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 39; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 40; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 41; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 42; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 43; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 44; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 45; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 46; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 47; recovered 0x14013b7d0
 Owned_Component_Method_14017d070(), // 48; recovered 0x14017d070
 Owned_Component_Method_14017dc70(), // 49; recovered 0x14017dc70
 Owned_Component_Method_14001fa90(), // 50; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 51; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 52; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 53; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 54; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 55; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xb8>)), // 56; recovered 0x140350ec0
 Owned_Component_Method_14001fa90(), // 57; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 58; recovered 0x14001fa90
 Owned_Component_Method_14006c530(), // 59; recovered 0x14006c530
 Owned_Component_Method_14017d070(), // 60; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 61; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 62; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 63; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 64; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 65; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 66; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 67; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 68; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_14001fa90(), // 70; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 71; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 72; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 73; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 74; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 75; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 76; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 77; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 78; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 79; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 80; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 81; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 82; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 83; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 84; recovered 0x14017d070
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 85; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 86; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 87; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 88; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 89; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 90; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 91; recovered 0x14034bdb0
 Owned_Component_Method_14017d070(), // 92; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 93; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 94; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 95; recovered 0x14013b7d0
 Owned_Component_Method_140350e90(), // 96; recovered 0x140350e90
 };return table;}
void** Icon_Table() noexcept {static void* table[]={
 Owned_Component_Method_14001fa90(), // 0; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Initialize_Gadget_Managers_TR), // 1; recovered 0x1403542a0
 Owned_Component_Method_140351930(), // 2; recovered 0x140351930
 Owned_Component_Method_14001fa90(), // 3; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0x17c>)), // 4; recovered 0x1403549f0
 Owned_Component_Method_14001fa90(), // 5; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 6; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 7; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x178>)), // 8; recovered 0x140353340
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0x270, 5>)), // 9; recovered 0x140350e70
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 reinterpret_cast<void*>(&leaf::IconComponentClass_Update_NP), // 11; recovered 0x140350360
 Owned_Component_Method_14001fa90(), // 12; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::IconComponentClass_Render_RK), // 13; recovered 0x14034edd0
 Owned_Component_Method_14001fa90(), // 14; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Shifted_Flag_SC), // 15; recovered 0x14034cda0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 2>)), // 16; recovered 0x14034b7c0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 3>)), // 17; recovered 0x1403527b0
 Owned_Component_Method_14013b7d0(), // 18; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 19; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Component_Texture_TT), // 20; recovered 0x140352d80
 reinterpret_cast<void*>(&leaf::IconComponentClass_Set_Texture_MW), // 21; recovered 0x140351bb0
 Owned_Component_Method_14013b7d0(), // 22; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 23; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 24; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 25; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 26; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 27; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 28; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 29; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 30; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Field_Address<0xc8>)), // 31; recovered 0x14034bf80
 Owned_Component_Method_14017d070(), // 32; recovered 0x14017d070
 reinterpret_cast<void*>(&leaf::Get_Low_Flag_SE), // 33; recovered 0x14034c370
 reinterpret_cast<void*>(&leaf::IconComponentClass_Set_Flashing), // 34; recovered 0x1403513f0
 reinterpret_cast<void*>(&leaf::Activate_Scale_Up_SW), // 35; recovered 0x140350df0
 reinterpret_cast<void*>(&leaf::Set_Control_Style_RI), // 36; recovered 0x14034bb80
 Owned_Component_Method_14001fa90(), // 37; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 38; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 39; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 40; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 41; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 42; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 43; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 44; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 45; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 46; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 47; recovered 0x14013b7d0
 Owned_Component_Method_14017d070(), // 48; recovered 0x14017d070
 Owned_Component_Method_14017dc70(), // 49; recovered 0x14017dc70
 Owned_Component_Method_14001fa90(), // 50; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 51; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 52; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 53; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 54; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 55; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xb8>)), // 56; recovered 0x140350ec0
 Owned_Component_Method_14001fa90(), // 57; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 58; recovered 0x14001fa90
 Owned_Component_Method_14006c530(), // 59; recovered 0x14006c530
 Owned_Component_Method_14017d070(), // 60; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 61; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 62; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 63; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 64; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 65; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 66; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 67; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 68; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_14001fa90(), // 70; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 71; recovered 0x14017d070
 Owned_Component_Method_140353300(), // 72; recovered 0x140353300
 Owned_Component_Method_14001fa90(), // 73; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 74; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 75; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Field_Address<0x148>)), // 76; recovered 0x14034c290
 Owned_Component_Method_14017d070(), // 77; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 78; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 79; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 80; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 81; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 82; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 83; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 84; recovered 0x14017d070
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x15c, 0x178>)), // 85; recovered 0x14034c300
 Owned_Component_Method_14034bf90(), // 86; recovered 0x14034bf90
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 87; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 88; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 89; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 90; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 91; recovered 0x14034bdb0
 Owned_Component_Method_14017d070(), // 92; recovered 0x14017d070
 Owned_Component_Method_14034d900(), // 93; recovered 0x14034d900
 reinterpret_cast<void*>(&leaf::Clear_Component_Flag40_SD), // 94; recovered 0x140355170
 reinterpret_cast<void*>(&leaf::Get_State_Bit_Six_SF), // 95; recovered 0x14034ce10
 Owned_Component_Method_14001fa90(), // 96; recovered 0x14001fa90
 };return table;}
void** Button_Table() noexcept {static void* table[]={
 Owned_Component_Method_14001fa90(), // 0; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Setup_Text_Style_TI), // 1; recovered 0x140353f40
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Color), // 2; recovered 0x140351750
 Owned_Component_Method_140351140(), // 3; recovered 0x140351140
 Owned_Component_Method_1403549a0(), // 4; recovered 0x1403549a0
 Owned_Component_Method_14001fa90(), // 5; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x4e0>)), // 6; recovered 0x1403535c0
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x300>)), // 7; recovered 0x1403511b0
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x178>)), // 8; recovered 0x140353340
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0x270, 5>)), // 9; recovered 0x140350e70
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 reinterpret_cast<void*>(&leaf::Update_Widget_Animation_XU), // 11; recovered 0x14034ff70
 Owned_Component_Method_14001fa90(), // 12; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Render_Text_Control_TI), // 13; recovered 0x14034e280
 Owned_Component_Method_14001fa90(), // 14; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Shifted_Flag_SC), // 15; recovered 0x14034cda0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Disabled_MA), // 16; recovered 0x14034b7e0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Pressed), // 17; recovered 0x1403527d0
 reinterpret_cast<void*>(&leaf::Update_State_Label_SI), // 18; recovered 0x14034b8d0
 reinterpret_cast<void*>(&leaf::Reset_State_Three_RV), // 19; recovered 0x140355190
 reinterpret_cast<void*>(&leaf::Set_Component_Texture_TT), // 20; recovered 0x140352d80
 reinterpret_cast<void*>(&leaf::IconComponentClass_Set_Texture_MW), // 21; recovered 0x140351bb0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Normal_Texture), // 22; recovered 0x140351050
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Highlight_Texture), // 23; recovered 0x1403535d0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Disabled_Texture), // 24; recovered 0x140354670
 Owned_Component_Method_14001fa90(), // 25; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Overlay_Texture), // 26; recovered 0x1403534c0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Pressed_Texture), // 27; recovered 0x140354b80
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Selected_Texture), // 28; recovered 0x1403539d0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Alternate_Texture), // 29; recovered 0x1403538d0
 Owned_Component_Method_1403515d0(), // 30; recovered 0x1403515d0
 reinterpret_cast<void*>(&(tiny::Field_Address<0xc8>)), // 31; recovered 0x14034bf80
 Owned_Component_Method_14034bf60(), // 32; recovered 0x14034bf60
 reinterpret_cast<void*>(&leaf::Get_Low_Flag_SE), // 33; recovered 0x14034c370
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Highlight), // 34; recovered 0x1403512d0
 reinterpret_cast<void*>(&leaf::Activate_Scale_Up_SW), // 35; recovered 0x140350df0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Fade_QV), // 36; recovered 0x14034bac0
 Owned_Component_Method_14001fa90(), // 37; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 38; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 39; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 40; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 41; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 42; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 43; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 44; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 45; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 46; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 47; recovered 0x14013b7d0
 Owned_Component_Method_14017d070(), // 48; recovered 0x14017d070
 Owned_Component_Method_14017dc70(), // 49; recovered 0x14017dc70
 Owned_Component_Method_14001fa90(), // 50; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 51; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 52; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 53; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 54; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 55; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xb8>)), // 56; recovered 0x140350ec0
 Owned_Component_Method_14001fa90(), // 57; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0x5f0>)), // 58; recovered 0x1403515f0
 reinterpret_cast<void*>(&(tiny::Get_Dword_Field<0x5f0>)), // 59; recovered 0x14034bee0
 Owned_Component_Method_14017d070(), // 60; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 61; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Activate_Button_YB), // 62; recovered 0x14034d470
 reinterpret_cast<void*>(&leaf::Set_Flag_Eight_SC), // 63; recovered 0x140355180
 reinterpret_cast<void*>(&leaf::Dispatch_Node_Callback_RG), // 64; recovered 0x14034cf10
 reinterpret_cast<void*>(&leaf::Select_Gadget_YC), // 65; recovered 0x14034cf90
 reinterpret_cast<void*>(&leaf::Invoke_Action_YE), // 66; recovered 0x140350cc0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Invoke_Action_LY), // 67; recovered 0x140350ca0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Notify_Changed_MG), // 68; recovered 0x1403551b0
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_140354530(), // 70; recovered 0x140354530
 reinterpret_cast<void*>(&(tiny::Field_Address<0x278>)), // 71; recovered 0x14034c8b0
 Owned_Component_Method_140353300(), // 72; recovered 0x140353300
 Owned_Component_Method_1403536f0(), // 73; recovered 0x1403536f0
 Owned_Component_Method_14017d070(), // 74; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 75; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Field_Address<0x148>)), // 76; recovered 0x14034c290
 reinterpret_cast<void*>(&(tiny::Field_Address<0x2d0>)), // 77; recovered 0x14034bd50
 Owned_Component_Method_14017d070(), // 78; recovered 0x14017d070
 reinterpret_cast<void*>(&(tiny::Field_Address<0x320>)), // 79; recovered 0x14034c5a0
 Owned_Component_Method_14034bec0(), // 80; recovered 0x14034bec0
 reinterpret_cast<void*>(&(tiny::Field_Address<0x4b0>)), // 81; recovered 0x14034c3a0
 reinterpret_cast<void*>(&(tiny::Field_Address<0x500>)), // 82; recovered 0x14034ca70
 reinterpret_cast<void*>(&(tiny::Field_Address<0x550>)), // 83; recovered 0x14034c6d0
 reinterpret_cast<void*>(&(tiny::Field_Address<0x5a0>)), // 84; recovered 0x14034c680
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x15c, 0x178>)), // 85; recovered 0x14034c300
 Owned_Component_Method_14034bf90(), // 86; recovered 0x14034bf90
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x284, 0x1, 0x2e4, 0x300>)), // 87; recovered 0x14034bdc0
 Owned_Component_Method_14034ca80(), // 88; recovered 0x14034ca80
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x284, 0x40, 0x4c4, 0x4e0>)), // 89; recovered 0x14034c3b0
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x564, 0x580>)), // 90; recovered 0x14034c6e0
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x5b4, 0x5d0>)), // 91; recovered 0x14034c690
 Owned_Component_Method_14017d070(), // 92; recovered 0x14017d070
 Owned_Component_Method_14034d900(), // 93; recovered 0x14034d900
 reinterpret_cast<void*>(&leaf::Clear_Component_Flag40_SD), // 94; recovered 0x140355170
 reinterpret_cast<void*>(&leaf::Get_State_Bit_Six_SF), // 95; recovered 0x14034ce10
 Owned_Component_Method_14001fa90(), // 96; recovered 0x14001fa90
 };return table;}
void** Text_Table() noexcept {static void* table[]={
 reinterpret_cast<void*>(&leaf::TextComponent_Clear_RA), // 0; recovered 0x140355020
 reinterpret_cast<void*>(&(tiny::Set_Qword_Field<0x88>)), // 1; recovered 0x140353f30
 Owned_Component_Method_14001fa90(), // 2; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 3; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xf4>)), // 4; recovered 0x140354a50
 Owned_Component_Method_14001fa90(), // 5; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 6; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 7; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 8; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 9; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 Owned_Component_Method_140350910(), // 11; recovered 0x140350910
 Owned_Component_Method_14001fa90(), // 12; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::TextComponentClass_Queue_Draw_NJ), // 13; recovered 0x14034f8f0
 Owned_Component_Method_14001fa90(), // 14; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Shifted_Flag_SC), // 15; recovered 0x14034cda0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 2>)), // 16; recovered 0x14034b7c0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 3>)), // 17; recovered 0x1403527b0
 Owned_Component_Method_14013b7d0(), // 18; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 19; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 20; recovered 0x14013b7d0
 Owned_Component_Method_140351b90(), // 21; recovered 0x140351b90
 Owned_Component_Method_14013b7d0(), // 22; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 23; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 24; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 25; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 26; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 27; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 28; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 29; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 30; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 31; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 32; recovered 0x14017d070
 Owned_Component_Method_14013b7d0(), // 33; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 34; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 35; recovered 0x14001fa90
 Owned_Component_Method_14034bd20(), // 36; recovered 0x14034bd20
 reinterpret_cast<void*>(&leaf::Set_Owner_Colour_RW), // 37; recovered 0x140354a90
 reinterpret_cast<void*>(&(tiny::Set_Qword_Field<0x168>)), // 38; recovered 0x140354ac0
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x108>)), // 39; recovered 0x140354b70
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0x10c>)), // 40; recovered 0x140354520
 reinterpret_cast<void*>(&leaf::Set_Component_Text_WO), // 41; recovered 0x140352250
 reinterpret_cast<void*>(&leaf::TextComponentClass_Refresh_Text_LZ), // 42; recovered 0x140350c70
 Owned_Component_Method_14017d070(), // 43; recovered 0x14017d070
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0x170>)), // 44; recovered 0x140354ae0
 Owned_Component_Method_140354b20(), // 45; recovered 0x140354b20
 Owned_Component_Method_14001fa90(), // 46; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 47; recovered 0x14013b7d0
 reinterpret_cast<void*>(&(tiny::Get_Qword_Field<0x168>)), // 48; recovered 0x14034c120
 Owned_Component_Method_14017dc70(), // 49; recovered 0x14017dc70
 Owned_Component_Method_14001fa90(), // 50; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Get_Byte_Field<0x17d>)), // 51; recovered 0x14034c390
 reinterpret_cast<void*>(&(tiny::Set_Byte_Field<0x17d>)), // 52; recovered 0x140353490
 reinterpret_cast<void*>(&(tiny::Get_Byte_Field<0x17e>)), // 53; recovered 0x14034c8d0
 reinterpret_cast<void*>(&(tiny::Set_Byte_Field<0x17e>)), // 54; recovered 0x140354560
 Owned_Component_Method_14001fa90(), // 55; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xb8>)), // 56; recovered 0x140350ec0
 reinterpret_cast<void*>(&leaf::Wrap_Text_Component_WK), // 57; recovered 0x140355100
 Owned_Component_Method_14001fa90(), // 58; recovered 0x14001fa90
 Owned_Component_Method_14006c530(), // 59; recovered 0x14006c530
 Owned_Component_Method_14017d070(), // 60; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 61; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 62; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 63; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 64; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 65; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 66; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 67; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 68; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_14001fa90(), // 70; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 71; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 72; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 73; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 74; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 75; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 76; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 77; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 78; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 79; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 80; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 81; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 82; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 83; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 84; recovered 0x14017d070
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 85; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 86; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 87; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 88; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 89; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 90; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 91; recovered 0x14034bdb0
 Owned_Component_Method_14017d070(), // 92; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 93; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 94; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 95; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 96; recovered 0x14001fa90
 };return table;}
void** TextButton_Table() noexcept {static void* table[]={
 reinterpret_cast<void*>(&leaf::Destroy_Strategic_UI_Members_VR), // 0; recovered 0x140354f30
 reinterpret_cast<void*>(&leaf::Setup_Text_Rectangle_TN), // 1; recovered 0x1403543c0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Color), // 2; recovered 0x140351750
 Owned_Component_Method_140351140(), // 3; recovered 0x140351140
 Owned_Component_Method_140354a00(), // 4; recovered 0x140354a00
 Owned_Component_Method_14001fa90(), // 5; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x4e0>)), // 6; recovered 0x1403535c0
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x300>)), // 7; recovered 0x1403511b0
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x178>)), // 8; recovered 0x140353340
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0x270, 5>)), // 9; recovered 0x140350e70
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 reinterpret_cast<void*>(&leaf::Update_Blink_Widget_YC), // 11; recovered 0x140350840
 Owned_Component_Method_14001fa90(), // 12; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Render_Text_Button_Overlay_TM), // 13; recovered 0x14034f160
 Owned_Component_Method_14001fa90(), // 14; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Shifted_Flag_SC), // 15; recovered 0x14034cda0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Disabled_MA), // 16; recovered 0x14034b7e0
 reinterpret_cast<void*>(&leaf::Set_Button_Overlay_WM), // 17; recovered 0x140352880
 reinterpret_cast<void*>(&leaf::Update_State_Label_SI), // 18; recovered 0x14034b8d0
 reinterpret_cast<void*>(&leaf::Reset_State_Three_RV), // 19; recovered 0x140355190
 reinterpret_cast<void*>(&leaf::Set_Component_Texture_TT), // 20; recovered 0x140352d80
 reinterpret_cast<void*>(&leaf::IconComponentClass_Set_Texture_MW), // 21; recovered 0x140351bb0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Normal_Texture), // 22; recovered 0x140351050
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Highlight_Texture), // 23; recovered 0x1403535d0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Disabled_Texture), // 24; recovered 0x140354670
 Owned_Component_Method_14001fa90(), // 25; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Overlay_Texture), // 26; recovered 0x1403534c0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Pressed_Texture), // 27; recovered 0x140354b80
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Selected_Texture), // 28; recovered 0x1403539d0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Set_Alternate_Texture), // 29; recovered 0x1403538d0
 Owned_Component_Method_1403515d0(), // 30; recovered 0x1403515d0
 reinterpret_cast<void*>(&(tiny::Field_Address<0xc8>)), // 31; recovered 0x14034bf80
 Owned_Component_Method_14034bf60(), // 32; recovered 0x14034bf60
 reinterpret_cast<void*>(&leaf::Get_Low_Flag_SE), // 33; recovered 0x14034c370
 reinterpret_cast<void*>(&leaf::TextButtonComponentClass_Set_Blink), // 34; recovered 0x1403514c0
 reinterpret_cast<void*>(&leaf::Activate_Scale_Up_SW), // 35; recovered 0x140350df0
 reinterpret_cast<void*>(&leaf::TextButtonComponentClass_Set_Fade_QV), // 36; recovered 0x14034bc60
 Owned_Component_Method_140354a60(), // 37; recovered 0x140354a60
 reinterpret_cast<void*>(&(tiny::Set_Qword_Field<0x7a8>)), // 38; recovered 0x140354ab0
 reinterpret_cast<void*>(&(tiny::Set_Float_Field<0x6a8>)), // 39; recovered 0x140354b60
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0x6ac>)), // 40; recovered 0x140354510
 reinterpret_cast<void*>(&leaf::Set_Widget_Text_WW), // 41; recovered 0x140351d50
 Owned_Component_Method_140350c10(), // 42; recovered 0x140350c10
 reinterpret_cast<void*>(&(tiny::Field_Address<0x608>)), // 43; recovered 0x14034c100
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0x7b0>)), // 44; recovered 0x140354ad0
 Owned_Component_Method_14001fa90(), // 45; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Text_Editing_TI), // 46; recovered 0x140352c90
 reinterpret_cast<void*>(&leaf::Handle_Text_Button_Key_UI), // 47; recovered 0x14034cad0
 reinterpret_cast<void*>(&(tiny::Get_Qword_Field<0x7a8>)), // 48; recovered 0x14034c110
 reinterpret_cast<void*>(&(tiny::Get_Byte_Field<0x7dd>)), // 49; recovered 0x140354e40
 Owned_Component_Method_140354760(), // 50; recovered 0x140354760
 reinterpret_cast<void*>(&(tiny::Get_Byte_Field<0x7df>)), // 51; recovered 0x14034c380
 reinterpret_cast<void*>(&(tiny::Set_Byte_Field<0x7df>)), // 52; recovered 0x140353480
 reinterpret_cast<void*>(&(tiny::Get_Byte_Field<0x7e0>)), // 53; recovered 0x14034c8c0
 reinterpret_cast<void*>(&(tiny::Set_Byte_Field<0x7e0>)), // 54; recovered 0x140354550
 Owned_Component_Method_140354b40(), // 55; recovered 0x140354b40
 reinterpret_cast<void*>(&leaf::Set_GUI_Font_Index_WC), // 56; recovered 0x140350ed0
 reinterpret_cast<void*>(&leaf::Wrap_Text_Button_WA), // 57; recovered 0x140355090
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0x5f0>)), // 58; recovered 0x1403515f0
 reinterpret_cast<void*>(&(tiny::Get_Dword_Field<0x5f0>)), // 59; recovered 0x14034bee0
 reinterpret_cast<void*>(&(tiny::Get_Dword_Field<0x7d8>)), // 60; recovered 0x14034c9b0
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0x7d8>)), // 61; recovered 0x1403547b0
 reinterpret_cast<void*>(&leaf::Activate_Button_YB), // 62; recovered 0x14034d470
 reinterpret_cast<void*>(&leaf::Set_Flag_Eight_SC), // 63; recovered 0x140355180
 reinterpret_cast<void*>(&leaf::Dispatch_Node_Callback_RG), // 64; recovered 0x14034cf10
 reinterpret_cast<void*>(&leaf::Select_Gadget_YC), // 65; recovered 0x14034cf90
 reinterpret_cast<void*>(&leaf::Invoke_Action_YE), // 66; recovered 0x140350cc0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Invoke_Action_LY), // 67; recovered 0x140350ca0
 reinterpret_cast<void*>(&leaf::ButtonComponentClass_Notify_Changed_MG), // 68; recovered 0x1403551b0
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_140354530(), // 70; recovered 0x140354530
 reinterpret_cast<void*>(&(tiny::Field_Address<0x278>)), // 71; recovered 0x14034c8b0
 Owned_Component_Method_140353300(), // 72; recovered 0x140353300
 Owned_Component_Method_1403536f0(), // 73; recovered 0x1403536f0
 Owned_Component_Method_14017d070(), // 74; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 75; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Field_Address<0x148>)), // 76; recovered 0x14034c290
 reinterpret_cast<void*>(&(tiny::Field_Address<0x2d0>)), // 77; recovered 0x14034bd50
 Owned_Component_Method_14034ca00(), // 78; recovered 0x14034ca00
 reinterpret_cast<void*>(&(tiny::Field_Address<0x320>)), // 79; recovered 0x14034c5a0
 Owned_Component_Method_14034bec0(), // 80; recovered 0x14034bec0
 reinterpret_cast<void*>(&(tiny::Field_Address<0x4b0>)), // 81; recovered 0x14034c3a0
 reinterpret_cast<void*>(&(tiny::Field_Address<0x500>)), // 82; recovered 0x14034ca70
 reinterpret_cast<void*>(&(tiny::Field_Address<0x550>)), // 83; recovered 0x14034c6d0
 reinterpret_cast<void*>(&(tiny::Field_Address<0x5a0>)), // 84; recovered 0x14034c680
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x15c, 0x178>)), // 85; recovered 0x14034c300
 Owned_Component_Method_14034bf90(), // 86; recovered 0x14034bf90
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x284, 0x1, 0x2e4, 0x300>)), // 87; recovered 0x14034bdc0
 Owned_Component_Method_14034ca80(), // 88; recovered 0x14034ca80
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x284, 0x40, 0x4c4, 0x4e0>)), // 89; recovered 0x14034c3b0
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x564, 0x580>)), // 90; recovered 0x14034c6e0
 reinterpret_cast<void*>(&(statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x5b4, 0x5d0>)), // 91; recovered 0x14034c690
 reinterpret_cast<void*>(&(tiny::Get_Qword_Field<0x600>)), // 92; recovered 0x14034c1c0
 Owned_Component_Method_14034d900(), // 93; recovered 0x14034d900
 reinterpret_cast<void*>(&leaf::Clear_Component_Flag40_SD), // 94; recovered 0x140355170
 reinterpret_cast<void*>(&leaf::Get_State_Bit_Six_SF), // 95; recovered 0x14034ce10
 Owned_Component_Method_14001fa90(), // 96; recovered 0x14001fa90
 Owned_Component_Method_140354af0(), // 97; recovered 0x140354af0
 };return table;}
void** Model_Table() noexcept {static void* table[]={
 Owned_Component_Method_140354e80(), // 0; recovered 0x140354e80
 reinterpret_cast<void*>(&(tiny::Set_Qword_Field<0x88>)), // 1; recovered 0x140353f30
 Owned_Component_Method_14001fa90(), // 2; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 3; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 4; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 5; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 6; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 7; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 8; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 9; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 Owned_Component_Method_14001fa90(), // 11; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::ModelComponentClass_Update_Screen_Bounds_ON), // 12; recovered 0x14034fb10
 Owned_Component_Method_14001fa90(), // 13; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Destroy_Model_Component_Virtual_SD), // 14; recovered 0x140350c00
 reinterpret_cast<void*>(&leaf::Set_Shifted_Flag_SC), // 15; recovered 0x14034cda0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 2>)), // 16; recovered 0x14034b7c0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 3>)), // 17; recovered 0x1403527b0
 Owned_Component_Method_14013b7d0(), // 18; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 19; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 20; recovered 0x14013b7d0
 Owned_Component_Method_140351b90(), // 21; recovered 0x140351b90
 Owned_Component_Method_14013b7d0(), // 22; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 23; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 24; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 25; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 26; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 27; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 28; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 29; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 30; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 31; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 32; recovered 0x14017d070
 Owned_Component_Method_14013b7d0(), // 33; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 34; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 35; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 36; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 37; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 38; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 39; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 40; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 41; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 42; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 43; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 44; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 45; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 46; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 47; recovered 0x14013b7d0
 Owned_Component_Method_14017d070(), // 48; recovered 0x14017d070
 Owned_Component_Method_14017dc70(), // 49; recovered 0x14017dc70
 Owned_Component_Method_14001fa90(), // 50; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 51; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 52; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 53; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 54; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 55; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xb8>)), // 56; recovered 0x140350ec0
 Owned_Component_Method_14001fa90(), // 57; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 58; recovered 0x14001fa90
 Owned_Component_Method_14006c530(), // 59; recovered 0x14006c530
 Owned_Component_Method_14017d070(), // 60; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 61; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 62; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 63; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 64; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::ModelComponentClass_Activate_LZ), // 65; recovered 0x14034d1b0
 Owned_Component_Method_14001fa90(), // 66; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 67; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 68; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_14001fa90(), // 70; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 71; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 72; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 73; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::ModelComponent_Query_QW), // 74; recovered 0x14034bef0
 reinterpret_cast<void*>(&leaf::Set_Record_Flag_SB), // 75; recovered 0x14034d460
 Owned_Component_Method_14017d070(), // 76; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 77; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 78; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 79; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 80; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 81; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 82; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 83; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 84; recovered 0x14017d070
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 85; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 86; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 87; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 88; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 89; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 90; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 91; recovered 0x14034bdb0
 Owned_Component_Method_14017d070(), // 92; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 93; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 94; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 95; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 96; recovered 0x14001fa90
 };return table;}
void** Bar_Table() noexcept {static void* table[]={
 Owned_Component_Method_140354e50(), // 0; recovered 0x140354e50
 reinterpret_cast<void*>(&leaf::Initialize_Component_Quads_SV), // 1; recovered 0x140353ae0
 Owned_Component_Method_140351600(), // 2; recovered 0x140351600
 Owned_Component_Method_14001fa90(), // 3; recovered 0x14001fa90
 Owned_Component_Method_140354880(), // 4; recovered 0x140354880
 Owned_Component_Method_140354570(), // 5; recovered 0x140354570
 Owned_Component_Method_14001fa90(), // 6; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 7; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 8; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 9; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 Owned_Component_Method_14034fd80(), // 11; recovered 0x14034fd80
 Owned_Component_Method_14001fa90(), // 12; recovered 0x14001fa90
 Owned_Component_Method_14034da70(), // 13; recovered 0x14034da70
 Owned_Component_Method_14001fa90(), // 14; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Shifted_Flag_SC), // 15; recovered 0x14034cda0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 2>)), // 16; recovered 0x14034b7c0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 3>)), // 17; recovered 0x1403527b0
 Owned_Component_Method_14013b7d0(), // 18; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 19; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 20; recovered 0x14013b7d0
 Owned_Component_Method_140351b90(), // 21; recovered 0x140351b90
 Owned_Component_Method_14013b7d0(), // 22; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 23; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 24; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 25; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 26; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 27; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 28; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 29; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 30; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 31; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 32; recovered 0x14017d070
 Owned_Component_Method_14013b7d0(), // 33; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 34; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 35; recovered 0x14001fa90
 Owned_Component_Method_14034ba50(), // 36; recovered 0x14034ba50
 Owned_Component_Method_14001fa90(), // 37; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 38; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 39; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 40; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 41; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 42; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 43; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 44; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 45; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 46; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 47; recovered 0x14013b7d0
 Owned_Component_Method_14017d070(), // 48; recovered 0x14017d070
 Owned_Component_Method_14017dc70(), // 49; recovered 0x14017dc70
 Owned_Component_Method_14001fa90(), // 50; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 51; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 52; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 53; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 54; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 55; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xb8>)), // 56; recovered 0x140350ec0
 Owned_Component_Method_14001fa90(), // 57; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 58; recovered 0x14001fa90
 Owned_Component_Method_14006c530(), // 59; recovered 0x14006c530
 Owned_Component_Method_14017d070(), // 60; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 61; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 62; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 63; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 64; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 65; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 66; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 67; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 68; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_14001fa90(), // 70; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 71; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 72; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 73; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 74; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 75; recovered 0x14001fa90
 Owned_Component_Method_14034c250(), // 76; recovered 0x14034c250
 Owned_Component_Method_14017d070(), // 77; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 78; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 79; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 80; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 81; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 82; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 83; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 84; recovered 0x14017d070
 Owned_Component_Method_14034c2a0(), // 85; recovered 0x14034c2a0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 86; recovered 0x14034bdb0
 Owned_Component_Method_14034bd60(), // 87; recovered 0x14034bd60
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 88; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 89; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 90; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 91; recovered 0x14034bdb0
 Owned_Component_Method_14017d070(), // 92; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 93; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 94; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 95; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 96; recovered 0x14001fa90
 };return table;}
void** Select_Table() noexcept {static void* table[]={
 Owned_Component_Method_14001fa90(), // 0; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Qword_Field<0x88>)), // 1; recovered 0x140353f30
 Owned_Component_Method_14001fa90(), // 2; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 3; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 4; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 5; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 6; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 7; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 8; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 9; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Get_Cursor_Position_SP), // 10; recovered 0x14034c7a0
 Owned_Component_Method_14001fa90(), // 11; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 12; recovered 0x14001fa90
 Owned_Component_Method_14034f140(), // 13; recovered 0x14034f140
 Owned_Component_Method_14001fa90(), // 14; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Set_Shifted_Flag_SC), // 15; recovered 0x14034cda0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 2>)), // 16; recovered 0x14034b7c0
 reinterpret_cast<void*>(&(statics::Set_Bit_Flag<0xc0, 3>)), // 17; recovered 0x1403527b0
 Owned_Component_Method_14013b7d0(), // 18; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 19; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 20; recovered 0x14013b7d0
 Owned_Component_Method_140351b90(), // 21; recovered 0x140351b90
 Owned_Component_Method_14013b7d0(), // 22; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 23; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 24; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 25; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 26; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 27; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 28; recovered 0x14013b7d0
 Owned_Component_Method_14013b7d0(), // 29; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 30; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 31; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 32; recovered 0x14017d070
 Owned_Component_Method_14013b7d0(), // 33; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 34; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 35; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 36; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 37; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 38; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 39; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 40; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 41; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 42; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 43; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 44; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 45; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 46; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 47; recovered 0x14013b7d0
 Owned_Component_Method_14017d070(), // 48; recovered 0x14017d070
 Owned_Component_Method_14017dc70(), // 49; recovered 0x14017dc70
 Owned_Component_Method_14001fa90(), // 50; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 51; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 52; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 53; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 54; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 55; recovered 0x14001fa90
 reinterpret_cast<void*>(&(tiny::Set_Dword_Field<0xb8>)), // 56; recovered 0x140350ec0
 Owned_Component_Method_14001fa90(), // 57; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 58; recovered 0x14001fa90
 Owned_Component_Method_14006c530(), // 59; recovered 0x14006c530
 Owned_Component_Method_14017d070(), // 60; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 61; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 62; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 63; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 64; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 65; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 66; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 67; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 68; recovered 0x14001fa90
 reinterpret_cast<void*>(&leaf::Drop_Fleet_YD), // 69; recovered 0x14034d940
 Owned_Component_Method_14001fa90(), // 70; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 71; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 72; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 73; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 74; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 75; recovered 0x14001fa90
 Owned_Component_Method_14017d070(), // 76; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 77; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 78; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 79; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 80; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 81; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 82; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 83; recovered 0x14017d070
 Owned_Component_Method_14017d070(), // 84; recovered 0x14017d070
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 85; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 86; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 87; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 88; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 89; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 90; recovered 0x14034bdb0
 reinterpret_cast<void*>(&leaf::BaseComponent_Clear_Output_RX), // 91; recovered 0x14034bdb0
 Owned_Component_Method_14017d070(), // 92; recovered 0x14017d070
 Owned_Component_Method_14001fa90(), // 93; recovered 0x14001fa90
 Owned_Component_Method_14001fa90(), // 94; recovered 0x14001fa90
 Owned_Component_Method_14013b7d0(), // 95; recovered 0x14013b7d0
 Owned_Component_Method_14001fa90(), // 96; recovered 0x14001fa90
 };return table;}
}
void** Component_Table(Component_Kind kind) noexcept {switch(kind){
case Component_Kind::Base:return Base_Table();
case Component_Kind::Shell:return Shell_Table();
case Component_Kind::Icon:return Icon_Table();
case Component_Kind::Button:return Button_Table();
case Component_Kind::Text:return Text_Table();
case Component_Kind::TextButton:return TextButton_Table();
case Component_Kind::Model:return Model_Table();
case Component_Kind::Bar:return Bar_Table();
case Component_Kind::Select:return Select_Table();
}return nullptr;}
void Install_Component_Table(void* p,Component_Kind kind) noexcept {*static_cast<void***>(p)=Component_Table(kind);}
Component_Kind Component_Table_Kind(const void* p){auto* table=*static_cast<void* const* const*>(p);for(unsigned i=0;i<9;++i)if(table==Component_Table(static_cast<Component_Kind>(i)))return static_cast<Component_Kind>(i);throw std::logic_error("Unknown component table");}
std::size_t Component_Allocation_Size(Component_Kind kind) noexcept {constexpr std::size_t bytes[]={0xc8,0xd8,0x278,0x600,0x180,0x7e8,0xd0,0x300,0x178};return bytes[static_cast<unsigned>(kind)];}
}
