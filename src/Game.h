//#pragma execution_character_set("utf-8")

#ifndef Game_H
#define Game_H
#include"Scene.h"
#include<SDL.h>
#include<SDL_mixer.h>
#include<SDL_ttf.h>
#include<string>
#include<map>
struct background
{
    SDL_Texture *tex;
    int width;
    int height;
    float delta;
    int speed=30;
};
class Game
{
public:
    static Game& getInstance(){
        static Game instance;
        return instance;
    }
    ~Game();
    void run();
    void init();
    void clean();
    void changescene(Scene *scene);
    void handleEvent(SDL_Event *event);
    void update(float deltaTime) ;
    void render();
    SDL_Point drawText(std::string text, float posY, bool font);
    SDL_Window *getwin() {return win;}; // 返回窗口对象的指针
    SDL_Renderer *getren() {return ren;};
    int getScreenWidth() {return w;};
    int getScreenHeight() {return h;};
    bool getisRunning() {return isRunning;};
    bool isRunning = true;
    int get_score(){return finalscore;};
    void set_score(int score){finalscore=score;};
    void renderword(std::string text,int x,int y,bool isleft);
    std::multimap<int,std::string,std::greater<int>> &getleaders(){return leaders;};//用引用，节省内存。普通的return返回的是拷贝
    void insertleaders(int score,std::string name);
private:
    Game();
// 禁止使用拷贝构造函数
// 通过将拷贝构造函数声明为delete，明确禁止了该类的拷贝操作
// 这是一种防止对象被意外拷贝的方式，通常用于类中包含指针或资源管理的情况
    Game(const Game&)=delete;
// 删除拷贝赋值运算符，防止对象被拷贝赋值
// 使用delete关键字明确禁用此操作
// 这是一种防止对象被意外拷贝的手段，通常用于实现单例模式或当对象包含不可复制资源时
    std::multimap<int,std::string,std::greater<int>>leaders; //排行榜
    Game& operator=(const Game&)=delete;
    Scene *CurrentScene= nullptr;
    TTF_Font* titlefont;
    TTF_Font* textfont;
    SDL_Window *win =nullptr;
    SDL_Renderer *ren=nullptr;
    int w =600;
    int h =800;
    int FPS=100;
    Uint32 frameDelay = 1000/FPS;
    float deltaTime;
    background near;
    background far;
    int finalscore;
};
#endif