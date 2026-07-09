#ifndef Scene_Title_H
#define Scene_Title_H
#include "Scene.h"
#include<SDL_mixer.h>
class SceneTitle : public Scene{
public:
    SceneTitle();
    ~SceneTitle();
    void init() override;
    void handleEvent(SDL_Event *event) override;
    void update(float deltaTime) override;
    void render() override;
    void clean() override;
private:
    Mix_Music* music;
    float timer=0.0f;
};
#endif