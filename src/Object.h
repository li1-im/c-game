#ifndef Object_H
#define Object_H
#include <SDL.h>

enum class type{
    health,
    time
};
struct Player {
    SDL_Texture* texture =nullptr;
    SDL_FPoint position={0,0};
    int width;
    int height;
    int speed=300;
    int health=3;
    int maxhealth=4;
    Uint32 cooldown=500;
    Uint32 lastTime=0;
    int damage=1;
    int score=0;
};
struct Enemy{
    SDL_Texture* texture =nullptr;
    SDL_FPoint position={0,0};
    int width;
    int height;
    int speed=200;
    int health=2;
    int damage=1;
    Uint32 cooldown=1000;
    Uint32 lastTime=0;
};
struct Bullet{
    SDL_Texture* texture =nullptr;
    SDL_FPoint position={0,0};
    int width;
    int height;
    int speed=400;
};
struct Enemybullet{
    SDL_Texture* texture =nullptr;
    SDL_FPoint direction={0,0};
    SDL_FPoint position={0,0};
    int width;
    int height;
    int speed=300;
};
struct Explosion{
    SDL_Texture* texture =nullptr;
    SDL_FPoint position={0,0};
    int width;
    int height;
    Uint32 starttime;
    Uint32 FPS=10;
    int totalframe;
    int currentframe;
};
struct Item
{
    SDL_Texture* texture =nullptr;
    SDL_FPoint position={0,0};
    SDL_FPoint direction={0,0};
    int width;
    int height;
    int speed=300;
    int bouncecount=3;
    type itemtype=type::health;
};

#endif