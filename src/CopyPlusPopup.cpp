
#include "CopyPlusPopup.hpp"

#include <numeric>
#include <algorithm>
#include <string>

using namespace geode::prelude;

const ccColor3B greyScale = {90, 90, 90};

CopyPlusPopup* CopyPlusPopup::create(GJUserScore* const& userDat) {
    auto temp = new CopyPlusPopup();

    if (temp && temp->init(userDat)) {
        temp->autorelease();
        return temp;
    }

    CC_SAFE_DELETE(temp);
    return nullptr;
}

CCMenuItemSpriteExtra* CopyPlusPopup::createFormatted(const char* imageName) {
    auto spr = CCSprite::createWithSpriteFrameName(imageName);

    if (!spr) {
        log::warn("Failed to load icon button: {}", imageName);
        return nullptr;
    }

    std::string tagID = std::string(imageName).substr(3);
    tagID = tagID.substr(0, tagID.find("Btn"));

    auto returnBtn = CCMenuItemSpriteExtra::create(
        spr,
        this,
        menu_selector(CopyPlusPopup::onSelect)
    );

    returnBtn->setID(tagID);

    return returnBtn;
}

CCMenuItemSpriteExtra* CopyPlusPopup::createTextButton(const char* buttonName) {
    auto spr = ButtonSprite::create(
        buttonName,
        "bigFont.fnt",
        "GJ_button_02.png"
    );

    spr->setScale(0.5f);

    auto textBtn = CCMenuItemSpriteExtra::create(
        spr,
        this,
        menu_selector(CopyPlusPopup::onSelect)
    );

    textBtn->setID(buttonName);

    return textBtn;
}

CopyPlusPopup::~CopyPlusPopup() {
    CC_SAFE_RELEASE_NULL(buttons);
}

bool CopyPlusPopup::init(GJUserScore* const& userDat) {
    if (!Popup::init(360.f, 180.f)) {
        return false;
    }

    m_score = userDat;

    if (!m_score) {
        return false;
    }

    buttons = CCArray::createWithCapacity(TOTAL_CUSTOMIZATIONS);

    if (!buttons) {
        return false;
    }

    buttons->retain();

    for (int i = 0; i < TOTAL_CUSTOMIZATIONS; i++) {
        activeIcons[i] = true;
        lockedArray[i] = false;
    }

    setTitle("Copy+");

    // Color buttons
    buttons->addObject(createTextButton("Col1"));
    buttons->addObject(createTextButton("Col2"));
    buttons->addObject(createTextButton("Col3"));
    buttons->addObject(createTextButton("Glow"));

    // Icon buttons
    const char* iconImages[] = {
        "gj_iconBtn_on_001.png",
        "gj_shipBtn_on_001.png",
        "gj_jetpackBtn_on_001.png",
        "gj_ballBtn_on_001.png",
        "gj_birdBtn_on_001.png",
        "gj_dartBtn_on_001.png",
        "gj_robotBtn_on_001.png",
        "gj_spiderBtn_on_001.png",
        "gj_swingBtn_on_001.png",
        "gj_explosionBtn_on_001.png"
    };

    for (auto image : iconImages) {
        auto button = createFormatted(image);

        if (!button) {
            return false;
        }

        buttons->addObject(button);
    }

    auto extrasMenu = CCMenu::create();
    extrasMenu->setPosition({
        m_mainLayer->getContentWidth() / 2.f,
        m_mainLayer->getContentHeight() * 3.f / 4.f
    });
    extrasMenu->setContentWidth(300.f);
    extrasMenu->setLayout(
        RowLayout::create()->setAxisAlignment(AxisAlignment::Even)
    );

    auto iconMenu = CCMenu::create();
    iconMenu->setPosition({
        m_mainLayer->getContentWidth() / 2.f,
        m_mainLayer->getContentHeight() / 2.f
    });
    iconMenu->setContentWidth(300.f);
    iconMenu->setLayout(
        RowLayout::create()->setAxisAlignment(AxisAlignment::Even)
    );

    m_mainLayer->addChild(extrasMenu);
    m_mainLayer->addChild(iconMenu);

    for (int i = 0; i < 4; i++) {
        auto button = static_cast<CCNode*>(buttons->objectAtIndex(i));
        button->setTag(i);
        extrasMenu->addChild(button);
    }

    for (int i = 4; i < TOTAL_CUSTOMIZATIONS; i++) {
        auto button = static_cast<CCNode*>(buttons->objectAtIndex(i));
        button->setTag(i);
        iconMenu->addChild(button);
    }

    if (Mod::get()->getSettingValue<bool>("unlocked")) {
        auto gm = GameManager::sharedState();

        if (!gm->isColorUnlocked(m_score->m_color1, UnlockType::Col1))
            lockObject(0);

        if (!gm->isColorUnlocked(m_score->m_color2, UnlockType::Col2))
            lockObject(1);

        if (!gm->isIconUnlocked(2, IconType::Special)) {
            lockObject(2);
            lockObject(3);
        }
        else if (!gm->isColorUnlocked(m_score->m_color3, UnlockType::Col2)) {
            lockObject(2);
        }

        if (!gm->isIconUnlocked(m_score->m_playerCube, IconType::Cube))
            lockObject(4);

        if (!gm->isIconUnlocked(m_score->m_playerShip, IconType::Ship))
            lockObject(5);

        if (!gm->isIconUnlocked(m_score->m_playerJetpack, IconType::Jetpack))
            lockObject(6);

        if (!gm->isIconUnlocked(m_score->m_playerBall, IconType::Ball))
            lockObject(7);

        if (!gm->isIconUnlocked(m_score->m_playerUfo, IconType::Ufo))
            lockObject(8);

        if (!gm->isIconUnlocked(m_score->m_playerWave, IconType::Wave))
            lockObject(9);

        if (!gm->isIconUnlocked(m_score->m_playerRobot, IconType::Robot))
            lockObject(10);

        if (!gm->isIconUnlocked(m_score->m_playerSpider, IconType::Spider))
            lockObject(11);

        if (!gm->isIconUnlocked(m_score->m_playerSwing, IconType::Swing))
            lockObject(12);

        if (!gm->isIconUnlocked(m_score->m_playerExplosion, IconType::DeathEffect))
            lockObject(13);
    }

    extrasMenu->updateLayout();
    iconMenu->updateLayout();

    // Set button
    auto confirmMenu = CCMenu::create();
    confirmMenu->setPosition({
        m_mainLayer->getContentWidth() / 2.f,
        m_mainLayer->getScaledContentHeight() / 8.f
    });

    m_mainLayer->addChild(confirmMenu);

    auto setSpr = ButtonSprite::create("Set");
    auto setBtn = CCMenuItemSpriteExtra::create(
        setSpr,
        this,
        menu_selector(CopyPlusPopup::setIcons)
    );

    confirmMenu->addChild(setBtn);

    // Info button
    auto infoMenu = CCMenu::create();
    infoMenu->setPosition({
        m_mainLayer->getContentWidth(),
        m_mainLayer->getContentHeight()
    });

    m_mainLayer->addChild(infoMenu);
    infoMenu->setID("info-menu"_spr);

    auto infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");

    auto infoButton = CCMenuItemSpriteExtra::create(
        infoSpr,
        this,
        menu_selector(CopyPlusPopup::createInfoPopup)
    );

    infoMenu->addChild(infoButton);
    infoButton->setID("info-btn"_spr);

    // Refresh button
    auto refreshMenu = CCMenu::create();
    refreshMenu->setPosition({0, 0});
    m_mainLayer->addChild(refreshMenu);
    refreshMenu->setID("refresh-menu"_spr);

    auto refreshSpr = CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png");
    refreshSpr->setScale(0.8f);

    auto refreshBtn = CCMenuItemSpriteExtra::create(
        refreshSpr,
        this,
        menu_selector(CopyPlusPopup::resetButtons)
    );

    refreshMenu->addChild(refreshBtn);
    refreshBtn->setID("refresh-btn"_spr);

    return true;
}

void CopyPlusPopup::onSelect(CCObject* sender) {
    int buttonNumber = sender->getTag();

    if (buttonNumber < 0 || buttonNumber >= TOTAL_CUSTOMIZATIONS)
        return;

    if (lockedArray[buttonNumber])
        return;

    bool enable = !activeIcons[buttonNumber];
    activeIcons[buttonNumber] = enable;

    if (auto btn = typeinfo_cast<CCMenuItemSpriteExtra*>(sender)) {
        if (buttonNumber > 3) {
            auto stringID =
                "gj_" + btn->getID() +
                (buttonNumber == 13 ? "n" : "") +
                "Btn_" + (enable ? "on" : "off") +
                "_001.png";

            auto sprite = CCSprite::createWithSpriteFrameName(stringID.c_str());

            if (sprite)
                btn->setSprite(sprite);
        }
        else {
            auto textTag = ButtonSprite::create(
                btn->getID().c_str(),
                "bigFont.fnt",
                enable ? "GJ_button_02.png" : "GJ_button_04.png"
            );

            textTag->setScale(0.5f);
            btn->setSprite(textTag);
        }
    }
}

void CopyPlusPopup::setIcons(CCObject* sender) {
    int copiedIcons = std::accumulate(
        activeIcons,
        activeIcons + TOTAL_CUSTOMIZATIONS,
        0
    );

    if (copiedIcons == 0) {
        Notification::create(
            "Nothing selected!",
            CCSprite::createWithSpriteFrameName("exMark_001.png")
        )->show();

        return;
    }

    auto gm = GameManager::sharedState();

    if (activeIcons[0]) gm->setPlayerColor(m_score->m_color1);
    if (activeIcons[1]) gm->setPlayerColor2(m_score->m_color2);
    if (activeIcons[2]) gm->setPlayerColor3(m_score->m_color3);
    if (activeIcons[3]) gm->setPlayerGlow(m_score->m_glowEnabled);

    if (activeIcons[4]) gm->setPlayerFrame(m_score->m_playerCube);
    if (activeIcons[5]) gm->setPlayerShip(m_score->m_playerShip);
    if (activeIcons[6]) gm->setPlayerJetpack(m_score->m_playerJetpack);
    if (activeIcons[7]) gm->setPlayerBall(m_score->m_playerBall);
    if (activeIcons[8]) gm->setPlayerBird(m_score->m_playerUfo);
    if (activeIcons[9]) gm->setPlayerDart(m_score->m_playerWave);
    if (activeIcons[10]) gm->setPlayerRobot(m_score->m_playerRobot);
    if (activeIcons[11]) gm->setPlayerSpider(m_score->m_playerSpider);
    if (activeIcons[12]) gm->setPlayerSwing(m_score->m_playerSwing);
    if (activeIcons[13]) gm->setPlayerDeathEffect(m_score->m_playerExplosion);

    if (Mod::get()->getSettingValue<bool>("updateProfile")) {
        GameLevelManager::get()->updateUserScore();
    }

    Notification::create(
        fmt::format(
            "Copied {} Icon{}!",
            copiedIcons,
            copiedIcons == 1 ? "" : "s"
        ),
        CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png")
    )->show();

    this->onClose(sender);
}

void CopyPlusPopup::createInfoPopup(CCObject* sender) {
    auto infoPopup = FLAlertLayer::create(
        "Copy+ Info",
        "This menu allows you to pick and choose which game modes you'd like to copy from the user!\n<cb>You can also hide this button in the mods settings!</c>",
        "Ok"
    );

    infoPopup->show();
    infoPopup->setID("Info-Layer");
}

void CopyPlusPopup::lockObject(int index) {
    if (index < 0 || index >= TOTAL_CUSTOMIZATIONS)
        return;

    auto btn = typeinfo_cast<CCMenuItemSpriteExtra*>(
        buttons->objectAtIndex(index)
    );

    if (!btn)
        return;

    activeIcons[index] = false;
    lockedArray[index] = true;

    auto spr = typeinfo_cast<CCRGBAProtocol*>(btn->getNormalImage());

    if (spr) {
        spr->setCascadeColorEnabled(true);
        spr->setColor(greyScale);
        spr->setOpacity(200);
    }

    auto lockSprite = CCSprite::createWithSpriteFrameName("GJ_lock_001.png");

    if (lockSprite) {
        lockSprite->setScale(btn->getTag() > 3 ? 0.8f : 0.5f);
        btn->addChild(lockSprite);
        lockSprite->setID("lock"_spr);
    }

    btn->setEnabled(false);
}

void CopyPlusPopup::resetButtons(CCObject* sender) {
    for (int i = 0; i < TOTAL_CUSTOMIZATIONS; i++) {
        if (!lockedArray[i] && !activeIcons[i]) {
            if (auto btn = typeinfo_cast<CCMenuItemSpriteExtra*>(
                buttons->objectAtIndex(i)
            )) {
                onSelect(btn);
            }
        }
    }
}
