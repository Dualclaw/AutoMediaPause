#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

class SettingsPopup : public geode::Popup {
protected:
    bool setup();

    void onToggleEnabled(CCObject* sender);
    void onToggleResumeOnPause(CCObject* sender);
    void onTogglePracticeMode(CCObject* sender);
    void onToggleStartPosition(CCObject* sender);
    void onToggleCheatDisable(CCObject* sender);
    void onToggleReplaceSong(CCObject* sender);
    void onSliderChanged(CCObject* sender);
    void onInfo(CCObject* sender);

    void updateSliderLabels();
    void updateSongVolumeState(bool enabled);

    CCLabelBMFont* m_runLengthLabel = nullptr;
    CCLabelBMFont* m_pauseAtLabel = nullptr;
    CCLabelBMFont* m_resumeAtLabel = nullptr;
    CCLabelBMFont* m_songVolLabel = nullptr;
    CCLabelBMFont* m_songVolTitle = nullptr;

    Slider* m_runLengthSlider = nullptr;
    Slider* m_pauseAtSlider = nullptr;
    Slider* m_resumeAtSlider = nullptr;
    Slider* m_songVolSlider = nullptr;

public:
    static SettingsPopup* create();
};
