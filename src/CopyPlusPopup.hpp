#pragma once

#include <Geode/Geode.hpp>
#include <string>

using namespace geode::prelude;

#define TOTAL_CUSTOMIZATIONS 14

class CopyPlusPopup final : public Popup {
public:
    static CopyPlusPopup* create(GJUserScore* const& userDat);

protected:
    bool activeIcons[TOTAL_CUSTOMIZATIONS] = {};
    bool lockedArray[TOTAL_CUSTOMIZATIONS] = {};

    CCArray* buttons = nullptr;

    const GJUserScore* m_score = nullptr;

    ~CopyPlusPopup();

    bool init(GJUserScore* const& userDat);

    CCMenuItemSpriteExtra* createFormatted(const char* imageName);
    CCMenuItemSpriteExtra* createTextButton(const char* buttonName);

    void lockObject(int index);

    void onSelect(CCObject* sender);
    void setIcons(CCObject* sender);
    void createInfoPopup(CCObject* sender);
    void resetButtons(CCObject* sender);
};
