#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <vector>

// Animated on/off switch used inside the menu.
class VCToggle : public cocos2d::CCNode {
public:
    static VCToggle* create(bool on);
    void setOn(bool on, bool animate);
    bool isOn() const { return m_on; }

protected:
    bool init(bool on);
    bool m_on = false;
    cocos2d::extension::CCScale9Sprite* m_track = nullptr;
    cocos2d::extension::CCScale9Sprite* m_knob = nullptr;
};

// Tab button (label + background) with tint animation.
class VCTab : public cocos2d::CCNode {
public:
    static VCTab* create(char const* text, float width, float height);
    void setActive(bool active, bool animate);

protected:
    bool init(char const* text, float width, float height);
    bool m_active = false;
    cocos2d::extension::CCScale9Sprite* m_bg = nullptr;
    cocos2d::CCLabelBMFont* m_label = nullptr;
};

// The VibeCode popup menu.
class VibeMenu : public geode::Popup {
public:
    static VibeMenu* s_open;

    ~VibeMenu() override;
    void onClose(cocos2d::CCObject* sender) override;
    bool init();

    static VibeMenu* getOpen() { return s_open; }

protected:
    enum Feat {
        FEAT_SPEEDHACK = 0,
        FEAT_NOCLIP,
        FEAT_AUTOCOINS,
        FEAT_VERIFY,
        FEAT_AUTORETRY,
        FEAT_FREEZEATTEMPTS,
        FEAT_HIDEPLAYER,
        FEAT_RGBPLAYER,
        FEAT_HITBOXES,
        FEAT_SHOWFPS,
        FEAT_ANIMATIONS,
        FEAT_COUNT
    };

    cocos2d::CCNode* m_root = nullptr;
    cocos2d::CCNode* m_cheatsPage = nullptr;
    cocos2d::CCNode* m_settingsPage = nullptr;
    cocos2d::CCMenu* m_cheatsMenu = nullptr;
    cocos2d::CCMenu* m_settingsMenu = nullptr;
    cocos2d::CCLayerColor* m_indicator = nullptr;
    cocos2d::CCLayerColor* m_divider = nullptr;
    cocos2d::CCLabelBMFont* m_speedValue = nullptr;
    VCTab* m_tabCheats = nullptr;
    VCTab* m_tabSettings = nullptr;
    VCToggle* m_toggles[FEAT_COUNT] = {};
    std::vector<geode::Ref<cocos2d::CCMenuItem>> m_cheatsItems;
    std::vector<geode::Ref<cocos2d::CCMenuItem>> m_settingsItems;
    int m_page = -1;

    void buildHeader();
    void buildCheatsPage();
    void buildSettingsPage();
    void addToggleRow(cocos2d::CCNode* page, cocos2d::CCMenu* menu, int feat,
                      float labelX, float rowY, float toggleX, float labelScale);
    void addMenuItem(cocos2d::CCMenu* menu, cocos2d::CCMenuItem* item, cocos2d::CCPoint const& pos);
    void showPage(int page, bool animate);
    void refreshSpeed(bool animate);

    void onTab(cocos2d::CCObject* sender);
    void onToggle(cocos2d::CCObject* sender);
    void onSpeedDelta(cocos2d::CCObject* sender);
    void onSpeedPreset(cocos2d::CCObject* sender);
    void onInstantComplete(cocos2d::CCObject* sender);
};
