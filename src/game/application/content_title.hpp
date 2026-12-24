#pragma once

namespace engine::application {
// Configured once at startup, before the content manager loads any assets.
enum class Content_Title { Expansion, Base };
inline Content_Title current_title=Content_Title::Expansion;
inline bool Base_Title(){return current_title==Content_Title::Base;}
}
