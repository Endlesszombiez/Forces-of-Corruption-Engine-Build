#include "game/text/text_crawl.hpp"
#include "game/text/raster_font.hpp"
#include "game/render/pixel_texture.hpp"
#include "game/render/texture.hpp"
#include "game/localization/database.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <string>

namespace engine::text {
namespace {
// Each crawl owns a pair of alTexture references. The localized strings and
// language descriptor remain owned by their databases.
struct Surface {
    Raster_Font Font{};
    HDC DC = nullptr;
    HBITMAP Bitmap = nullptr;
    Surface() { Construct_Raster_Font(&Font); }
    ~Surface() {
        if (DC) DeleteDC(DC);
        if (Bitmap) DeleteObject(Bitmap);
        Destroy_Raster_Font(&Font);
    }
};

void Build_Texture(Text_Crawl& crawl, bool header) {
    auto* data = static_cast<Crawl_Data*>(crawl.Current);
    if (!data || (header && !data->Header)) return;
    const auto& lines = header ? data->HeaderLines : data->Lines;
    const auto& face = header ? data->HeaderFont : data->Font;
    const auto* size = header ? data->ValuesE8 : data->ValuesA0;
    const auto* style = data->Values178 + (header ? 6 : 4);
    const float stretch = std::bit_cast<float>(style[0]);
    const int padding = std::bit_cast<int>(style[1]);
    if (!lines.Data || !size[0] || size[0] > 1024 || !size[1] || size[1] > 8192 ||
        !size[2] || size[2] > 8192 || !std::isfinite(stretch) || stretch <= 0) return;

    std::wstring text;
    for (int i = 0; i < lines.Count; ++i) {
        const auto* value = localization::Find_Name(localization::Master_As<localization::Database>(),
                                                    lines.Data[i].c_str());
        if (value->empty()) continue;
        if (!text.empty()) text += L"\n\n";
        text.append(*value);
    }
    if (text.empty()) return;

    Surface surface;
    const int width = size[1], height = size[2];
    const int language = localization::Current_As<int>();
    if (!leaf::Load_Windows_Font_VO(&surface.Font, language, &face, size[0], 0, 0, 1, stretch)) return;
    surface.DC = CreateCompatibleDC(nullptr);
    if (!surface.DC) return;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    surface.Bitmap = CreateDIBSection(surface.DC, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!surface.Bitmap || !bits || !SelectObject(surface.DC, surface.Bitmap) ||
        !SelectObject(surface.DC, surface.Font.Font)) return;
    std::memset(bits, 0, size_t(width) * height * 4);
    SetBkMode(surface.DC, TRANSPARENT);
    SetTextColor(surface.DC, RGB(255,255,255));
    SetTextCharacterExtra(surface.DC, padding);
    RECT area{0,0,width,height};
    if (!DrawTextW(surface.DC, text.c_str(), -1, &area, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX) ||
        !GdiFlush()) return;
    // GDI fills RGB only. Transfer glyph coverage to the material's alpha.
    auto* pixels = static_cast<std::uint32_t*>(bits);
    for (int i = 0; i < width * height; ++i) pixels[i] = (pixels[i] << 24) | 0xffffff;
    auto* texture = graphics::Create_Pixel_Texture(width, height, pixels, 0);
    if (!texture) return;
    texture->AddRef();
    void*& slot = header ? crawl.Font : crawl.Auxiliary;
    if (slot) static_cast<alD3dTexture2D*>(slot)->Release();
    slot = texture;
}

void Build_Body(void* self) { Build_Texture(*static_cast<Text_Crawl*>(self), false); }
void Build_Header(void* self) { Build_Texture(*static_cast<Text_Crawl*>(self), true); }
void Stop_Crawl(void* self) { leaf::Detach_Hero_Pair_RJ(self); }
}
REIMPL_REPLACE(0x1405d9070, Build_Body);
REIMPL_REPLACE(0x1405d9780, Build_Header);
REIMPL_REPLACE(0x1405db3d0, Stop_Crawl);
}

