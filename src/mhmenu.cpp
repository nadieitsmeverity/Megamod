// The MegaHack-like interface.
//
// Dark windows side by side, one per group of options, like the Mega Hack menu: a title bar and one line per
// option. Tap a line to switch it on or off. On a line with a number, tap its left side to lower it and its right
// side to raise it (the middle shows what it does). The "Mega Hack" window has the classic menu and its other
// tabs. Tapping empty space (or the back button) closes everything.

#include <algorithm>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

#include "state.hpp"

using namespace geode::prelude;

namespace {

    constexpr float kWinW = 108.f;     // width of a window
    constexpr float kRowH = 16.f;      // height of a line
    constexpr float kTitleH = 17.f;    // height of the title bar
    constexpr float kGap = 4.f;        // space between windows
    constexpr size_t kPerRow = 5;      // windows in one row of windows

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

    // One line of a window.
    struct Row {
        std::string text;
        bool number = false;   // shows < and > and a value
        bool on = false;       // a switch that is on
        std::function<void(float)> act;   // float: where in the line the tap was, 0 = left edge, 1 = right edge
    };

    struct Window {
        std::string title;
        std::vector<Row> rows;
        float height() const { return kTitleH + kRowH * static_cast<float>(rows.size()); }
    };

    class MegaHackLayer : public CCLayer {
        struct Hit {
            CCRect rect;   // in screen coordinates
            std::function<void(float)> act;
        };

        CCNode* m_root = nullptr;
        std::vector<Hit> m_hits;
        CCPoint m_start;
        int m_hitStart = -1;
        bool m_safeArmed = false;   // Safe mode is turned off with two taps

        inline static MegaHackLayer* s_open = nullptr;

    public:
        static bool isOpen() { return s_open != nullptr; }

        static void open() {
            if (s_open) return;
            CCScene* scene = CCDirector::sharedDirector()->getRunningScene();
            if (!scene) return;
            auto* layer = new MegaHackLayer();
            if (layer && layer->init()) {
                layer->autorelease();
                scene->addChild(layer, 100000);
                s_open = layer;
            } else {
                delete layer;
            }
        }

        ~MegaHackLayer() override {
            if (s_open == this) s_open = nullptr;
        }

        bool init() override {
            if (!CCLayer::init()) return false;
            this->setTouchEnabled(true);
            this->setKeypadEnabled(true);   // the Android back button
            auto* dim = CCLayerColor::create(ccc4(0, 0, 0, 110));
            this->addChild(dim, 0);
            render();
            return true;
        }

        void registerWithTouchDispatcher() override {
            // Above the game and the pop-ups: while the windows are open, nothing behind them gets a tap.
            CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -510, true);
        }

        void keyBackClicked() override {
            close();
        }

        bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
            m_start = touch->getLocation();
            m_hitStart = hitAt(m_start);
            return true;
        }

        void ccTouchEnded(CCTouch* touch, CCEvent*) override {
            const CCPoint p = touch->getLocation();
            if (ccpDistance(p, m_start) > 14.f) return;   // a drag is not a tap
            const int hit = hitAt(p);
            if (hit < 0) {
                close();   // empty space
                return;
            }
            if (hit != m_hitStart) return;
            const CCRect rect = m_hits[static_cast<size_t>(hit)].rect;
            const float rel = rect.size.width > 0.f ? (p.x - rect.origin.x) / rect.size.width : 0.5f;
            auto act = m_hits[static_cast<size_t>(hit)].act;   // a copy: the action may close this layer
            this->retain();
            if (act) act(rel);
            this->release();
        }

        void ccTouchCancelled(CCTouch*, CCEvent*) override {
            m_hitStart = -1;
        }

    private:
        void close() {
            s_open = nullptr;
            this->removeFromParentAndCleanup(true);
        }

        int hitAt(CCPoint const& p) const {
            for (size_t i = 0; i < m_hits.size(); ++i) {
                if (m_hits[i].rect.containsPoint(p)) return static_cast<int>(i);
            }
            return -1;
        }

        // A text that is 10 points tall and no wider than maxWidth.
        CCLabelBMFont* makeText(std::string const& text, float maxWidth) {
            CCLabelBMFont* label = mm::makeLabel(text.c_str(), false);
            const float h = label->getContentSize().height;
            float scale = h > 0.f ? 10.f / h : 0.4f;
            const float w = label->getContentSize().width * scale;
            if (w > maxWidth && w > 0.f) scale *= maxWidth / w;
            label->setScale(scale);
            return label;
        }

        // ------------------------------------------------------------------ what the windows hold

        void toggle(int i) {
            mm::Values& v = mm::vals();
            const bool on = v.v[static_cast<size_t>(i)] != 0.0;
            if (i == mm::idx(mm::F::PracticeOnly) && on) {
                // Safe mode ON -> OFF takes two taps, like in the classic menu.
                if (!m_safeArmed) {
                    m_safeArmed = true;
                    mm::toast(T(mm::S::SafeConfirm) + ". " + T(mm::S::SafeWarning));
                    render();
                    return;
                }
            }
            m_safeArmed = false;
            v.setAt(i, on ? 0.0 : 1.0);
            mm::saveValues();
            render();
        }

        void stepNumber(int i, float rel) {
            m_safeArmed = false;
            if (rel > 0.3f && rel < 0.7f) {
                mm::toast(std::string(mm::featureName(mm::lang(), i)) + ": " + mm::featureDesc(mm::lang(), i));
                return;
            }
            mm::Values& v = mm::vals();
            v.setAt(i, mm::stepped(mm::kDefs[i], v.v[static_cast<size_t>(i)], rel >= 0.7f ? 1 : -1));
            mm::saveValues();
            if (i == mm::idx(mm::F::BallSize) || i == mm::idx(mm::F::BallOpacity)) mm::refreshBallLook();
            render();
        }

        void openClassic(int tab) {
            close();
            mm::openClassicMenu(tab);
        }

        std::vector<Window> makeWindows() {
            std::vector<Window> out;

            // The first window: the classic menu and the tabs that are not simple lists of options.
            Window first;
            first.title = "Mega Hack";
            auto link = [this, &first](std::string const& text, int tab) {
                Row r;
                r.text = text;
                r.act = [this, tab](float) { openClassic(tab); };
                first.rows.push_back(r);
            };
            link(T(mm::S::MhClassic), 0);
            {
                Row r;
                r.text = T(mm::S::LanguageLabel) + ": " + mm::langName(mm::lang());
                r.act = [this](float) {
                    mm::Values& v = mm::vals();
                    v.set(mm::F::Language, (static_cast<int>(v.num(mm::F::Language)) + 1) % mm::kLangCount);
                    mm::saveValues();
                    render();
                };
                first.rows.push_back(r);
            }
            link(T(mm::S::TabStats) + " ...", 9);
            link(T(mm::S::TabKeys) + " ...", 7);
            link(T(mm::S::TabStartPos) + " ...", 6);
            link(T(mm::S::TabBackgrounds) + " ...", 11);
            link(T(mm::S::TabSocial) + " ...", 12);
            {
                Row r;
                r.text = T(mm::S::MhClose);
                r.act = [this](float) { close(); };
                first.rows.push_back(r);
            }
            out.push_back(first);

            // One window per group of options.
            struct Group {
                mm::Cat cat;
                mm::S title;
            };
            const Group groups[] = {{mm::Cat::Player, mm::S::TabPlayer}, {mm::Cat::Visual, mm::S::TabVisual},
                                    {mm::Cat::Perf, mm::S::TabPerf},     {mm::Cat::Hud, mm::S::TabHud},
                                    {mm::Cat::Misc, mm::S::TabMisc},     {mm::Cat::Clicks, mm::S::TabClicks},
                                    {mm::Cat::Bypass, mm::S::TabBypass}};
            for (Group const& g : groups) {
                Window w;
                w.title = T(g.title);
                for (int i = 0; i < mm::kCount; ++i) {
                    if (mm::kDefs[i].cat != g.cat) continue;
                    Row r;
                    r.text = mm::featureName(mm::lang(), i);
                    if (mm::kDefs[i].kind == mm::Kind::Toggle) {
                        r.on = mm::vals().v[static_cast<size_t>(i)] != 0.0;
                        r.act = [this, i](float) { toggle(i); };
                    } else {
                        r.number = true;
                        r.text += " " + valueText(mm::kDefs[i], mm::vals().v[static_cast<size_t>(i)]);
                        r.act = [this, i](float rel) { stepNumber(i, rel); };
                    }
                    w.rows.push_back(r);
                }
                if (!w.rows.empty()) out.push_back(w);
            }

            // The ready-made sets of options.
            Window presets;
            presets.title = T(mm::S::TabPresets);
            for (int p = 0; p < mm::kPresetCount; ++p) {
                Row r;
                r.text = mm::presetName(mm::lang(), static_cast<mm::Preset>(p));
                r.act = [this, p](float) {
                    m_safeArmed = false;
                    mm::applyPreset(mm::vals(), static_cast<mm::Preset>(p));
                    mm::saveValues();
                    mm::refreshBallLook();
                    mm::toast(T(mm::S::Applied) + mm::presetName(mm::lang(), static_cast<mm::Preset>(p)));
                    render();
                };
                presets.rows.push_back(r);
            }
            out.push_back(presets);
            return out;
        }

        // ------------------------------------------------------------------ drawing

        void addBox(CCNode* parent, float x, float y, float w, float h, ccColor4B color) {
            auto* box = CCLayerColor::create(color);
            box->setContentSize(CCSize(w, h));
            box->setPosition(CCPoint(x, y));
            parent->addChild(box);
        }

        void render() {
            if (m_root) m_root->removeFromParent();
            m_hits.clear();
            m_root = CCNode::create();
            this->addChild(m_root, 1);

            const std::vector<Window> wins = makeWindows();
            const size_t groups = (wins.size() + kPerRow - 1) / kPerRow;

            // Size of everything, so it can be centered and shrunk if the screen is small.
            std::vector<float> groupHeight(groups, 0.f);
            for (size_t i = 0; i < wins.size(); ++i) {
                float& h = groupHeight[i / kPerRow];
                h = std::max(h, wins[i].height());
            }
            float totalH = kGap * static_cast<float>(groups - 1);   // groups is never 0: there is always the first window
            for (float h : groupHeight) totalH += h;
            const float totalW = kWinW * static_cast<float>(kPerRow) + kGap * static_cast<float>(kPerRow - 1);

            const CCSize win = CCDirector::sharedDirector()->getWinSize();
            const float scale = std::min(1.f, std::min((win.width - 8.f) / totalW, (win.height - 8.f) / totalH));
            const CCPoint origin((win.width - totalW * scale) / 2.f, (win.height + totalH * scale) / 2.f);   // top-left
            m_root->setScale(scale);
            m_root->setPosition(origin);

            float groupTop = 0.f;   // in the units of m_root, growing downwards
            for (size_t g = 0; g < groups; ++g) {
                for (size_t k = 0; k < kPerRow; ++k) {
                    const size_t idx = g * kPerRow + k;
                    if (idx >= wins.size()) break;
                    drawWindow(wins[idx], static_cast<float>(k) * (kWinW + kGap), -groupTop, scale, origin);
                }
                groupTop += groupHeight[g] + kGap;
            }
        }

        // x, yTop: the top-left corner of the window in m_root; scale and origin turn that into screen coordinates.
        void drawWindow(Window const& w, float x, float yTop, float scale, CCPoint const& origin) {
            const float h = w.height();
            addBox(m_root, x - 1.f, yTop - h - 1.f, kWinW + 2.f, h + 2.f, ccc4(95, 95, 108, 255));   // thin edge
            addBox(m_root, x, yTop - h, kWinW, h, ccc4(8, 8, 10, 225));                              // body
            addBox(m_root, x, yTop - kTitleH, kWinW, kTitleH, ccc4(46, 46, 52, 255));                 // title bar

            CCLabelBMFont* title = makeText(w.title, kWinW - 8.f);
            title->setPosition(CCPoint(x + kWinW / 2.f, yTop - kTitleH / 2.f));
            m_root->addChild(title, 2);

            for (size_t i = 0; i < w.rows.size(); ++i) {
                Row const& row = w.rows[i];
                const float top = yTop - kTitleH - kRowH * static_cast<float>(i);
                if (row.on) addBox(m_root, x + 1.f, top - kRowH + 0.5f, kWinW - 2.f, kRowH - 1.f, ccc4(70, 190, 105, 120));

                const float pad = row.number ? 13.f : 6.f;
                CCLabelBMFont* text = makeText(row.text, kWinW - 2.f * pad);
                text->setColor(row.on ? ccc3(190, 255, 205) : ccc3(225, 225, 230));
                text->setPosition(CCPoint(x + kWinW / 2.f, top - kRowH / 2.f));
                if (!row.number) {
                    text->setAnchorPoint(CCPoint(0.f, 0.5f));
                    text->setPosition(CCPoint(x + pad, top - kRowH / 2.f));
                }
                m_root->addChild(text, 2);

                if (row.number) {
                    CCLabelBMFont* left = makeText("<", 10.f);
                    left->setColor(ccc3(150, 210, 255));
                    left->setPosition(CCPoint(x + 7.f, top - kRowH / 2.f));
                    m_root->addChild(left, 2);
                    CCLabelBMFont* right = makeText(">", 10.f);
                    right->setColor(ccc3(150, 210, 255));
                    right->setPosition(CCPoint(x + kWinW - 7.f, top - kRowH / 2.f));
                    m_root->addChild(right, 2);
                }

                Hit hit;
                hit.rect = CCRect(origin.x + x * scale, origin.y + (top - kRowH) * scale, kWinW * scale, kRowH * scale);
                hit.act = row.act;
                m_hits.push_back(hit);
            }
        }
    };

}   // namespace

namespace mm {

    void openMegaHackMenu() {
        MegaHackLayer::open();
    }

    bool megaHackOpen() {
        return MegaHackLayer::isOpen();
    }

}   // namespace mm
