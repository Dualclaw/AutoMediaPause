#include "RunTracker.hpp"
#include <Geode/loader/Mod.hpp>

using namespace geode::prelude;

void RunTracker::resetRun(float startPercent, bool enableRunLength) {
    m_runStartPercent = startPercent;
    m_runLengthEnabled = enableRunLength;
    m_hasPausedForRunLength = false;
    m_hasPausedAtPosition = false;
    m_hasResumedAtPosition = false;
}

RunTracker::Action RunTracker::update(float currentPercent) {
    int runLength = Mod::get()->getSavedValue<int>("run-length", 30);
    int pauseAt = Mod::get()->getSavedValue<int>("pause-at", 30);
    int resumeAt = Mod::get()->getSavedValue<int>("resume-at", 100);

    // Check resume-at threshold first (skip if we started past it)
    if (!m_hasResumedAtPosition && resumeAt < 100 && static_cast<float>(resumeAt) > m_runStartPercent && currentPercent >= static_cast<float>(resumeAt)) {
        m_hasResumedAtPosition = true;
        if (m_modPausedMedia) {
            return Action::Resume;
        }
    }

    // Check run-length threshold (only in practice/startpos modes)
    float runProgress = currentPercent - m_runStartPercent;
    if (m_runLengthEnabled && !m_hasPausedForRunLength && runLength > 0 && runProgress >= static_cast<float>(runLength)) {
        m_hasPausedForRunLength = true;
        if (!m_modPausedMedia) {
            return Action::Pause;
        }
    }

    // Check pause-at threshold (skip during practice/startpos runs, and if we started past it)
    if (!m_runLengthEnabled && !m_hasPausedAtPosition && pauseAt > 0 && static_cast<float>(pauseAt) > m_runStartPercent && currentPercent >= static_cast<float>(pauseAt)) {
        m_hasPausedAtPosition = true;
        if (!m_modPausedMedia) {
            return Action::Pause;
        }
    }

    return Action::None;
}

void RunTracker::fullReset() {
    m_runStartPercent = 0.f;
    m_runLengthEnabled = false;
    m_hasPausedForRunLength = false;
    m_hasPausedAtPosition = false;
    m_hasResumedAtPosition = false;
    m_modPausedMedia = false;
    m_modResumedForGamePause = false;
}
