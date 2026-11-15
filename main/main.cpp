#include "SnowEngine/core/engine.h"
#include "SnowEngine/scene/sceneManager.h"
#include "SnowEngine/renderer/text.h"
#include "SnowEngine/resources/color.h"

#include "scene/scene1.h"

#define TESTING true

int main() {

    SnowEngine engine;
    engine.init();

    float lastTime  = 0.0f;
    float deltaTime = 0.0f;

    Window&   window   = engine.getWindow();
    Renderer& renderer = engine.getRenderer();

    SceneManager sceneManager {};

    sceneManager.setScene(
        new Scene1()
    );

    while (engine.isRunning()) {

        // Time
        const float currentTime = static_cast<float>(glfwGetTime());

        deltaTime = currentTime - lastTime;
        lastTime  = currentTime;

        // Inputs & Update
        engine.update(deltaTime);
        sceneManager.update(deltaTime);

        // Render
        renderer.startFrame();
        sceneManager.render();

        TextManager::renderText(
            renderer,
            "SNOWENGINE",
            "Lato-Bold",
            colors::WHITE,
            glm::vec2(10.0f, 680.0f), 
            0.3f
        );

        renderer.endFrame(window.getWindow());

        if (TESTING) engine.stop();
    }

    sceneManager.destroy();
    TextManager::terminate();
    engine.terminate();

    std::cout << "Exited Successfully!\n";

    return 0;
}