// MegaMobile by EJB3 - the draggable floating ball and the tabbed menu popup.
//
// The menu is made only of toggles, +/- buttons and pages (no scrolling, no sliders), so it works
// the same with a finger on any screen size. Texts come from logic.hpp in English, Spanish or Russian.

#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Popup.hpp>

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include "state.hpp"

using namespace geode::prelude;

// --------------------------------------------------------------------- helpers

namespace {

    std::string T(mm::S s) {
        return mm::tr(mm::lang(), s);
    }

    std::string valueText(mm::FeatureDef const& d, double x) {
        char buf[24];
        if (d.step >= 1.0) std::snprintf(buf, sizeof(buf), "%.0f", x);
        else if (d.step < 0.1) std::snprintf(buf, sizeof(buf), "%.2f", x);
        else std::snprintf(buf, sizeof(buf), "%.1f", x);
        return buf;
    }

    // A button whose width follows the length of its text (so Russian and Spanish fit).
    ButtonSprite* makeButtonSprite(std::string const& text, float scale, int minWidth = 44) {
        const int chars = mm::utf8Length(text);
        const int perChar = mm::ownFont() ? 16 : 14;   // our font is a bit wider than bigFont
        const int width = std::clamp(chars * perChar + 28, minWidth, 360);
        auto* sprite = ButtonSprite::create(text.c_str(), width, true, mm::buttonFont(), mm::megaStyle() ? "GJ_button_04.png" : "GJ_button_01.png", 25.f,
                                            0.8f * mm::fontScale(true));
        sprite->setScale(scale);
        return sprite;
    }

} // namespace

// ------------------------------------------------------------------- the menu

class MegaMenuPopup : public geode::Popup {
protected:
    inline static bool s_open = false;

    // Player, Visual, Perf, HUD, Misc, Clicks, StartPos, Keys, Presets, Stats, Bypass, Backgrounds, Social.
    // The tab bar is vertical: it shows 7 tabs and the arrows above and below it slide it up and down.
    static constexpr int kTabs = 13;
    static constexpr int kTabVisible = 7;
    static constexpr int kTabClicks = 5;
    static constexpr int kTabStartPos = 6;
    static constexpr int kTabKeys = 7;
    static constexpr int kTabPresets = 8;
    static constexpr int kTabStats = 9;
    static constexpr int kTabBypass = 10;
    static constexpr int kTabBackgrounds = 11;
    static constexpr int kTabSocial = 12;

    inline static MegaMenuPopup* s_current = nullptr;   // the open menu (for the keyboard to refresh it)

    // Layout of the panel (480 x 280, the origin is its centre). The tabs are a vertical bar on the left and
    // everything else lives in the area to its right.
    static constexpr float kSideX = -193.f;      // centre of the tab bar
    static constexpr float kLeft = -148.f;       // left edge of the content
    static constexpr float kMid = 38.f;          // centre of the content
    static constexpr float kWide = 365.f;        // width of a full-width line of text
    static constexpr float kNameMax = 195.f;     // width of the name of a row
    static constexpr float kInfoX = 208.f;       // the "?" button
    static constexpr float kToggleX = 165.f;
    static constexpr float kValueX = 80.f;       // value of a number row, then its "-" and "+"
    static constexpr float kMinusX = 118.f;
    static constexpr float kPlusX = 152.f;
    static constexpr int kRows = 5;

    int m_tab = 0;
    int m_page = 0;
    int m_tabFirst = 0;               // first tab shown in the tab bar
    bool m_safeArmed = false;         // the first tap on "turn safe mode off" was done
    std::vector<CCNode*> m_dyn;       // rows, rebuilt when the tab or page changes
    std::vector<CCNode*> m_chrome;    // tabs and footer buttons, rebuilt when the language changes
    CCLabelBMFont* m_msg = nullptr;   // the line under the rows (help text and confirmations)
    CCNode* m_wall = nullptr;         // the picture of the background (null = the original panel)
    std::vector<CCNode*> m_floaters;  // the small stars and bubbles in front of the panel
    bool m_statsGame = false;         // Stats tab: false = this session, true = the game's own numbers (editable)
    TextInput* m_inputs[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};   // the number boxes of the Stats tab

    std::string tabName(int t) const {
        static const mm::S names[kTabs] = {mm::S::TabPlayer, mm::S::TabVisual, mm::S::TabPerf, mm::S::TabHud,
                                           mm::S::TabMisc, mm::S::TabClicks, mm::S::TabStartPos,
                                           mm::S::TabKeys, mm::S::TabPresets, mm::S::TabStats,
                                           mm::S::TabBypass, mm::S::TabBackgrounds,
                                           mm::S::TabSocial};
        return T(names[std::clamp(t, 0, kTabs - 1)]);
    }

    std::vector<int> featuresOf(int tab) const {
        std::vector<int> out;
        mm::Cat want;
        if (tab == kTabBypass) want = mm::Cat::Bypass;
        else if (tab >= 0 && tab <= kTabClicks) want = static_cast<mm::Cat>(tab);   // Player..Clicks share their number
        else return out;   // StartPos, Keys, Presets and Stats build their own content
        for (int i = 0; i < mm::kCount; ++i) {
            if (mm::kDefs[i].cat == want) out.push_back(i);
        }
        return out;
    }

    void clearDyn() {
        for (CCNode* n : m_dyn) n->removeFromParent();
        m_dyn.clear();
        for (TextInput*& in : m_inputs) in = nullptr;
    }

    void clearChrome() {
        for (CCNode* n : m_chrome) n->removeFromParent();
        m_chrome.clear();
    }

    void addLabel(std::string const& text, bool big, float x, float y, float scale, bool left, float maxWidth) {
        auto* label = mm::makeLabel(text.c_str(), big);
        if (!label) return;
        const float sc = scale * mm::fontScale(big);
        label->setScale(sc);
        if (maxWidth > 0.f) label->limitLabelWidth(maxWidth, sc, 0.15f);
        if (left) label->setAnchorPoint({0.f, 0.5f});
        m_mainLayer->addChildAtPosition(label, Anchor::Center, {x, y});
        m_dyn.push_back(label);
    }

    CCMenuItemSpriteExtra* addButton(std::vector<CCNode*>& group, std::string const& text, float scale,
                                     SEL_MenuHandler handler, int tag, float x, float y, int minWidth = 44) {
        auto* btn = CCMenuItemSpriteExtra::create(makeButtonSprite(text, scale, minWidth), this, handler);
        btn->setTag(tag);
        m_buttonMenu->addChildAtPosition(btn, Anchor::Center, {x, y});
        group.push_back(btn);
        return btn;
    }

    void clearMessage() {
        if (m_msg) {
            m_msg->removeFromParent();
            m_msg = nullptr;
        }
    }

    void showMessage(std::string const& text) {
        clearMessage();
        m_msg = mm::makeLabel(text.c_str(), false);
        if (!m_msg) return;
        const float sc = 0.6f * mm::fontScale();
        m_msg->setScale(sc);
        m_msg->limitLabelWidth(kWide, sc, 0.15f);
        m_mainLayer->addChildAtPosition(m_msg, Anchor::Center, {kMid, -76.f});
    }

    // ------------------------------------------------------------------ content

    static float rowY(int row) { return 58.f - 28.f * static_cast<float>(row); }

    void addPager(int pages) {
        addButton(m_dyn, "<", 0.45f, menu_selector(MegaMenuPopup::onPage), 0, kMid - 60.f, -98.f);
        addButton(m_dyn, ">", 0.45f, menu_selector(MegaMenuPopup::onPage), 1, kMid + 60.f, -98.f);
        addLabel(std::to_string(m_page + 1) + "/" + std::to_string(pages), true, kMid, -98.f, 0.45f, false, 0.f);
    }

    // Up to 5 rows (name, "?" and a toggle or +/- buttons) for the given feature indices.
    void buildRowsFor(std::vector<int> const& list) {
        const mm::Lang lang = mm::lang();
        mm::Values& v = mm::vals();

        for (int row = 0; row < kRows && row < static_cast<int>(list.size()); ++row) {
            const int i = list[static_cast<size_t>(row)];
            mm::FeatureDef const& d = mm::kDefs[i];
            const float y = rowY(row);

            addLabel(mm::featureName(lang, i), true, kLeft, y, 0.42f, true, kNameMax);
            addButton(m_dyn, "?", 0.4f, menu_selector(MegaMenuPopup::onInfo), i, kInfoX, y);

            if (d.kind == mm::Kind::Toggle) {
                auto* toggler = CCMenuItemToggler::createWithStandardSprites(
                    this, menu_selector(MegaMenuPopup::onToggle), 0.55f);
                toggler->toggle(v.v[i] >= 0.5);
                toggler->setTag(i);
                m_buttonMenu->addChildAtPosition(toggler, Anchor::Center, {kToggleX, y});
                m_dyn.push_back(toggler);
            } else {
                addLabel(valueText(d, v.v[i]), true, kValueX, y, 0.45f, false, 48.f);
                addButton(m_dyn, "-", 0.45f, menu_selector(MegaMenuPopup::onStep), i * 2, kMinusX, y);
                addButton(m_dyn, "+", 0.45f, menu_selector(MegaMenuPopup::onStep), i * 2 + 1, kPlusX, y);
            }
        }
    }

    // The features of one category, 5 per page.
    void buildFeatureRows(int tab, int page) {
        const std::vector<int> all = featuresOf(tab);
        std::vector<int> slice;
        for (int k = page * kRows; k < (page + 1) * kRows && k < static_cast<int>(all.size()); ++k) {
            slice.push_back(all[static_cast<size_t>(k)]);
        }
        buildRowsFor(slice);
    }

    // Tabs with only features (Player, Visual, Perf, HUD, Misc): paged by 5 rows.
    void buildFeatureTab() {
        const int pages = std::max(1, (static_cast<int>(featuresOf(m_tab).size()) + kRows - 1) / kRows);
        m_page = std::clamp(m_page, 0, pages - 1);
        buildFeatureRows(m_tab, m_page);
        if (pages > 1) addPager(pages);
    }

    // ------------------------------------------------------------ clicks tab

    struct Swatch {
        int r, g, b;
    };
    static constexpr Swatch kSwatches[8] = {{255, 255, 255}, {255, 70, 70},  {255, 150, 40}, {255, 230, 60},
                                            {80, 230, 90},   {80, 200, 255}, {90, 110, 255}, {255, 100, 200}};

    // A row of ready-made colors: tap one to set the circle color.
    void addSwatches(float y) {
        for (int k = 0; k < 8; ++k) {
            CCSprite* dot = CCSprite::create("click.png"_spr);
            if (!dot) return;
            const float w = dot->getContentSize().width;
            if (w > 0.f) dot->setScale(24.f / w);
            dot->setColor(ccc3(static_cast<GLubyte>(kSwatches[k].r), static_cast<GLubyte>(kSwatches[k].g),
                               static_cast<GLubyte>(kSwatches[k].b)));
            auto* btn = CCMenuItemSpriteExtra::create(dot, this, menu_selector(MegaMenuPopup::onSwatch));
            btn->setTag(k);
            m_buttonMenu->addChildAtPosition(btn, Anchor::Center, {kMid - 126.f + 36.f * static_cast<float>(k), y});
            m_dyn.push_back(btn);
        }
    }

    // A circle with the color and size the clicks will have.
    void addPreview(float y) {
        CCSprite* dot = CCSprite::create("click.png"_spr);
        if (!dot) return;
        const mm::ClickLook look = mm::clickLook(mm::vals());
        const float w = dot->getContentSize().width;
        if (w > 0.f) dot->setScale(std::min(look.diameter, 44.f) / w);
        dot->setColor(ccc3(static_cast<GLubyte>(look.r), static_cast<GLubyte>(look.g), static_cast<GLubyte>(look.b)));
        dot->setOpacity(static_cast<GLubyte>(look.opacity));
        m_mainLayer->addChildAtPosition(dot, Anchor::Center, {kMid, y});
        m_dyn.push_back(dot);
    }

    // Page 1: on/off, size, opacity, time and quick colors. Page 2: red, green, blue and a preview.
    void buildClicks() {
        m_page = std::clamp(m_page, 0, 1);
        const std::vector<int> all = featuresOf(kTabClicks);   // show, size, opacity, time, red, green, blue
        if (all.size() < 7) return;
        if (m_page == 0) {
            buildRowsFor(std::vector<int>(all.begin(), all.begin() + 4));
            addSwatches(rowY(4));
        } else {
            buildRowsFor(std::vector<int>(all.begin() + 4, all.end()));
            addPreview(rowY(3));
        }
        addPager(2);
    }

    // ---------------------------------------------------------- start position tab

    void buildStartPos() {
        mm::Runtime& r = mm::rt();
        if (!PlayLayer::get()) {
            addLabel(T(mm::S::SpNeedLevel), false, kLeft, rowY(0), 0.8f, true, kWide);
            return;
        }
        const int count = static_cast<int>(r.startPositions.size());
        if (count == 0) {
            addLabel(T(mm::S::SpNone), false, kLeft, rowY(0), 0.8f, true, kWide);
            return;
        }
        const bool pending = r.pendingStart != mm::kNoPendingStart;
        const int shown = pending ? r.pendingStart : r.startIndex;
        std::string status = T(mm::S::SpCurrent) + ": " +
                             (shown < 0 ? T(mm::S::SpStart) : std::to_string(shown + 1) + "/" + std::to_string(count));
        if (pending) status += " (" + T(mm::S::SpPending) + ")";
        addLabel(status, false, kLeft, rowY(0), 0.9f, true, kWide);
        addButton(m_dyn, T(mm::S::SpPrev), 0.5f, menu_selector(MegaMenuPopup::onStartPos), 0, kMid - 80.f, rowY(1));
        addButton(m_dyn, T(mm::S::SpNext), 0.5f, menu_selector(MegaMenuPopup::onStartPos), 1, kMid + 80.f, rowY(1));
        addLabel(T(mm::S::SpHint), false, kLeft, rowY(3), 0.65f, true, kWide);
    }

    // ------------------------------------------------------------------ keys tab

    void buildKeys() {
        mm::Runtime& r = mm::rt();
        const mm::Lang lang = mm::lang();
        const int total = mm::actionCount();
        const int pages = std::max(1, (total + kRows - 1) / kRows);
        m_page = std::clamp(m_page, 0, pages - 1);

        for (int row = 0; row < kRows; ++row) {
            const int a = m_page * kRows + row;
            if (a >= total) break;
            const float y = rowY(row);
            addLabel(mm::actionName(lang, a), true, kLeft, y, 0.4f, true, 160.f);
            const bool waiting = r.captureAction == a;
            addLabel(waiting ? std::string("...") : mm::keyName(lang, r.keys.code[static_cast<size_t>(a)]), true, 50.f, y,
                     0.42f, false, 72.f);
            addButton(m_dyn, T(mm::S::KeySet), 0.4f, menu_selector(MegaMenuPopup::onKeySet), a, 120.f, y);
            addButton(m_dyn, "X", 0.4f, menu_selector(MegaMenuPopup::onKeyClear), a, 188.f, y);
        }
        if (pages > 1) addPager(pages);
    }

    void buildPresets() {
        const mm::Lang lang = mm::lang();
        for (int p = 0; p < mm::kPresetCount; ++p) {
            const auto preset = static_cast<mm::Preset>(p);
            const float y = rowY(p);
            addLabel(mm::presetName(lang, preset), true, kLeft, y + 6.f, 0.42f, true, 250.f);
            addLabel(mm::presetDesc(lang, preset), false, kLeft, y - 8.f, 0.6f, true, 290.f);
            addButton(m_dyn, T(mm::S::Apply), 0.45f, menu_selector(MegaMenuPopup::onPreset), p, 190.f, y);
        }
    }

    // The numbers the game keeps for your account. Orbs, diamonds, demons and jumps are the game's own stat ids.
    static constexpr const char* kStatKeys[4] = {"14", "13", "5", "1"};

    int statValue(int row) const {
        if (row == 4) return static_cast<int>(mm::vals().num(mm::F::IconLimit));
        auto* gsm = GameStatsManager::sharedState();
        return gsm ? gsm->getStat(kStatKeys[row]) : 0;
    }

    void buildStats() {
        if (m_statsGame) {
            buildGameStats();
            return;
        }
        mm::Runtime& r = mm::rt();
        const double acc = mm::accuracyPercent(r.attempt.frames, r.attempt.deathFrames);
        const std::vector<std::string> lines = mm::statsLines(r.stats, acc, mm::lang());
        for (size_t i = 0; i < lines.size(); ++i) {
            addLabel(lines[i], false, kLeft, rowY(static_cast<int>(i)), 0.75f, true, kWide);
        }
        addButton(m_dyn, T(mm::S::ResetStats), 0.45f, menu_selector(MegaMenuPopup::onResetStats), 0, kMid - 85.f, -98.f);
        addButton(m_dyn, T(mm::S::StatsGameBtn), 0.45f, menu_selector(MegaMenuPopup::onStatsView), 1, kMid + 85.f, -98.f);
    }

    // One row per number: its name and current value, a box to type the new amount and an Apply button.
    void buildGameStats() {
        const mm::S names[5] = {mm::S::StatOrbs, mm::S::StatDiamonds, mm::S::StatDemons, mm::S::StatJumps,
                                mm::S::StatIcons};
        for (int i = 0; i < 5; ++i) {
            const float y = rowY(i);
            addLabel(T(names[i]) + ": " + std::to_string(statValue(i)), false, kLeft, y, 0.7f, true, 130.f);
            auto* input = TextInput::create(150.f, "0", "chatFont.fnt");
            input->setFilter("0123456789");
            input->setNumericMode(true);   // Geode v6: a number keyboard on phones
            input->setMaxCharCount(9);
            input->setString(std::to_string(statValue(i)));
            input->setScale(0.75f);
            m_mainLayer->addChildAtPosition(input, Anchor::Center, {kValueX + 40.f, y});
            m_dyn.push_back(input);
            m_inputs[i] = input;
            addButton(m_dyn, T(mm::S::Apply), 0.4f, menu_selector(MegaMenuPopup::onStatApply), i, kInfoX - 5.f, y);
        }
        addButton(m_dyn, T(mm::S::StatsSessionBtn), 0.45f, menu_selector(MegaMenuPopup::onStatsView), 0, kMid, -98.f);
    }

    // ------------------------------------------------------------ social tab
    // Your names for the social networks, 4 per page. They are saved on this device and shared as ONE comment on
    // your GD profile: copy it, post it on your profile, and players who have the mod see your icons.
    static constexpr int kSocRows = 4;

    static std::string socialKey(int idx) { return std::string("social-") + mm::kSocials[static_cast<size_t>(idx)].code; }

    static std::string socialName(int idx) {
        return Mod::get()->getSavedValue<std::string>(socialKey(idx), std::string());
    }

    std::string currentPost() const {
        std::vector<std::string> names(static_cast<size_t>(mm::kSocialCount));
        for (int i = 0; i < mm::kSocialCount; ++i) names[static_cast<size_t>(i)] = socialName(i);
        return mm::socialEncode(names);
    }

    void refreshSocialCounter() {
        const std::string post = currentPost();
        if (post.empty()) {
            showMessage(T(mm::S::SocInfo));
            return;
        }
        std::string text = T(mm::S::SocCount) + ": " + std::to_string(post.size()) + "/" + std::to_string(mm::kSocialLimit);
        if (static_cast<int>(post.size()) > mm::kSocialLimit) text += "  -  " + T(mm::S::SocTooLong);
        showMessage(text);
    }

    void buildSocial() {
        const int pages = (mm::kSocialCount + kSocRows - 1) / kSocRows;
        m_page = std::clamp(m_page, 0, pages - 1);
        for (int row = 0; row < kSocRows; ++row) {
            const int idx = m_page * kSocRows + row;
            if (idx >= mm::kSocialCount) break;
            const float y = rowY(row);
            addLabel(mm::kSocials[static_cast<size_t>(idx)].name, false, kLeft, y, 0.7f, true, 130.f);
            auto* input = TextInput::create(150.f, "name", "chatFont.fnt");
            input->setFilter(std::string(mm::kSocialChars) + "@");
            input->setMaxCharCount(static_cast<size_t>(mm::kSocialMaxName) + 1);
            input->setString(socialName(idx));
            input->setCallback([this, idx](std::string const& text) {   // set after the text, so filling the box saves nothing
                Mod::get()->setSavedValue<std::string>(socialKey(idx), mm::socialSanitize(text));
                refreshSocialCounter();
            });
            input->setScale(0.75f);
            m_mainLayer->addChildAtPosition(input, Anchor::Center, {kValueX + 40.f, y});
            m_dyn.push_back(input);
        }
        addButton(m_dyn, T(mm::S::SocCopy), 0.45f, menu_selector(MegaMenuPopup::onSocialCopy), 0, kMid - 85.f, rowY(4));
        addButton(m_dyn, T(mm::S::SocProfile), 0.45f, menu_selector(MegaMenuPopup::onSocialProfile), 0, kMid + 85.f, rowY(4));
        addPager(pages);
    }

    // ------------------------------------------------------------ backgrounds tab
    void buildBackgrounds() {
        const int cur = std::clamp(static_cast<int>(mm::vals().num(mm::F::Wallpaper)), 0, 3);
        const mm::S names[4] = {mm::S::BgDefault, mm::S::BgSpace, mm::S::BgRocky, mm::S::BgRobTop};
        addLabel(T(mm::S::BgCurrent) + ": " + T(names[cur]), true, kMid, rowY(0), 0.5f, false, kWide);
        for (int i = 0; i < 4; ++i) {
            const std::string text = std::string(i == cur ? "> " : "") + T(names[i]) + (i == cur ? " <" : "");
            addButton(m_dyn, text, 0.5f, menu_selector(MegaMenuPopup::onWallpaper), i,
                      kMid + ((i % 2) ? 100.f : -100.f), 18.f - 40.f * static_cast<float>(i / 2), 120);
        }
    }

    void rebuild(bool resetMessage = true) {
        clearDyn();
        addLabel("- " + tabName(m_tab) + " -", false, kMid, 82.f, 0.8f, false, 0.f);
        if (m_tab == kTabClicks) buildClicks();
        else if (m_tab == kTabStartPos) buildStartPos();
        else if (m_tab == kTabKeys) buildKeys();
        else if (m_tab == kTabPresets) buildPresets();
        else if (m_tab == kTabStats) buildStats();
        else if (m_tab == kTabBackgrounds) buildBackgrounds();
        else if (m_tab == kTabSocial) buildSocial();
        else buildFeatureTab();
        if (resetMessage) {
            // Stats has no rows with "?", so it must not keep an old message (it could be in another language).
            if (m_tab == kTabStats && m_statsGame) showMessage(T(mm::S::StatInfo));
            else if (m_tab == kTabBackgrounds) showMessage(T(mm::megaStyle() ? mm::S::BgMhNote : mm::S::BgInfo));
            else if (m_tab == kTabSocial) refreshSocialCounter();
            else if (m_tab == kTabStats) clearMessage();
            else showMessage(T(m_tab == kTabKeys ? mm::S::KeysNote : mm::S::TapForInfo));
        }
    }

    // A vertical bar of tabs on the left (the arrows above and below slide it up and down) and the three
    // always-visible buttons at the bottom.
    void buildChrome() {
        clearChrome();
        m_tabFirst = std::clamp(m_tabFirst, 0, kTabs - kTabVisible);
        addButton(m_chrome, "^", 0.45f, menu_selector(MegaMenuPopup::onTabScroll), 0, kSideX, 112.f);
        addButton(m_chrome, "v", 0.45f, menu_selector(MegaMenuPopup::onTabScroll), 1, kSideX, -86.f);
        for (int k = 0; k < kTabVisible; ++k) {
            const int t = m_tabFirst + k;
            // All tabs have the same minimum width so they line up; the open one is a little bigger.
            addButton(m_chrome, tabName(t), t == m_tab ? 0.52f : 0.46f, menu_selector(MegaMenuPopup::onTab), t, kSideX,
                      88.f - 25.f * static_cast<float>(k), 84);
        }
        const bool safe = mm::vals().on(mm::F::PracticeOnly);
        addButton(m_chrome, T(safe ? mm::S::SafeOn : mm::S::SafeOff), 0.4f, menu_selector(MegaMenuPopup::onSafe), 0,
                  -150.f, -124.f);
        addButton(m_chrome, T(mm::S::LanguageLabel) + ": " + mm::langName(mm::lang()), 0.4f,
                  menu_selector(MegaMenuPopup::onLang), 0, 0.f, -124.f);
        addButton(m_chrome, T(mm::S::ResetBall), 0.4f, menu_selector(MegaMenuPopup::onResetBall), 0, 150.f, -124.f);
    }

    // The picture of the Backgrounds tab: cut to the inside of the panel (the rainbow edge stays) and moving
    // slowly by itself. If an image is missing, the original panel stays.
    void applyWallpaper() {
        if (m_wall) {
            m_wall->removeFromParent();
            m_wall = nullptr;
        }
        const int pick = std::clamp(static_cast<int>(mm::vals().num(mm::F::Wallpaper)), 0, 3);
        // Stars and bubbles float over the original and the space, not over the photo and the drawing.
        for (CCNode* f : m_floaters) f->setVisible(pick <= 1);
        if (pick == 0) return;

        const CCSize size = m_mainLayer->getContentSize();
        const CCPoint center = {size.width / 2.f, size.height / 2.f};
        CCSprite* mask = CCSprite::create("wall_mask.png"_spr);
        CCSprite* veil = CCSprite::create("wall_mask.png"_spr);
        CCSprite* pic = pick == 1   ? CCSprite::create("wall_space.png"_spr)
                        : pick == 2 ? CCSprite::create("wall_rocks.png"_spr)
                                    : CCSprite::create("wall_robtop.png"_spr);
        if (!mask || !veil || !pic) return;
        const CCSize maskTex = mask->getContentSize();
        const CCSize picTex = pic->getContentSize();
        if (maskTex.width <= 0.f || maskTex.height <= 0.f || picTex.width <= 0.f || picTex.height <= 0.f) return;

        // The mask is the shape of the inside of the panel; the picture is only drawn where the mask is.
        mask->setScaleX(size.width / maskTex.width);
        mask->setScaleY(size.height / maskTex.height);
        mask->setPosition(center);
        auto* clip = CCClippingNode::create();
        clip->setStencil(mask);
        clip->setAlphaThreshold(0.5f);

        // The picture covers the panel a bit more than needed, so it can move without showing an edge.
        const float cover = std::max(size.width / picTex.width, size.height / picTex.height);
        CCPoint from = {-16.f, -8.f};
        CCPoint to = {16.f, 8.f};
        float zoomFrom = 1.2f, zoomTo = 1.32f, seconds = 22.f;   // space: a slow drift and zoom
        if (pick == 2) {
            from = CCPoint(-22.f, 0.f);   // rocks: a slow pan from side to side
            to = CCPoint(22.f, 0.f);
            zoomTo = 1.2f;
            seconds = 15.f;
        } else if (pick == 3) {
            from = CCPoint(0.f, -6.f);    // RobTop: the face slowly comes closer and goes back
            to = CCPoint(0.f, 6.f);
            zoomTo = 1.34f;
            seconds = 9.f;
        }
        pic->setScale(cover * zoomFrom);
        pic->setPosition(center + from);
        pic->runAction(CCRepeatForever::create(CCSequence::create(
            CCEaseSineInOut::create(CCSpawn::create(CCMoveTo::create(seconds, center + to),
                                                    CCScaleTo::create(seconds, cover * zoomTo), nullptr)),
            CCEaseSineInOut::create(CCSpawn::create(CCMoveTo::create(seconds, center + from),
                                                    CCScaleTo::create(seconds, cover * zoomFrom), nullptr)),
            nullptr)));
        clip->addChild(pic);

        // A dark veil on top keeps the white text readable on bright pictures.
        veil->setScaleX(size.width / maskTex.width);
        veil->setScaleY(size.height / maskTex.height);
        veil->setPosition(center);
        veil->setColor(ccc3(0, 0, 0));
        veil->setOpacity(pick == 1 ? 45 : (pick == 2 ? 120 : 150));
        clip->addChild(veil);

        m_mainLayer->addChild(clip, -99);   // above the original panel (-100), below the floating stars (-50)
        m_wall = clip;
    }

    // The fun look: our own panel (confetti, glows and a rainbow edge) instead of the plain one, with
    // small stars and bubbles floating slowly in front of it and behind the buttons.
    // If the image is missing, the normal panel stays.
    void addFunBackground() {
        const CCSize size = m_mainLayer->getContentSize();
        const bool flat = mm::megaStyle();   // the MegaHack-like look: a flat dark panel, no confetti, no pictures
        CCSprite* bg = CCSprite::create(flat ? "bg_mh.png"_spr : "bg.png"_spr);
        if (!bg) return;
        const CCSize tex = bg->getContentSize();
        if (tex.width <= 0.f || tex.height <= 0.f) return;
        bg->setScaleX(size.width / tex.width);
        bg->setScaleY(size.height / tex.height);
        bg->setPosition({size.width / 2.f, size.height / 2.f});
        m_mainLayer->addChild(bg, -100);   // behind everything
        if (m_bgSprite) m_bgSprite->setVisible(false);
        if (flat) return;

        for (mm::Floater const& f : mm::funFloaters(16)) {
            CCSprite* dot = CCSprite::create(f.star ? "star.png"_spr : "click.png"_spr);
            if (!dot) continue;
            const float w = dot->getContentSize().width;
            if (w > 0.f) dot->setScale(f.size / w);
            const mm::Rgb c = mm::floaterColor(f.color);
            dot->setColor(ccc3(static_cast<GLubyte>(c.r), static_cast<GLubyte>(c.g), static_cast<GLubyte>(c.b)));
            dot->setOpacity(static_cast<GLubyte>(f.opacity));
            dot->setPosition({size.width * f.fx, size.height * f.fy});
            dot->runAction(CCRepeatForever::create(CCSequence::create(
                CCEaseSineInOut::create(CCMoveBy::create(f.period, {f.dx, f.dy})),
                CCEaseSineInOut::create(CCMoveBy::create(f.period, {-f.dx, -f.dy})),
                nullptr)));
            if (f.star) dot->runAction(CCRepeatForever::create(CCRotateBy::create(f.spin, 360.f)));
            m_mainLayer->addChild(dot, -50);   // above the panel, below the text and buttons
            m_floaters.push_back(dot);
        }
        applyWallpaper();
    }

    // Not called "init": that name would override CCLayer::init() and could be called by the engine itself.
    bool setup() {
        if (!Popup::init(480.f, 280.f)) return false;
        addFunBackground();
        this->setTitle("MegaMobile by EJB3");
        s_current = this;
        m_tab = std::clamp(s_startTab, 0, kTabs - 1);   // normally the first tab
        m_tabFirst = std::clamp(m_tab - 3, 0, kTabs - kTabVisible);
        s_startTab = 0;
        buildChrome();
        rebuild();
        return true;
    }

    // ---------------------------------------------------------------- callbacks

    // Any other tap also cancels a pending "turn safe mode off" and a key waiting to be pressed.
    void disarm() {
        m_safeArmed = false;
        mm::rt().captureAction = -1;
    }

    void onTab(CCObject* sender) {
        disarm();
        m_tab = std::clamp(static_cast<CCNode*>(sender)->getTag(), 0, kTabs - 1);
        m_page = 0;
        m_statsGame = false;
        buildChrome();   // the open tab is highlighted
        rebuild();
    }

    void onTabScroll(CCObject* sender) {
        disarm();
        m_tabFirst += (static_cast<CCNode*>(sender)->getTag() == 1) ? 3 : -3;
        buildChrome();
    }

    void onPage(CCObject* sender) {
        disarm();
        m_page += (static_cast<CCNode*>(sender)->getTag() == 1) ? 1 : -1;
        rebuild();
    }

    // Safe mode ON  -> OFF needs two taps (the first one only shows a warning).
    // Safe mode OFF -> ON happens right away.
    void setSafe(bool safe) {
        m_safeArmed = false;
        mm::vals().set(mm::F::PracticeOnly, safe ? 1.0 : 0.0);
        mm::saveValues();
        buildChrome();
        rebuild(false);
        showMessage(T(safe ? mm::S::SafeEnabled : mm::S::SafeDisabled));
    }

    void requestSafeToggle() {
        if (!mm::vals().on(mm::F::PracticeOnly)) {
            setSafe(true);
        } else if (!m_safeArmed) {
            m_safeArmed = true;
            rebuild(false);   // puts the toggle back to its real position
            showMessage(T(mm::S::SafeConfirm) + ". " + T(mm::S::SafeWarning));
        } else {
            setSafe(false);
        }
    }

    void onSafe(CCObject*) {
        requestSafeToggle();
    }

    void onToggle(CCObject* sender) {
        auto* toggler = static_cast<CCMenuItemToggler*>(sender);
        const int i = toggler->getTag();
        if (i == mm::idx(mm::F::PracticeOnly)) {
            requestSafeToggle();
            return;
        }
        disarm();
        // GD calls this before the toggler flips, so the new value is the opposite of isToggled().
        mm::vals().setAt(i, toggler->isToggled() ? 0.0 : 1.0);
        mm::saveValues();
    }

    void onStep(CCObject* sender) {
        disarm();
        const int tag = static_cast<CCNode*>(sender)->getTag();
        const int i = tag / 2;
        const int dir = (tag % 2 == 1) ? 1 : -1;
        mm::Values& v = mm::vals();
        v.setAt(i, mm::stepped(mm::kDefs[i], v.v[i], dir));
        mm::saveValues();
        if (i == mm::idx(mm::F::BallSize) || i == mm::idx(mm::F::BallOpacity)) refreshBall();
        rebuild(false);
    }

    void onInfo(CCObject* sender) {
        disarm();
        const int i = static_cast<CCNode*>(sender)->getTag();
        if (i < 0 || i >= mm::kCount) return;
        showMessage(std::string(mm::featureName(mm::lang(), i)) + ": " + mm::featureDesc(mm::lang(), i));
    }

    void onPreset(CCObject* sender) {
        disarm();
        const int p = static_cast<CCNode*>(sender)->getTag();
        if (p < 0 || p >= mm::kPresetCount) return;
        mm::applyPreset(mm::vals(), static_cast<mm::Preset>(p));
        mm::saveValues();
        refreshBall();
        buildChrome();
        showMessage(T(mm::S::Applied) + mm::presetName(mm::lang(), static_cast<mm::Preset>(p)));
    }

    void onLang(CCObject*) {
        disarm();
        mm::Values& v = mm::vals();
        const int next = (static_cast<int>(v.num(mm::F::Language)) + 1) % mm::kLangCount;
        v.set(mm::F::Language, next);
        mm::saveValues();
        buildChrome();
        rebuild();
    }

    void onResetBall(CCObject*) {
        disarm();
        mm::Values& v = mm::vals();
        v.set(mm::F::BallX, mm::kDefs[mm::idx(mm::F::BallX)].def);
        v.set(mm::F::BallY, mm::kDefs[mm::idx(mm::F::BallY)].def);
        mm::saveValues();
        refreshBall();
        showMessage(T(mm::S::BallReset));
    }

    void onSwatch(CCObject* sender) {
        disarm();
        const int k = std::clamp(static_cast<CCNode*>(sender)->getTag(), 0, 7);
        mm::Values& v = mm::vals();
        v.set(mm::F::ClickR, kSwatches[k].r);
        v.set(mm::F::ClickG, kSwatches[k].g);
        v.set(mm::F::ClickB, kSwatches[k].b);
        mm::saveValues();
        rebuild(false);
    }

    void onStartPos(CCObject* sender) {
        disarm();
        mm::requestStartPos(static_cast<CCNode*>(sender)->getTag() == 1 ? 1 : -1);   // also refreshes this menu
    }

    void onKeySet(CCObject* sender) {
        disarm();
        mm::startKeyCapture(static_cast<CCNode*>(sender)->getTag());
        rebuild(false);
        showMessage(T(mm::S::KeyPress));
    }

    void onKeyClear(CCObject* sender) {
        disarm();
        const int a = static_cast<CCNode*>(sender)->getTag();
        mm::rt().keys.assign(a, 0);
        mm::saveValues();
        rebuild(false);
        showMessage(T(mm::S::KeyCleared));
    }

    // Copies the comment for your profile; it only goes out when it is not empty and fits in one comment.
    void onSocialCopy(CCObject*) {
        disarm();
        const std::string post = currentPost();
        if (post.empty()) {
            showMessage(T(mm::S::SocEmpty));
        } else if (static_cast<int>(post.size()) > mm::kSocialLimit) {
            showMessage(T(mm::S::SocTooLong));
        } else {
            geode::utils::clipboard::write(post);
            showMessage(T(mm::S::SocCopied));
        }
    }

    void onSocialProfile(CCObject*) {
        disarm();
        auto* account = GJAccountManager::sharedState();
        const int id = account ? account->m_accountID : 0;
        if (id <= 0) {
            showMessage(T(mm::S::SocLogin));
            return;
        }
        ProfilePage::create(id, true)->show();
    }

    void onWallpaper(CCObject* sender) {
        disarm();
        mm::vals().set(mm::F::Wallpaper, static_cast<double>(std::clamp(static_cast<CCNode*>(sender)->getTag(), 0, 3)));
        mm::saveValues();
        applyWallpaper();
        rebuild();
    }

    void onStatsView(CCObject* sender) {
        disarm();
        m_statsGame = static_cast<CCNode*>(sender)->getTag() == 1;
        rebuild();
    }

    // Reads the box of the row, clamps it to what the game can hold and applies it.
    void onStatApply(CCObject* sender) {
        disarm();
        const int row = std::clamp(static_cast<CCNode*>(sender)->getTag(), 0, 4);
        TextInput* input = m_inputs[row];
        std::string text;
        if (input) text = input->getString();
        if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos) {
            showMessage(T(mm::S::StatBad));
            return;
        }
        long long value = 0;
        for (char c : text) value = std::min(value * 10 + (c - '0'), 2000000000LL);
        if (row == 4) {
            mm::vals().set(mm::F::IconLimit, static_cast<double>(value));
            mm::saveValues();
        } else if (auto* gsm = GameStatsManager::sharedState()) {
            gsm->setStat(kStatKeys[row], static_cast<int>(value));
        }
        rebuild(false);
        showMessage(T(mm::S::StatSaved));
    }

    void onResetStats(CCObject*) {
        disarm();
        mm::rt().stats.reset();
        mm::rt().attempt.reset();
        rebuild(false);
        showMessage(T(mm::S::StatsReset));
    }

    static void refreshBall();   // defined after the ball class
    inline static int s_startTab = 0;   // the tab to show when the popup is opened from the MegaHack-like windows

public:
    static void refreshBallLook() { refreshBall(); }
    static bool isOpen() { return s_open; }

    ~MegaMenuPopup() override {
        s_open = false;
        if (s_current == this) s_current = nullptr;
        mm::rt().captureAction = -1;
    }

    static MegaMenuPopup* current() { return s_current; }

    // Called when the keyboard captured (or cancelled) a key for an action.
    void onKeyCaptured(int action, int key, int displaced) {
        (void)action;
        rebuild(false);
        if (key <= 0) {
            showMessage(T(mm::S::KeysNote));
            return;
        }
        std::string text = T(mm::S::KeyBound) + mm::keyName(mm::lang(), key);
        if (displaced >= 0) text += ". " + T(mm::S::KeyMoved) + mm::actionName(mm::lang(), displaced);
        showMessage(text);
    }

    // Called when something changed from outside the menu (a key toggled a feature, a start position, panic).
    void refreshRows() {
        buildChrome();
        rebuild(false);
    }

    static void open(int tab = 0) {
        if (s_open) return;
        s_startTab = tab;
        auto* ret = new MegaMenuPopup();
        if (ret->setup()) {
            ret->autorelease();
            s_open = true;
            ret->show();
        } else {
            delete ret;
        }
    }
};

// ------------------------------------------------------ the draggable floating ball

// A tap opens the menu, dragging moves the ball and the position is saved. Like GD's own
// overlay buttons it sits above everything else (touch priority -1000) and ignores touches while hidden.
class MMBall : public CCMenu {
protected:
    CCSprite* m_sprite = nullptr;
    bool m_moved = false;
    CCPoint m_start = {0.f, 0.f};   // where the touch began
    CCPoint m_grab = {0.f, 0.f};    // offset between the touch and the ball centre

    float baseScale() const {
        const float w = m_sprite->getContentSize().width;
        return (w > 0.f) ? (70.f * static_cast<float>(mm::vals().num(mm::F::BallSize)) / 100.f) / w : 0.25f;
    }

    float radius() const {
        return m_sprite->getContentSize().width * baseScale() * 0.5f + 4.f;
    }

    void place(float x, float y) {
        auto win = CCDirector::sharedDirector()->getWinSize();
        const float r = radius();
        m_sprite->setPosition({std::clamp(x, r, std::max(r, win.width - r)), std::clamp(y, r, std::max(r, win.height - r))});
    }

    bool setup() {
        if (!CCMenu::init()) return false;
        this->setPosition({0.f, 0.f});   // local coordinates = screen coordinates

        m_sprite = CCSprite::create("ball.png"_spr);
        if (!m_sprite) m_sprite = ButtonSprite::create("MM");   // fallback if the image is missing
        this->addChild(m_sprite);
        applyLook();
        return true;
    }

public:
    static MMBall* create() {
        auto* ret = new MMBall();
        if (ret->setup()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    // Size, opacity and saved position.
    void applyLook() {
        mm::Values& v = mm::vals();
        auto win = CCDirector::sharedDirector()->getWinSize();
        m_sprite->setScale(baseScale());
        m_sprite->setOpacity(static_cast<unsigned char>(mm::percentToByte(v.num(mm::F::BallOpacity))));
        place(static_cast<float>(v.num(mm::F::BallX)) / 1000.f * win.width,
              static_cast<float>(v.num(mm::F::BallY)) / 1000.f * win.height);
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
        if (!this->isVisible() || !m_sprite) return false;
        const CCPoint p = this->convertToNodeSpace(touch->getLocation());
        const CCPoint c = m_sprite->getPosition();
        if (ccpDistance(p, c) > radius()) return false;
        m_moved = false;
        m_start = p;
        m_grab = CCPoint(c.x - p.x, c.y - p.y);   // (not "= {..}": CCPoint has two operator=, a braced list is ambiguous)
        m_sprite->setScale(baseScale() * 0.9f);
        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent*) override {
        const CCPoint p = this->convertToNodeSpace(touch->getLocation());
        if (!m_moved && ccpDistance(p, m_start) < 8.f) return;   // small wobble is still a tap
        m_moved = true;
        place(p.x + m_grab.x, p.y + m_grab.y);
    }

    void ccTouchEnded(CCTouch*, CCEvent*) override {
        m_sprite->setScale(baseScale());
        if (!m_moved) {
            mm::openMenuNow();
        } else {
            auto win = CCDirector::sharedDirector()->getWinSize();
            const CCPoint c = m_sprite->getPosition();
            mm::Values& v = mm::vals();
            v.set(mm::F::BallX, c.x / win.width * 1000.f);
            v.set(mm::F::BallY, c.y / win.height * 1000.f);
            mm::saveValues();
        }
        m_moved = false;
    }

    void ccTouchCancelled(CCTouch*, CCEvent*) override {
        m_sprite->setScale(baseScale());
        m_moved = false;
    }

    void registerWithTouchDispatcher() override {
        CCTouchDispatcher::get()->addTargetedDelegate(this, -1000, true);
    }
};

void MegaMenuPopup::refreshBall() {
    auto* overlay = OverlayManager::get();
    if (!overlay) return;
    // Only MMBall gets the id "ball", so a plain cast is safe (and avoids RTTI tricks on a custom class).
    if (CCNode* node = overlay->getChildByID("ball"_spr)) static_cast<MMBall*>(node)->applyLook();
}

namespace mm {
    void openMenuNow() {
        if (menuIsOpen()) return;
        if (megaStyle()) openMegaHackMenu();
        else MegaMenuPopup::open();
    }

    void openClassicMenu(int tab) {
        MegaMenuPopup::open(tab);
    }

    bool menuIsOpen() {
        return MegaMenuPopup::isOpen() || megaHackOpen();
    }

    void refreshBallLook() {
        MegaMenuPopup::refreshBallLook();
    }

    void notifyKeysChanged(int action, int key, int displaced) {
        if (auto* menu = MegaMenuPopup::current()) menu->onKeyCaptured(action, key, displaced);
    }

    void notifyMenuRefresh() {
        if (auto* menu = MegaMenuPopup::current()) menu->refreshRows();
    }

    void setBallVisible(bool visible) {
        auto* overlay = OverlayManager::get();
        if (!overlay) return;
        CCNode* ball = overlay->getChildByID("ball"_spr);
        const bool show = visible && !ballHidden();   // the Geode setting can hide the ball for good
        if (ball && ball->isVisible() != show) ball->setVisible(show);
    }

    // Puts the round button in the overlay if it is not there. Geode v6 empties the overlay when the textures are
    // reloaded, so this also runs after that.
    void installBall();

    void applyBallSetting() {
        auto* overlay = OverlayManager::get();
        if (!overlay) return;
        if (CCNode* ball = overlay->getChildByID("ball"_spr)) ball->setVisible(!ballHidden());
    }
} // namespace mm

void mm::installBall() {
    auto* overlay = OverlayManager::get();
    if (overlay && !overlay->getChildByID("ball"_spr)) {
        if (auto* ball = MMBall::create()) {
            ball->setID("ball"_spr);
            ball->setVisible(!mm::ballHidden());
            overlay->addChild(ball, 1000);
        }
    }
}

$on_game(TexturesLoaded) {
    mm::installBall();
}

class $modify(MMMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        mm::installBall();
        return true;
    }
};

// The ball comes or goes as soon as the setting is changed in Geode.
$on_mod(Loaded) {
    listenForSettingChanges<bool>("hide-button", [](bool) { mm::applyBallSetting(); });
}
