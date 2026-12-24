#pragma once
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/lua/script/lua_script.hpp"
#include <cmath>
#include <optional>

namespace engine::ai {
// The native callback writes a single owned reference, even for a wrong type.
// Consume it before the next request or VM reset. Only copied numbers escape.
class Scoring_Stat {
    void* Value=nullptr;

    bool Is(std::uintptr_t type) const {
        return Value && luascript::Is_Kind_Of(static_cast<luascript::LuaVar*>(Value),type);
    }
public:
    Scoring_Stat(void* manager,void* player,const game_stl::String& control,bool tactical) {
        leaf::Get_Game_Stat_For_Control_ID_ZB(manager,&Value,player,&control,tactical);
    }
    Scoring_Stat(const Scoring_Stat&)=delete;
    Scoring_Stat& operator=(const Scoring_Stat&)=delete;
    ~Scoring_Stat() {if(Value) static_cast<luascript::LuaVar*>(Value)->Release();}

    const game_stl::String* Title() const {
        if(!Is(luascript::type_info::kLuaString)) return nullptr;
        const auto& key=static_cast<luascript::LuaString*>(Value)->Value;
        return key.Size ? &key : nullptr;
    }
    std::optional<double> Number() const {
        if(!Is(luascript::type_info::kLuaNumber)) return {};
        const double raw=static_cast<luascript::LuaNumber*>(Value)->Value;
        if(!std::isfinite(raw)) return {};
        return raw;
    }
    std::optional<std::int32_t> Loss() const {
        auto raw=Number();
        if(!raw) return {};
        const double integral=std::trunc(*raw);
        if(integral<INT32_MIN || integral>INT32_MAX) return {};
        return static_cast<std::int32_t>(integral);
    }
    const char* Type() const {
        if(!Value) return "missing";
        if(Is(luascript::type_info::kLuaNumber)) return "number";
        if(Is(luascript::type_info::kLuaString)) return "string";
        return "other";
    }
};
}
