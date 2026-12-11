#include "painter.h"

namespace launcher {


// About: what this is, its version and licence, the legal note (the README's words)
// Controls: keys pressed into the Xbox pad, and the PC pad's buttons remapped (hayabusa.ini kb_*, padmap_*; the game
// program's input/padkeys.cpp). Saved like the other settings pages.
void Painter::controls_page()
{
    D2D1_RECT_F c;
    settings_page(Str::NavControls, g.ctl_tab ? Str::PadCard : Str::KeyboardCard, 10, &c);
    segmented(kHitCtlTab, c.right - 26 - 2 * 110 - 6, c.top + 12, {S(Str::KeyboardCard), S(Str::PadCard)}, g.ctl_tab, [](int i) { g.ctl_tab = i; }, 110);
    const float top = c.top + 52, rh = 32;
    if (g.ctl_tab == 0) {
        for (int i = 0; i < padlayout::kInputs; i++) {
            int col = i < 12 ? 0 : 1, row = i % 12;
            float x = c.left + 26 + col * 390, y = top + row * rh;
            text(S((Str)((int)Str::InA + i)), {x, y, x + 150, y + 28}, 13, kAsh, 1.0f, DWRITE_FONT_WEIGHT_NORMAL, nullptr,
                 DWRITE_TEXT_ALIGNMENT_LEADING, 0.0f, true);
            for (int s = 0; s < 2; s++) {
                D2D1_RECT_F r = {x + 160 + s * 92, y + 1, x + 160 + s * 92 + 84, y + 27};
                int id = kHitKey + i * 2 + s;
                bool cap = g.capture == i * 2 + s, hov = g.hover == id;
                g_hits.push_back({id, r, [id] {
                                      g.capture = id - kHitKey; // waits for a key
                                      SetFocus(g.hwnd);
                                  }});
                fill(r, cap ? kBlood : hov ? kInk3 : kInk, cap ? 0.3f : 0.9f, 3);
                stroke(r, cap || hov ? kGold : kInk3, 1.0f, 3);
                uint16_t k = kb_key(i, s);
                text(cap ? S(Str::PressKey) : k ? keys::display(k) : L"\u2014", r, 12.5f, cap ? kGold : k ? kBone : kAsh,
                     k || cap ? 1.0f : 0.5f, DWRITE_FONT_WEIGHT_NORMAL, nullptr, DWRITE_TEXT_ALIGNMENT_CENTER, 0.0f, true);
            }
        }
        text(S(Str::KeyHint), {c.left, c.bottom + 8, c.right, c.bottom + 30}, 12, kAsh, 0.8f);
    } else {
        std::vector<ListRow> sources;
        for (int b = 0; b < padlayout::kButtons; b++) sources.push_back({S((Str)((int)Str::InA + b))});
        for (int i = padlayout::kButtons - 1; i >= 0; i--) { // drawn bottom up: an open list lies over the rows below it
            int col = i < 6 ? 0 : 1, row = i % 6;
            float x = c.left + 26 + col * 390, y = top + row * 52;
            text(S((Str)((int)Str::InA + i)), {x, y, x + 150, y + 30}, 13, kAsh);
            int src = pad_source(i);
            drop_list(kHitPadMap + i * 16, x + 160, y - 1, {200, 200, 0, 0}, sources[src], sources, src, L"", [i](int row) {
                if (row >= 0 && row < padlayout::kButtons) game_ini_set((std::string("padmap_") + padlayout::kIni[i]).c_str(), padlayout::kIni[row]);
            });
            if (src != i) text(S(Str::PadChanged), {x + 160, y + 32, x + 370, y + 50}, 11.5f, kGold, 0.9f);
        }
        text(S(Str::PadHint), {c.left, c.bottom + 8, c.right, c.bottom + 30}, 12, kAsh, 0.8f);
    }
}

} // namespace launcher
