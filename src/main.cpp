#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/utils/clipboard.hpp>
#include <Geode/utils/web.hpp>

using namespace geode::prelude;
USING_NS_CC;

class GDPSHubPopup : public Popup<> {
protected:
    bool setup() override {
        this->setTitle("GDPS Hub");

        auto winSize = m_mainLayer->getContentSize();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu);

        // Pre-loaded DashBlock GDPS entry
        const char* serverName = "DashBlock GDPS";
        const char* serverUrl = "https://dashblockgd.ps.fhgdps.com";

        auto label = CCLabelBMFont::create(serverName, "bigFont.fnt");
        label->setScale(0.65f);
        label->setPosition({winSize.width / 2.f, winSize.height * 0.62f});
        m_mainLayer->addChild(label);

        auto copySpr = ButtonSprite::create("Copy URL");
        auto copyBtn = CCMenuItemSpriteExtra::create(
            copySpr,
            this,
            menu_selector(GDPSHubPopup::onCopyUrl)
        );
        copyBtn->setPosition({winSize.width / 2.f - 65.f, winSize.height * 0.38f});
        menu->addChild(copyBtn);

        auto openSpr = ButtonSprite::create("Open");
        auto openBtn = CCMenuItemSpriteExtra::create(
            openSpr,
            this,
            menu_selector(GDPSHubPopup::onOpenUrl)
        );
        openBtn->setPosition({winSize.width / 2.f + 65.f, winSize.height * 0.38f});
        menu->addChild(openBtn);

        return true;
    }

    void onCopyUrl(CCObject*) {
        clipboard::write("https://dashblockgd.ps.fhgdps.com");
        Notification::create("Copied DashBlock GDPS URL", NotificationIcon::Success)->show();
    }

    void onOpenUrl(CCObject*) {
        web::openLinkInBrowser("https://dashblockgd.ps.fhgdps.com");
    }

public:
    static GDPSHubPopup* create() {
        auto ret = new GDPSHubPopup();
        if (ret->initAnchored(320.f, 190.f, "GJ_square01.png")) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(GDPSMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto* spr = CCSprite::create("gdps_button.png"_spr);
        if (!spr) {
            spr = CCSprite::createWithSpriteFrameName("GJ_globeIcon_001.png");
        }
        if (!spr) {
            spr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
        }

        auto* btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(GDPSMenuLayer::onGDPSHub)
        );
        btn->setID("gdps-hub-button"_spr);

        auto* menu = this->getChildByID("bottom-menu");
        if (menu) {
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onGDPSHub(CCObject*) {
        GDPSHubPopup::create()->show();
    }
};
