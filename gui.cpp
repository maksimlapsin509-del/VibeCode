namespace {    
// Neon palette.
    cocos2d::ccColor3B const kCyan     = {0, 255, 235};
    cocos2d::ccColor3B const kPink     = {255, 60, 190};
    cocos2d::ccColor3B const kViolet   = {124, 72, 255};
    cocos2d::ccColor3B const kDark     = {22, 18, 42};
    cocos2d::ccColor3B const kOff      = {58, 60, 86};
    cocos2d::ccColor3B const kKnobOff  = {176, 182, 212};
    cocos2d::ccColor3B const kText     = {232, 234, 255};
    cocos2d::ccColor3B const kMuted    = {150, 156, 190};
    cocos2d::ccColor3B const kGold     = {255, 214, 92};
    cocos2d::ccColor3B const kGray     = {140, 144, 170};    
// Feature metadata, indexed by VibeMenu::Feat.    
char const* const kFeatNames[] = {        
"Speedhack",        
"Noclip",        
"Auto Coins",        
"Verify Hack",        
"Auto Retry",        
"Freeze Attempts",        
"Hide Player",        
"RGB Player",        
"Hitboxes",        
"Show FPS",        
"GUI Animations",    
};    
char const* const kFeatDescs[] = {        
"Change game speed",        
"Pass through obstacles",        
"Collect all level coins",        
"Upload without verifying",        
"Restart after death",        
"Stop attempt counter",        
"Make icon invisible",        
"Rainbow icon tint",        
"Show hitbox overlay",        
"FPS counter in level",// ---------------------------------------------------------------------------
// VibeMenu
// ---------------------------------------------------------------------------
VibeMenu* VibeMenu::s_open = nullptr;
VibeMenu::~VibeMenu() {    
if (s_open == this) s_open = nullptr;
}
void VibeMenu::onClose(cocos2d::CCObject* sender) {    
if (s_open == this) s_open = nullptr;
    geode::Popup::onClose(sender);
}
bool VibeMenu::init() {    
if (!geode::Popup::init(460.f, 330.f)) return false;
    m_noElasticity = !vc::animations;
    // Root sits at the center of the popup. Its origin is the center, so every    
// child coordinate below is relative to the middle of the window.
    m_root = cocos2d::CCNode::create();
    m_root->setContentSize({460.f, 330.f});
    m_root->setAnchorPoint({0.f, 0.f});
    m_root->setPosition({230.f, 165.f});
    m_root->setID("vibecode-root"_spr);
    m_mainLayer->addChild(m_root, 2);
    buildHeader();    
buildCheatsPage();    
buildSettingsPage();
    refreshSpeed(false);    
showPage(0, false);    
return true;
}
void VibeMenu::buildHeader() {    
auto ghostPink = cocos2d::CCLabelBMFont::create("VIBECODE", "bigFont.fnt");
    ghostPink->setPosition({-1.8f, 125.9f});
    ghostPink->setScale(0.72f);
    ghostPink->setColor(kPink);
    ghostPink->setOpacity(170);
    m_root->addChild(ghostPink);
    auto ghostCyan = cocos2d::CCLabelBMFont::create("VIBECODE", "bigFont.fnt");    // Left column.
    addToggleRow(m_settingsPage, m_settingsMenu, FEAT_AUTORETRY, -196.f, 34.f, -30.f, 0.36f);
    addToggleRow(m_settingsPage, m_settingsMenu, FEAT_FREEZEATTEMPTS, -196.f, -2.f, -30.f, 0.36f);
    addToggleRow(m_settingsPage, m_settingsMenu, FEAT_HIDEPLAYER, -196.f, -38.f, -30.f, 0.36f);
    addToggleRow(m_settingsPage, m_settingsMenu, FEAT_RGBPLAYER, -196.f, -74.f, -30.f, 0.36f);

    // Right column.
    addToggleRow(m_settingsPage, m_settingsMenu, FEAT_HITBOXES, 10.f, 34.f, 192.f, 0.36f);
    addToggleRow(m_settingsPage, m_settingsMenu, FEAT_SHOWFPS, 10.f, -2.f, 192.f, 0.36f);
    addToggleRow(m_settingsPage, m_settingsMenu, FEAT_ANIMATIONS, 10.f, -38.f, 192.f, 0.36f);

    // Instant Win row (button instead of a toggle).
    auto iwLabel = cocos2d::CCLabelBMFont::create("Instant Win", "bigFont.fnt");
    iwLabel->setAnchorPoint({0.f, 0.5f});
    iwLabel->setScale(0.36f);
    iwLabel->setPosition({10.f, -74.f + 5.f});
    iwLabel->setColor(kText);
    m_settingsPage->addChild(iwLabel);

    auto iwDesc = cocos2d::CCLabelBMFont::create("Skip level instantly", "chatFont.fnt");
    iwDesc->setAnchorPoint({0.f, 0.5f});
    iwDesc->setScale(0.30f);
    iwDesc->setPosition({10.f, -74.f - 8.5f});
    iwDesc->setColor(kMuted);
    m_settingsPage->addChild(iwDesc);

    auto go = ButtonSprite::create("GO", "bigFont.fnt", "GJ_button_01.png", 0.5f);
    auto goItem = cocos2d::CCMenuItemSpriteExtra::create(
        go, this, menu_selector(VibeMenu::onInstantComplete));
    addMenuItem(m_settingsMenu, goItem, {192.f, -74.f});
    m_settingsItems.push_back(goItem);

    // Author / version card.
    auto glow = cocos2d::extension::CCScale9Sprite::create("GJ_square01.png");
    glow->setAnchorPoint({0.5f, 0.5f});
    glow->setContentSize({420.f, 40.f});
    glow->setPosition({0.f, -118.f});
    glow->setColor(kViolet);
    glow->setOpacity(150);
    m_settingsPage->addChild(glow);

    if (vc::animations) {
        glow->runAction(cocos2d::CCRepeatForever::create(cocos2d::CCSequence::create(
            cocos2d::CCFadeTo::create(1.3f, 90),
            cocos2d::CCFadeTo::create(1.3f, 220),
            nullptr)));
    }

    auto inner = cocos2d::extension::CCScale9Sprite::create("GJ_square01.png");
    inner->setAnchorPoint({0.5f, 0.5f});
    inner->setContentSize({414.f, 34.f});
    inner->setPosition({0.f, -118.f});
    inner->setColor(kDark);
    m_settingsPage->addChild(inner, 1);

    auto author = cocos2d::CCLabelBMFont::create("AUTHOR: aapm4n - vibecode", "chatFont.fnt");
    author->setAnchorPoint({0.f, 0.5f});
    author->setScale(0.36f);
    author->setPosition({-194.f, -118.f});
    author->setColor(kText);
    m_settingsPage->addChild(author, 2);

    auto version = cocos2d::CCLabelBMFont::create("VERSION: 14.88", "chatFont.fnt");
    version->setAnchorPoint({1.f, 0.5f});
    version->setScale(0.36f);
    version->setPosition({194.f, -118.f});
    version->setColor(kCyan);
    m_settingsPage->addChild(version, 2);

    if (vc::animations) {
        version->runAction(cocos2d::CCRepeatForever::create(cocos2d::CCSequence::create(
            cocos2d::CCTintTo::create(1.1f, 255, 70, 190),
            cocos2d::CCTintTo::create(1.1f, 0, 255, 235),
            nullptr)));
    }
}

void VibeMenu::showPage(int page, bool animate) {
    if (page == m_page) return;
    m_page = page;
    bool const showCheats = (page == 0);

    if (m_tabCheats) m_tabCheats->setActive(showCheats, animate);
    if (m_tabSettings) m_tabSettings->setActive(!showCheats, animate);

    if (m_indicator) {
        float const targetX = (showCheats ? -92.f : 92.f) - 42.f;
        m_indicator->stopAllActions();
        if (animate) {
            m_indicator->runAction(cocos2d::CCEaseBackOut::create(
                cocos2d::CCMoveTo::create(0.22f, {targetX, 53.f})));
        } else {
            m_indicator->setPosition({targetX, 53.f});
        }
    }

    cocos2d::CCNode* inPage = showCheats ? m_cheatsPage : m_settingsPage;
    cocos2d::CCNode* outPage = showCheats ? m_settingsPage : m_cheatsPage;
    cocos2d::CCMenu* inMenu = showCheats ? m_cheatsMenu : m_settingsMenu;
    cocos2d::CCMenu* outMenu = showCheats ? m_settingsMenu : m_cheatsMenu;
    auto& inItems = showCheats ? m_cheatsItems : m_settingsItems;
    auto& outItems = showCheats ? m_settingsItems : m_cheatsItems;

    if (outMenu) outMenu->setEnabled(false);
    if (outPage) {
        outPage->stopAllActions();
        outPage->setVisible(false);
    }
    for (auto& it : outItems) {
        if (it) it->setEnabled(false);
    }

    if (inMenu) inMenu->setEnabled(true);
    if (inPage) {
        inPage->stopAllActions();
        inPage->setVisible(true);
        for (auto& it : inItems) {
            if (it) it->setEnabled(true);
        }
        if (animate) {
            float const fromX = showCheats ? -26.f : 26.f;
            inPage->setScale(0.92f);
            inPage->setPosition({fromX, 0.f});
            inPage->runAction(cocos2d::CCSpawn::create(
                cocos2d::CCEaseBackOut::create(cocos2d::CCScaleTo::create(0.22f, 1.f)),
                cocos2d::CCEaseSineOut::create(cocos2d::CCMoveTo::create(0.22f, {0.f, 0.f})),
                nullptr));
        } else {
            inPage->setScale(1.f);
            inPage->setPosition({0.f, 0.f});
        }
    }
}

void VibeMenu::refreshSpeed(bool animate) {
    if (!m_speedValue) return;

    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.2fx", static_cast<float>(vc::speed) / 100.f);
    m_speedValue->setString(buf);

    cocos2d::ccColor3B const col = vc::speedHack ? kCyan : kGray;
    m_speedValue->stopAllActions();
    if (animate && vc::animations) {
        m_speedValue->setScale(0.78f);
        m_speedValue->runAction(cocos2d::CCEaseBackOut::create(
            cocos2d::CCScaleTo::create(0.18f, 0.60f)));
        m_speedValue->runAction(cocos2d::CCTintTo::create(0.15f, col.r, col.g, col.b));
    } else {
        m_speedValue->setScale(0.60f);
        m_speedValue->setColor(col);
    }
}

void VibeMenu::onTab(cocos2d::CCObject* sender) {
    auto item = static_cast<cocos2d::CCMenuItem*>(sender);
    if (!item) return;
    int page = item->getTag();
    if (page < 0 || page > 1) return;
    showPage(page, vc::animations);
}

void VibeMenu::onToggle(cocos2d::CCObject* sender) {
    auto item = static_cast<cocos2d::CCMenuItem*>(sender);
    if (!item) return;
    int feat = item->getTag();
    if (feat < 0 || feat >= FEAT_COUNT) return;

    bool* flag = kFeatPtrs[feat];
    if (!flag) return;
    *flag = !*flag;
    vc::saveBool(kFeatKeys[feat], *flag);

    if (auto t = m_toggles[feat]) {
        t->setOn(*flag, vc::animations);
    }
    if (feat == FEAT_SPEEDHACK) {
        refreshSpeed(true);
    }
}

void VibeMenu::onSpeedDelta(cocos2d::CCObject* sender) {
    auto item = static_cast<cocos2d::CCMenuItem*>(sender);
    if (!item) return;
    vc::speed += item->getTag();
    if (vc::speed < 10) vc::speed = 10;
    if (vc::speed > 500) vc::speed = 500;
    vc::saveSpeed();
    refreshSpeed(true);
}

void VibeMenu::onSpeedPreset(cocos2d::CCObject* sender) {
    auto item = static_cast<cocos2d::CCMenuItem*>(sender);
    if (!item) return;
    int value = item->getTag();
    if (value < 10) value = 10;
    if (value > 500) value = 500;
    vc::speed = value;
    vc::saveSpeed();
    refreshSpeed(true);
}

void VibeMenu::onInstantComplete(cocos2d::CCObject* sender) {
    vibecode::instantComplete();
}
