#include "SnowEngine/scene/scene.h"

class Scene1 : public Scene {

public:

    Scene1();

    void onEnter() override;
    void onExit() override;

    void update(const float deltaTime) override;
    void render() override;

private:


};