#pragma once
// Native game-evaluator callback facade; original private owner is unchanged.
namespace leaf {bool Player_Subject_Matches_Target_HY(void*,void*,double*);}
namespace leaf { bool Game_Mode_Flags_HY(void*,void*,double*); }
namespace leaf {bool Tactical_Unit_Child_Ratio_HY(void*,void*,double*);bool Tactical_Unit_Speed_HY(void*,void*,double*);bool Tactical_Unit_Flag_HY(void*,void*,double*);}
namespace leaf {bool Ship_Subobject_Flag_HY(void*,void*,double*);}
