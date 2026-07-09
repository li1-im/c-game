#include "SceneEnd.h"
#include "Game.h"
#include<string>
#include"SceneTitle.h"
#include"SceneMain.h"

SceneEnd::SceneEnd()
{
}

SceneEnd::~SceneEnd()
{
}

void SceneEnd::init()
{
    if(!SDL_IsTextInputActive())
    {
        SDL_StartTextInput();
    }
    if(!SDL_IsTextInputActive())
    {
        SDL_Log("SDL_StartTextInput Failed: %s",SDL_GetError());
    }
}

void SceneEnd::handleEvent(SDL_Event *event)
{
    if(!ischange)
    {
        if(event->type==SDL_TEXTINPUT)
        {
            name+=event->text.text;
        }
        if(event->type==SDL_KEYDOWN)//只有在SDL_KEYDOWN事件中才调用key
        {
            if(event->key.keysym.sym==SDLK_BACKSPACE)
            {
                if(name!="")
                {
                    UTF8remove(name);
                }
            }
            if(event->key.keysym.sym==SDLK_RETURN)
            {
                ischange=true;
                SDL_StopTextInput();
                if(name=="")
                {
                    name="无名";
                }
                game.insertleaders(game.get_score(),name);
                
            }
        }
    }
    else
    {
        if(event->type==SDL_KEYDOWN)
        {
            if(event->key.keysym.sym==SDLK_j)
            {
                game.changescene(new SceneMain());
            }
    }
}
}
void SceneEnd::update(float deltaTime)
{
    timer+=deltaTime;
    if(timer>1.0f)
    {
        timer=0.0f;
    }
}

void SceneEnd::render()
{
    if(!ischange)
    {
        renderphrase1();
    }
    else
    {
        renderphrase2();
}
}

void SceneEnd::clean()
{
}

void SceneEnd::renderphrase1()
{
    int score=game.get_score();
    auto text1="你的分数是"+std::to_string(score);
    auto text2="Game Over";
    auto text3="输入名字后按ENTER键继续";
    game.drawText(text1,0.2f,false);
    game.drawText(text2,0.4f,true);
    game.drawText(text3,0.7f,false);
    if(name!="")
    {
        SDL_Point pos=game.drawText(name,0.9f,false);
        if(timer<0.5f)
        game.renderword("_",pos.x,pos.y,true);
    }
    else if(timer<0.5f){
        game.drawText("_",0.9f,false);
    }
    
}

void SceneEnd::renderphrase2()
{
    game.drawText("得分榜",0.1f,true);
    int y=static_cast<int>(0.2*game.getScreenHeight());
    int i=1;
    for(auto item:game.getleaders())
    {
        std::string name1=std::to_string(i)+". "+item.second;
        int score=item.first;
        game.renderword(name1,30,y,true);
        game.renderword(std::to_string(score),30,y,false);
        y+=50;
        i++;
    }
    game.drawText("按J重新开始游戏",0.8f,false);
}

void SceneEnd::UTF8remove(std::string &text)//引用变量text，
{
    if((text.back() & 0b10000000)==0b10000000)
    {
        text.pop_back();
        while((text.back()& 0b11000000)!=0b11000000)
        {
            text.pop_back();
        }   

    }
    text.pop_back();
}

