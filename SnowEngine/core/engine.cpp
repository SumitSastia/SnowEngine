#include "engine.h"

#include "input.h"
#include "timer.h"

SnowEngine::SnowEngine() {

}

bool SnowEngine::init() {

    window.init();
    window.toggleVsync(true);
    
    renderer.init();
    Input::init();
}

void SnowEngine::update(const float dt) {

    Input::update();
}

void SnowEngine::terminate() {

    window.terminate();
    renderer.terminate();
}