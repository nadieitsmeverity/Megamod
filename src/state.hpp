// MegaMobile by EJB3 - shared runtime state (uses Geode only for the save folder and PlayLayer).
#pragma once

#include <Geode/Geode.hpp>

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <vector>

#include <asp/fs/std.hpp>   // asp::fs::Path -> std::filesystem::path (Geode v6)
#include <filesystem>
#include <fstream>
#include <iterator>

#include "logic.hpp"

using namespace geode::prelude;

namespace mm {

    struct Runtime {
        Values values;
        bool loaded = false;

        SessionStats stats;
        Attempt attempt;
        bool blockedThisFrame = false;   // a death was blocked by noclip during this frame
        bool deathCounted = false;       // the death of this attempt is already in the stats

        FpsMeter meter;
        FpsSample lastFps;
        Pressure pressure = Pressure::None;
        bool ecoActive = false;
        double hudTimer = 0.0;
        Lang hudLang = Lang::En;     // language the HUD label was created with

        KeyMap keys;                 // keyboard keys given to actions
        int captureAction = -1;      // >= 0 while the menu waits for the next key press
        std::vector<StartPosObject*> startPositions;   // StartPos objects of the level, sorted by X
        int startIndex = -1;         // -1 = normal start of the level
        int pendingStart = -2;       // StartPos to apply when the game is resumed (-2 = none)

    };

    inline Runtime& rt() {
        static Runtime r;
        return r;
    }

    // The save folder as a normal std::filesystem path (in Geode 6, toStdPath() gives a Result that can fail).
    inline std::filesystem::path saveDir() {
        return geode::Mod::get()->getSaveDir().toStdPath().unwrapOr(std::filesystem::path());
    }

    inline std::filesystem::path configPath() {
        return saveDir() / "megamobile-config.txt";
    }

    inline void loadValues() {
        Runtime& r = rt();
        r.loaded = true;
        std::ifstream in(configPath());
        if (!in) return;   // first run: defaults
        std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        parse(r.values, text);
        parseKeys(r.keys, text);
    }

    inline void saveValues() {
        std::error_code ec;
        std::filesystem::create_directories(saveDir(), ec);
        std::ofstream out(configPath(), std::ios::trunc);
        if (out) out << serialize(rt().values) << serializeKeys(rt().keys);
    }

    inline Values& vals() {
        Runtime& r = rt();
        if (!r.loaded) loadValues();
        return r.values;
    }

    inline Lang lang() {
        return langOf(vals());
    }

    constexpr int kNoPendingStart = -2;

    // Defined in actions.cpp
    void toast(std::string const& text);                  // short message at the top of the screen
    void requestStartPos(int delta);                      // -1 previous, +1 next
    void applyStartIndex(PlayLayer* pl, int index);
    void applyPanic();
    void toggleFeatureByKey(int featureIndex);
    void startKeyCapture(int action);
    bool handleKey(int key, bool down, bool repeat);      // true = the key was used by the mod
    void onTouchesBegan(cocos2d::CCSet* touches);         // draws the click circles
    void showSocials(ProfilePage* page, cocos2d::CCArray* comments);   // the social icons on a profile

    // Defined in menu.cpp
    void openMenuNow();                // opens the menu that is chosen in Geode's settings
    void openMegaHackMenu();           // the MegaHack-like windows (mhmenu.cpp)
    bool megaHackOpen();
    void openClassicMenu(int tab);     // the classic popup, at a tab (menu.cpp)
    bool menuIsOpen();                 // either menu is on screen
    void refreshBallLook();
    void checkSecretTaps(cocos2d::CCSet* touches);   // 5 quick taps in the top-left corner open the menu when the ball is hidden
    void applyBallSetting();                          // shows or hides the ball after the Geode setting changed
    void notifyKeysChanged(int action, int key, int displaced);
    void notifyMenuRefresh();

    // Defined in menu.cpp: shows or hides the floating ball (it is hidden while you play a level).
    void setBallVisible(bool visible);

    // The two settings of the mod in Geode's settings.
    inline bool megaStyle() { return Mod::get()->getSettingValue<bool>("megahack-style"); }
    inline bool ballHidden() { return Mod::get()->getSettingValue<bool>("hide-button"); }

    // Our own font is used for Spanish and Russian (it has the accents and Cyrillic) and for the MegaHack-like look.
    inline bool ownFont() { return lang() != Lang::En || megaStyle(); }

    // Our own generated font shows Spanish accents and Cyrillic; English keeps the game's fonts.
    // If the generated font is not available for any reason, the game's font is used instead.
    inline CCLabelBMFont* makeLabel(char const* text, bool big) {
        CCLabelBMFont* label = nullptr;
        if (ownFont()) label = CCLabelBMFont::create(text, "MegaFont.fnt"_spr);
        if (!label) label = CCLabelBMFont::create(text, big ? "bigFont.fnt" : "chatFont.fnt");
        return label;
    }

    // Height of one line of a font, in points ("Ag" is enough: it is the line height that counts).
    inline float lineHeightOf(char const* fnt) {
        CCLabelBMFont* label = CCLabelBMFont::create("Ag", fnt);
        return label ? label->getContentSize().height : 0.f;
    }

    // Our own font is generated smaller than the game's. This factor makes its lines as tall as the game's
    // (bigFont for big text, chatFont for small text), so every language and style looks the same size.
    // It is 1 when the game's own font is in use.
    inline float fontScale(bool big = false) {
        if (!ownFont()) return 1.f;
        static float cache[2] = {0.f, 0.f};
        float& c = cache[big ? 1 : 0];
        if (c <= 0.f) {
            const float mine = lineHeightOf("MegaFont.fnt"_spr);
            const float ref = lineHeightOf(big ? "bigFont.fnt" : "chatFont.fnt");
            c = (mine > 0.f && ref > 0.f) ? std::clamp(ref / mine, 0.5f, 3.f) : 1.f;
        }
        return c;
    }

    inline char const* buttonFont() {
        return ownFont() ? "MegaFont.fnt"_spr : "bigFont.fnt";
    }

    // Cheats only act inside a level, and (by default) only in Practice or Test mode.
    inline bool cheatsOk(PlayLayer* pl) {
        if (!pl) return false;
        return cheatsAllowed(vals().on(F::PracticeOnly), pl->m_isPracticeMode, pl->m_isTestMode);
    }

    inline bool effNoShaders() {
        Runtime& r = rt();
        return vals().on(F::NoShaders) || (vals().on(F::Eco) && r.ecoActive);
    }

    inline bool effNoParticles() {
        Runtime& r = rt();
        return vals().on(F::NoParticles) || (vals().on(F::Eco) && r.ecoActive);
    }

} // namespace mm
