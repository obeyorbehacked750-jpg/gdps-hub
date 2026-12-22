#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;
USING_NS_CC;

class GDPSHubPopup : public FLAlertLayer {
protected:
    bool init() {
        if (!FLAlertLayer::init(nullptr, "GDPS Hub", "", "Close", nullptr, 340.f, false, 180.f, 0.8f)) {
            return false;
        }

        // Remove the default FLAlertLayer body text node if present so we can lay out custom controls
        if (m_mainLayer) {
            auto size = m_mainLayer->getContentSize();

            auto* label = CCLabelBMFont::create("DashBlock GDPS", "bigFont.fnt");
            label->setScale(0.65f);
            label->setPosition({size.width / 2.f, size.height * 0.63f});
            m_mainLayer->addChild(label);

            auto* urlLabel = CCLabelBMFont::create("dashblockgd.ps.fhgdps.com", "chatFont.fnt");
            urlLabel->setScale(0.75f);
            urlLabel->setColor({180, 210, 255});
            urlLabel->setPosition({size.width / 2.f, size.height * 0.51f});
            m_mainLayer->addChild(urlLabel);

            auto* menu = CCMenu::create();
            menu->setPosition({0.f, 0.f});
            m_mainLayer->addChild(menu);

            const char* serverUrl = "https://dashblockgd.ps.fhgdps.com";

            auto* copySpr = ButtonSprite::create("Copy URL");
            auto* copyBtn = CCMenuItemExt::createSpriteExtra(
                copySpr,
                [serverUrl](CCMenuItemSpriteExtra*) {
                    clipboard::write(serverUrl);
                    Notification::create("Copied DashBlock GDPS URL", NotificationIcon::Success)->show();
                }
            );
            copyBtn->setPosition({size.width / 2.f - 65.f, size.height * 0.34f});
            menu->addChild(copyBtn);

            auto* openSpr = ButtonSprite::create("Open");
            auto* openBtn = CCMenuItemExt::createSpriteExtra(
                openSpr,
                [serverUrl](CCMenuItemSpriteExtra*) {
                    web::openLinkInBrowser(serverUrl);
                }
            );
            openBtn->setPosition({size.width / 2.f + 65.f, size.height * 0.34f});
            menu->addChild(openBtn);
        }

        return true;
    }

public:
    static GDPSHubPopup* create() {
        auto* ret = new GDPSHubPopup();
        if (ret->init()) {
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

        auto* btn = CCMenuItemExt::createSpriteExtra(
            spr,
            [](CCMenuItemSpriteExtra*) {
                if (auto* popup = GDPSHubPopup::create()) {
                    popup->show();
                }
            }
        );
        btn->setID("gdps-hub-button"_spr);

        auto* menu = this->getChildByID("bottom-menu");
        if (menu) {
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }
};
