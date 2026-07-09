#include "Game.h"
#include "SceneMain.h"
#include"SceneTitle.h"
#include <SDL.h>
#include<SDL_image.h>
#include<SDL_mixer.h>
#include <SDL_ttf.h>



Game::Game()
{
}

// Game类的析构函数
Game::~Game()
{
    // 调用clean函数进行资源清理
    clean();
}


void Game::run()//封装，主程序要独立渲染背景（不仅仅是场景要）
{
    while(isRunning)
    {
        auto frameStart=SDL_GetTicks();
        SDL_Event event;
        handleEvent(&event);
        update(deltaTime);
        render();
        auto frameEnd =SDL_GetTicks();
        auto gap=frameEnd-frameStart;
        if(gap<frameDelay)
        {
            SDL_Delay(frameDelay-gap);
            deltaTime=frameDelay/1000.0f;
        }
        else
        {
            deltaTime=gap/1000.0f;
        }
    }
}

void Game::init()
{

    if(SDL_Init(SDL_INIT_EVERYTHING) != 0){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_Init Error: %s", SDL_GetError());
        isRunning = false;
    }
    win =SDL_CreateWindow("Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,w, h, SDL_WINDOW_SHOWN);
    if(win == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_CreateWindow Error: %s", SDL_GetError());
        isRunning = false;
    }
    if(IMG_Init(IMG_INIT_JPG|IMG_INIT_PNG)!=(IMG_INIT_JPG|IMG_INIT_PNG)){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"IMG_Init Error: %s", SDL_GetError());
        isRunning = false;
    }
    ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED );
    if(ren == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"SDL_CreateRenderer Error: %s", SDL_GetError());
        isRunning = false;
    }
    if(Mix_Init(MIX_INIT_MP3|MIX_INIT_OGG)!= (MIX_INIT_MP3|MIX_INIT_OGG)){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Mix_Init Error: %s", SDL_GetError());
        isRunning = false;
    }
    if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) <0){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Mix_OpenAudio Error: %s", SDL_GetError());
        isRunning = false;
    }
    if(TTF_Init() == -1){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"TTF_Init Error: %s", SDL_GetError());
        isRunning = false;
    }
    Mix_AllocateChannels(32);
    Mix_VolumeMusic(MIX_MAX_VOLUME/3);
    //Mix_Volume(-1, MIX_MAX_VOLUME/8);
    titlefont=TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf",64);
    textfont=TTF_OpenFont("assets/font/VonwaonBitmap-16px.ttf",32);

    if(titlefont == nullptr || textfont == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"TTF_OpenFont Error: %s", SDL_GetError());
        isRunning = false;
    }

    far.tex= IMG_LoadTexture(ren, "assets/image/Stars-B.png");
    far.speed=20;
    if(far.tex == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"IMG_LoadTexture Error: %s", SDL_GetError());
        isRunning = false;
    }
    SDL_QueryTexture(far.tex, NULL, NULL, &far.width, &far.height);


    near.tex= IMG_LoadTexture(ren, "assets/image/Stars-A.png");
    if(near.tex == nullptr){
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"IMG_LoadTexture Error: %s", SDL_GetError());
        isRunning = false;
    }
    SDL_QueryTexture(near.tex, NULL, NULL, &near.width, &near.height);



    CurrentScene= new SceneTitle();
    CurrentScene->init();
}


void Game::clean()
{
    if(near.tex!=nullptr)
    {
        SDL_DestroyTexture(near.tex);
    }
    if(far.tex!=nullptr)
    {
        SDL_DestroyTexture(far.tex);
    }
    if(CurrentScene!=nullptr)
    {
        CurrentScene->clean();
        delete CurrentScene;
    }
    if(titlefont!=nullptr)
    {
        TTF_CloseFont(titlefont);
    }
    if(textfont!=nullptr)
    {
        TTF_CloseFont(textfont);
    }   
    


    TTF_Quit();

    Mix_CloseAudio();
    Mix_Quit();

    IMG_Quit();
    
    SDL_DestroyWindow(win);
    SDL_DestroyRenderer(ren);
    SDL_Quit();
}

void Game::changescene(Scene *scene)
{
    if(CurrentScene!=nullptr)
    {
        CurrentScene->clean();
        delete CurrentScene;
    }
    CurrentScene = scene;
    CurrentScene->init();
}

/*void Game::handleEvent(SDL_Event event)
{
    while(isRunning)
    {
        while(SDL_PollEvent(&event)) {//用if?
            if(event.type == SDL_QUIT) {
                isRunning = false;
            }
            CurrentScene->handleEvent(&event);//为什么要放进来？
        }
    }
}*/
void Game::handleEvent(SDL_Event *event)
{
    while(SDL_PollEvent(event)) {//用if?每帧只能处理事件列表中的一个事件，会卡
        if(event->type == SDL_QUIT) {
            isRunning = false;
        }
        CurrentScene->handleEvent(event);//为什么要放进来？
    }
}


void Game::update(float deltaTime)
{
    near.delta+=near.speed*deltaTime;
    if(near.delta>0)
    {
        near.delta-=near.height;
    }
    far.delta+=far.speed*deltaTime;
    if(far.delta>0)
    {
        far.delta-=far.height;
    }
    CurrentScene->update(deltaTime);

}

void Game::render()
{
    SDL_RenderClear(ren);
    for(int y=static_cast<int>(near.delta);y<h;y+=near.height)
    {
        for(int x=0;x<w;x+=near.width)
        {
            SDL_Rect draw={x,y,near.width,near.height};
            SDL_RenderCopy(ren, near.tex, NULL, &draw);
        }
    }
    for(int y=static_cast<int>(far.delta);y<h;y+=far.height)
    {
        for(int x=0;x<w;x+=far.width)
        {
            SDL_Rect draw={x,y,far.width,far.height};
            SDL_RenderCopy(ren, far.tex, NULL, &draw);
        }
    }
    CurrentScene->render();
    SDL_RenderPresent(ren);
}
void Game::renderword(std::string text, int x,int y,bool isleft)
{
    SDL_Color color={255,255,255,255};
    SDL_Surface *surface=TTF_RenderUTF8_Blended(textfont,text.c_str(),color);
    SDL_Texture *texture=SDL_CreateTextureFromSurface(ren,surface);
    SDL_Rect dr;
    if(isleft)
    {
        dr={x,y,surface->w,surface->h};
    }
    else{
        dr={w-x-surface->w,y,surface->w,surface->h};
    }
    SDL_RenderCopy(ren,texture,NULL,&dr);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}
void Game::insertleaders(int score, std::string name)
{
    leaders.insert({score,name});
    if(leaders.size()>8)
    {
        leaders.erase(--leaders.end());
    }
}
SDL_Point Game::drawText(std::string text, float posY, bool istitle)
{
    SDL_Color color={255,255,255,255};
    SDL_Surface* surface;
    if(istitle)
    {
        surface=TTF_RenderUTF8_Solid(titlefont,text.c_str(),color);
    }
    else{
        surface=TTF_RenderUTF8_Solid(textfont,text.c_str(),color);
    }
    SDL_Texture *texture=SDL_CreateTextureFromSurface(ren,surface);
    int y=static_cast<int>(posY*(h-surface->h));
    SDL_Rect dr={w/2-surface->w/2,y,surface->w,surface->h};
    SDL_RenderCopy(ren,texture,NULL,&dr);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
    return{dr.x+dr.w,y};
}
