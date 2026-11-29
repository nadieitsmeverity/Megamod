#include "../src/logic.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <set>
using namespace mm;
int main() {
    // ---- registry integrity
    static_assert(kCount == 43, "feature count changed: update the menu/docs");
    std::set<std::string> keys;
    for (int i = 0; i < kCount; ++i) {
        auto const& d = kDefs[i];
        assert(d.key && d.name && d.desc);
        assert(keys.insert(d.key).second);                         // unique keys
        assert(d.def >= d.min && d.def <= d.max);                  // default inside range
        assert(d.kind == Kind::Number || (d.min == 0 && d.max == 1));
        assert(clampStep(d, d.def) == d.def);                      // default is a valid stepped value
    }
    // enum order == table order (spot checks on both ends and every category start)
    assert(std::string(kDefs[idx(F::Noclip)].key) == "noclip");
    assert(std::string(kDefs[idx(F::Speed)].key) == "speed");
    assert(std::string(kDefs[idx(F::RespawnTime)].key) == "respawn_time");
    assert(std::string(kDefs[idx(F::NoGlow)].key) == "no_glow");
    assert(std::string(kDefs[idx(F::NoMirror)].key) == "no_mirror");
    assert(std::string(kDefs[idx(F::AutoLdm)].key) == "auto_ldm");
    assert(std::string(kDefs[idx(F::EcoTarget)].key) == "eco_target");
    assert(std::string(kDefs[idx(F::HudFps)].key) == "hud_fps");
    assert(std::string(kDefs[idx(F::HudCheats)].key) == "hud_cheats");
    assert(std::string(kDefs[idx(F::UnlockIcons)].key) == "unlock_icons");
    assert(std::string(kDefs[idx(F::BallOpacity)].key) == "ball_opacity");
    assert(std::string(kDefs[idx(F::BallInPause)].key) == "ball_in_pause");
    assert(std::string(kDefs[idx(F::BallX)].key) == "ball_x" && std::string(kDefs[idx(F::Language)].key) == "language");
    assert(kDefs[idx(F::Noclip)].cat == Cat::Player && kDefs[idx(F::RespawnTime)].cat == Cat::Player);
    assert(kDefs[idx(F::NoGlow)].cat == Cat::Visual && kDefs[idx(F::NoMirror)].cat == Cat::Visual);
    assert(kDefs[idx(F::AutoLdm)].cat == Cat::Perf && kDefs[idx(F::EcoTarget)].cat == Cat::Perf);
    assert(kDefs[idx(F::HudFps)].cat == Cat::Hud && kDefs[idx(F::HudCheats)].cat == Cat::Hud);
    assert(kDefs[idx(F::UnlockIcons)].cat == Cat::Bypass && kDefs[idx(F::BallInPause)].cat == Cat::Misc);
    assert(kDefs[idx(F::BallX)].cat == Cat::Hidden && kDefs[idx(F::Language)].cat == Cat::Hidden);
    int perCat[8] = {0,0,0,0,0,0,0,0};
    for (int i = 0; i < kCount; ++i) perCat[static_cast<int>(kDefs[i].cat)]++;
    assert(perCat[0]==6 && perCat[1]==7 && perCat[2]==3 && perCat[3]==4 && perCat[4]==4 && perCat[5]==7 && perCat[6]==5 && perCat[7]==7);
    assert(std::string(kDefs[idx(F::ShowClicks)].key) == "show_clicks" && std::string(kDefs[idx(F::ClickB)].key) == "click_b");
    assert(kDefs[idx(F::ShowClicks)].cat == Cat::Clicks && kDefs[idx(F::ClickB)].cat == Cat::Clicks);
    assert(kDefs[idx(F::BallX)].cat == Cat::Hidden);

    // ---- clamp / step
    auto const& sp = kDefs[idx(F::Speed)];
    assert(clampStep(sp, 5.0) == 1.0 && clampStep(sp, -1.0) == 0.1);
    assert(std::fabs(clampStep(sp, 0.52) - 0.5) < 1e-9);
    assert(std::fabs(stepped(sp, 1.0, -1) - 0.95) < 1e-9);
    assert(stepped(sp, 1.0, +1) == 1.0);                           // cannot go above the max
    assert(std::fabs(stepped(sp, 0.1, -1) - 0.1) < 1e-9);          // nor under the min
    assert(clampStep(kDefs[0], 0.7) == 1.0 && clampStep(kDefs[0], 0.2) == 0.0);
    assert(clampStep(sp, NAN) == 1.0);                             // NaN falls back to the default

    // ---- config file round trip + hostile input
    Values a;
    a.set(F::Noclip, 1); a.set(F::Speed, 0.35); a.set(F::RespawnTime, 1.2); a.set(F::BallX, 321); a.set(F::BallY, 777); a.set(F::Language, 2);
    Values b;
    parse(b, serialize(a));
    for (int i = 0; i < kCount; ++i) assert(std::fabs(a.v[i] - b.v[i]) < 1e-6);
    Values c;
    parse(c, "garbage\n=5\nnoclip=abc\nspeed=99\nunknown=1\nball_size=-4\r\nhud_fps = 1\nno_glow=1\n");
    assert(c.num(F::Speed) == 1.0);                                // clamped
    assert(c.num(F::BallSize) == 30.0);                            // clamped to min
    Values old;                                                    // an old config (with the removed ball_corner key) still loads
    parse(old, "noclip=1\nball_corner=3\nlanguage=9\n");
    assert(old.on(F::Noclip) && old.num(F::Language) == 2.0);
    assert(!c.on(F::Noclip));                                      // "abc" ignored
    assert(c.on(F::NoGlow));                                       // valid line still applied
    assert(!c.on(F::PracticeOnly));                                // safe mode is OFF by default: cheats work outside practice mode

    // ---- presets keep the safety and the ball
    Values p;
    p.set(F::PracticeOnly, 0); p.set(F::BallX, 400); p.set(F::BallY, 600); p.set(F::BallSize, 90); p.set(F::BallOpacity, 40); p.set(F::Language, 1); p.set(F::BallInPause, 0);
    p.set(F::Noclip, 1); p.set(F::JumpHack, 1);
    applyPreset(p, Preset::Panic);
    assert(!p.on(F::Noclip) && !p.on(F::JumpHack) && !anyCheatEnabled(p));
    assert(!p.on(F::PracticeOnly) && p.num(F::BallX) == 400 && p.num(F::BallY) == 600 && p.num(F::BallSize) == 90 && p.num(F::BallOpacity) == 40);
    p.set(F::IconLimit, 250); applyPreset(p, Preset::Panic); assert(p.num(F::IconLimit) == 250);   // presets keep the icons you set
    assert(Values().num(F::IconLimit) == 0);
    assert(p.num(F::Language) == 1 && !p.on(F::BallInPause));    // presets keep the language and the ball settings
    applyPreset(p, Preset::Practice);
    assert(p.on(F::Respawn) && p.on(F::HudStats) && p.on(F::HudAcc) && !anyCheatEnabled(p));
    applyPreset(p, Preset::Performance);
    assert(p.on(F::AutoLdm) && p.on(F::NoGlow) && p.on(F::NoShaders) && p.on(F::NoParticles) && p.on(F::Eco) && p.on(F::HudFps));
    assert(!p.on(F::Respawn) && !anyCheatEnabled(p));              // presets never enable cheats
    applyPreset(p, Preset::MinimalVisuals);
    assert(p.on(F::NoDeathFx) && p.on(F::NoParticles) && p.on(F::NoGlow) && !p.on(F::NoShaders));
    for (int li = 0; li < kLangCount; ++li)
        for (int i = 0; i < kPresetCount; ++i)
            assert(presetName(static_cast<Lang>(li), static_cast<Preset>(i))[0] != '\0' && presetDesc(static_cast<Lang>(li), static_cast<Preset>(i))[0] != '\0');

    // ---- cheats gating
    assert(cheatsAllowed(true, true, false) && cheatsAllowed(true, false, true));
    assert(!cheatsAllowed(true, false, false));
    assert(cheatsAllowed(false, false, false));
    Values g;
    assert(!anyCheatEnabled(g));
    g.set(F::Speed, 0.5);  assert(anyCheatEnabled(g));
    assert(speedFactor(g, true) == 0.5 && speedFactor(g, false) == 1.0);
    g.set(F::Speed, 1.0);  g.set(F::JumpHack, 1);  assert(anyCheatEnabled(g));

    // ---- noclip accuracy
    assert(accuracyPercent(0, 0) == 100.0 && accuracyPercent(100, 25) == 75.0);
    assert(accuracyPercent(10, 99) == 0.0);
    assert(noclipBlocksDeath(0.0, 1000, 999));                     // min 0 = never die
    assert(noclipBlocksDeath(90.0, 10, 9));                        // too early to judge
    assert(noclipBlocksDeath(90.0, 100, 5));                       // 94% >= 90%
    assert(!noclipBlocksDeath(90.0, 100, 10));                     // 11/100 -> 89% < 90%
    Attempt at; at.frames = 5; at.deathFrames = 2; at.reset(); assert(at.frames == 0 && at.deathFrames == 0);

    // ---- session stats
    SessionStats s;
    s.onAttempt(); s.onAttempt();
    s.onDeath(42.0); s.onDeath(43.0); s.onDeath(7.0); s.onDeath(250.0); s.onDeath(NAN);
    assert(s.attempts == 2 && s.deaths == 5 && s.furthest == 100.0);
    int cnt = 0;
    assert(s.hotZone(cnt) == 8 && cnt == 2);                       // 40-45% twice
    for (int i = 0; i < 20; ++i) s.onDeath(1.0);
    assert(s.last.size() == 10);
    SessionStats z; assert(z.hotZone(cnt) == -1 && cnt == 0);
    s.addTime(65.4); s.addTime(-3); assert(formatTime(s.seconds) == "1:05");
    auto lines = statsLines(s, 97.25);
    assert(lines.size() == 5);
    assert(lines[2].find("97.2%") != std::string::npos || lines[2].find("97.3%") != std::string::npos);
    assert(statsLines(z, 100.0)[3] == "Last deaths: none yet" && statsLines(z, 100.0)[4] == "Hot zone: none yet");
    s.reset(); assert(s.attempts == 0 && s.deaths == 0 && s.last.empty() && s.hotZone(cnt) == -1);

    // ---- FPS meter, eco
    FpsMeter m; FpsSample smp;
    for (int i = 0; i < 29; ++i) assert(!m.push(1.f / 60.f, 0.5f, smp));
    assert(m.push(1.f / 60.f, 0.5f, smp) && std::fabs(smp.fps - 60.f) < 0.5f);
    assert(!m.push(0.f, 0.5f, smp) && !m.push(-1.f, 0.5f, smp) && !m.push(NAN, 0.5f, smp));
    assert(updatePressure(Pressure::None, 49.f, 50) == Pressure::Low);
    assert(updatePressure(Pressure::Low, 52.f, 50) == Pressure::Low);   // hysteresis
    assert(updatePressure(Pressure::Low, 56.f, 50) == Pressure::None);
    assert(updatePressure(Pressure::None, 52.f, 50) == Pressure::None);

    // ---- HUD
    HudInput h;
    assert(hudText(h).empty());
    h.fps = true; h.sample.fps = 59.6f; h.sample.ms = 16.8f;
    SessionStats hs; hs.onAttempt(); hs.onDeath(12.5);
    h.stats = true; h.session = &hs; h.acc = true; h.accuracy = 88.0; h.cheats = true; h.cheatsOn = false;
    assert(hudText(h) == "60 FPS  16.8 ms\nAtt 1  Deaths 1  Best 12.5%\nAcc 88.0%");
    h.cheatsOn = true;
    assert(hudText(h).ends_with("\nCHEATS ON"));
    h.stats = false;
    assert(hudText(h) == "60 FPS  16.8 ms\nAcc 88.0%\nCHEATS ON");


    // ---- languages: nothing missing, Russian is really Russian, Spanish has its accents
    auto hasCyrillic = [](const char* t) {
        for (const unsigned char* c = reinterpret_cast<const unsigned char*>(t); *c; ++c) if (*c == 0xD0 || *c == 0xD1) return true;
        return false;
    };
    for (int i = 0; i < kStrCount; ++i)
        for (int li = 0; li < kLangCount; ++li) {
            const char* t = kStr[i][li];
            assert(t != nullptr && t[0] != '\0');
        }
    for (int i = 0; i < kStrCount; ++i) {                        // every Russian string except the pure "HUD" one has Cyrillic
        if (std::string(kStr[i][2]) != "HUD" && std::string(kStr[i][2]) != "StartPos") assert(hasCyrillic(kStr[i][2]));
        if (i != static_cast<int>(S::TabHud) && std::string(kStr[i][1]) != std::string(kStr[i][0])) assert(!hasCyrillic(kStr[i][1]));
    }
    for (int i = 0; i < kCount; ++i) {
        assert(kNamesEs[i] && kNamesEs[i][0] && kDescsEs[i] && kDescsEs[i][0]);
        assert(kNamesRu[i] && hasCyrillic(kNamesRu[i]) && kDescsRu[i] && hasCyrillic(kDescsRu[i]));
        assert(std::string(featureName(Lang::En, i)) == kDefs[i].name && std::string(featureDesc(Lang::En, i)) == kDefs[i].desc);
        assert(std::string(featureName(Lang::Es, i)) == kNamesEs[i] && std::string(featureName(Lang::Ru, i)) == kNamesRu[i]);
    }
    assert(std::string(featureName(Lang::Es, idx(F::PracticeOnly))) == "Modo seguro");
    assert(std::string(featureName(Lang::En, idx(F::PracticeOnly))) == "Safe mode");
    assert(std::string(featureName(Lang::Ru, -1)).empty() && std::string(featureName(Lang::Ru, kCount)).empty());
    assert(std::string(tr(Lang::En, S::SafeOn)) == "Safe mode: ON" && std::string(tr(Lang::Es, S::SafeOff)) == "Modo seguro: NO");
    assert(utf8Length("abc") == 3 && utf8Length("\u0418\u0433\u0440\u043e\u043a") == 5 && utf8Length("Espa\u00f1ol") == 7 && utf8Length("") == 0);
    assert(std::string(langName(Lang::En)) == "English" && std::string(langName(Lang::Es)) == "Espa\u00f1ol" && utf8Length(langName(Lang::Ru)) == 7);
    Values lv;
    assert(langOf(lv) == Lang::En);
    lv.set(F::Language, 1); assert(langOf(lv) == Lang::Es);
    lv.set(F::Language, 2); assert(langOf(lv) == Lang::Ru);
    lv.v[idx(F::Language)] = 77; assert(langOf(lv) == Lang::Ru);   // out-of-range falls back safely
    lv.v[idx(F::Language)] = -3; assert(langOf(lv) == Lang::En);
    // translated stats and HUD
    SessionStats ts; ts.onAttempt(); ts.onDeath(12.5);
    auto es = statsLines(ts, 90.0, Lang::Es);
    assert(es[0] == "Intentos: 1   Muertes: 1" && es[4].find("muertes") != std::string::npos && es[3].find("\u00daltimas") == 0);
    auto ru = statsLines(ts, 90.0, Lang::Ru);
    assert(hasCyrillic(ru[0].c_str()) && ru[0].find("1") != std::string::npos);
    HudInput hl; hl.stats = true; hl.session = &ts; hl.cheats = true; hl.cheatsOn = true; hl.lang = Lang::Es;
    assert(hudText(hl) == "Int 1  Muertes 1  Mejor 12.5%\nTRAMPAS ACTIVAS");
    hl.lang = Lang::Ru; assert(hasCyrillic(hudText(hl).c_str()));
    hl.lang = Lang::En; assert(hudText(hl) == "Att 1  Deaths 1  Best 12.5%\nCHEATS ON");
    // the ball: saved position and the safe-mode switch live in the config
    Values bv; bv.set(F::BallX, 5000); bv.set(F::BallY, -9);
    assert(bv.num(F::BallX) == 1000 && bv.num(F::BallY) == 0);
    assert(!bv.on(F::PracticeOnly) && bv.on(F::BallInPause));    // safe mode OFF by default, ball in pause menu by default
    bv.set(F::PracticeOnly, 0);
    assert(cheatsAllowed(bv.on(F::PracticeOnly), false, false));  // safe mode OFF: cheats work in normal runs
    bv.set(F::PracticeOnly, 1);
    assert(!cheatsAllowed(bv.on(F::PracticeOnly), false, false)); // safe mode ON: blocked outside practice/test

    // ---- keybinds: the list of actions
    assert(actionCount() > kFixedActions);
    std::set<std::string> ids;
    for (int a = 0; a < actionCount(); ++a) {
        assert(!actionId(a).empty() && ids.insert(actionId(a)).second);              // unique, non-empty ids
        for (int li = 0; li < kLangCount; ++li) assert(!actionName(static_cast<Lang>(li), a).empty());
    }
    assert(kFixedActions == 6 && actionId(0) == "jump_p1" && actionId(5) == "startpos_next" && actionId(kFixedActions) == "noclip");
    assert(ids.count("safe_mode") == 0 && ids.count("macro_record") == 0);             // safe mode is never bindable; the macro actions are gone
    assert(ids.count("ball_x") == 0 && ids.count("language") == 0);                  // hidden settings neither
    assert(ids.count("noclip") == 1 && ids.count("show_clicks") == 1);
    assert(ids.count("speed") == 0 && ids.count("click_r") == 0);                    // only toggles can be bound
    assert(actionName(Lang::En, 0) == "Jump (player 1)" && actionName(Lang::Es, 2) == "Abrir men\u00fa");
    assert(actionName(Lang::En, kFixedActions) == "Noclip" && actionName(Lang::Es, kFixedActions) == "Noclip");
    assert(hasCyrillic(actionName(Lang::Ru, 3).c_str()) && actionName(Lang::En, 9999).empty() && actionId(-1).empty());

    // ---- keybinds: assigning keys
    KeyMap km;
    assert(km.actionFor(75) == -1 && km.actionFor(0) == -1);
    assert(km.assign(0, 74) == -1 && km.actionFor(74) == 0);                         // J jumps
    assert(km.assign(kFixedActions, 78) == -1 && km.actionFor(78) == kFixedActions);   // N toggles noclip
    assert(km.assign(1, 74) == 0);                                                   // J moves to action 1; action 0 loses it
    assert(km.code[0] == 0 && km.code[1] == 74 && km.actionFor(74) == 1);
    assert(km.assign(1, 27) == -1 && km.code[1] == 74);                              // Escape cannot be bound
    assert(km.assign(1, 0) == -1 && km.code[1] == 0);                                // 0 clears
    assert(km.assign(-3, 70) == -1 && km.assign(9999, 70) == -1);                    // bad action: ignored
    assert(km.assign(2, 1000) == -1 && km.code[2] == 0);                             // absurd key: ignored
    assert(!keyAllowed(0) && !keyAllowed(27) && !keyAllowed(401) && keyAllowed(65));
    // key names
    assert(keyName(Lang::En, 65) == "A" && keyName(Lang::En, 57) == "9" && keyName(Lang::En, 32) == "Space");
    assert(keyName(Lang::En, 112) == "F1" && keyName(Lang::En, 123) == "F12" && keyName(Lang::En, 96) == "Num0");
    assert(keyName(Lang::En, 37) == "Left" && keyName(Lang::En, 300) == "Key 300");
    assert(keyName(Lang::En, 0) == "None" && keyName(Lang::Es, 0) == "Ninguna" && hasCyrillic(keyName(Lang::Ru, 0).c_str()));
    // saving and loading
    KeyMap saved;
    saved.assign(0, 74); saved.assign(kFixedActions, 78); saved.assign(actionCount() - 1, 90);
    const std::string keyText = serializeKeys(saved);
    assert(keyText.find("bind.jump_p1=74\n") != std::string::npos && keyText.find("bind.noclip=78\n") != std::string::npos);
    assert(keyText.find("jump_p2") == std::string::npos);                            // unbound actions are not written
    KeyMap loaded; parseKeys(loaded, keyText);
    assert(loaded.code == saved.code);
    KeyMap hostile;                                                                  // hostile / broken lines
    parseKeys(hostile, "bind.noclip=abc\nbind.nope=70\nbind.jump_p1=27\nbind.jump_p2=9999\nbind.panic=-5\nnoclip=1\n"
                       "bind.jump_p1=70\nbind.noclip=70\nbind.startpos_prev=80\r\nbind.startpos_next = 81\n");
    assert(hostile.code[0] == 70);                                                   // first valid line wins
    assert(hostile.actionFor(70) == 0 && hostile.code[static_cast<size_t>(kFixedActions)] == 0);   // noclip did not get the same key
    assert(hostile.code[4] == 80 && hostile.code[5] == 0);                           // CRLF line works; "id = value" with spaces is ignored
    Values mixed; mixed.set(F::Noclip, 1);                                           // the values parser ignores the bind lines
    parse(mixed, keyText + serialize(mixed));
    assert(mixed.on(F::Noclip));

    // ---- start positions
    assert(nextStartIndex(-1, 1, 3) == 0 && nextStartIndex(0, 1, 3) == 1 && nextStartIndex(2, 1, 3) == -1);   // wraps to the level start
    assert(nextStartIndex(-1, -1, 3) == 2 && nextStartIndex(0, -1, 3) == -1 && nextStartIndex(1, -1, 3) == 0);
    assert(nextStartIndex(5, 1, 0) == -1 && nextStartIndex(-1, 1, 0) == -1 && nextStartIndex(0, 1, 1) == -1);

    // ---- percent to 0-255
    assert(percentToByte(100) == 255 && percentToByte(0) == 0 && percentToByte(50) == 128 && percentToByte(80) == 204);
    assert(percentToByte(-5) == 0 && percentToByte(900) == 255 && percentToByte(20) == 51);

    // ---- click circle
    Values cv;
    ClickLook cl = clickLook(cv);
    assert(cl.r == 80 && cl.g == 200 && cl.b == 255 && cl.diameter == 60.f && cl.opacity == 179 && std::fabs(cl.seconds - 0.4f) < 1e-6f);
    cv.set(F::ClickR, 255); cv.set(F::ClickG, 0); cv.set(F::ClickB, 5); cv.set(F::ClickSize, 200); cv.set(F::ClickOpacity, 100); cv.set(F::ClickTime, 2.0);
    cl = clickLook(cv);
    assert(cl.r == 255 && cl.g == 0 && cl.b == 5 && cl.diameter == 120.f && cl.opacity == 255 && cl.seconds == 2.0f);
    cv.v[idx(F::ClickR)] = 9999; cv.v[idx(F::ClickTime)] = -4;                        // even corrupt values give a valid look
    cl = clickLook(cv);
    assert(cl.r == 255 && std::fabs(cl.seconds - 0.1f) < 1e-6f);
    assert(!cv.on(F::ShowClicks));                                                   // off by default
    assert(clampStep(kDefs[idx(F::ClickR)], 77) == 75 && clampStep(kDefs[idx(F::ClickR)], 78) == 80);
    assert(std::string(featureName(Lang::Es, idx(F::ShowClicks))) == "Mostrar clics" && hasCyrillic(featureName(Lang::Ru, idx(F::ClickB))));
    assert(std::string(tr(Lang::En, S::TabKeys)) == "Keys" && std::string(tr(Lang::Es, S::TabKeys)) == "Teclas");
    // panic keeps the keys: they live outside the feature values
    Values pv; pv.set(F::ShowClicks, 1); applyPreset(pv, Preset::Panic); assert(!pv.on(F::ShowClicks));

    // ---- cheats work outside practice mode by default, and an old saved "practice_only" no longer matters
    Values fresh;
    assert(!fresh.on(F::PracticeOnly) && cheatsAllowed(fresh.on(F::PracticeOnly), false, false));
    assert(std::string(kDefs[idx(F::PracticeOnly)].key) == "safe_mode");
    Values oldCfg;
    parse(oldCfg, "practice_only=1\nnoclip=1\n");                   // saved by an older version
    assert(!oldCfg.on(F::PracticeOnly) && oldCfg.on(F::Noclip));
    Values onCfg;
    parse(onCfg, serialize(fresh));
    onCfg.set(F::PracticeOnly, 1);
    Values reloaded; parse(reloaded, serialize(onCfg));
    assert(reloaded.on(F::PracticeOnly) && !cheatsAllowed(reloaded.on(F::PracticeOnly), false, false));   // turning it ON is remembered

    // ---- fun background floaters
    auto fl = funFloaters(16);
    assert(fl.size() == 16 && funFloaters(0).empty() && funFloaters(-5).empty() && funFloaters(9999).size() == 60);
    int stars = 0;
    for (auto const& f : fl) {
        assert(f.fx >= 0.07f && f.fx <= 0.93f && f.fy >= 0.10f && f.fy <= 0.90f);         // inside the panel, off the border
        assert(f.size >= 8.f && f.size <= 26.f && f.opacity >= 70 && f.opacity <= 130);
        assert(f.period >= 2.2f && f.period <= 4.6f && f.dy >= 5.f && f.dy <= 14.f && std::fabs(f.dx) <= 10.f);
        assert(f.color >= 0 && f.color < 8);
        if (f.star) { ++stars; assert(f.spin >= 5.f && f.spin <= 11.f); } else assert(f.spin == 0.f);
    }
    assert(stars == 6);                                                                      // every third one is a star
    auto fl2 = funFloaters(16);
    for (size_t i = 0; i < fl.size(); ++i) assert(fl[i].fx == fl2[i].fx && fl[i].size == fl2[i].size);   // same picture every time
    assert(floaterColor(0).r == 255 && floaterColor(8).g == floaterColor(0).g && floaterColor(-1).r == 255);

    // social networks: the comment on the profile
    assert(socialSanitize("@My Name!") == "MyName" && socialSanitize("  @a.b_c-d") == "a.b_c-d");
    assert(socialSanitize(std::string(80, 'a')).size() == 30 && socialSanitize("<>?/\\").empty());
    std::vector<std::string> names(kSocialCount);
    assert(socialEncode(names).empty());
    names[0] = "Foo"; names[1] = "@Bar"; names[17] = "Baz.1";
    const std::string post = socialEncode(names);
    assert(post == "MM|yt=Foo;x=Bar;pn=Baz.1" && socialIsPost(post) && !socialIsPost("hello"));
    auto back = socialDecode(post + "  \n");
    assert(back.size() == 3 && back[0] == std::make_pair(0, std::string("Foo")) && back[2].first == 17 && back[2].second == "Baz.1");
    auto bad = socialDecode("MM|zz=foo;yt=bad name;yt=Good;yt=Dup;x=;tg=a/b;=x;ig");
    assert(bad.size() == 1 && bad[0].first == 0 && bad[0].second == "Good");
    assert(socialDecode("hello yt=Foo").empty() && socialDecode("MM|").empty());
    assert(socialUrl(0, "Foo") == "https://www.youtube.com/@Foo" && socialUrl(99, "Foo").empty() && socialUrl(0, "").empty());
    for (int i = 0; i < kSocialCount; ++i) {
        const std::string c = kSocials[static_cast<size_t>(i)].code;
        assert(socialIndexOf(c) == i && std::string(kSocials[static_cast<size_t>(i)].prefix).rfind("https://", 0) == 0);
    }
    std::vector<std::string> full(kSocialCount, "abcdefgh");
    assert(static_cast<int>(socialEncode(full).size()) > kSocialLimit);   // everything at once does not fit a comment

    // the key that opens the menu
    assert(openKeyFromName("A") == 65 && openKeyFromName("Z") == 90 && openKeyFromName("F1") == 112 && openKeyFromName("F12") == 123);
    assert(openKeyFromName("None") == 0 && openKeyFromName("") == 0 && openKeyFromName("a") == 0 && openKeyFromName("F13") == 0 &&
           openKeyFromName("F0") == 0 && openKeyFromName("Fx") == 0 && openKeyFromName("AB") == 0);

    std::cout << "megamobile logic tests passed\n";
}
