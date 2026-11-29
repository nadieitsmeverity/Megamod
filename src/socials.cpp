// The social icons that show on other players' profiles.
//
// A player shares their names as one short comment on their GD profile ("MM|yt=Name;x=Name"). When a profile
// loads its comments, we look for that comment and draw one round icon per network in a column just to the left
// of the profile panel. Tapping an icon asks first, then opens the link in the browser. The link is always built
// from a fixed address plus the name, so a comment can never put a link of its own on screen.

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "state.hpp"

using namespace geode::prelude;

namespace {

    CCSprite* socialIcon(int idx) {
        switch (idx) {
            case 0: return CCSprite::create("soc_yt.png"_spr);
            case 1: return CCSprite::create("soc_x.png"_spr);
            case 2: return CCSprite::create("soc_tv.png"_spr);
            case 3: return CCSprite::create("soc_dc.png"_spr);
            case 4: return CCSprite::create("soc_ig.png"_spr);
            case 5: return CCSprite::create("soc_tt.png"_spr);
            case 6: return CCSprite::create("soc_fb.png"_spr);
            case 7: return CCSprite::create("soc_rd.png"_spr);
            case 8: return CCSprite::create("soc_tg.png"_spr);
            case 9: return CCSprite::create("soc_kk.png"_spr);
            case 10: return CCSprite::create("soc_st.png"_spr);
            case 11: return CCSprite::create("soc_gh.png"_spr);
            case 12: return CCSprite::create("soc_sp.png"_spr);
            case 13: return CCSprite::create("soc_sc.png"_spr);
            case 14: return CCSprite::create("soc_sn.png"_spr);
            case 15: return CCSprite::create("soc_bs.png"_spr);
            case 16: return CCSprite::create("soc_th.png"_spr);
            case 17: return CCSprite::create("soc_pn.png"_spr);
            default: return nullptr;
        }
    }

    // The icon of a network: its picture, or a round label with its two letters if the picture is missing.
    CCNode* iconFor(int idx) {
        if (CCSprite* sprite = socialIcon(idx)) {
            const float h = sprite->getContentSize().height;
            if (h > 0.f) sprite->setScale(22.f / h);
            return sprite;
        }
        auto* label = CCLabelBMFont::create(mm::kSocials[static_cast<size_t>(idx)].code, "bigFont.fnt");
        label->setScale(0.6f);
        return label;
    }

}

namespace mm {

    void showSocials(ProfilePage* page, CCArray* comments) {
        if (!page || !comments || !page->m_mainLayer) return;

        // The newest comment of ours on the page wins (comments come newest first).
        std::vector<std::pair<int, std::string>> links;
        for (unsigned int i = 0; i < comments->count(); ++i) {
            auto* comment = typeinfo_cast<GJComment*>(comments->objectAtIndex(i));
            if (!comment) continue;
            const std::string text = comment->m_commentString.c_str();
            if (!socialIsPost(text)) continue;
            links = socialDecode(text);
            break;
        }
        if (links.empty()) return;

        if (CCNode* old = page->m_mainLayer->getChildByID("mm-socials")) old->removeFromParent();

        const CCSize win = CCDirector::sharedDirector()->getWinSize();
        auto* menu = CCMenu::create();
        menu->setID("mm-socials");
        menu->setPosition(CCPoint(0.f, 0.f));
        menu->setHandlerPriority(-504);   // above the profile's own buttons, so a tap reaches the icon

        const int shown = std::min(static_cast<int>(links.size()), 10);
        const float gap = 26.f;
        const float x = std::max(20.f, win.width / 2.f - 232.f);   // in the free space left of the panel
        const float top = win.height / 2.f + gap * static_cast<float>(shown - 1) / 2.f;
        for (int i = 0; i < shown; ++i) {
            const int idx = links[static_cast<size_t>(i)].first;
            const std::string url = socialUrl(idx, links[static_cast<size_t>(i)].second);
            const std::string name = kSocials[static_cast<size_t>(idx)].name;
            auto* item = CCMenuItemExt::createSpriteExtra(iconFor(idx), [name, url](CCMenuItemSpriteExtra*) {
                const std::string text = std::string(tr(lang(), S::SocOpenAsk)) + "\n" + url;
                createQuickPopup(name.c_str(), text, tr(lang(), S::SocCancel), tr(lang(), S::SocOpen),
                                 [url](FLAlertLayer*, bool open) {
                                     if (open) CCApplication::sharedApplication()->openURL(url.c_str());
                                 });
            });
            item->setPosition(CCPoint(x, top - gap * static_cast<float>(i)));
            menu->addChild(item);
        }
        page->m_mainLayer->addChild(menu, 20);
    }

} // namespace mm
