class $modify(GDPSMenuLayer, MenuLayer) {
    bool init() override {
        if (!MenuLayer::init()) return false;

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
            menu_selector(GDPSMenuLayer::onOpenHub)
        );
        btn->setID("gdps-hub-btn"_spr);

        if (auto* menu = this->getChildByID("bottom-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onOpenHub(CCObject*) {
        GDPSHubPopup::create()->show();
    }
};