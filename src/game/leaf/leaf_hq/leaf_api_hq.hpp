#pragma once
// Native game-evaluator callback facade; original private owner is unchanged.
namespace leaf {bool Tactical_Object_Type_Count_HQ(void*,void*,double*);}
namespace leaf { bool Game_Mode_Count_HQ(void*,void*,double*); }

namespace leaf {void* Script_Save_Writer_Callback_HQ() noexcept;}
