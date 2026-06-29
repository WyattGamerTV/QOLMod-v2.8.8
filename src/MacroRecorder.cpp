#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <vector>

using namespace geode::prelude;

struct MacroAction {
    size_t frame;
    bool push;
    int player; 
};

std::vector<MacroAction> recordedMacro;
bool isRecording = true; // Set to true for initial testing to auto-record your runs
bool isPlaying = false;
size_t currentFrame = 0;

class $modify(MyPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        currentFrame++;

        // Basic frame matching loop for playback testing
        if (isPlaying && !recordedMacro.empty()) {
            // Playback mapping will match currentFrame here
        }
    }

    void pushButton(PlayerButton btn, bool isPlayer2) {
        PlayLayer::pushButton(btn, isPlayer2);
        if (isRecording) {
            recordedMacro.push_back({currentFrame, true, isPlayer2 ? 2 : 1});
            FLAlertLayer::create("Macro Engine", "Frame Click Recorded!", "OK")->show();
        }
    }

    void releaseButton(PlayerButton btn, bool isPlayer2) {
        PlayLayer::releaseButton(btn, isPlayer2);
        if (isRecording) {
            recordedMacro.push_back({currentFrame, false, isPlayer2 ? 2 : 1});
        }
    }
};
