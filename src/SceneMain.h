#ifndef Scene_Main_H
#define Scene_Main_H
#include<SDL.h>
#include "Scene.h"
#include "Object.h"
#include<list>
#include<random>
#include<map>
#include<SDL_mixer.h>
#include<SDL_ttf.h>
class SceneMain : public Scene{
public:
    SceneMain();
    ~SceneMain();
    void init() override;
    void handleEvent(SDL_Event *event) override;
    void update(float deltaTime) override;
    void render() override;
    void clean() override;
    void keyboardcontrol(float deltaTime);
    void playershoot();
    void updateplayer();
    void updatebullets(float deltaTime);
    void renderbullet();
    void createenemies();
    void updateenemies(float deltaTime);
    void renderenemy();
    void enemyshoot(Enemy *oneenemy);
    SDL_FPoint getdirection(Enemy *oneenemy);
    void updateenemybullets(float deltaTime);
    void renderenemybullet();
    void enemykill(Enemy *oneenemy);
    void updateexplosions();
    void renderexplosion();
    void updateitems(float deltaTime);
    void renderitem();
    void getitem(Item *oneitem);
    void renderhealthui();
    void change(float deltaTime,float delay);
private:
    std::mt19937 gen;
    std::uniform_real_distribution<float>dis;
    Player player;
    std::list<Bullet*>bullets;
    Bullet copybullet;
    Enemy copyenemy;
    std::list<Enemy*>enemies;
    Enemybullet copyenemybullet;
    std::list<Enemybullet*>enemybullets;
    bool dead=false;
    Explosion copyexplosion;
    std::list<Explosion*>explosions;
    Item copyhealthitem;
    std::list<Item*>items;
    Mix_Music *bgm;
    std::map<std::string,Mix_Chunk*>sounds;
    SDL_Texture *healthui;
    TTF_Font *scorefont;
    float timer=0.0f;
};
#endif