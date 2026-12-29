#include "vibecode.hpp"
#include "gui.hpp"
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/GameLevelManager.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <Geode/ui/Notification.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
using namespace geode::prelude;
// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------
$on_mod(Loaded) {
    vc::load();
}
namespace vibecode {    
void toggleMenu() {        
if (VibeMenu::getOpen()) {
            vibecode::closeMenu();            
return;        
}        
auto menu = new VibeMenu();        
if (menu->init()) {
            VibeMenu::s_open = menu;
            menu->autorelease();
            menu->show();        
} else {
            menu->release();        
}    
}
    void closeMenu() {        
if (auto menu = VibeMenu::getOpen()) {
            menu->onClose(nullptr);        
}    void onOpenMenu(CCObject*) {
        vibecode::toggleMenu();
    }

    void addObject(GameObject* object) {
        PlayLayer::addObject(object);
        if (!object) return;

        auto type = object->m_objectType;
        if (type == GameObjectType::SecretCoin || type == GameObjectType::UserCoin) {
            auto coin = static_cast<EffectGameObject*>(object);
            auto& coins = m_fields->coins;
            bool exists = false;
            for (auto const& c : coins) {
                if (c.data() == coin) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                coins.push_back(coin);
            }
        }
    }

    void pickupCoins() {
        auto sorted = m_fields->coins;
        std::sort(sorted.begin(), sorted.end(), [](auto const& a, auto const& b) {
            return a->getPositionX() < b->getPositionX();
        });

        size_t taken = 0;
        for (auto const& ref : sorted) {
            if (taken >= 3) break;
            auto coin = ref.data();
            if (!coin || !coin->isVisible()) continue;
            this->destroyObject(coin);
            this->pickupItem(coin);
            ++taken;
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (vc::noclip && object != m_anticheatSpike) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
        if (vc::autoRetry && player && player->m_isDead) {
            this->scheduleOnce(schedule_selector(VCPlayLayer::onAutoRetry), 0.35f);
        }
    }

    void onAutoRetry(float) {
        if (!vc::autoRetry) return;
        this->resetLevel();
    }

    void resetLevel() {
        this->unschedule(schedule_selector(VCPlayLayer::onAutoRetry));
        PlayLayer::resetLevel();
        m_fields->coinsPicked = false;
        m_fields->hideApplied = false;
    }

    void updateAttempts() {
        if (vc::freezeAttempts) return;
        PlayLayer::updateAttempts();
    }

    bool shouldDrawDebugHitboxes() {
        return vc::hitboxes || PlayLayer::shouldDrawDebugHitboxes();
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        // Auto Coins: once per attempt, collect up to three visible coins.
        if (vc::autoCoins && !m_fields->coinsPicked) {
            m_fields->coinsPicked = true;
            this->pickupCoins();
        }

        // Hide Player.
        if (m_player1 && vc::hidePlayer != m_fields->hideApplied) {
            m_fields->hideApplied = vc::hidePlayer;
            m_player1->setVisible(!vc::hidePlayer);
            if (m_player2) m_player2->setVisible(!vc::hidePlayer);
        }

        // RGB Player.
        if (m_player1) {
            if (vc::rgbPlayer) {
                if (!m_fields->rgbApplied) {
                    m_fields->rgbApplied = true;
                    m_fields->rgbOriginal = m_player1->getColor();
                }
                m_fields->rgbTime += dt * 3.f;
                float r = 127.f + 127.f * std::sin(m_fields->rgbTime);
                float g = 127.f + 127.f * std::sin(m_fields->rgbTime + 2.094f);
                float b = 127.f + 127.f * std::sin(m_fields->rgbTime + 4.188f);
                m_player1->setColor({
                    static_cast<GLubyte>(std::clamp(r, 0.f, 255.f)),
                    static_cast<GLubyte>(std::clamp(g, 0.f, 255.f)),
                    static_cast<GLubyte>(std::clamp(b, 0.f, 255.f)),
                });
            } else if (m_fields->rgbApplied) {
                m_fields->rgbApplied = false;
                m_player1->setColor(m_fields->rgbOriginal);
            }
        }

        // Hitboxes overlay.
        if (vc::hitboxes) {
            if (!m_isDebugDrawEnabled) {
                m_isDebugDrawEnabled = true;
                m_fields->debugDrawByMod = true;
            }
            if (m_debugDrawNode) {
                this->updateDebugDraw();
                m_debugDrawNode->setVisible(true);
            }
        } else if (m_fields->debugDrawByMod) {
            m_fields->debugDrawByMod = false;
            m_isDebugDrawEnabled = false;
            if (m_debugDrawNode) {
                m_debugDrawNode->setVisible(false);
            }
        }

        // FPS counter.
        if (auto fps = static_cast<cocos2d::CCLabelBMFont*>(
                this->getChildByID("vibecode-fps-label"_spr))) {
            fps->setVisible(vc::showFps);
            if (vc::showFps) {
                float realDt = dt;
                if (vc::speedHack && vc::speed > 0) {
                    realDt = dt * 100.f / static_cast<float>(vc::speed);
                }
                m_fields->fpsTimer += realDt;
                ++m_fields->fpsFrames;
                if (m_fields->fpsTimer >= 0.5f) {
                    int value = static_cast<int>(std::lround(
                        static_cast<float>(m_fields->fpsFrames) / m_fields->fpsTimer));
                    std::string text = std::to_string(value) + " FPS";
                    fps->setString(text.c_str());
                    m_fields->fpsTimer = 0.f;
                    m_fields->fpsFrames = 0;
                }
            } else {
                m_fields->fpsTimer = 0.f;
                m_fields->fpsFrames = 0;
            }
        }
    }
};
