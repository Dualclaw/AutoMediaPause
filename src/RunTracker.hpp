#pragma once

class RunTracker {
public:
    enum class Action {
        None,
        Pause,
        Resume
    };

    void resetRun(float startPercent, bool enableRunLength);
    Action update(float currentPercent);
    void fullReset();

    bool m_modPausedMedia = false;
    bool m_modResumedForGamePause = false;

private:
    float m_runStartPercent = 0.f;
    bool m_runLengthEnabled = false;
    bool m_hasPausedForRunLength = false;
    bool m_hasPausedAtPosition = false;
    bool m_hasResumedAtPosition = false;
};
