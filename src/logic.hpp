// MegaMobile by EJB3 - pure C++ logic (no Geode types), unit tested on any PC.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <locale>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace mm {

    // ------------------------------------------------------------------ features

    // Order here MUST match the order of kDefs below (a test checks it).
    enum class F : int {
        // Player
        Noclip, NoclipMinAcc, JumpHack, Speed, Respawn, RespawnTime,
        // Visual
        NoGlow, NoShaders, NoParticles, NoDeathFx, HidePlayer, NoCamera, NoMirror,
        // Performance
        AutoLdm, Eco, EcoTarget,
        // HUD
        HudFps, HudStats, HudAcc, HudCheats,
        // Bypass (own tab) and Misc
        UnlockIcons, UnlockShops, UnlockPaths, UnlockVault, UnlockMainLevels, UnlockMusicCustomizer, UnlockPracticeMusic, PracticeOnly, BallSize, BallOpacity, BallInPause,
        // Show clicks
        ShowClicks, ClickSize, ClickOpacity, ClickTime, ClickR, ClickG, ClickB,
        // Hidden (not shown as rows: saved position of the ball and the language)
        BallX, BallY, Language, IconLimit, Wallpaper,
        Count
    };
    constexpr int kCount = static_cast<int>(F::Count);
    constexpr int idx(F f) { return static_cast<int>(f); }

    enum class Cat { Player, Visual, Perf, Hud, Misc, Clicks, Hidden, Bypass };
    enum class Kind { Toggle, Number };

    struct FeatureDef {
        const char* key;    // key used in the config file
        const char* name;   // short name shown in the menu
        const char* desc;   // text of the "?" button
        Cat cat;
        Kind kind;
        double def, min, max, step;
    };

    inline constexpr std::array<FeatureDef, kCount> kDefs = {{
        // ---- Player
        {"noclip", "Noclip", "The player survives obstacles. Counts as a cheat.", Cat::Player, Kind::Toggle, 0, 0, 1, 1},
        {"noclip_min_acc", "Noclip min accuracy %", "If your noclip accuracy falls under this value you can die again. 0 = never die.", Cat::Player, Kind::Number, 0, 0, 100, 5},
        {"jump_hack", "Jump hack", "Lets you jump in the air. Counts as a cheat.", Cat::Player, Kind::Toggle, 0, 0, 1, 1},
        {"speed", "Game speed", "Slow motion for practice, from 0.10 to 1.00. Anything under 1.00 counts as a cheat.", Cat::Player, Kind::Number, 1.0, 0.1, 1.0, 0.05},
        {"respawn", "Custom respawn time", "Changes how long you wait to respawn after dying.", Cat::Player, Kind::Toggle, 0, 0, 1, 1},
        {"respawn_time", "Respawn time (s)", "Seconds to wait before respawning (needs Custom respawn time).", Cat::Player, Kind::Number, 0.5, 0.1, 3.0, 0.1},
        // ---- Visual
        {"no_glow", "No glow", "Removes glow from objects placed from now on (restart the level to apply).", Cat::Visual, Kind::Toggle, 0, 0, 1, 1},
        {"no_shaders", "No shaders", "Turns shader effects off in levels.", Cat::Visual, Kind::Toggle, 0, 0, 1, 1},
        {"no_particles", "No particles", "Stops particle effects from showing.", Cat::Visual, Kind::Toggle, 0, 0, 1, 1},
        {"no_death_fx", "No death effect", "Skips the death explosion.", Cat::Visual, Kind::Toggle, 0, 0, 1, 1},
        {"hide_player", "Hide player", "Hides the player icon.", Cat::Visual, Kind::Toggle, 0, 0, 1, 1},
        {"no_camera", "No camera triggers", "Ignores camera triggers.", Cat::Visual, Kind::Toggle, 0, 0, 1, 1},
        {"no_mirror", "No mirror", "Disables level mirroring.", Cat::Visual, Kind::Toggle, 0, 0, 1, 1},
        // ---- Performance
        {"auto_ldm", "Auto Low Detail", "Turns on Low Detail Mode when you open a level page.", Cat::Perf, Kind::Toggle, 0, 0, 1, 1},
        {"eco", "Eco mode (auto)", "When your FPS falls under the target, shaders and new particles are switched off until it recovers.", Cat::Perf, Kind::Toggle, 0, 0, 1, 1},
        {"eco_target", "Eco target FPS", "FPS under which Eco mode starts.", Cat::Perf, Kind::Number, 50, 20, 240, 5},
        // ---- HUD
        {"hud_fps", "Show FPS", "FPS and frame time in the corner of the level.", Cat::Hud, Kind::Toggle, 0, 0, 1, 1},
        {"hud_stats", "Show session stats", "Attempts, deaths and furthest death.", Cat::Hud, Kind::Toggle, 0, 0, 1, 1},
        {"hud_acc", "Show noclip accuracy", "Percentage of frames without touching a hazard.", Cat::Hud, Kind::Toggle, 0, 0, 1, 1},
        {"hud_cheats", "Cheat indicator", "Shows CHEATS ON while a cheat feature is active.", Cat::Hud, Kind::Toggle, 1, 0, 1, 1},
        // ---- Misc
        {"unlock_icons", "Unlock all icons", "Makes every icon and color usable on this device.", Cat::Bypass, Kind::Toggle, 0, 0, 1, 1},
        {"unlock_shops", "Unlock shops", "Opens the Treasure Room door without Demon Keys and unlocks the items of its shops. The Diamond Shop may still ask for diamonds: set them in the Stats tab.", Cat::Bypass, Kind::Toggle, 0, 0, 1, 1},
        {"unlock_paths", "Unlock paths", "Opens every Path without the stars it asks for.", Cat::Bypass, Kind::Toggle, 0, 0, 1, 1},
        {"unlock_vault", "Unlock vault", "Opens the Vault door without the coins it asks for.", Cat::Bypass, Kind::Toggle, 0, 0, 1, 1},
        {"unlock_main_levels", "Unlock main levels", "Lets you play the locked main levels (Clubstep, Deadlocked...) without the secret coins.", Cat::Bypass, Kind::Toggle, 0, 0, 1, 1},
        {"unlock_music_customizer", "Unlock music customizer", "Unlocks the Music Customizer so you can choose your own song. It also opens the other special items of the shops.", Cat::Bypass, Kind::Toggle, 0, 0, 1, 1},
        {"unlock_practice_music", "Unlock practice music", "Unlocks the Music Unlocker: the level's own song plays in practice mode too. Then turn on Practice Music Sync in the practice settings.", Cat::Bypass, Kind::Toggle, 0, 0, 1, 1},
        {"safe_mode", "Safe mode", "ON: noclip, jump hack and game speed only work in Practice or Test mode. OFF: they work everywhere.", Cat::Misc, Kind::Toggle, 0, 0, 1, 1},
        {"ball_size", "Ball size %", "Size of the floating menu ball.", Cat::Misc, Kind::Number, 60, 30, 120, 10},
        {"ball_opacity", "Ball opacity %", "How solid the floating menu ball is.", Cat::Misc, Kind::Number, 80, 20, 100, 10},
        {"ball_in_pause", "Ball in pause menu", "Shows the ball when you pause a level, so you can open the menu. The ball is hidden while you play.", Cat::Misc, Kind::Toggle, 1, 0, 1, 1},
        // ---- Show clicks
        {"show_clicks", "Show clicks", "Shows a circle where you tap the screen.", Cat::Clicks, Kind::Toggle, 0, 0, 1, 1},
        {"click_size", "Circle size %", "Size of the click circle.", Cat::Clicks, Kind::Number, 100, 30, 200, 10},
        {"click_opacity", "Circle opacity %", "How solid the click circle looks.", Cat::Clicks, Kind::Number, 70, 10, 100, 10},
        {"click_time", "Circle time (s)", "How long the circle takes to fade away.", Cat::Clicks, Kind::Number, 0.4, 0.1, 2.0, 0.1},
        {"click_r", "Color red", "Red part of the circle color (0-255).", Cat::Clicks, Kind::Number, 80, 0, 255, 5},
        {"click_g", "Color green", "Green part of the circle color (0-255).", Cat::Clicks, Kind::Number, 200, 0, 255, 5},
        {"click_b", "Color blue", "Blue part of the circle color (0-255).", Cat::Clicks, Kind::Number, 255, 0, 255, 5},
        // ---- Hidden
        {"ball_x", "Ball position X", "Saved horizontal position of the ball.", Cat::Hidden, Kind::Number, 60, 0, 1000, 1},
        {"ball_y", "Ball position Y", "Saved vertical position of the ball.", Cat::Hidden, Kind::Number, 150, 0, 1000, 1},
        {"language", "Language", "0 English, 1 Spanish, 2 Russian.", Cat::Hidden, Kind::Number, 0, 0, 2, 1},
        {"icon_limit", "Icons to own", "How many icons of each type you own (set in the Stats tab, 0 = only your own).", Cat::Hidden, Kind::Number, 0, 0, 1000, 1},
        {"wallpaper", "Menu background", "Which background the menu uses: 0 original, 1 space, 2 rocky, 3 RobTop.", Cat::Hidden, Kind::Number, 0, 0, 3, 1},
    }};

    inline double clampStep(FeatureDef const& d, double x) {
        if (!std::isfinite(x)) x = d.def;
        if (d.kind == Kind::Toggle) return x >= 0.5 ? 1.0 : 0.0;
        x = std::clamp(x, d.min, d.max);
        if (d.step > 0) {
            x = d.min + std::round((x - d.min) / d.step) * d.step;
            x = std::clamp(x, d.min, d.max);
        }
        return std::round(x * 1000.0) / 1000.0;
    }

    struct Values {
        std::array<double, kCount> v{};
        Values() { reset(); }
        void reset() {
            for (int i = 0; i < kCount; ++i) v[i] = kDefs[i].def;
        }
        bool on(F f) const { return v[idx(f)] >= 0.5; }
        double num(F f) const { return v[idx(f)]; }
        void set(F f, double x) { v[idx(f)] = clampStep(kDefs[idx(f)], x); }
        void setAt(int i, double x) {
            if (i >= 0 && i < kCount) v[i] = clampStep(kDefs[i], x);
        }
    };

    inline double stepped(FeatureDef const& d, double cur, int dir) {
        return clampStep(d, cur + (dir >= 0 ? d.step : -d.step));
    }

    // ------------------------------------------------------------ config file

    inline std::string serialize(Values const& vals) {
        std::ostringstream o;
        o.imbue(std::locale::classic());
        o.precision(6);
        for (int i = 0; i < kCount; ++i) o << kDefs[i].key << "=" << vals.v[i] << "\n";
        return o.str();
    }

    // Unknown keys and malformed lines are ignored; values are clamped.
    inline void parse(Values& vals, std::string const& text) {
        std::istringstream in(text);
        std::string line;
        while (std::getline(in, line)) {
            while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
            const auto eq = line.find('=');
            if (eq == std::string::npos || eq == 0) continue;
            const std::string key = line.substr(0, eq);
            std::istringstream num(line.substr(eq + 1));
            num.imbue(std::locale::classic());
            double x = 0;
            num >> x;
            if (num.fail()) continue;
            for (int i = 0; i < kCount; ++i) {
                if (key == kDefs[i].key) {
                    vals.setAt(i, x);
                    break;
                }
            }
        }
    }

    // ------------------------------------------------------------- languages

    enum class Lang { En = 0, Es = 1, Ru = 2 };
    constexpr int kLangCount = 3;

    inline Lang langOf(Values const& v) {
        const int n = static_cast<int>(v.num(F::Language));
        return static_cast<Lang>(std::clamp(n, 0, kLangCount - 1));
    }

    // Each language written in itself.
    inline const char* langName(Lang l) {
        switch (l) {
            case Lang::En: return "English";
            case Lang::Es: return "Espa\u00f1ol";
            case Lang::Ru: return "\u0420\u0443\u0441\u0441\u043a\u0438\u0439";
        }
        return "English";
    }

    // Number of characters (not bytes) of a UTF-8 string.
    inline int utf8Length(std::string const& s) {
        int n = 0;
        for (unsigned char c : s) {
            if ((c & 0xC0) != 0x80) ++n;
        }
        return n;
    }

    enum class S : int {
        TabPlayer, TabVisual, TabPerf, TabHud, TabMisc, TabPresets, TabStats,
        Apply, Applied, ResetStats, StatsReset,
        SafeOn, SafeOff, SafeConfirm, SafeWarning, SafeDisabled, SafeEnabled,
        LanguageLabel, ResetBall, BallReset, TapForInfo,
        Attempts, Deaths, Furthest, Time, NoclipAcc, LastDeaths, NoneYet, HotZone, DeathsWord,
        HudAtt, HudDeaths, HudBest, HudAcc, CheatsOn,
        TabClicks,
        TabStartPos,
        TabKeys,
        On,
        Off,
        SpStart,
        SpCurrent,
        SpNone,
        SpNeedLevel,
        SpPrev,
        SpNext,
        SpHint,
        KeyNone,
        KeySet,
        KeyPress,
        KeyBound,
        KeyMoved,
        KeyCleared,
        KeysNote,
        ActJumpP1,
        ActJumpP2,
        ActOpenMenu,
        ActPanic,
        ActSpPrev,
        ActSpNext,
        SpPending,
        TabBypass,
        BypassStatus,
        BypassUnlock,
        BypassOn,
        BypassOff,
        BypassInfo,
        StatsGameBtn,
        StatsSessionBtn,
        StatOrbs,
        StatDiamonds,
        StatDemons,
        StatJumps,
        StatIcons,
        StatSaved,
        StatBad,
        StatInfo,
        TabBackgrounds,
        BgCurrent,
        BgDefault,
        BgSpace,
        BgRocky,
        BgRobTop,
        BgInfo,
        TabSocial,
        SocCopy,
        SocProfile,
        SocCount,
        SocTooLong,
        SocEmpty,
        SocCopied,
        SocLogin,
        SocInfo,
        SocOpenAsk,
        SocCancel,
        SocOpen,
        BgMhNote,
        MhClassic,
        MhClose,
        Count
    };
    constexpr int kStrCount = static_cast<int>(S::Count);

    // Order must match enum S (a test checks that nothing is empty and Russian really is Russian).
    inline const std::array<std::array<const char*, kLangCount>, kStrCount> kStr = {{
        /* TabPlayer   */ {{"Player", "Jugador", "\u0418\u0433\u0440\u043e\u043a"}},
        /* TabVisual   */ {{"Visual", "Visual", "\u0412\u0438\u0437\u0443\u0430\u043b"}},
        /* TabPerf     */ {{"Perf", "Rend.", "\u041f\u0440\u043e\u0438\u0437\u0432."}},
        /* TabHud      */ {{"HUD", "HUD", "HUD"}},
        /* TabMisc     */ {{"Misc", "Otros", "\u0420\u0430\u0437\u043d\u043e\u0435"}},
        /* TabPresets  */ {{"Presets", "Perfiles", "\u041f\u0440\u0435\u0441\u0435\u0442\u044b"}},
        /* TabStats    */ {{"Stats", "Datos", "\u0421\u0442\u0430\u0442\u044b"}},
        /* Apply       */ {{"Apply", "Aplicar", "\u041f\u0440\u0438\u043c\u0435\u043d\u0438\u0442\u044c"}},
        /* Applied     */ {{"Applied: ", "Aplicado: ", "\u041f\u0440\u0438\u043c\u0435\u043d\u0435\u043d\u043e: "}},
        /* ResetStats  */ {{"Reset stats", "Borrar datos", "\u0421\u0431\u0440\u043e\u0441\u0438\u0442\u044c"}},
        /* StatsReset  */ {{"Stats reset", "Datos borrados", "\u0421\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0430 \u0441\u0431\u0440\u043e\u0448\u0435\u043d\u0430"}},
        /* SafeOn      */ {{"Safe mode: ON", "Modo seguro: SI", "\u0411\u0435\u0437\u043e\u043f\u0430\u0441\u043d\u044b\u0439: \u0412\u041a\u041b"}},
        /* SafeOff     */ {{"Safe mode: OFF", "Modo seguro: NO", "\u0411\u0435\u0437\u043e\u043f\u0430\u0441\u043d\u044b\u0439: \u0412\u042b\u041a\u041b"}},
        /* SafeConfirm */ {{"Tap again to turn safe mode OFF", "Toca otra vez para apagar el modo seguro", "\u041d\u0430\u0436\u043c\u0438\u0442\u0435 \u0435\u0449\u0451 \u0440\u0430\u0437, \u0447\u0442\u043e\u0431\u044b \u0432\u044b\u043a\u043b\u044e\u0447\u0438\u0442\u044c \u0431\u0435\u0437\u043e\u043f\u0430\u0441\u043d\u044b\u0439 \u0440\u0435\u0436\u0438\u043c"}},
        /* SafeWarning */ {{"Cheats will work in normal runs too. You are responsible for how you use them.", "Las trampas funcionar\u00e1n tambi\u00e9n en partidas normales. T\u00fa eres responsable de c\u00f3mo las uses.", "\u0427\u0438\u0442\u044b \u0431\u0443\u0434\u0443\u0442 \u0440\u0430\u0431\u043e\u0442\u0430\u0442\u044c \u0438 \u0432 \u043e\u0431\u044b\u0447\u043d\u043e\u0439 \u0438\u0433\u0440\u0435. \u0412\u044b \u043d\u0435\u0441\u0451\u0442\u0435 \u043e\u0442\u0432\u0435\u0442\u0441\u0442\u0432\u0435\u043d\u043d\u043e\u0441\u0442\u044c \u0437\u0430 \u0438\u0445 \u0438\u0441\u043f\u043e\u043b\u044c\u0437\u043e\u0432\u0430\u043d\u0438\u0435."}},
        /* SafeDisabled*/ {{"Safe mode is OFF", "Modo seguro DESACTIVADO", "\u0411\u0435\u0437\u043e\u043f\u0430\u0441\u043d\u044b\u0439 \u0440\u0435\u0436\u0438\u043c \u0432\u044b\u043a\u043b\u044e\u0447\u0435\u043d"}},
        /* SafeEnabled */ {{"Safe mode is ON", "Modo seguro ACTIVADO", "\u0411\u0435\u0437\u043e\u043f\u0430\u0441\u043d\u044b\u0439 \u0440\u0435\u0436\u0438\u043c \u0432\u043a\u043b\u044e\u0447\u0451\u043d"}},
        /* LanguageLabel*/ {{"Language", "Idioma", "\u042f\u0437\u044b\u043a"}},
        /* ResetBall   */ {{"Reset ball", "Reiniciar bola", "\u0421\u0431\u0440\u043e\u0441\u0438\u0442\u044c \u0448\u0430\u0440"}},
        /* BallReset   */ {{"Ball position reset", "Posici\u00f3n de la bola reiniciada", "\u041f\u043e\u043b\u043e\u0436\u0435\u043d\u0438\u0435 \u0448\u0430\u0440\u0430 \u0441\u0431\u0440\u043e\u0448\u0435\u043d\u043e"}},
        /* TapForInfo  */ {{"Tap ? to read what a row does", "Toca ? para ver qu\u00e9 hace cada opci\u00f3n", "\u041d\u0430\u0436\u043c\u0438\u0442\u0435 ?, \u0447\u0442\u043e\u0431\u044b \u0443\u0437\u043d\u0430\u0442\u044c, \u0447\u0442\u043e \u0434\u0435\u043b\u0430\u0435\u0442 \u043e\u043f\u0446\u0438\u044f"}},
        /* Attempts    */ {{"Attempts", "Intentos", "\u041f\u043e\u043f\u044b\u0442\u043a\u0438"}},
        /* Deaths      */ {{"Deaths", "Muertes", "\u0421\u043c\u0435\u0440\u0442\u0438"}},
        /* Furthest    */ {{"Furthest death", "Muerte m\u00e1s lejana", "\u0421\u0430\u043c\u0430\u044f \u0434\u0430\u043b\u044c\u043d\u044f\u044f \u0441\u043c\u0435\u0440\u0442\u044c"}},
        /* Time        */ {{"Time", "Tiempo", "\u0412\u0440\u0435\u043c\u044f"}},
        /* NoclipAcc   */ {{"Noclip accuracy this attempt", "Precisi\u00f3n de noclip en este intento", "\u0422\u043e\u0447\u043d\u043e\u0441\u0442\u044c \u043d\u043e\u043a\u043b\u0438\u043f\u0430 \u0432 \u044d\u0442\u043e\u0439 \u043f\u043e\u043f\u044b\u0442\u043a\u0435"}},
        /* LastDeaths  */ {{"Last deaths", "\u00daltimas muertes", "\u041f\u043e\u0441\u043b\u0435\u0434\u043d\u0438\u0435 \u0441\u043c\u0435\u0440\u0442\u0438"}},
        /* NoneYet     */ {{"none yet", "ninguna a\u00fan", "\u043f\u043e\u043a\u0430 \u043d\u0435\u0442"}},
        /* HotZone     */ {{"Hot zone", "Zona caliente", "\u0422\u0440\u0443\u0434\u043d\u044b\u0439 \u0443\u0447\u0430\u0441\u0442\u043e\u043a"}},
        /* DeathsWord  */ {{"deaths", "muertes", "\u0441\u043c\u0435\u0440\u0442\u0435\u0439"}},
        /* HudAtt      */ {{"Att", "Int", "\u041f\u043e\u043f"}},
        /* HudDeaths   */ {{"Deaths", "Muertes", "\u0421\u043c\u0435\u0440\u0442\u0438"}},
        /* HudBest     */ {{"Best", "Mejor", "\u041b\u0443\u0447\u0448\u0430\u044f"}},
        /* HudAcc      */ {{"Acc", "Prec", "\u0422\u043e\u0447\u043d"}},
        /* CheatsOn    */ {{"CHEATS ON", "TRAMPAS ACTIVAS", "\u0427\u0418\u0422\u042b \u0412\u041a\u041b"}},
        /* TabClicks */ {{"Clicks", "Clics", "\u041a\u0430\u0441\u0430\u043d\u0438\u044f"}},
        /* TabStartPos */ {{"StartPos", "StartPos", "StartPos"}},
        /* TabKeys */ {{"Keys", "Teclas", "\u041a\u043b\u0430\u0432\u0438\u0448\u0438"}},
        /* On */ {{"ON", "ACTIVADO", "\u0412\u041a\u041b"}},
        /* Off */ {{"OFF", "DESACTIVADO", "\u0412\u042b\u041a\u041b"}},
        /* SpStart */ {{"Level start", "Inicio del nivel", "\u041d\u0430\u0447\u0430\u043b\u043e \u0443\u0440\u043e\u0432\u043d\u044f"}},
        /* SpCurrent */ {{"Start position", "Posici\u00f3n de inicio", "\u041f\u043e\u0437\u0438\u0446\u0438\u044f \u0441\u0442\u0430\u0440\u0442\u0430"}},
        /* SpNone */ {{"This level has no start positions", "Este nivel no tiene posiciones de inicio", "\u0412 \u044d\u0442\u043e\u043c \u0443\u0440\u043e\u0432\u043d\u0435 \u043d\u0435\u0442 \u0441\u0442\u0430\u0440\u0442\u043e\u0432\u044b\u0445 \u043f\u043e\u0437\u0438\u0446\u0438\u0439"}},
        /* SpNeedLevel */ {{"Open this menu from a level's pause menu", "Abre este men\u00fa desde el men\u00fa de pausa de un nivel", "\u041e\u0442\u043a\u0440\u043e\u0439\u0442\u0435 \u044d\u0442\u043e \u043c\u0435\u043d\u044e \u0438\u0437 \u043c\u0435\u043d\u044e \u043f\u0430\u0443\u0437\u044b \u0443\u0440\u043e\u0432\u043d\u044f"}},
        /* SpPrev */ {{"Previous", "Anterior", "\u041d\u0430\u0437\u0430\u0434"}},
        /* SpNext */ {{"Next", "Siguiente", "\u0414\u0430\u043b\u0435\u0435"}},
        /* SpHint */ {{"Switching restarts the level in test mode (progress is not saved)", "Cambiar reinicia el nivel en modo de prueba (no se guarda el progreso)", "\u041f\u0435\u0440\u0435\u043a\u043b\u044e\u0447\u0435\u043d\u0438\u0435 \u043f\u0435\u0440\u0435\u0437\u0430\u043f\u0443\u0441\u043a\u0430\u0435\u0442 \u0443\u0440\u043e\u0432\u0435\u043d\u044c \u0432 \u0442\u0435\u0441\u0442\u043e\u0432\u043e\u043c \u0440\u0435\u0436\u0438\u043c\u0435 (\u043f\u0440\u043e\u0433\u0440\u0435\u0441\u0441 \u043d\u0435 \u0441\u043e\u0445\u0440\u0430\u043d\u044f\u0435\u0442\u0441\u044f)"}},
        /* KeyNone */ {{"None", "Ninguna", "\u041d\u0435\u0442"}},
        /* KeySet */ {{"Set", "Poner", "\u0417\u0430\u0434\u0430\u0442\u044c"}},
        /* KeyPress */ {{"Press a key... (Esc cancels)", "Pulsa una tecla... (Esc cancela)", "\u041d\u0430\u0436\u043c\u0438\u0442\u0435 \u043a\u043b\u0430\u0432\u0438\u0448\u0443... (Esc - \u043e\u0442\u043c\u0435\u043d\u0430)"}},
        /* KeyBound */ {{"Key set: ", "Tecla asignada: ", "\u041a\u043b\u0430\u0432\u0438\u0448\u0430 \u043d\u0430\u0437\u043d\u0430\u0447\u0435\u043d\u0430: "}},
        /* KeyMoved */ {{"It was taken from: ", "Se la quitamos a: ", "\u041a\u043b\u0430\u0432\u0438\u0448\u0430 \u0441\u043d\u044f\u0442\u0430 \u0441: "}},
        /* KeyCleared */ {{"Key cleared", "Tecla borrada", "\u041a\u043b\u0430\u0432\u0438\u0448\u0430 \u043e\u0447\u0438\u0449\u0435\u043d\u0430"}},
        /* KeysNote */ {{"Needs a keyboard. A bound key stops doing its normal game action.", "Necesita un teclado. Una tecla asignada deja de hacer su acci\u00f3n normal del juego.", "\u041d\u0443\u0436\u043d\u0430 \u043a\u043b\u0430\u0432\u0438\u0430\u0442\u0443\u0440\u0430. \u041d\u0430\u0437\u043d\u0430\u0447\u0435\u043d\u043d\u0430\u044f \u043a\u043b\u0430\u0432\u0438\u0448\u0430 \u0431\u043e\u043b\u044c\u0448\u0435 \u043d\u0435 \u0432\u044b\u043f\u043e\u043b\u043d\u044f\u0435\u0442 \u043e\u0431\u044b\u0447\u043d\u043e\u0435 \u0434\u0435\u0439\u0441\u0442\u0432\u0438\u0435 \u0438\u0433\u0440\u044b."}},
        /* ActJumpP1 */ {{"Jump (player 1)", "Saltar (jugador 1)", "\u041f\u0440\u044b\u0436\u043e\u043a (\u0438\u0433\u0440\u043e\u043a 1)"}},
        /* ActJumpP2 */ {{"Jump (player 2)", "Saltar (jugador 2)", "\u041f\u0440\u044b\u0436\u043e\u043a (\u0438\u0433\u0440\u043e\u043a 2)"}},
        /* ActOpenMenu */ {{"Open menu", "Abrir men\u00fa", "\u041e\u0442\u043a\u0440\u044b\u0442\u044c \u043c\u0435\u043d\u044e"}},
        /* ActPanic */ {{"Panic (all off)", "P\u00e1nico (todo apagado)", "\u041f\u0430\u043d\u0438\u043a\u0430 (\u0432\u0441\u0451 \u0432\u044b\u043a\u043b.)"}},
        /* ActSpPrev */ {{"StartPos: previous", "StartPos: anterior", "StartPos: \u043d\u0430\u0437\u0430\u0434"}},
        /* ActSpNext */ {{"StartPos: next", "StartPos: siguiente", "StartPos: \u0434\u0430\u043b\u0435\u0435"}},
        /* SpPending */ {{"applies when you resume", "se aplica al reanudar", "\u043f\u0440\u0438\u043c\u0435\u043d\u0438\u0442\u0441\u044f \u043f\u043e\u0441\u043b\u0435 \u0432\u043e\u0437\u043e\u0431\u043d\u043e\u0432\u043b\u0435\u043d\u0438\u044f"}},
        /* TabBypass */ {{"Bypass", "Bypass", "\u0411\u0430\u0439\u043f\u0430\u0441"}},
        /* BypassStatus */ {{"Status", "Estado", "\u0421\u0442\u0430\u0442\u0443\u0441"}},
        /* BypassUnlock */ {{"Unlock all icons", "Desbloquear todos los iconos", "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u0432\u0441\u0435 \u0438\u043a\u043e\u043d\u043a\u0438"}},
        /* BypassOn */ {{"All icons and colors unlocked", "Todos los iconos y colores desbloqueados", "\u0412\u0441\u0435 \u0438\u043a\u043e\u043d\u043a\u0438 \u0438 \u0446\u0432\u0435\u0442\u0430 \u0440\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u043d\u044b"}},
        /* BypassOff */ {{"Icons back to normal", "Los iconos vuelven a la normalidad", "\u0418\u043a\u043e\u043d\u043a\u0438 \u0441\u043d\u043e\u0432\u0430 \u043a\u0430\u043a \u043e\u0431\u044b\u0447\u043d\u043e"}},
        /* BypassInfo */ {{"Opens every icon and color in the garage. Tap again to turn it off.", "Abre todos los iconos y colores del garaje. Toca otra vez para apagarlo.", "\u041e\u0442\u043a\u0440\u044b\u0432\u0430\u0435\u0442 \u0432\u0441\u0435 \u0438\u043a\u043e\u043d\u043a\u0438 \u0438 \u0446\u0432\u0435\u0442\u0430 \u0432 \u0433\u0430\u0440\u0430\u0436\u0435. \u041d\u0430\u0436\u043c\u0438\u0442\u0435 \u0435\u0449\u0451 \u0440\u0430\u0437, \u0447\u0442\u043e\u0431\u044b \u0432\u044b\u043a\u043b\u044e\u0447\u0438\u0442\u044c."}},
        /* StatsGameBtn */ {{"Game stats", "Estad\u00edsticas del juego", "\u0421\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0430 \u0438\u0433\u0440\u044b"}},
        /* StatsSessionBtn */ {{"Session stats", "Estad\u00edsticas de la sesi\u00f3n", "\u0421\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0430 \u0441\u0435\u0441\u0441\u0438\u0438"}},
        /* StatOrbs */ {{"Orbs", "Orbes", "\u041e\u0440\u0431\u044b"}},
        /* StatDiamonds */ {{"Diamonds", "Diamantes", "\u0410\u043b\u043c\u0430\u0437\u044b"}},
        /* StatDemons */ {{"Demons", "Demons", "\u0414\u0435\u043c\u043e\u043d\u044b"}},
        /* StatJumps */ {{"Jumps", "Saltos", "\u041f\u0440\u044b\u0436\u043a\u0438"}},
        /* StatIcons */ {{"Icons", "Iconos", "\u0418\u043a\u043e\u043d\u043a\u0438"}},
        /* StatSaved */ {{"Saved", "Guardado", "\u0421\u043e\u0445\u0440\u0430\u043d\u0435\u043d\u043e"}},
        /* StatBad */ {{"Type a number first", "Escribe un n\u00famero primero", "\u0421\u043d\u0430\u0447\u0430\u043b\u0430 \u0432\u0432\u0435\u0434\u0438\u0442\u0435 \u0447\u0438\u0441\u043b\u043e"}},
        /* StatInfo */ {{"Type the amount and tap Apply. Icons = how many of each type you own.", "Escribe la cantidad y toca Aplicar. Iconos = cu\u00e1ntos de cada tipo tienes.", "\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u0447\u0438\u0441\u043b\u043e \u0438 \u043d\u0430\u0436\u043c\u0438\u0442\u0435 \u00ab\u041f\u0440\u0438\u043c\u0435\u043d\u0438\u0442\u044c\u00bb. \u0418\u043a\u043e\u043d\u043a\u0438 = \u0441\u043a\u043e\u043b\u044c\u043a\u043e \u043a\u0430\u0436\u0434\u043e\u0433\u043e \u0442\u0438\u043f\u0430 \u0443 \u0432\u0430\u0441 \u0435\u0441\u0442\u044c."}},
        /* TabBackgrounds */ {{"Backgrounds", "Fondos", "\u0424\u043e\u043d\u044b"}},
        /* BgCurrent */ {{"Background", "Fondo", "\u0424\u043e\u043d"}},
        /* BgDefault */ {{"Original", "Original", "\u041e\u0431\u044b\u0447\u043d\u044b\u0439"}},
        /* BgSpace */ {{"Space", "Espacio", "\u041a\u043e\u0441\u043c\u043e\u0441"}},
        /* BgRocky */ {{"Rocky", "Rocoso", "\u041a\u0430\u043c\u0435\u043d\u043d\u044b\u0439"}},
        /* BgRobTop */ {{"RobTop", "RobTop", "\u0420\u043e\u0431\u0422\u043e\u043f"}},
        /* BgInfo */ {{"Tap one to use it. It keeps moving slowly by itself.", "Toca uno para usarlo. Se mueve despacio solo.", "\u041d\u0430\u0436\u043c\u0438\u0442\u0435, \u0447\u0442\u043e\u0431\u044b \u0432\u044b\u0431\u0440\u0430\u0442\u044c. \u041e\u043d \u0441\u0430\u043c \u043c\u0435\u0434\u043b\u0435\u043d\u043d\u043e \u0434\u0432\u0438\u0436\u0435\u0442\u0441\u044f."}},
        /* TabSocial */ {{"Social", "Social", "\u0421\u043e\u0446\u0441\u0435\u0442\u0438"}},
        /* SocCopy */ {{"Copy comment", "Copiar comentario", "\u041a\u043e\u043f\u0438\u0440\u043e\u0432\u0430\u0442\u044c"}},
        /* SocProfile */ {{"My profile", "Mi perfil", "\u041c\u043e\u0439 \u043f\u0440\u043e\u0444\u0438\u043b\u044c"}},
        /* SocCount */ {{"Comment length", "Largo del comentario", "\u0414\u043b\u0438\u043d\u0430 \u043a\u043e\u043c\u043c\u0435\u043d\u0442\u0430\u0440\u0438\u044f"}},
        /* SocTooLong */ {{"Too long: remove a network or shorten a name", "Muy largo: quita una red o acorta un nombre", "\u0421\u043b\u0438\u0448\u043a\u043e\u043c \u0434\u043b\u0438\u043d\u043d\u043e: \u0443\u0431\u0435\u0440\u0438\u0442\u0435 \u0441\u0435\u0442\u044c \u0438\u043b\u0438 \u0441\u043e\u043a\u0440\u0430\u0442\u0438\u0442\u0435 \u0438\u043c\u044f"}},
        /* SocEmpty */ {{"Type at least one name first", "Escribe al menos un nombre primero", "\u0421\u043d\u0430\u0447\u0430\u043b\u0430 \u0432\u0432\u0435\u0434\u0438\u0442\u0435 \u0445\u043e\u0442\u044f \u0431\u044b \u043e\u0434\u043d\u043e \u0438\u043c\u044f"}},
        /* SocCopied */ {{"Copied! Open your profile, tap the comment button and paste it.", "\u00a1Copiado! Abre tu perfil, toca el bot\u00f3n de comentar y p\u00e9galo.", "\u0421\u043a\u043e\u043f\u0438\u0440\u043e\u0432\u0430\u043d\u043e! \u041e\u0442\u043a\u0440\u043e\u0439\u0442\u0435 \u043f\u0440\u043e\u0444\u0438\u043b\u044c, \u043d\u0430\u0436\u043c\u0438\u0442\u0435 \u043a\u043d\u043e\u043f\u043a\u0443 \u043a\u043e\u043c\u043c\u0435\u043d\u0442\u0430\u0440\u0438\u044f \u0438 \u0432\u0441\u0442\u0430\u0432\u044c\u0442\u0435."}},
        /* SocLogin */ {{"Log in to your GD account first", "Inicia sesi\u00f3n en tu cuenta de GD primero", "\u0421\u043d\u0430\u0447\u0430\u043b\u0430 \u0432\u043e\u0439\u0434\u0438\u0442\u0435 \u0432 \u0430\u043a\u043a\u0430\u0443\u043d\u0442 GD"}},
        /* SocInfo */ {{"Type your names, copy the comment and post it on your profile. Players with MegaMod will see your icons.", "Escribe tus nombres, copia el comentario y publ\u00edcalo en tu perfil. Los que tengan MegaMod ver\u00e1n tus iconos.", "\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u0438\u043c\u0435\u043d\u0430, \u0441\u043a\u043e\u043f\u0438\u0440\u0443\u0439\u0442\u0435 \u043a\u043e\u043c\u043c\u0435\u043d\u0442\u0430\u0440\u0438\u0439 \u0438 \u043e\u043f\u0443\u0431\u043b\u0438\u043a\u0443\u0439\u0442\u0435 \u0432 \u043f\u0440\u043e\u0444\u0438\u043b\u0435. \u0418\u0433\u0440\u043e\u043a\u0438 \u0441 MegaMod \u0443\u0432\u0438\u0434\u044f\u0442 \u0432\u0430\u0448\u0438 \u0437\u043d\u0430\u0447\u043a\u0438."}},
        /* SocOpenAsk */ {{"Open this link in your browser?", "\u00bfAbrir este enlace en tu navegador?", "\u041e\u0442\u043a\u0440\u044b\u0442\u044c \u044d\u0442\u0443 \u0441\u0441\u044b\u043b\u043a\u0443 \u0432 \u0431\u0440\u0430\u0443\u0437\u0435\u0440\u0435?"}},
        /* SocCancel */ {{"Cancel", "Cancelar", "\u041e\u0442\u043c\u0435\u043d\u0430"}},
        /* SocOpen */ {{"Open", "Abrir", "\u041e\u0442\u043a\u0440\u044b\u0442\u044c"}},
        /* BgMhNote */ {{"The MegaHack-like menu is on (Geode settings): the backgrounds are off.", "El men\u00fa estilo MegaHack est\u00e1 activo (ajustes de Geode): los fondos est\u00e1n apagados.", "\u041c\u0435\u043d\u044e \u0432 \u0441\u0442\u0438\u043b\u0435 MegaHack \u0432\u043a\u043b\u044e\u0447\u0435\u043d\u043e (\u043d\u0430\u0441\u0442\u0440\u043e\u0439\u043a\u0438 Geode): \u0444\u043e\u043d\u044b \u043e\u0442\u043a\u043b\u044e\u0447\u0435\u043d\u044b."}},
        /* MhClassic */ {{"Classic menu", "Men\u00fa cl\u00e1sico", "\u041a\u043b\u0430\u0441\u0441\u0438\u0447\u0435\u0441\u043a\u043e\u0435 \u043c\u0435\u043d\u044e"}},
        /* MhClose */ {{"Close", "Cerrar", "\u0417\u0430\u043a\u0440\u044b\u0442\u044c"}},
    }};

    inline const char* tr(Lang l, S s) {
        return kStr[static_cast<int>(s)][static_cast<int>(l)];
    }

    // Feature names/descriptions. English lives in kDefs; same order as enum F.
    inline const std::array<const char*, kCount> kNamesEs = {{
        "Noclip", "Precisi\u00f3n m\u00ednima de noclip %", "Salto infinito", "Velocidad de juego", "Reaparici\u00f3n propia", "Tiempo de reaparici\u00f3n (s)",
        "Sin brillo", "Sin shaders", "Sin part\u00edculas", "Sin efecto de muerte", "Ocultar jugador", "Sin triggers de c\u00e1mara", "Sin espejo",
        "Bajo detalle autom\u00e1tico", "Modo Eco (auto)", "FPS objetivo del Eco",
        "Mostrar FPS", "Mostrar estad\u00edsticas", "Mostrar precisi\u00f3n de noclip", "Aviso de trampas",
        "Desbloquear iconos", "Desbloquear tiendas", "Desbloquear paths", "Desbloquear vault", "Desbloquear niveles principales", "Desbloquear personalizador de m\u00fasica", "Desbloquear m\u00fasica en pr\u00e1ctica", "Modo seguro", "Tama\u00f1o de la bola %", "Opacidad de la bola %", "Bola en el men\u00fa de pausa",
        "Mostrar clics", "Tama\u00f1o del c\u00edrculo %", "Opacidad del c\u00edrculo %", "Duraci\u00f3n del c\u00edrculo (s)", "Color: rojo", "Color: verde", "Color: azul",
        "Posici\u00f3n X de la bola", "Posici\u00f3n Y de la bola", "Idioma", "Iconos que tener", "Fondo del men\u00fa"}};
    inline const std::array<const char*, kCount> kDescsEs = {{
        "El jugador sobrevive a los obst\u00e1culos. Cuenta como trampa.",
        "Si tu precisi\u00f3n cae por debajo de este valor, puedes volver a morir. 0 = nunca mueres.",
        "Permite saltar en el aire. Cuenta como trampa.",
        "C\u00e1mara lenta para practicar, de 0.10 a 1.00. Menos de 1.00 cuenta como trampa.",
        "Cambia cu\u00e1nto esperas para reaparecer tras morir.",
        "Segundos de espera antes de reaparecer (requiere el ajuste anterior).",
        "Quita el brillo de los objetos colocados desde ahora (reinicia el nivel para aplicarlo).",
        "Apaga los efectos de shader en los niveles.",
        "Evita que se muestren las part\u00edculas.",
        "Omite la explosi\u00f3n al morir.",
        "Oculta el icono del jugador.",
        "Ignora los triggers de c\u00e1mara.",
        "Desactiva el efecto espejo del nivel.",
        "Activa el modo de bajo detalle al abrir la p\u00e1gina de un nivel.",
        "Si tus FPS bajan del objetivo, apaga shaders y part\u00edculas nuevas hasta que se recuperen.",
        "FPS por debajo de los cuales empieza el modo Eco.",
        "FPS y tiempo por frame en la esquina del nivel.",
        "Intentos, muertes y la muerte m\u00e1s lejana.",
        "Porcentaje de frames sin tocar un peligro.",
        "Muestra TRAMPAS ACTIVAS mientras una trampa est\u00e1 activa.",
        "Permite usar todos los iconos y colores en este dispositivo.",
        "Abre la puerta de la Treasure Room sin llaves de demon y desbloquea los objetos de sus tiendas. La tienda de diamantes puede pedir diamantes: ponlos en la pesta\u00f1a Stats.",
        "Abre todos los Paths sin pedir las estrellas.",
        "Abre la puerta del Vault sin pedir las monedas.",
        "Permite jugar los niveles principales bloqueados (Clubstep, Deadlocked...) sin las monedas secretas.",
        "Desbloquea el Music Customizer para elegir tu propia canci\u00f3n. Tambi\u00e9n abre los otros objetos especiales de las tiendas.",
        "Desbloquea el Music Unlocker: la canci\u00f3n del nivel suena tambi\u00e9n en pr\u00e1ctica. Luego activa Practice Music Sync en los ajustes de pr\u00e1ctica.",
        "Activado: noclip, salto infinito y velocidad solo funcionan en modo Pr\u00e1ctica o Test. Desactivado: funcionan siempre.",
        "Tama\u00f1o de la bola flotante del men\u00fa.",
        "Qu\u00e9 tan s\u00f3lida se ve la bola.",
        "Muestra la bola al pausar un nivel, para abrir el men\u00fa. Durante el juego la bola se oculta.",
        "Muestra un c\u00edrculo donde tocas la pantalla.",
        "Tama\u00f1o del c\u00edrculo de clic.",
        "Qu\u00e9 tan s\u00f3lido se ve el c\u00edrculo de clic.",
        "Cu\u00e1nto tarda el c\u00edrculo en desvanecerse.",
        "Parte roja del color del c\u00edrculo (0-255).",
        "Parte verde del color del c\u00edrculo (0-255).",
        "Parte azul del color del c\u00edrculo (0-255).",
        "Posici\u00f3n horizontal guardada de la bola.",
        "Posici\u00f3n vertical guardada de la bola.",
        "0 ingl\u00e9s, 1 espa\u00f1ol, 2 ruso.",
        "Cu\u00e1ntos iconos de cada tipo tienes (se pone en Stats, 0 = solo los tuyos).",
        "Qu\u00e9 fondo usa el men\u00fa: 0 original, 1 espacio, 2 rocoso, 3 RobTop."}};

    inline const std::array<const char*, kCount> kNamesRu = {{
        "\u041d\u043e\u043a\u043b\u0438\u043f", "\u041c\u0438\u043d. \u0442\u043e\u0447\u043d\u043e\u0441\u0442\u044c \u043d\u043e\u043a\u043b\u0438\u043f\u0430 %", "\u041f\u0440\u044b\u0436\u043a\u0438 \u0432 \u0432\u043e\u0437\u0434\u0443\u0445\u0435", "\u0421\u043a\u043e\u0440\u043e\u0441\u0442\u044c \u0438\u0433\u0440\u044b", "\u0421\u0432\u043e\u0451 \u0432\u0440\u0435\u043c\u044f \u0432\u043e\u0437\u0440\u043e\u0436\u0434\u0435\u043d\u0438\u044f", "\u0412\u0440\u0435\u043c\u044f \u0432\u043e\u0437\u0440\u043e\u0436\u0434\u0435\u043d\u0438\u044f (\u0441)",
        "\u0411\u0435\u0437 \u0441\u0432\u0435\u0447\u0435\u043d\u0438\u044f", "\u0411\u0435\u0437 \u0448\u0435\u0439\u0434\u0435\u0440\u043e\u0432", "\u0411\u0435\u0437 \u0447\u0430\u0441\u0442\u0438\u0446", "\u0411\u0435\u0437 \u044d\u0444\u0444\u0435\u043a\u0442\u0430 \u0441\u043c\u0435\u0440\u0442\u0438", "\u0421\u043a\u0440\u044b\u0442\u044c \u0438\u0433\u0440\u043e\u043a\u0430", "\u0411\u0435\u0437 \u0442\u0440\u0438\u0433\u0433\u0435\u0440\u043e\u0432 \u043a\u0430\u043c\u0435\u0440\u044b", "\u0411\u0435\u0437 \u0437\u0435\u0440\u043a\u0430\u043b\u0430",
        "\u0410\u0432\u0442\u043e \u043d\u0438\u0437\u043a\u0430\u044f \u0434\u0435\u0442\u0430\u043b\u0438\u0437\u0430\u0446\u0438\u044f", "\u042d\u043a\u043e-\u0440\u0435\u0436\u0438\u043c (\u0430\u0432\u0442\u043e)", "\u0426\u0435\u043b\u0435\u0432\u043e\u0439 FPS \u0434\u043b\u044f \u044d\u043a\u043e",
        "\u041f\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0442\u044c FPS", "\u041f\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0442\u044c \u0441\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0443", "\u041f\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0442\u044c \u0442\u043e\u0447\u043d\u043e\u0441\u0442\u044c \u043d\u043e\u043a\u043b\u0438\u043f\u0430", "\u0418\u043d\u0434\u0438\u043a\u0430\u0442\u043e\u0440 \u0447\u0438\u0442\u043e\u0432",
        "\u041e\u0442\u043a\u0440\u044b\u0442\u044c \u0432\u0441\u0435 \u0438\u043a\u043e\u043d\u043a\u0438", "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u043c\u0430\u0433\u0430\u0437\u0438\u043d\u044b", "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u043f\u0443\u0442\u0438", "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u0445\u0440\u0430\u043d\u0438\u043b\u0438\u0449\u0435", "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u043e\u0441\u043d\u043e\u0432\u043d\u044b\u0435 \u0443\u0440\u043e\u0432\u043d\u0438", "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u043a\u0430\u0441\u0442\u043e\u043c\u0430\u0439\u0437\u0435\u0440 \u043c\u0443\u0437\u044b\u043a\u0438", "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u043c\u0443\u0437\u044b\u043a\u0443 \u0432 \u043f\u0440\u0430\u043a\u0442\u0438\u043a\u0435", "\u0411\u0435\u0437\u043e\u043f\u0430\u0441\u043d\u044b\u0439 \u0440\u0435\u0436\u0438\u043c", "\u0420\u0430\u0437\u043c\u0435\u0440 \u0448\u0430\u0440\u0430 %", "\u041d\u0435\u043f\u0440\u043e\u0437\u0440\u0430\u0447\u043d\u043e\u0441\u0442\u044c \u0448\u0430\u0440\u0430 %", "\u0428\u0430\u0440 \u0432 \u043c\u0435\u043d\u044e \u043f\u0430\u0443\u0437\u044b",
        "\u041f\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0442\u044c \u043a\u0430\u0441\u0430\u043d\u0438\u044f", "\u0420\u0430\u0437\u043c\u0435\u0440 \u043a\u0440\u0443\u0433\u0430 %", "\u041d\u0435\u043f\u0440\u043e\u0437\u0440\u0430\u0447\u043d\u043e\u0441\u0442\u044c \u043a\u0440\u0443\u0433\u0430 %", "\u0412\u0440\u0435\u043c\u044f \u043a\u0440\u0443\u0433\u0430 (\u0441)", "\u0426\u0432\u0435\u0442: \u043a\u0440\u0430\u0441\u043d\u044b\u0439", "\u0426\u0432\u0435\u0442: \u0437\u0435\u043b\u0451\u043d\u044b\u0439", "\u0426\u0432\u0435\u0442: \u0441\u0438\u043d\u0438\u0439",
        "\u041f\u043e\u0437\u0438\u0446\u0438\u044f \u0448\u0430\u0440\u0430 X", "\u041f\u043e\u0437\u0438\u0446\u0438\u044f \u0448\u0430\u0440\u0430 Y", "\u042f\u0437\u044b\u043a", "\u0418\u043a\u043e\u043d\u043e\u043a \u0438\u043c\u0435\u0442\u044c", "\u0424\u043e\u043d \u043c\u0435\u043d\u044e"}};
    inline const std::array<const char*, kCount> kDescsRu = {{
        "\u0418\u0433\u0440\u043e\u043a \u043d\u0435 \u0443\u043c\u0438\u0440\u0430\u0435\u0442 \u043e\u0442 \u043f\u0440\u0435\u043f\u044f\u0442\u0441\u0442\u0432\u0438\u0439. \u0421\u0447\u0438\u0442\u0430\u0435\u0442\u0441\u044f \u0447\u0438\u0442\u043e\u043c.",
        "\u0415\u0441\u043b\u0438 \u0442\u043e\u0447\u043d\u043e\u0441\u0442\u044c \u0443\u043f\u0430\u0434\u0451\u0442 \u043d\u0438\u0436\u0435 \u044d\u0442\u043e\u0433\u043e \u0437\u043d\u0430\u0447\u0435\u043d\u0438\u044f, \u0432\u044b \u0441\u043d\u043e\u0432\u0430 \u0441\u043c\u043e\u0436\u0435\u0442\u0435 \u0443\u043c\u0435\u0440\u0435\u0442\u044c. 0 = \u043d\u0438\u043a\u043e\u0433\u0434\u0430 \u043d\u0435 \u0443\u043c\u0438\u0440\u0430\u0442\u044c.",
        "\u041f\u043e\u0437\u0432\u043e\u043b\u044f\u0435\u0442 \u043f\u0440\u044b\u0433\u0430\u0442\u044c \u0432 \u0432\u043e\u0437\u0434\u0443\u0445\u0435. \u0421\u0447\u0438\u0442\u0430\u0435\u0442\u0441\u044f \u0447\u0438\u0442\u043e\u043c.",
        "\u0417\u0430\u043c\u0435\u0434\u043b\u0435\u043d\u0438\u0435 \u0434\u043b\u044f \u0442\u0440\u0435\u043d\u0438\u0440\u043e\u0432\u043a\u0438, \u043e\u0442 0.10 \u0434\u043e 1.00. \u0417\u043d\u0430\u0447\u0435\u043d\u0438\u0435 \u043d\u0438\u0436\u0435 1.00 \u0441\u0447\u0438\u0442\u0430\u0435\u0442\u0441\u044f \u0447\u0438\u0442\u043e\u043c.",
        "\u041c\u0435\u043d\u044f\u0435\u0442 \u0432\u0440\u0435\u043c\u044f \u043e\u0436\u0438\u0434\u0430\u043d\u0438\u044f \u0432\u043e\u0437\u0440\u043e\u0436\u0434\u0435\u043d\u0438\u044f \u043f\u043e\u0441\u043b\u0435 \u0441\u043c\u0435\u0440\u0442\u0438.",
        "\u0421\u0435\u043a\u0443\u043d\u0434\u044b \u0434\u043e \u0432\u043e\u0437\u0440\u043e\u0436\u0434\u0435\u043d\u0438\u044f (\u043d\u0443\u0436\u043d\u0430 \u043f\u0440\u0435\u0434\u044b\u0434\u0443\u0449\u0430\u044f \u043e\u043f\u0446\u0438\u044f).",
        "\u0423\u0431\u0438\u0440\u0430\u0435\u0442 \u0441\u0432\u0435\u0447\u0435\u043d\u0438\u0435 \u0443 \u043e\u0431\u044a\u0435\u043a\u0442\u043e\u0432, \u0440\u0430\u0437\u043c\u0435\u0449\u0451\u043d\u043d\u044b\u0445 \u0441 \u044d\u0442\u043e\u0433\u043e \u043c\u043e\u043c\u0435\u043d\u0442\u0430 (\u043f\u0435\u0440\u0435\u0437\u0430\u043f\u0443\u0441\u0442\u0438\u0442\u0435 \u0443\u0440\u043e\u0432\u0435\u043d\u044c).",
        "\u041e\u0442\u043a\u043b\u044e\u0447\u0430\u0435\u0442 \u0448\u0435\u0439\u0434\u0435\u0440\u043d\u044b\u0435 \u044d\u0444\u0444\u0435\u043a\u0442\u044b \u043d\u0430 \u0443\u0440\u043e\u0432\u043d\u044f\u0445.",
        "\u041d\u0435 \u043f\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0435\u0442 \u044d\u0444\u0444\u0435\u043a\u0442\u044b \u0447\u0430\u0441\u0442\u0438\u0446.",
        "\u041f\u0440\u043e\u043f\u0443\u0441\u043a\u0430\u0435\u0442 \u0432\u0437\u0440\u044b\u0432 \u043f\u0440\u0438 \u0441\u043c\u0435\u0440\u0442\u0438.",
        "\u0421\u043a\u0440\u044b\u0432\u0430\u0435\u0442 \u0438\u043a\u043e\u043d\u043a\u0443 \u0438\u0433\u0440\u043e\u043a\u0430.",
        "\u0418\u0433\u043d\u043e\u0440\u0438\u0440\u0443\u0435\u0442 \u0442\u0440\u0438\u0433\u0433\u0435\u0440\u044b \u043a\u0430\u043c\u0435\u0440\u044b.",
        "\u041e\u0442\u043a\u043b\u044e\u0447\u0430\u0435\u0442 \u043e\u0442\u0437\u0435\u0440\u043a\u0430\u043b\u0438\u0432\u0430\u043d\u0438\u0435 \u0443\u0440\u043e\u0432\u043d\u044f.",
        "\u0412\u043a\u043b\u044e\u0447\u0430\u0435\u0442 \u0440\u0435\u0436\u0438\u043c \u043d\u0438\u0437\u043a\u043e\u0439 \u0434\u0435\u0442\u0430\u043b\u0438\u0437\u0430\u0446\u0438\u0438 \u043f\u0440\u0438 \u043e\u0442\u043a\u0440\u044b\u0442\u0438\u0438 \u0441\u0442\u0440\u0430\u043d\u0438\u0446\u044b \u0443\u0440\u043e\u0432\u043d\u044f.",
        "\u0415\u0441\u043b\u0438 FPS \u043d\u0438\u0436\u0435 \u0446\u0435\u043b\u0438, \u043e\u0442\u043a\u043b\u044e\u0447\u0430\u0435\u0442 \u0448\u0435\u0439\u0434\u0435\u0440\u044b \u0438 \u043d\u043e\u0432\u044b\u0435 \u0447\u0430\u0441\u0442\u0438\u0446\u044b, \u043f\u043e\u043a\u0430 FPS \u043d\u0435 \u0432\u043e\u0441\u0441\u0442\u0430\u043d\u043e\u0432\u0438\u0442\u0441\u044f.",
        "FPS, \u043d\u0438\u0436\u0435 \u043a\u043e\u0442\u043e\u0440\u043e\u0433\u043e \u0432\u043a\u043b\u044e\u0447\u0430\u0435\u0442\u0441\u044f \u044d\u043a\u043e-\u0440\u0435\u0436\u0438\u043c.",
        "FPS \u0438 \u0432\u0440\u0435\u043c\u044f \u043a\u0430\u0434\u0440\u0430 \u0432 \u0443\u0433\u043b\u0443 \u0443\u0440\u043e\u0432\u043d\u044f.",
        "\u041f\u043e\u043f\u044b\u0442\u043a\u0438, \u0441\u043c\u0435\u0440\u0442\u0438 \u0438 \u0441\u0430\u043c\u0430\u044f \u0434\u0430\u043b\u044c\u043d\u044f\u044f \u0441\u043c\u0435\u0440\u0442\u044c.",
        "\u0414\u043e\u043b\u044f \u043a\u0430\u0434\u0440\u043e\u0432 \u0431\u0435\u0437 \u043a\u0430\u0441\u0430\u043d\u0438\u044f \u043e\u043f\u0430\u0441\u043d\u044b\u0445 \u043e\u0431\u044a\u0435\u043a\u0442\u043e\u0432.",
        "\u041f\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0435\u0442 \u0427\u0418\u0422\u042b \u0412\u041a\u041b, \u043f\u043e\u043a\u0430 \u0432\u043a\u043b\u044e\u0447\u0451\u043d \u0447\u0438\u0442.",
        "\u041f\u043e\u0437\u0432\u043e\u043b\u044f\u0435\u0442 \u0438\u0441\u043f\u043e\u043b\u044c\u0437\u043e\u0432\u0430\u0442\u044c \u0432\u0441\u0435 \u0438\u043a\u043e\u043d\u043a\u0438 \u0438 \u0446\u0432\u0435\u0442\u0430 \u043d\u0430 \u044d\u0442\u043e\u043c \u0443\u0441\u0442\u0440\u043e\u0439\u0441\u0442\u0432\u0435.",
        "\u041e\u0442\u043a\u0440\u044b\u0432\u0430\u0435\u0442 \u0432\u0445\u043e\u0434 \u0432 \u0421\u043e\u043a\u0440\u043e\u0432\u0438\u0449\u043d\u0438\u0446\u0443 \u0431\u0435\u0437 \u043a\u043b\u044e\u0447\u0435\u0439 \u0434\u0435\u043c\u043e\u043d\u0430 \u0438 \u0440\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u0443\u0435\u0442 \u043f\u0440\u0435\u0434\u043c\u0435\u0442\u044b \u043c\u0430\u0433\u0430\u0437\u0438\u043d\u043e\u0432. \u041c\u0430\u0433\u0430\u0437\u0438\u043d \u0430\u043b\u043c\u0430\u0437\u043e\u0432 \u043c\u043e\u0436\u0435\u0442 \u043f\u043e\u0442\u0440\u0435\u0431\u043e\u0432\u0430\u0442\u044c \u0430\u043b\u043c\u0430\u0437\u044b: \u0437\u0430\u0434\u0430\u0439\u0442\u0435 \u0438\u0445 \u0432\u043e \u0432\u043a\u043b\u0430\u0434\u043a\u0435 \u00ab\u0421\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0430\u00bb.",
        "\u041e\u0442\u043a\u0440\u044b\u0432\u0430\u0435\u0442 \u0432\u0441\u0435 \u041f\u0443\u0442\u0438 \u0431\u0435\u0437 \u043d\u0443\u0436\u043d\u044b\u0445 \u0437\u0432\u0451\u0437\u0434.",
        "\u041e\u0442\u043a\u0440\u044b\u0432\u0430\u0435\u0442 \u0432\u0445\u043e\u0434 \u0432 \u0425\u0440\u0430\u043d\u0438\u043b\u0438\u0449\u0435 \u0431\u0435\u0437 \u043d\u0443\u0436\u043d\u044b\u0445 \u043c\u043e\u043d\u0435\u0442.",
        "\u041f\u043e\u0437\u0432\u043e\u043b\u044f\u0435\u0442 \u0438\u0433\u0440\u0430\u0442\u044c \u0432 \u0437\u0430\u0431\u043b\u043e\u043a\u0438\u0440\u043e\u0432\u0430\u043d\u043d\u044b\u0435 \u043e\u0441\u043d\u043e\u0432\u043d\u044b\u0435 \u0443\u0440\u043e\u0432\u043d\u0438 (Clubstep, Deadlocked...) \u0431\u0435\u0437 \u0441\u0435\u043a\u0440\u0435\u0442\u043d\u044b\u0445 \u043c\u043e\u043d\u0435\u0442.",
        "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u0443\u0435\u0442 Music Customizer, \u0447\u0442\u043e\u0431\u044b \u0432\u044b\u0431\u0440\u0430\u0442\u044c \u0441\u0432\u043e\u044e \u043f\u0435\u0441\u043d\u044e. \u0422\u0430\u043a\u0436\u0435 \u043e\u0442\u043a\u0440\u044b\u0432\u0430\u0435\u0442 \u0434\u0440\u0443\u0433\u0438\u0435 \u043e\u0441\u043e\u0431\u044b\u0435 \u043f\u0440\u0435\u0434\u043c\u0435\u0442\u044b \u043c\u0430\u0433\u0430\u0437\u0438\u043d\u043e\u0432.",
        "\u0420\u0430\u0437\u0431\u043b\u043e\u043a\u0438\u0440\u0443\u0435\u0442 Music Unlocker: \u043f\u0435\u0441\u043d\u044f \u0443\u0440\u043e\u0432\u043d\u044f \u0438\u0433\u0440\u0430\u0435\u0442 \u0438 \u0432 \u043f\u0440\u0430\u043a\u0442\u0438\u043a\u0435. \u0417\u0430\u0442\u0435\u043c \u0432\u043a\u043b\u044e\u0447\u0438\u0442\u0435 Practice Music Sync \u0432 \u043d\u0430\u0441\u0442\u0440\u043e\u0439\u043a\u0430\u0445 \u043f\u0440\u0430\u043a\u0442\u0438\u043a\u0438.",
        "\u0412\u043a\u043b: \u043d\u043e\u043a\u043b\u0438\u043f, \u043f\u0440\u044b\u0436\u043a\u0438 \u0432 \u0432\u043e\u0437\u0434\u0443\u0445\u0435 \u0438 \u0441\u043a\u043e\u0440\u043e\u0441\u0442\u044c \u0440\u0430\u0431\u043e\u0442\u0430\u044e\u0442 \u0442\u043e\u043b\u044c\u043a\u043e \u0432 \u0440\u0435\u0436\u0438\u043c\u0435 \u043f\u0440\u0430\u043a\u0442\u0438\u043a\u0438 \u0438\u043b\u0438 \u0442\u0435\u0441\u0442\u0430. \u0412\u044b\u043a\u043b: \u0440\u0430\u0431\u043e\u0442\u0430\u044e\u0442 \u0432\u0435\u0437\u0434\u0435.",
        "\u0420\u0430\u0437\u043c\u0435\u0440 \u043f\u043b\u0430\u0432\u0430\u044e\u0449\u0435\u0433\u043e \u0448\u0430\u0440\u0430 \u043c\u0435\u043d\u044e.",
        "\u041d\u0430\u0441\u043a\u043e\u043b\u044c\u043a\u043e \u043f\u043b\u043e\u0442\u043d\u043e \u0432\u0438\u0434\u0435\u043d \u0448\u0430\u0440.",
        "\u041f\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0435\u0442 \u0448\u0430\u0440 \u043f\u0440\u0438 \u043f\u0430\u0443\u0437\u0435 \u0443\u0440\u043e\u0432\u043d\u044f, \u0447\u0442\u043e\u0431\u044b \u043e\u0442\u043a\u0440\u044b\u0442\u044c \u043c\u0435\u043d\u044e. \u0412\u043e \u0432\u0440\u0435\u043c\u044f \u0438\u0433\u0440\u044b \u0448\u0430\u0440 \u0441\u043a\u0440\u044b\u0442.",
        "\u041f\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0435\u0442 \u043a\u0440\u0443\u0433 \u0442\u0430\u043c, \u0433\u0434\u0435 \u0432\u044b \u043a\u0430\u0441\u0430\u0435\u0442\u0435\u0441\u044c \u044d\u043a\u0440\u0430\u043d\u0430.",
        "\u0420\u0430\u0437\u043c\u0435\u0440 \u043a\u0440\u0443\u0433\u0430 \u043a\u0430\u0441\u0430\u043d\u0438\u044f.",
        "\u041d\u0430\u0441\u043a\u043e\u043b\u044c\u043a\u043e \u043f\u043b\u043e\u0442\u043d\u043e \u0432\u0438\u0434\u0435\u043d \u043a\u0440\u0443\u0433 \u043a\u0430\u0441\u0430\u043d\u0438\u044f.",
        "\u041a\u0430\u043a \u0434\u043e\u043b\u0433\u043e \u043a\u0440\u0443\u0433 \u0438\u0441\u0447\u0435\u0437\u0430\u0435\u0442.",
        "\u041a\u0440\u0430\u0441\u043d\u0430\u044f \u0441\u043e\u0441\u0442\u0430\u0432\u043b\u044f\u044e\u0449\u0430\u044f \u0446\u0432\u0435\u0442\u0430 \u043a\u0440\u0443\u0433\u0430 (0-255).",
        "\u0417\u0435\u043b\u0451\u043d\u0430\u044f \u0441\u043e\u0441\u0442\u0430\u0432\u043b\u044f\u044e\u0449\u0430\u044f \u0446\u0432\u0435\u0442\u0430 \u043a\u0440\u0443\u0433\u0430 (0-255).",
        "\u0421\u0438\u043d\u044f\u044f \u0441\u043e\u0441\u0442\u0430\u0432\u043b\u044f\u044e\u0449\u0430\u044f \u0446\u0432\u0435\u0442\u0430 \u043a\u0440\u0443\u0433\u0430 (0-255).",
        "\u0421\u043e\u0445\u0440\u0430\u043d\u0451\u043d\u043d\u0430\u044f \u0433\u043e\u0440\u0438\u0437\u043e\u043d\u0442\u0430\u043b\u044c\u043d\u0430\u044f \u043f\u043e\u0437\u0438\u0446\u0438\u044f \u0448\u0430\u0440\u0430.",
        "\u0421\u043e\u0445\u0440\u0430\u043d\u0451\u043d\u043d\u0430\u044f \u0432\u0435\u0440\u0442\u0438\u043a\u0430\u043b\u044c\u043d\u0430\u044f \u043f\u043e\u0437\u0438\u0446\u0438\u044f \u0448\u0430\u0440\u0430.",
        "0 \u0430\u043d\u0433\u043b\u0438\u0439\u0441\u043a\u0438\u0439, 1 \u0438\u0441\u043f\u0430\u043d\u0441\u043a\u0438\u0439, 2 \u0440\u0443\u0441\u0441\u043a\u0438\u0439.",
         "\u0421\u043a\u043e\u043b\u044c\u043a\u043e \u0438\u043a\u043e\u043d\u043e\u043a \u043a\u0430\u0436\u0434\u043e\u0433\u043e \u0442\u0438\u043f\u0430 \u0443 \u0432\u0430\u0441 \u0435\u0441\u0442\u044c (\u0437\u0430\u0434\u0430\u0451\u0442\u0441\u044f \u0432 \u0421\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0435, 0 = \u0442\u043e\u043b\u044c\u043a\u043e \u0432\u0430\u0448\u0438).",
         "\u041a\u0430\u043a\u043e\u0439 \u0444\u043e\u043d \u0443 \u043c\u0435\u043d\u044e: 0 \u043e\u0431\u044b\u0447\u043d\u044b\u0439, 1 \u043a\u043e\u0441\u043c\u043e\u0441, 2 \u043a\u0430\u043c\u0435\u043d\u043d\u044b\u0439, 3 \u0420\u043e\u0431\u0422\u043e\u043f."}};

    inline const char* featureName(Lang l, int i) {
        if (i < 0 || i >= kCount) return "";
        if (l == Lang::Es) return kNamesEs[i];
        if (l == Lang::Ru) return kNamesRu[i];
        return kDefs[i].name;
    }
    inline const char* featureDesc(Lang l, int i) {
        if (i < 0 || i >= kCount) return "";
        if (l == Lang::Es) return kDescsEs[i];
        if (l == Lang::Ru) return kDescsRu[i];
        return kDefs[i].desc;
    }

    // ------------------------------------------------------------------ keybinds

    enum class FixedAction : int {
        JumpP1, JumpP2, OpenMenu, Panic, StartPosPrev, StartPosNext, Count
    };
    constexpr int kFixedActions = static_cast<int>(FixedAction::Count);

    // One entry per thing that can have a key: the fixed actions, then every toggle feature
    // (except Safe mode, which always needs the on-screen confirmation).
    struct ActionRef {
        bool fixed = true;
        int index = 0;    // FixedAction value, or feature index
    };

    inline std::vector<ActionRef> const& actions() {
        static const std::vector<ActionRef> list = [] {
            std::vector<ActionRef> out;
            for (int i = 0; i < kFixedActions; ++i) out.push_back({true, i});
            for (int i = 0; i < kCount; ++i) {
                if (kDefs[i].kind == Kind::Toggle && kDefs[i].cat != Cat::Hidden && i != idx(F::PracticeOnly)) {
                    out.push_back({false, i});
                }
            }
            return out;
        }();
        return list;
    }

    inline int actionCount() { return static_cast<int>(actions().size()); }

    inline std::string actionId(int a) {
        static const char* fixedIds[kFixedActions] = {"jump_p1", "jump_p2", "open_menu", "panic",
                                                      "startpos_prev", "startpos_next"};
        if (a < 0 || a >= actionCount()) return "";
        ActionRef const& r = actions()[static_cast<size_t>(a)];
        return r.fixed ? fixedIds[r.index] : kDefs[r.index].key;
    }

    inline std::string actionName(Lang l, int a) {
        if (a < 0 || a >= actionCount()) return "";
        ActionRef const& r = actions()[static_cast<size_t>(a)];
        if (!r.fixed) return featureName(l, r.index);
        return tr(l, static_cast<S>(static_cast<int>(S::ActJumpP1) + r.index));
    }

    // Keys use the game's key codes (the same numbers as Windows virtual keys). 0 = no key.
    inline bool keyAllowed(int key) {
        return key > 0 && key <= 400 && key != 27;   // 27 = Escape: it cancels the capture
    }

    inline std::string keyName(Lang l, int key) {
        if (key <= 0) return tr(l, S::KeyNone);
        if (key >= 65 && key <= 90) return std::string(1, static_cast<char>(key));
        if (key >= 48 && key <= 57) return std::string(1, static_cast<char>(key));
        if (key >= 96 && key <= 105) return "Num" + std::to_string(key - 96);
        if (key >= 112 && key <= 123) return "F" + std::to_string(key - 111);
        switch (key) {
            case 8: return "Backspace";
            case 9: return "Tab";
            case 13: return "Enter";
            case 16: return "Shift";
            case 17: return "Ctrl";
            case 18: return "Alt";
            case 20: return "CapsLock";
            case 32: return "Space";
            case 33: return "PageUp";
            case 34: return "PageDown";
            case 35: return "End";
            case 36: return "Home";
            case 37: return "Left";
            case 38: return "Up";
            case 39: return "Right";
            case 40: return "Down";
            case 45: return "Insert";
            case 46: return "Delete";
            default: return "Key " + std::to_string(key);
        }
    }

    struct KeyMap {
        std::vector<int> code;   // one per action, 0 = unbound
        KeyMap() : code(static_cast<size_t>(actionCount()), 0) {}

        int actionFor(int key) const {
            if (key <= 0) return -1;
            for (size_t i = 0; i < code.size(); ++i) {
                if (code[i] == key) return static_cast<int>(i);
            }
            return -1;
        }

        // Gives `key` to `action`. A key belongs to one action only: if another one had it, it loses it
        // and its index is returned (-1 when nobody lost it). key 0 clears the action.
        int assign(int action, int key) {
            if (action < 0 || action >= static_cast<int>(code.size())) return -1;
            if (key == 0) {
                code[static_cast<size_t>(action)] = 0;
                return -1;
            }
            if (!keyAllowed(key)) return -1;
            int displaced = -1;
            for (size_t i = 0; i < code.size(); ++i) {
                if (static_cast<int>(i) != action && code[i] == key) {
                    code[i] = 0;
                    displaced = static_cast<int>(i);
                }
            }
            code[static_cast<size_t>(action)] = key;
            return displaced;
        }
    };

    // "bind.noclip=75": only bound actions are written.
    inline std::string serializeKeys(KeyMap const& km) {
        std::string out;
        for (int a = 0; a < actionCount(); ++a) {
            if (km.code[static_cast<size_t>(a)] > 0) out += "bind." + actionId(a) + "=" + std::to_string(km.code[static_cast<size_t>(a)]) + "\n";
        }
        return out;
    }

    // Unknown ids, bad numbers and keys that are not allowed are ignored; a key already given to an
    // earlier line is not given twice.
    inline void parseKeys(KeyMap& km, std::string const& text) {
        std::istringstream in(text);
        std::string line;
        while (std::getline(in, line)) {
            while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
            if (line.rfind("bind.", 0) != 0) continue;
            const auto eq = line.find('=');
            if (eq == std::string::npos) continue;
            const std::string id = line.substr(5, eq - 5);
            std::istringstream num(line.substr(eq + 1));
            num.imbue(std::locale::classic());
            long long v = 0;
            num >> v;
            if (num.fail() || v <= 0 || v > 400 || !keyAllowed(static_cast<int>(v))) continue;
            for (int a = 0; a < actionCount(); ++a) {
                if (actionId(a) == id) {
                    if (km.actionFor(static_cast<int>(v)) < 0) km.code[static_cast<size_t>(a)] = static_cast<int>(v);
                    break;
                }
            }
        }
    }

    // ---------------------------------------------------------------- start positions

    // Index -1 is the normal start of the level, 0..count-1 are the StartPos objects (sorted by X).
    inline int nextStartIndex(int current, int delta, int count) {
        if (count <= 0) return -1;
        int next = current + (delta >= 0 ? 1 : -1);
        if (next < -1) next = count - 1;
        if (next >= count) next = -1;
        return next;
    }

    // ----------------------------------------------------------------- click circle

    // 0-100 percent -> 0-255, rounded (so 100% is exactly 255, not 254.99 cut down to 254).
    inline int percentToByte(double percent) {
        return static_cast<int>(std::lround(std::clamp(percent, 0.0, 100.0) * 255.0 / 100.0));
    }

    struct ClickLook {
        int r = 0, g = 0, b = 0;
        float diameter = 0.f;   // in points
        int opacity = 0;        // 0-255
        float seconds = 0.f;
    };

    inline ClickLook clickLook(Values const& v) {
        ClickLook c;
        c.r = static_cast<int>(std::clamp(v.num(F::ClickR), 0.0, 255.0));
        c.g = static_cast<int>(std::clamp(v.num(F::ClickG), 0.0, 255.0));
        c.b = static_cast<int>(std::clamp(v.num(F::ClickB), 0.0, 255.0));
        c.diameter = static_cast<float>(60.0 * v.num(F::ClickSize) / 100.0);
        c.opacity = percentToByte(v.num(F::ClickOpacity));
        c.seconds = static_cast<float>(std::clamp(v.num(F::ClickTime), 0.1, 2.0));
        return c;
    }

    // ----------------------------------------------------------------- presets

    enum class Preset { Panic = 0, Practice = 1, Performance = 2, MinimalVisuals = 3 };
    constexpr int kPresetCount = 4;

    inline const char* presetName(Lang l, Preset p) {
        static const char* names[kPresetCount][kLangCount] = {
            {"Panic: everything off", "P\u00e1nico: todo apagado", "\u041f\u0430\u043d\u0438\u043a\u0430: \u0432\u0441\u0451 \u0432\u044b\u043a\u043b\u044e\u0447\u0435\u043d\u043e"},
            {"Practice", "Pr\u00e1ctica", "\u041f\u0440\u0430\u043a\u0442\u0438\u043a\u0430"},
            {"Performance", "Rendimiento", "\u041f\u0440\u043e\u0438\u0437\u0432\u043e\u0434\u0438\u0442\u0435\u043b\u044c\u043d\u043e\u0441\u0442\u044c"},
            {"Minimal visuals", "Visuales m\u00ednimos", "\u041c\u0438\u043d\u0438\u043c\u0443\u043c \u044d\u0444\u0444\u0435\u043a\u0442\u043e\u0432"}};
        const int i = static_cast<int>(p);
        if (i < 0 || i >= kPresetCount) return "";
        return names[i][static_cast<int>(l)];
    }

    inline const char* presetDesc(Lang l, Preset p) {
        static const char* descs[kPresetCount][kLangCount] = {
            {"Turns every feature off", "Apaga todas las funciones", "\u0412\u044b\u043a\u043b\u044e\u0447\u0430\u0435\u0442 \u0432\u0441\u0435 \u0444\u0443\u043d\u043a\u0446\u0438\u0438"},
            {"Custom respawn 0.5 s, stats and accuracy HUD", "Reaparici\u00f3n 0.5 s, estad\u00edsticas y precisi\u00f3n en pantalla", "\u0412\u043e\u0437\u0440\u043e\u0436\u0434\u0435\u043d\u0438\u0435 0.5 \u0441, \u0441\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0430 \u0438 \u0442\u043e\u0447\u043d\u043e\u0441\u0442\u044c \u043d\u0430 \u044d\u043a\u0440\u0430\u043d\u0435"},
            {"Auto LDM, no glow, no shaders, no particles, eco, FPS", "LDM auto, sin brillo, shaders ni part\u00edculas, eco, FPS", "\u0410\u0432\u0442\u043e LDM, \u0431\u0435\u0437 \u0441\u0432\u0435\u0447\u0435\u043d\u0438\u044f, \u0448\u0435\u0439\u0434\u0435\u0440\u043e\u0432 \u0438 \u0447\u0430\u0441\u0442\u0438\u0446, \u044d\u043a\u043e, FPS"},
            {"No death effect, no particles, no glow", "Sin efecto de muerte, part\u00edculas ni brillo", "\u0411\u0435\u0437 \u044d\u0444\u0444\u0435\u043a\u0442\u0430 \u0441\u043c\u0435\u0440\u0442\u0438, \u0447\u0430\u0441\u0442\u0438\u0446 \u0438 \u0441\u0432\u0435\u0447\u0435\u043d\u0438\u044f"}};
        const int i = static_cast<int>(p);
        if (i < 0 || i >= kPresetCount) return "";
        return descs[i][static_cast<int>(l)];
    }

    // Every preset starts from "all off" but keeps the menu ball and the practice-only safety.
    inline void applyPreset(Values& vals, Preset p) {
        const Values keep = vals;
        vals.reset();
        for (F f : {F::BallSize, F::BallOpacity, F::BallInPause, F::BallX, F::BallY, F::Language, F::IconLimit, F::Wallpaper, F::PracticeOnly}) {
            vals.set(f, keep.num(f));
        }
        switch (p) {
            case Preset::Panic: break;
            case Preset::Practice:
                vals.set(F::Respawn, 1);
                vals.set(F::RespawnTime, 0.5);
                vals.set(F::HudStats, 1);
                vals.set(F::HudAcc, 1);
                break;
            case Preset::Performance:
                vals.set(F::AutoLdm, 1);
                vals.set(F::NoGlow, 1);
                vals.set(F::NoShaders, 1);
                vals.set(F::NoParticles, 1);
                vals.set(F::Eco, 1);
                vals.set(F::HudFps, 1);
                break;
            case Preset::MinimalVisuals:
                vals.set(F::NoDeathFx, 1);
                vals.set(F::NoParticles, 1);
                vals.set(F::NoGlow, 1);
                break;
        }
    }

    // ------------------------------------------------------------------ cheats

    inline bool cheatsAllowed(bool practiceOnly, bool inPractice, bool inTest) {
        return !practiceOnly || inPractice || inTest;
    }

    inline bool anyCheatEnabled(Values const& v) {
        return v.on(F::Noclip) || v.on(F::JumpHack) || v.num(F::Speed) < 0.999;
    }

    inline double speedFactor(Values const& v, bool allowed) {
        return allowed ? std::clamp(v.num(F::Speed), 0.1, 1.0) : 1.0;
    }

    inline double accuracyPercent(int frames, int deathFrames) {
        if (frames <= 0) return 100.0;
        const int d = std::clamp(deathFrames, 0, frames);
        return 100.0 * (1.0 - static_cast<double>(d) / static_cast<double>(frames));
    }

    // minAccPct <= 0 means "never die". Under 30 frames there is too little data to judge.
    inline bool noclipBlocksDeath(double minAccPct, int frames, int deathFramesSoFar) {
        if (minAccPct <= 0.0) return true;
        if (frames < 30) return true;
        return accuracyPercent(frames, deathFramesSoFar + 1) >= minAccPct;
    }

    struct Attempt {
        int frames = 0;
        int deathFrames = 0;
        void reset() { frames = deathFrames = 0; }
    };

    // ------------------------------------------------------------------- stats

    struct SessionStats {
        int attempts = 0;
        int deaths = 0;
        double furthest = 0.0;       // furthest death, in percent
        double seconds = 0.0;
        std::deque<double> last;     // last deaths, newest at the back
        std::array<int, 20> zones{}; // 5% buckets

        void reset() { *this = SessionStats{}; }
        void onAttempt() { ++attempts; }
        void addTime(double dt) {
            if (dt > 0) seconds += dt;
        }
        void onDeath(double pct) {
            pct = std::clamp(std::isfinite(pct) ? pct : 0.0, 0.0, 100.0);
            ++deaths;
            furthest = std::max(furthest, pct);
            last.push_back(pct);
            while (last.size() > 10) last.pop_front();
            ++zones[std::min(19, static_cast<int>(pct / 5.0))];
        }
        // Returns the bucket with most deaths (first one on ties) or -1 when there are none.
        int hotZone(int& count) const {
            int best = -1;
            count = 0;
            for (int i = 0; i < 20; ++i) {
                if (zones[i] > count) {
                    count = zones[i];
                    best = i;
                }
            }
            return best;
        }
    };

    inline std::string formatTime(double sec) {
        const long long s = static_cast<long long>(std::max(0.0, sec));
        char buf[24];
        std::snprintf(buf, sizeof(buf), "%lld:%02lld", s / 60, s % 60);
        return buf;
    }

    inline std::string fmt1(double x) {
        char buf[24];
        std::snprintf(buf, sizeof(buf), "%.1f", x);
        return buf;
    }

    inline std::vector<std::string> statsLines(SessionStats const& s, double accPct, Lang l = Lang::En) {
        std::vector<std::string> out;
        out.push_back(std::string(tr(l, S::Attempts)) + ": " + std::to_string(s.attempts) + "   " + tr(l, S::Deaths) +
                      ": " + std::to_string(s.deaths));
        out.push_back(std::string(tr(l, S::Furthest)) + ": " + fmt1(s.furthest) + "%   " + tr(l, S::Time) + ": " +
                      formatTime(s.seconds));
        out.push_back(std::string(tr(l, S::NoclipAcc)) + ": " + fmt1(accPct) + "%");
        std::string last = std::string(tr(l, S::LastDeaths)) + ": ";
        if (s.last.empty()) {
            last += tr(l, S::NoneYet);
        } else {
            const size_t from = s.last.size() > 6 ? s.last.size() - 6 : 0;
            for (size_t i = from; i < s.last.size(); ++i) {
                if (i > from) last += ", ";
                last += fmt1(s.last[i]) + "%";
            }
        }
        out.push_back(last);
        int count = 0;
        const int zone = s.hotZone(count);
        if (zone < 0) {
            out.push_back(std::string(tr(l, S::HotZone)) + ": " + tr(l, S::NoneYet));
        } else {
            out.push_back(std::string(tr(l, S::HotZone)) + ": " + std::to_string(zone * 5) + "-" +
                          std::to_string(zone * 5 + 5) + "% (" + std::to_string(count) + " " + tr(l, S::DeathsWord) + ")");
        }
        return out;
    }

    // ---------------------------------------------------------------- FPS / eco

    struct FpsSample {
        float fps = 0.f;
        float ms = 0.f;
    };

    struct FpsMeter {
        float acc = 0.f;
        int frames = 0;
        bool push(float dt, float windowSec, FpsSample& out) {
            if (!(dt > 0.f)) return false;
            acc += dt;
            ++frames;
            if (acc < windowSec) return false;
            out.fps = static_cast<float>(frames) / acc;
            out.ms = 1000.f * acc / static_cast<float>(frames);
            acc = 0.f;
            frames = 0;
            return true;
        }
        void reset() { acc = 0.f; frames = 0; }
    };

    enum class Pressure { None = 0, Low = 1 };

    // Low under the target FPS; needs 5 FPS above the target to calm down (no flicker).
    inline Pressure updatePressure(Pressure prev, float fps, int target) {
        const float t = static_cast<float>(target);
        if (fps < t) return Pressure::Low;
        if (prev == Pressure::Low && fps < t + 5.f) return Pressure::Low;
        return Pressure::None;
    }

    // ---------------------------------------------------------------------- HUD

    struct HudInput {
        bool fps = false, stats = false, acc = false, cheats = false;
        FpsSample sample;
        SessionStats const* session = nullptr;
        double accuracy = 100.0;
        bool cheatsOn = false;
        Lang lang = Lang::En;
    };

    inline std::string hudText(HudInput const& in) {
        std::vector<std::string> lines;
        if (in.fps) {
            char buf[40];
            std::snprintf(buf, sizeof(buf), "%.0f FPS  %.1f ms", in.sample.fps, in.sample.ms);
            lines.push_back(buf);
        }
        if (in.stats && in.session) {
            lines.push_back(std::string(tr(in.lang, S::HudAtt)) + " " + std::to_string(in.session->attempts) + "  " +
                            tr(in.lang, S::HudDeaths) + " " + std::to_string(in.session->deaths) + "  " +
                            tr(in.lang, S::HudBest) + " " + fmt1(in.session->furthest) + "%");
        }
        if (in.acc) lines.push_back(std::string(tr(in.lang, S::HudAcc)) + " " + fmt1(in.accuracy) + "%");
        if (in.cheats && in.cheatsOn) lines.push_back(tr(in.lang, S::CheatsOn));
        std::string out;
        for (size_t i = 0; i < lines.size(); ++i) {
            if (i) out += "\n";
            out += lines[i];
        }
        return out;
    }

    // ------------------------------------------------------------ fun background

    // Small stars and bubbles that float slowly behind the menu. Positions are fractions of the panel
    // (kept away from the border); the same call always gives the same picture.
    struct Rgb {
        int r = 255, g = 255, b = 255;
    };

    inline Rgb floaterColor(int i) {
        static const Rgb palette[8] = {{255, 120, 190}, {90, 220, 255}, {255, 230, 90}, {140, 255, 160},
                                       {255, 160, 70},  {200, 150, 255}, {120, 255, 220}, {255, 255, 255}};
        return palette[((i % 8) + 8) % 8];
    }

    struct Floater {
        float fx = 0.5f, fy = 0.5f;   // position, 0-1 of the panel
        float size = 10.f;            // diameter in points
        int color = 0;                // index for floaterColor
        bool star = false;
        float dx = 0.f, dy = 0.f;     // how far it drifts (points)
        float period = 3.f;           // seconds for one way
        float spin = 0.f;             // seconds per turn (stars only)
        int opacity = 100;            // 0-255
    };

    inline std::vector<Floater> funFloaters(int count) {
        std::vector<Floater> out;
        uint32_t seed = 12345u;
        auto next = [&seed]() {
            seed = seed * 1664525u + 1013904223u;
            return static_cast<float>((seed >> 8) & 0xFFFFu) / 65535.f;   // 0..1
        };
        for (int i = 0; i < std::clamp(count, 0, 60); ++i) {
            Floater f;
            f.fx = 0.07f + 0.86f * next();
            f.fy = 0.10f + 0.80f * next();
            f.star = (i % 3 == 0);
            f.size = f.star ? 14.f + 12.f * next() : 8.f + 14.f * next();
            f.color = i % 8;
            f.dx = (next() - 0.5f) * 20.f;
            f.dy = 5.f + 9.f * next();   // mostly up and down
            f.period = 2.2f + 2.4f * next();
            f.spin = f.star ? 5.f + 6.f * next() : 0.f;
            f.opacity = 70 + static_cast<int>(60.f * next());
            out.push_back(f);
        }
        return out;
    }


    // ------------------------------------------------------------------ social networks
    // Your names are shared as one short comment on your GD profile ("MM|yt=Name;x=Name"). Only the name is
    // stored: the link is built here from a fixed address, so nobody can put a link of their own on a profile.

    constexpr int kSocialLimit = 140;     // longest comment on a profile
    constexpr int kSocialMaxName = 30;    // longest name of one network
    constexpr int kSocialCount = 18;

    struct SocialDef {
        const char* code;     // 1 or 2 letters, used in the comment
        const char* name;     // shown in the menu
        const char* prefix;   // the link is prefix + name
    };

    constexpr std::array<SocialDef, kSocialCount> kSocials = {{
        SocialDef{"yt", "YouTube", "https://www.youtube.com/@"},
        SocialDef{"x", "X (Twitter)", "https://x.com/"},
        SocialDef{"tv", "Twitch", "https://www.twitch.tv/"},
        SocialDef{"dc", "Discord (invite)", "https://discord.gg/"},
        SocialDef{"ig", "Instagram", "https://www.instagram.com/"},
        SocialDef{"tt", "TikTok", "https://www.tiktok.com/@"},
        SocialDef{"fb", "Facebook", "https://www.facebook.com/"},
        SocialDef{"rd", "Reddit", "https://www.reddit.com/user/"},
        SocialDef{"tg", "Telegram", "https://t.me/"},
        SocialDef{"kk", "Kick", "https://kick.com/"},
        SocialDef{"st", "Steam", "https://steamcommunity.com/id/"},
        SocialDef{"gh", "GitHub", "https://github.com/"},
        SocialDef{"sp", "Spotify", "https://open.spotify.com/user/"},
        SocialDef{"sc", "SoundCloud", "https://soundcloud.com/"},
        SocialDef{"sn", "Snapchat", "https://www.snapchat.com/add/"},
        SocialDef{"bs", "Bluesky", "https://bsky.app/profile/"},
        SocialDef{"th", "Threads", "https://www.threads.net/@"},
        SocialDef{"pn", "Pinterest", "https://www.pinterest.com/"},
    }};

    constexpr const char* kSocialChars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-";

    inline bool socialCharOk(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == '_' ||
               c == '-';
    }

    // A name as it is kept: no spaces or leading @, only letters, digits and . _ -, at most 30 characters.
    inline std::string socialSanitize(std::string const& text) {
        std::string out;
        for (char c : text) {
            if (out.empty() && (c == '@' || c == ' ')) continue;
            if (!socialCharOk(c)) continue;
            if (static_cast<int>(out.size()) >= kSocialMaxName) break;
            out.push_back(c);
        }
        return out;
    }

    inline std::string socialUrl(int idx, std::string const& name) {
        if (idx < 0 || idx >= kSocialCount || name.empty()) return std::string();
        return std::string(kSocials[static_cast<size_t>(idx)].prefix) + name;
    }

    inline int socialIndexOf(std::string const& code) {
        for (int i = 0; i < kSocialCount; ++i) {
            if (code == kSocials[static_cast<size_t>(i)].code) return i;
        }
        return -1;
    }

    inline bool socialIsPost(std::string const& text) {
        return text.rfind("MM|", 0) == 0;
    }

    // names[i] is the name for network i (it may be shorter than the list). Empty when there is nothing to share.
    inline std::string socialEncode(std::vector<std::string> const& names) {
        std::string body;
        for (size_t i = 0; i < names.size() && i < static_cast<size_t>(kSocialCount); ++i) {
            const std::string name = socialSanitize(names[i]);
            if (name.empty()) continue;
            if (!body.empty()) body.push_back(';');
            body += kSocials[i].code;
            body.push_back('=');
            body += name;
        }
        return body.empty() ? std::string() : "MM|" + body;
    }

    // Reads a comment made by socialEncode. Anything that does not look right is skipped, never repaired.
    inline std::vector<std::pair<int, std::string>> socialDecode(std::string const& text) {
        std::vector<std::pair<int, std::string>> out;
        size_t end = text.size();
        while (end > 0 && (text[end - 1] == ' ' || text[end - 1] == '\n' || text[end - 1] == '\r')) --end;
        const std::string whole = text.substr(0, end);
        if (!socialIsPost(whole)) return out;
        size_t pos = 3;
        while (pos <= whole.size()) {
            size_t next = whole.find(';', pos);
            if (next == std::string::npos) next = whole.size();
            const std::string token = whole.substr(pos, next - pos);
            const size_t eq = token.find('=');
            if (eq != std::string::npos) {
                const int idx = socialIndexOf(token.substr(0, eq));
                const std::string name = token.substr(eq + 1);
                bool seen = false;
                for (auto const& p : out) seen = seen || p.first == idx;
                if (idx >= 0 && !seen && !name.empty() && socialSanitize(name) == name) out.emplace_back(idx, name);
            }
            pos = next + 1;
        }
        return out;
    }


    // The key chosen in Geode's settings to open the menu: "A".."Z" or "F1".."F12" ("None" or anything else = no key).
    // The numbers are the ones the game uses for its keys (letters are their capital letter codes).
    inline int openKeyFromName(std::string const& name) {
        if (name.size() == 1 && name[0] >= 'A' && name[0] <= 'Z') return static_cast<int>(name[0]);
        if (name.size() >= 2 && name.size() <= 3 && name[0] == 'F') {
            int n = 0;
            for (size_t i = 1; i < name.size(); ++i) {
                if (name[i] < '0' || name[i] > '9') return 0;
                n = n * 10 + (name[i] - '0');
            }
            if (n >= 1 && n <= 12) return 111 + n;
        }
        return 0;
    }

} // namespace mm
