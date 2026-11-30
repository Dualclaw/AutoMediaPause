#include "MediaController.hpp"
#include <Geode/Geode.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>

#pragma push_macro("GetCurrentTime")
#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>

#pragma pop_macro("GetCurrentTime")

using namespace winrt;
using namespace winrt::Windows::Media::Control;

static bool s_smtcAvailable = false;
static GlobalSystemMediaTransportControlsSessionManager s_manager = nullptr;

void MediaController::initialize() {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        s_manager = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
        s_smtcAvailable = true;
        geode::log::info("SMTC media controller initialized successfully");
    } catch (const winrt::hresult_error& e) {
        s_smtcAvailable = false;
        geode::log::warn("SMTC unavailable ({}), falling back to VK_MEDIA_PLAY_PAUSE", winrt::to_string(e.message()));
    } catch (...) {
        s_smtcAvailable = false;
        geode::log::warn("SMTC unavailable, falling back to VK_MEDIA_PLAY_PAUSE");
    }
}

bool MediaController::pauseMedia() {
    if (!s_smtcAvailable || !s_manager) {
        toggleMediaFallback();
        return true;
    }

    try {
        auto session = s_manager.GetCurrentSession();
        if (!session) return false;

        auto info = session.GetPlaybackInfo();
        if (info.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing) {
            session.TryPauseAsync().get();
            return true;
        }
    } catch (const winrt::hresult_error& e) {
        geode::log::warn("SMTC pause failed ({}), using fallback", winrt::to_string(e.message()));
        s_smtcAvailable = false;
        toggleMediaFallback();
        return true;
    } catch (...) {
        s_smtcAvailable = false;
        toggleMediaFallback();
        return true;
    }

    return false;
}

bool MediaController::resumeMedia() {
    if (!s_smtcAvailable || !s_manager) {
        toggleMediaFallback();
        return true;
    }

    try {
        auto session = s_manager.GetCurrentSession();
        if (!session) return false;

        auto info = session.GetPlaybackInfo();
        if (info.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Paused) {
            session.TryPlayAsync().get();
            return true;
        }
    } catch (const winrt::hresult_error& e) {
        geode::log::warn("SMTC resume failed ({}), using fallback", winrt::to_string(e.message()));
        s_smtcAvailable = false;
        toggleMediaFallback();
        return true;
    } catch (...) {
        s_smtcAvailable = false;
        toggleMediaFallback();
        return true;
    }

    return false;
}

void MediaController::toggleMediaFallback() {
    keybd_event(VK_MEDIA_PLAY_PAUSE, 0, 0, 0);
    keybd_event(VK_MEDIA_PLAY_PAUSE, 0, KEYEVENTF_KEYUP, 0);
}

#else

void MediaController::initialize() {
    geode::log::warn("MediaController: not supported on this platform");
}

bool MediaController::pauseMedia() { return false; }
bool MediaController::resumeMedia() { return false; }
void MediaController::toggleMediaFallback() {}

#endif
