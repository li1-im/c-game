#include "SceneTitle.h"
#include<string>
#include"Game.h"
#include"SceneMain.h"
SceneTitle::SceneTitle()
{
}

SceneTitle::~SceneTitle()
{
}

void SceneTitle::init()
{
    music= Mix_LoadMUS("assets/music/06_Battle_in_Space_Intro.ogg");
    if(music==nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't load sound: %s", Mix_GetError());
    }
    Mix_PlayMusic(music, -1);
}

void SceneTitle::handleEvent(SDL_Event *event)
{
    if(event->type==SDL_KEYDOWN)
    {
        if(event->key.keysym.sym==SDLK_j)
        {
            game.changescene(new SceneMain());
        }
    }
}

void SceneTitle::update(float deltaTime)
{
    /*auto keyboardState = SDL_GetKeyboardState(NULL);
    if (keyboardState[SDL_SCANCODE_J])
    {
        game.changescene(new SceneMain());
    }*/
    timer+=deltaTime;
    if(timer>=0.8f)
    {      
        timer=0.0f;
    }
}

void SceneTitle::render()
{
    auto content="SDL太空战机";
    game.drawText(content,0.4f,true);
    if(timer<0.4f)
    {
        auto textcontent="按J以开始游戏";
        game.drawText(textcontent,0.8f,false);
    }
}

void SceneTitle::clean()
{
    if(music!=nullptr)
    {
        Mix_HaltMusic();
        Mix_FreeMusic(music);
    }
}
