#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

#include "MediaController.hpp"
#include "RunTracker.hpp"
#include "SettingsPopup.hpp"

using namespace geode::prelude;

static RunTracker g_runTracker;
static bool g_isPlatformer = false;
static bool g_inLevel = false;
static bool g_songMuted = false;

static bool isModEnabled() {
    return Mod::get()->getSavedValue<bool>("mod-enabled", true);
}

static bool isDisabledByCheating() {
    if (!Mod::get()->getSavedValue<bool>("disable-when-cheating", true)) return false;
    auto pl = PlayLayer::get();
    if (!pl || !pl->m_statusLabel) return false;
    if (!pl->m_statusLabel->isVisible()) return false;
    auto color = pl->m_statusLabel->getColor();
    bool isCheating = (color.r > color.g + 30);
    return isCheating;
}

static void muteGameSong() {
    if (g_songMuted) return;
    FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(0.f);
    g_songMuted = true;
}

static void unmuteGameSong() {
    if (!g_songMuted) return;
    float vol = Mod::get()->getSavedValue<int>("song-volume", 100) / 100.f;
    FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(vol);
    g_songMuted = false;
}

static void restoreOriginalVolume() {
    if (!g_songMuted) return;
    auto gm = GameManager::sharedState();
    FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(gm->m_bgVolume);
    g_songMuted = false;
}

static void onMediaPaused() {
    if (Mod::get()->getSavedValue<bool>("replace-with-song", false)) {
        unmuteGameSong();
    }
}

static void onMediaResumed() {
    if (Mod::get()->getSavedValue<bool>("replace-with-song", false)) {
        muteGameSong();
    }
}

// --- PlayLayer Hooks ---

class $modify(AutoMediaPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        g_isPlatformer = m_isPlatformer;
        g_inLevel = true;
        g_songMuted = false;
        g_runTracker.fullReset();

        if (!isModEnabled()) return true;

        if (!g_isPlatformer && Mod::get()->getSavedValue<bool>("replace-with-song", false)) {
            muteGameSong();
        }

        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();

        if (g_isPlatformer) return;
        if (!isModEnabled()) return;
        if (isDisabledByCheating()) return;

        if (g_runTracker.m_modPausedMedia) {
            MediaController::resumeMedia();
            onMediaResumed();
            g_runTracker.m_modPausedMedia = false;
        }
        g_runTracker.m_modResumedForGamePause = false;

        bool practiceEnabled = Mod::get()->getSavedValue<bool>("practice-mode", false);
        bool startPosEnabled = Mod::get()->getSavedValue<bool>("start-position", false);

        bool inPractice = m_isPracticeMode && practiceEnabled;
        bool atStartPos = m_startPosObject && startPosEnabled;
        bool useRunLength = inPractice || atStartPos;

        float startPercent = (m_startPosObject || m_isPracticeMode) ? this->getCurrentPercent() : 0.f;
        g_runTracker.resetRun(startPercent, useRunLength);
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (g_isPlatformer) return;
        if (!g_inLevel) return;
        if (!isModEnabled()) return;
        if (isDisabledByCheating()) return;

        float currentPercent = this->getCurrentPercent();
        auto action = g_runTracker.update(currentPercent);

        if (action == RunTracker::Action::Pause) {
            if (MediaController::pauseMedia()) {
                onMediaPaused();
                g_runTracker.m_modPausedMedia = true;
            }
        } else if (action == RunTracker::Action::Resume) {
            if (MediaController::resumeMedia()) {
                onMediaResumed();
                g_runTracker.m_modPausedMedia = false;
            }
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* obj) {
        PlayLayer::destroyPlayer(player, obj);

        if (g_isPlatformer) return;
        if (m_isPracticeMode) return;

        if (g_runTracker.m_modPausedMedia) {
            MediaController::resumeMedia();
            onMediaResumed();
            g_runTracker.m_modPausedMedia = false;
        }
        g_runTracker.m_modResumedForGamePause = false;
    }

    void pauseGame(bool fromBackground) {
        PlayLayer::pauseGame(fromBackground);

        if (g_isPlatformer) return;

        bool resumeOnPause = Mod::get()->getSavedValue<bool>("resume-on-pause", true);
        if (resumeOnPause && g_runTracker.m_modPausedMedia) {
            MediaController::resumeMedia();
            onMediaResumed();
            g_runTracker.m_modResumedForGamePause = true;
        }
    }

    void resume() {
        PlayLayer::resume();

        if (g_isPlatformer) return;

        if (g_runTracker.m_modResumedForGamePause) {
            MediaController::pauseMedia();
            onMediaPaused();
            g_runTracker.m_modResumedForGamePause = false;
        }
    }

    void levelComplete() {
        PlayLayer::levelComplete();

        if (g_isPlatformer) return;

        if (g_runTracker.m_modPausedMedia) {
            MediaController::resumeMedia();
            onMediaResumed();
            g_runTracker.m_modPausedMedia = false;
        }
    }

    void onQuit() {
        if (g_runTracker.m_modPausedMedia) {
            MediaController::resumeMedia();
        }
        restoreOriginalVolume();
        g_runTracker.fullReset();
        g_inLevel = false;

        PlayLayer::onQuit();
    }

    void checkpointActivated(CheckpointGameObject* checkpoint) {
        PlayLayer::checkpointActivated(checkpoint);

        if (g_isPlatformer) return;

        bool practiceEnabled = Mod::get()->getSavedValue<bool>("practice-mode", false);
        if (practiceEnabled && m_isPracticeMode) {
            float currentPercent = this->getCurrentPercent();
            g_runTracker.resetRun(currentPercent, true);
        }
    }
};

// --- PauseLayer Hook ---

class $modify(AutoMediaPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto sprite = CCSprite::create("button.png"_spr);
        if (sprite) {
            sprite->setScale(28.5f / sprite->getContentSize().width);
        } else {
            sprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
            sprite->setScale(0.43f);
        }

        auto btn = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(AutoMediaPauseLayer::onSettingsBtn)
        );
        btn->setID("auto-media-pause-button"_spr);

        auto ws = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition(ccp(0.f, 0.f));
        btn->setPosition(ccp(130.f, ws.height - 38.f));
        menu->addChild(btn);
        this->addChild(menu, 100);
    }

    void onSettingsBtn(CCObject*) {
        auto popup = SettingsPopup::create();
        if (popup) popup->show();
    }
};

// --- Initialization ---

$on_mod(Loaded) {
    MediaController::initialize();
    log::info("Auto Media Pause loaded");
}
