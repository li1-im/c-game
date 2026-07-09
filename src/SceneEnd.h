#ifndef Scene_End_H
#define Scene_End_H
#include "Scene.h"
#include<string>

class SceneEnd : public Scene{
public:
    SceneEnd();
    ~SceneEnd();
    void init() override;
    void handleEvent(SDL_Event *event) override;
    void update(float deltaTime) override;
    void render() override;
    void clean() override;
    void renderphrase1();
    void renderphrase2();
    void UTF8remove(std::string &text);
private:
    bool ischange=false;
    std::string name="";
    float timer=0.0f;
};
#endif