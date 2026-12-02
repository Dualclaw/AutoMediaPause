#include "SettingsPopup.hpp"

SettingsPopup* SettingsPopup::create() {
    auto ret = new SettingsPopup();
    if (ret->setup()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

static CCMenuItemSpriteExtra* createInfoBtn(CCObject* target, SEL_MenuHandler callback, int tag) {
    auto spr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
    spr->setScale(0.3f);
    auto btn = CCMenuItemSpriteExtra::create(spr, target, callback);
    btn->setTag(tag);
    return btn;
}

bool SettingsPopup::setup() {
    if (!Popup::init(258.f, 284.f)) return false;

    setTitle("Auto Media Pause");

    float centerX = m_mainLayer->getContentSize().width / 2.f;
    float top = m_mainLayer->getContentSize().height;

    float toggleX = 22.f;
    float labelX = 36.f;
    float toggleStartY = top - 38.f;
    float toggleSpacing = 20.f;

    // --- Master Enable toggle ---
    auto enableToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(SettingsPopup::onToggleEnabled), 0.5f
    );
    enableToggle->toggle(Mod::get()->getSavedValue<bool>("mod-enabled", true));
    enableToggle->setPosition(toggleX, toggleStartY);
    m_buttonMenu->addChild(enableToggle);

    auto enableLabel = CCLabelBMFont::create("Enable Mod", "bigFont.fnt");
    enableLabel->setScale(0.35f);
    enableLabel->setAnchorPoint(ccp(0.f, 0.5f));
    enableLabel->setPosition(ccp(labelX, toggleStartY));
    m_buttonMenu->addChild(enableLabel);

    float settingsStartY = toggleStartY - toggleSpacing - 2.f;

    // --- Resume on Pause ---
    auto resumeToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(SettingsPopup::onToggleResumeOnPause), 0.42f
    );
    resumeToggle->toggle(Mod::get()->getSavedValue<bool>("resume-on-pause", true));
    resumeToggle->setPosition(toggleX, settingsStartY);
    m_buttonMenu->addChild(resumeToggle);

    auto resumeLabel = CCLabelBMFont::create("Resume Media on Pause", "bigFont.fnt");
    resumeLabel->setScale(0.27f);
    resumeLabel->setAnchorPoint(ccp(0.f, 0.5f));
    resumeLabel->setPosition(ccp(labelX, settingsStartY));
    m_buttonMenu->addChild(resumeLabel);

    auto resumeInfo = createInfoBtn(this, menu_selector(SettingsPopup::onInfo), 1);
    float rw = resumeLabel->getContentSize().width * resumeLabel->getScale();
    resumeInfo->setPosition(labelX + rw + 4.f, settingsStartY + 5.f);
    m_buttonMenu->addChild(resumeInfo);

    // --- Practice Mode ---
    auto practiceToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(SettingsPopup::onTogglePracticeMode), 0.42f
    );
    practiceToggle->toggle(Mod::get()->getSavedValue<bool>("practice-mode", false));
    practiceToggle->setPosition(toggleX, settingsStartY - toggleSpacing);
    m_buttonMenu->addChild(practiceToggle);

    auto practiceLabel = CCLabelBMFont::create("Pause in Practice Mode", "bigFont.fnt");
    practiceLabel->setScale(0.27f);
    practiceLabel->setAnchorPoint(ccp(0.f, 0.5f));
    practiceLabel->setPosition(ccp(labelX, settingsStartY - toggleSpacing));
    m_buttonMenu->addChild(practiceLabel);

    // --- Start Position ---
    auto startPosToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(SettingsPopup::onToggleStartPosition), 0.42f
    );
    startPosToggle->toggle(Mod::get()->getSavedValue<bool>("start-position", false));
    startPosToggle->setPosition(toggleX, settingsStartY - toggleSpacing * 2.f);
    m_buttonMenu->addChild(startPosToggle);

    auto startPosLabel = CCLabelBMFont::create("Pause on Start Position", "bigFont.fnt");
    startPosLabel->setScale(0.27f);
    startPosLabel->setAnchorPoint(ccp(0.f, 0.5f));
    startPosLabel->setPosition(ccp(labelX, settingsStartY - toggleSpacing * 2.f));
    m_buttonMenu->addChild(startPosLabel);

    // --- Disable When Cheating ---
    auto cheatToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(SettingsPopup::onToggleCheatDisable), 0.42f
    );
    cheatToggle->toggle(Mod::get()->getSavedValue<bool>("disable-when-cheating", true));
    cheatToggle->setPosition(toggleX, settingsStartY - toggleSpacing * 3.f);
    m_buttonMenu->addChild(cheatToggle);

    auto cheatLabel = CCLabelBMFont::create("Disable When Cheating", "bigFont.fnt");
    cheatLabel->setScale(0.27f);
    cheatLabel->setAnchorPoint(ccp(0.f, 0.5f));
    cheatLabel->setPosition(ccp(labelX, settingsStartY - toggleSpacing * 3.f));
    m_buttonMenu->addChild(cheatLabel);

    // --- Replace with Level Song ---
    auto replaceSongToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(SettingsPopup::onToggleReplaceSong), 0.42f
    );
    replaceSongToggle->toggle(Mod::get()->getSavedValue<bool>("replace-with-song", false));
    replaceSongToggle->setPosition(toggleX, settingsStartY - toggleSpacing * 4.f);
    m_buttonMenu->addChild(replaceSongToggle);

    auto replaceSongLabel = CCLabelBMFont::create("Replace with Level Song", "bigFont.fnt");
    replaceSongLabel->setScale(0.27f);
    replaceSongLabel->setAnchorPoint(ccp(0.f, 0.5f));
    replaceSongLabel->setPosition(ccp(labelX, settingsStartY - toggleSpacing * 4.f));
    m_buttonMenu->addChild(replaceSongLabel);

    auto replaceInfo = createInfoBtn(this, menu_selector(SettingsPopup::onInfo), 4);
    float rsw = replaceSongLabel->getContentSize().width * replaceSongLabel->getScale();
    replaceInfo->setPosition(labelX + rsw + 4.f, settingsStartY - toggleSpacing * 4.f + 5.f);
    m_buttonMenu->addChild(replaceInfo);

    // --- Sliders ---
    float sliderStartY = settingsStartY - toggleSpacing * 5.f - 6.f;
    float sliderSpacing = 30.f;
    float sliderScale = 0.48f;

    // Song Volume slider
    m_songVolTitle = CCLabelBMFont::create("Song Volume", "bigFont.fnt");
    m_songVolTitle->setScale(0.24f);
    m_songVolTitle->setPosition(ccp(centerX, sliderStartY));
    m_mainLayer->addChild(m_songVolTitle);

    m_songVolSlider = Slider::create(this, menu_selector(SettingsPopup::onSliderChanged), sliderScale);
    m_songVolSlider->setValue(Mod::get()->getSavedValue<int>("song-volume", 100) / 100.f);
    m_songVolSlider->setPosition(ccp(centerX, sliderStartY - 12.f));
    m_mainLayer->addChild(m_songVolSlider);

    m_songVolLabel = CCLabelBMFont::create("100%", "bigFont.fnt");
    m_songVolLabel->setScale(0.24f);
    m_songVolLabel->setPosition(ccp(centerX + 82.f, sliderStartY - 12.f));
    m_mainLayer->addChild(m_songVolLabel);

    // Run Length slider
    auto runLengthTitle = CCLabelBMFont::create("Run Length", "bigFont.fnt");
    runLengthTitle->setScale(0.27f);
    runLengthTitle->setPosition(ccp(centerX, sliderStartY - sliderSpacing));
    m_mainLayer->addChild(runLengthTitle);

    auto rlInfo = createInfoBtn(this, menu_selector(SettingsPopup::onInfo), 6);
    float rlw = runLengthTitle->getContentSize().width * runLengthTitle->getScale();
    rlInfo->setPosition(centerX + rlw / 2.f + 4.f, sliderStartY - sliderSpacing + 4.f);
    m_buttonMenu->addChild(rlInfo);

    m_runLengthSlider = Slider::create(this, menu_selector(SettingsPopup::onSliderChanged), sliderScale);
    m_runLengthSlider->setValue(Mod::get()->getSavedValue<int>("run-length", 30) / 100.f);
    m_runLengthSlider->setPosition(ccp(centerX, sliderStartY - sliderSpacing - 12.f));
    m_mainLayer->addChild(m_runLengthSlider);

    m_runLengthLabel = CCLabelBMFont::create("30%", "bigFont.fnt");
    m_runLengthLabel->setScale(0.24f);
    m_runLengthLabel->setPosition(ccp(centerX + 82.f, sliderStartY - sliderSpacing - 12.f));
    m_mainLayer->addChild(m_runLengthLabel);

    // Pause At slider
    auto pauseAtTitle = CCLabelBMFont::create("Pause At", "bigFont.fnt");
    pauseAtTitle->setScale(0.27f);
    pauseAtTitle->setPosition(ccp(centerX, sliderStartY - sliderSpacing * 2.f));
    m_mainLayer->addChild(pauseAtTitle);

    m_pauseAtSlider = Slider::create(this, menu_selector(SettingsPopup::onSliderChanged), sliderScale);
    m_pauseAtSlider->setValue(Mod::get()->getSavedValue<int>("pause-at", 30) / 100.f);
    m_pauseAtSlider->setPosition(ccp(centerX, sliderStartY - sliderSpacing * 2.f - 12.f));
    m_mainLayer->addChild(m_pauseAtSlider);

    m_pauseAtLabel = CCLabelBMFont::create("30%", "bigFont.fnt");
    m_pauseAtLabel->setScale(0.24f);
    m_pauseAtLabel->setPosition(ccp(centerX + 82.f, sliderStartY - sliderSpacing * 2.f - 12.f));
    m_mainLayer->addChild(m_pauseAtLabel);

    // Resume At slider
    auto resumeAtTitle = CCLabelBMFont::create("Resume At", "bigFont.fnt");
    resumeAtTitle->setScale(0.27f);
    resumeAtTitle->setPosition(ccp(centerX, sliderStartY - sliderSpacing * 3.f));
    m_mainLayer->addChild(resumeAtTitle);

    auto raInfo = createInfoBtn(this, menu_selector(SettingsPopup::onInfo), 8);
    float raw = resumeAtTitle->getContentSize().width * resumeAtTitle->getScale();
    raInfo->setPosition(centerX + raw / 2.f + 4.f, sliderStartY - sliderSpacing * 3.f + 4.f);
    m_buttonMenu->addChild(raInfo);

    m_resumeAtSlider = Slider::create(this, menu_selector(SettingsPopup::onSliderChanged), sliderScale);
    m_resumeAtSlider->setValue(Mod::get()->getSavedValue<int>("resume-at", 100) / 100.f);
    m_resumeAtSlider->setPosition(ccp(centerX, sliderStartY - sliderSpacing * 3.f - 12.f));
    m_mainLayer->addChild(m_resumeAtSlider);

    m_resumeAtLabel = CCLabelBMFont::create("100%", "bigFont.fnt");
    m_resumeAtLabel->setScale(0.24f);
    m_resumeAtLabel->setPosition(ccp(centerX + 82.f, sliderStartY - sliderSpacing * 3.f - 12.f));
    m_mainLayer->addChild(m_resumeAtLabel);

    updateSliderLabels();
    updateSongVolumeState(Mod::get()->getSavedValue<bool>("replace-with-song", false));

    return true;
}

void SettingsPopup::onToggleEnabled(CCObject* sender) {
    auto toggle = static_cast<CCMenuItemToggler*>(sender);
    Mod::get()->setSavedValue("mod-enabled", !toggle->isToggled());
}

void SettingsPopup::onToggleCheatDisable(CCObject* sender) {
    auto toggle = static_cast<CCMenuItemToggler*>(sender);
    Mod::get()->setSavedValue("disable-when-cheating", !toggle->isToggled());
}

void SettingsPopup::onToggleResumeOnPause(CCObject* sender) {
    auto toggle = static_cast<CCMenuItemToggler*>(sender);
    Mod::get()->setSavedValue("resume-on-pause", !toggle->isToggled());
}

void SettingsPopup::onTogglePracticeMode(CCObject* sender) {
    auto toggle = static_cast<CCMenuItemToggler*>(sender);
    Mod::get()->setSavedValue("practice-mode", !toggle->isToggled());
}

void SettingsPopup::onToggleStartPosition(CCObject* sender) {
    auto toggle = static_cast<CCMenuItemToggler*>(sender);
    Mod::get()->setSavedValue("start-position", !toggle->isToggled());
}

void SettingsPopup::onToggleReplaceSong(CCObject* sender) {
    auto toggle = static_cast<CCMenuItemToggler*>(sender);
    bool enabled = !toggle->isToggled();
    Mod::get()->setSavedValue("replace-with-song", enabled);
    updateSongVolumeState(enabled);
}

void SettingsPopup::onSliderChanged(CCObject* sender) {
    updateSliderLabels();
}

void SettingsPopup::onInfo(CCObject* sender) {
    int tag = static_cast<CCNode*>(sender)->getTag();
    std::string title = "Info";
    std::string msg;
    switch (tag) {
        case 1:
            msg = "When you pause the game, your external media resumes playing. It pauses again when you unpause.";
            break;
        case 4:
            msg = "Mutes the level song while your media plays. When the mod pauses your media, the level song comes back at the Song Volume below.";
            break;
        case 6:
            msg = "Pause your media after running this many percent from your start point (not from 0%). Only triggers with Practice Mode or Start Position enabled.";
            break;
        case 8:
            msg = "Resume media when you reach this exact level percentage, usually set to the end of the level.";
            break;
        default:
            return;
    }
    FLAlertLayer::create(title.c_str(), msg.c_str(), "OK")->show();
}

void SettingsPopup::updateSongVolumeState(bool enabled) {
    GLubyte alpha = enabled ? 255 : 100;
    m_songVolTitle->setOpacity(alpha);
    m_songVolLabel->setOpacity(alpha);
    m_songVolSlider->setVisible(enabled);
    if (!enabled) {
        m_songVolLabel->setString("--");
    } else {
        int vol = static_cast<int>(m_songVolSlider->getValue() * 100.f);
        vol = std::clamp(vol, 0, 100);
        m_songVolLabel->setString(fmt::format("{}%", vol).c_str());
    }
}

void SettingsPopup::updateSliderLabels() {
    int runLength = static_cast<int>(m_runLengthSlider->getValue() * 100.f);
    int pauseAt = static_cast<int>(m_pauseAtSlider->getValue() * 100.f);
    int resumeAt = static_cast<int>(m_resumeAtSlider->getValue() * 100.f);
    int songVol = static_cast<int>(m_songVolSlider->getValue() * 100.f);

    runLength = std::clamp(runLength, 0, 100);
    pauseAt = std::clamp(pauseAt, 0, 100);
    resumeAt = std::clamp(resumeAt, 0, 100);
    songVol = std::clamp(songVol, 0, 100);

    Mod::get()->setSavedValue("run-length", runLength);
    Mod::get()->setSavedValue("pause-at", pauseAt);
    Mod::get()->setSavedValue("resume-at", resumeAt);
    Mod::get()->setSavedValue("song-volume", songVol);

    m_runLengthLabel->setString(fmt::format("{}%", runLength).c_str());
    m_pauseAtLabel->setString(fmt::format("{}%", pauseAt).c_str());
    m_resumeAtLabel->setString(fmt::format("{}%", resumeAt).c_str());

    bool replaceEnabled = Mod::get()->getSavedValue<bool>("replace-with-song", false);
    if (replaceEnabled) {
        m_songVolLabel->setString(fmt::format("{}%", songVol).c_str());
    }
}
