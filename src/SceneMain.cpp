#include "SceneMain.h"
#include <SDL.h>
#include "SDL_image.h"
#include "Game.h"
#include"Object.h"
#include<iostream>
#include<string>
#include"SceneTitle.h"
#include"SceneEnd.h"


SceneMain::SceneMain()
{
}

SceneMain::~SceneMain()
{
}

void SceneMain::init()
{
    bgm=Mix_LoadMUS("assets/music/03_Racing_Through_Asteroids_Loop.ogg");
    if(bgm==nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't load sound: %s", Mix_GetError());
    }
    
    Mix_PlayMusic(bgm, -1);
    for(int i=0;i<30;i++)
    {
        Mix_Volume(i, MIX_MAX_VOLUME/8);
    }
    //Mix_Volume(0,MIX_MAX_VOLUME/16);
    sounds["playershoot"]=Mix_LoadWAV("assets/sound/laser_shoot4.wav");
    //Mix_VolumeChunk(sounds["playershoot"], 128*8);
    sounds["enemyshoot"]=Mix_LoadWAV("assets/sound/xs_laser.wav");
    //Mix_VolumeChunk(sounds["enemyshoot"], MIX_MAX_VOLUME/8);
    sounds["plex"]=Mix_LoadWAV("assets/sound/explosion1.wav");
    Mix_VolumeChunk(sounds["plex"], MIX_MAX_VOLUME/3);
    sounds["enemyexplosion"]=Mix_LoadWAV("assets/sound/explosion3.wav");
    Mix_Volume(30,MIX_MAX_VOLUME/4);
    //Mix_VolumeChunk(sounds["enemyexplosion"], MIX_MAX_VOLUME/8);
    sounds["hit"]=Mix_LoadWAV("assets/sound/eff11.wav");
    //Mix_VolumeChunk(sounds["hit"], MIX_MAX_VOLUME/8);
    sounds["getitem"]=Mix_LoadWAV("assets/sound/eff5.wav");
    std::random_device rd;
    gen =std::mt19937(rd());
    dis = std::uniform_real_distribution<float>(0.0f, 1.0f);
    healthui=IMG_LoadTexture(game.getren(), "assets/image/Health UI Black.png");
    player.texture=IMG_LoadTexture(game.getren(), "assets/image/SpaceShip.png");
    if(player.texture==nullptr)
    {
        
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't load texture: %s", IMG_GetError());
    }
    SDL_QueryTexture(player.texture, NULL, NULL, &player.width,&player.height);
    player.width/=4;
    player.height/=4;
    player.position.x=(game.getScreenWidth()-player.width)/2;
    player.position.y=(game.getScreenHeight()-player.height);


    copybullet.texture=IMG_LoadTexture(game.getren(), "assets/image/laser-1.png");
    if(copybullet.texture==nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't load texture: %s", IMG_GetError());
    }
    SDL_QueryTexture(copybullet.texture, NULL, NULL, &copybullet.width,&copybullet.height);
    copybullet.width/=4;
    copybullet.height/=4;

    copyenemy.texture=IMG_LoadTexture(game.getren(), "assets/image/insect-2.png");
    if(copyenemy.texture==nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't load texture: %s", IMG_GetError());
    }
    SDL_QueryTexture(copyenemy.texture, NULL, NULL, &copyenemy.width,&copyenemy.height);
    copyenemy.width/=4;
    copyenemy.height/=4;

    copyenemybullet.texture=IMG_LoadTexture(game.getren(), "assets/image/bullet-2.png");
    if(copyenemybullet.texture==nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't load texture: %s", IMG_GetError());
    }
    SDL_QueryTexture(copyenemybullet.texture, NULL, NULL, &copyenemybullet.width,&copyenemybullet.height);
    /*copyenemybullet.width;
    copyenemybullet.height;*/
    scorefont=TTF_OpenFont("assets/font/VonwaonBitmap-12px.ttf", 24);
    if(scorefont==nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Couldn't load font: %s", TTF_GetError());
    }
    
    copyexplosion.texture=IMG_LoadTexture(game.getren(), "assets/effect/explosion.png");
    SDL_QueryTexture(copyexplosion.texture, NULL, NULL, &copyexplosion.width,&copyexplosion.height);
    copyexplosion.totalframe=copyexplosion.width/copyexplosion.height;
    copyexplosion.width=copyexplosion.height;

    copyhealthitem.texture=IMG_LoadTexture(game.getren(), "assets/image/bonus_life.png");
    SDL_QueryTexture(copyhealthitem.texture, NULL, NULL, &copyhealthitem.width,&copyhealthitem.height);
    copyhealthitem.width/=4;
    copyhealthitem.height/=4;
    

}

void SceneMain::handleEvent(SDL_Event *event)
{
    if(event->type==SDL_KEYDOWN)
    {
        if(event->key.keysym.sym==SDLK_ESCAPE)
        {
            game.changescene(new SceneTitle());
        }
    }   
}

void SceneMain::update(float deltaTime)
{
    keyboardcontrol(deltaTime);
    updatebullets(deltaTime);
    createenemies();
    updateenemies(deltaTime);
    updateenemybullets(deltaTime);
    updateplayer();
    updateitems(deltaTime);
    updateexplosions();
    change(deltaTime,3.0);
    
}

void SceneMain::render()
{
    renderbullet();
    if(!dead)
    {
        SDL_Rect district = {static_cast<int>(player.position.x), static_cast<int>(player.position.y),player.width ,player.height};
        SDL_RenderCopy(game.getren(), player.texture, NULL, &district);
    }
    renderenemybullet();
    renderenemy();
    renderitem();
    renderexplosion();
    renderhealthui();
}

void SceneMain::clean()
{ 
    if(player.texture!=nullptr)
    {
        SDL_DestroyTexture(player.texture);
    }
    if(copybullet.texture!=nullptr)
    {
        SDL_DestroyTexture(copybullet.texture);
    }
    if(copyenemy.texture!=nullptr)
    {
        SDL_DestroyTexture(copyenemy.texture);
    }
    if(copyenemybullet.texture!=nullptr)
    {
        SDL_DestroyTexture(copyenemybullet.texture);
    }
    if(copyexplosion.texture!=nullptr)
    {
        SDL_DestroyTexture(copyexplosion.texture);
    }
    if(copyhealthitem.texture!=nullptr)
    {
        SDL_DestroyTexture(copyhealthitem.texture);
    }
    if(bgm!=nullptr)
    {
        Mix_HaltMusic();
        Mix_FreeMusic(bgm);
    }
    if(healthui!=nullptr)
    {
        SDL_DestroyTexture(healthui);
    }
    if(scorefont!=nullptr)
    {
        TTF_CloseFont(scorefont);
    }
    
    for(auto &onebullet:bullets)
    {      
        if(onebullet!=nullptr)
        {
            delete onebullet;
        }
        //SDL_Log("delete");
    }
    bullets.clear();
    for(auto &oneenemy :enemies)
    {
        if(oneenemy!=nullptr)
        {
            delete oneenemy;
        }
    }
    enemies.clear();
    for(auto &oneenemybullet:enemybullets)
    {
        if(oneenemybullet!=nullptr)
        {
            delete oneenemybullet;
        }
    }
    enemybullets.clear();
    for(auto &oneexplosion:explosions)
    {
        if(oneexplosion!=nullptr)
        {
            delete oneexplosion;
        }
    }
    explosions.clear();
    for(auto &oneitem:items)
    {
        if(oneitem!=nullptr)
        {
            delete oneitem;
        }
    }
    items.clear();
    for(auto sound:sounds)
    {
        if(sound.second!=nullptr)
        {
            Mix_FreeChunk(sound.second);
        }
    }
    sounds.clear();
        
}

void SceneMain::keyboardcontrol(float deltaTime)
{
    if(dead)
    {
        return;
    }
    auto keyboardState = SDL_GetKeyboardState(NULL);
    /*if(keyboardState[SDL_SCANCODE_ESCAPE])
    {
        game.changescene(new SceneTitle);
        dead=true;
        return;
    }这样在之后会访问空指针，因为scenemain已经被删除了*/
    if (keyboardState[SDL_SCANCODE_W])
    {
        if(player.position.y<=0)
        {
            player.position.y-=0;
        }
        else{
            player.position.y -= deltaTime*player.speed;
        }
    }
    if (keyboardState[SDL_SCANCODE_S])
    {
        if(player.position.y>=game.getScreenHeight()-player.height)
        {
            player.position.y+=0;
        }
        else
        {
            player.position.y += player.speed*deltaTime;
        }
    }
    if (keyboardState[SDL_SCANCODE_A])
    {
        if(player.position.x<=0)
        {
            player.position.x-=0;
        }
        else{
            player.position.x -= player.speed*deltaTime;
        }
    }
    if (keyboardState[SDL_SCANCODE_D])
    {
        if(player.position.x>=game.getScreenWidth()-player.width)
        {
            player.position.x+=0;
        }
        else{
            player.position.x += player.speed*deltaTime;
        }
    }
    if(keyboardState[SDL_SCANCODE_J])
    {
        auto currentTime=SDL_GetTicks();
        if((currentTime-player.lastTime)>=player.cooldown)
        {
        playershoot();
        player.lastTime=currentTime;
        }
    }
}

void SceneMain::playershoot()
{
    auto bullet=new Bullet(copybullet);
    bullet->texture=copybullet.texture;//注意bullet是指针而copybullet不是指针。
    bullet->position.x=player.position.x+player.width/2-copybullet.width/2;
    bullet->position.y=player.position.y;
    bullets.push_back(bullet);
    Mix_PlayChannel(-1,sounds["playershoot"],0);

}

void SceneMain::updateplayer()
{
    if(dead)
    {
        return;
    }   
    /*if(player.health==0)
    {
        auto cu=SDL_GetTicks();
        auto explosion=new Explosion(copyexplosion);
        explosion->position.x=player.position.x+player.width/2-explosion->width/2;
        explosion->position.y=player.position.y+player.height/2-explosion->height/2;
        explosion->starttime=cu;
        explosions.push_back(explosion);
        
    }尾焰效果*/
    if(player.health<=0)
    {
        dead=true;
        auto cu=SDL_GetTicks();
        auto explosion=new Explosion(copyexplosion);
        explosion->position.x=player.position.x+player.width/2-explosion->width/2;
        explosion->position.y=player.position.y+player.height/2-explosion->height/2;
        explosion->starttime=cu;
        explosions.push_back(explosion);
        game.set_score(player.score);
        Mix_PlayChannel(31,sounds["plex"],0);
    }

    else
    {
        SDL_Rect pl={static_cast<int>(player.position.x),static_cast<int>(player.position.y),
                player.width,player.height};
        for(auto oneenemy:enemies)
        {
            SDL_Rect en={static_cast<int>(oneenemy->position.x),static_cast<int>(oneenemy->position.y),
                oneenemy->width,oneenemy->height};
            if(SDL_HasIntersection(&pl,&en))
            {
                player.health-=oneenemy->damage;
                oneenemy->health=0;
                //enemykill(oneenemy);这样会产生悬空指针，删除了oneenemy指针指向的数据，但是在列表中该指针仍然存在。
                //可直接对oneenemy的health赋值0，交给下面的迭代器处理。erase函数会删除列表中的指针
            }
        }
    }
}

void SceneMain::createenemies()
{
    if(dis(gen)>1/200.0f)
    {
        return;
    }
    auto enemy=new Enemy(copyenemy);
    enemy->texture=copyenemy.texture;
    enemy->position.x=dis(gen)*(game.getScreenWidth()-enemy->width);
    enemy->position.y=-enemy->height;
    enemies.push_back(enemy);
}

void SceneMain::enemyshoot(Enemy *oneenemy)
{
    auto enemybullet=new Enemybullet(copyenemybullet);
    enemybullet->texture=copyenemybullet.texture;
    enemybullet->position.x=oneenemy->position.x+oneenemy->width/2-copyenemybullet.width/2;
    enemybullet->position.y=oneenemy->position.y+oneenemy->height/2-copyenemybullet.height/2;
    enemybullet->direction=getdirection(oneenemy);
    enemybullets.push_back(enemybullet);
    Mix_PlayChannel(-1,sounds["enemyshoot"],0);
}

SDL_FPoint SceneMain::getdirection(Enemy *oneenemy)
{
    float x=-(oneenemy->position.x+oneenemy->width/2-player.position.x-player.width/2);
    float y=-(oneenemy->position.y+oneenemy->height/2-player.position.y-player.height/2);
    float length=sqrt(x*x+y*y);
    x/=length;
    y/=length;
    return {x,y};
}
void SceneMain::updateitems(float deltaTime)
{
    SDL_Rect bu={static_cast<int>(player.position.x),static_cast<int>(player.position.y),
                player.width,player.height};
    for(auto it=items.begin();it!=items.end();)
    {
        auto oneitem=*it;
        oneitem->position.x+=oneitem->direction.x*oneitem->speed*deltaTime;
        oneitem->position.y+=oneitem->direction.y*oneitem->speed*deltaTime;
        if(oneitem->bouncecount>0)
        {
            if(oneitem->position.y>game.getScreenHeight()-oneitem->height)
            {
                oneitem->direction.y=-oneitem->direction.y;
                oneitem->bouncecount-=1;
            }
            if(oneitem->position.y<0)
            {
                oneitem->direction.y=-oneitem->direction.y;
                oneitem->bouncecount-=1;
            }
            if(oneitem->position.x>game.getScreenWidth()-oneitem->width)
            {
                oneitem->direction.x=-oneitem->direction.x;
                oneitem->bouncecount-=1;
            }
            if(oneitem->position.x<0)
            {
                oneitem->direction.x=-oneitem->direction.x;
                oneitem->bouncecount-=1;
            }
        }
        if(oneitem->position.y>=game.getScreenHeight()||oneitem->position.y<=-oneitem->height||
            oneitem->position.x>=game.getScreenWidth()||oneitem->position.x<=-oneitem->width)
        {
            delete oneitem;
            it=items.erase(it);
        }
        else 
        {
            SDL_Rect en={static_cast<int>(oneitem->position.x),static_cast<int>(oneitem->position.y),
                oneitem->width,oneitem->height};
            if(SDL_HasIntersection(&bu,&en)&&dead==false)
            {
                getitem(oneitem);
                delete oneitem;
                it=items.erase(it);

            }
            
            else{
                ++it;
            }
        }
        
    }

}
void SceneMain::getitem(Item *oneitem)
{
    if(oneitem->itemtype==type::health)
    {
        player.health+=1;
        player.score+=5;
        // 只有此时要对血量进行判定
        if(player.health>player.maxhealth)
        {
            player.health=player.maxhealth;
        }
    }
    Mix_PlayChannel(-1,sounds["getitem"],0);

}

void SceneMain::updateexplosions()
{
    auto current=SDL_GetTicks();
    for(auto it=explosions.begin();it!=explosions.end();)
    {
        auto oneexplosion=*it;
        oneexplosion->currentframe=(current-oneexplosion->starttime)*oneexplosion->FPS/1000;
        ///printf("now %d\n",oneexplosion->currentframe);//这时候会输出十个0,十个1...因为总帧数100,动画帧数10。
        if(oneexplosion->currentframe>=oneexplosion->totalframe)//注意是>=
        {
            delete oneexplosion;
            it=explosions.erase(it);
        }
        else{
            ++it;
        }
    }
}



void SceneMain::updateenemybullets(float deltaTime)
{
    for(auto it=enemybullets.begin();it!=enemybullets.end();)
    {
        auto oneenemybullet=*it;
        oneenemybullet->position.x+=oneenemybullet->direction.x*oneenemybullet->speed*deltaTime;
        oneenemybullet->position.y+=oneenemybullet->direction.y*oneenemybullet->speed*deltaTime;
        if(oneenemybullet->position.y>=game.getScreenHeight()||oneenemybullet->position.y<=-oneenemybullet->height||
            oneenemybullet->position.x>=game.getScreenWidth()||oneenemybullet->position.x<=-oneenemybullet->width)
            {
                delete oneenemybullet;
                it=enemybullets.erase(it);
            
            }
        else{
            SDL_Rect bu={static_cast<int>(player.position.x),static_cast<int>(player.position.y),
                player.width,player.height};
            SDL_Rect en={static_cast<int>(oneenemybullet->position.x),static_cast<int>(oneenemybullet->position.y),
                oneenemybullet->width,oneenemybullet->height};
            if(SDL_HasIntersection(&bu,&en)&&dead==false)
            {
                player.health-=copyenemy.damage;
                delete oneenemybullet;
                it=enemybullets.erase(it);
                Mix_PlayChannel(-1,sounds["hit"],0);
                if(player.score>0)
                {
                    player.score--;
                }
            }
            else{
                ++it;
            }
        }
    }
        
}


void SceneMain::updatebullets(float deltaTime)
{
    for(auto it = bullets.begin(); it != bullets.end();)
    {
        auto onebullet =*it;
        onebullet->position.y-=onebullet->speed*deltaTime;
        if(onebullet->position.y<=-(copybullet.height))
        {
            delete onebullet;
            it=bullets.erase(it);//删除后自动指向下一个物体
            //SDL_Log("delete bullet");
        }
        else
        {
            bool test =false;
            SDL_Rect bu={static_cast<int>(onebullet->position.x),static_cast<int>(onebullet->position.y),
                onebullet->width,onebullet->height};
            for(auto oneenemy:enemies)
            {
                SDL_Rect en={static_cast<int>(oneenemy->position.x),static_cast<int>(oneenemy->position.y),
                    oneenemy->width,oneenemy->height};
                if(SDL_HasIntersection(&bu,&en))
                {
                    oneenemy->health-=player.damage;
                    delete onebullet;
                    it=bullets.erase(it);
                    test=true;
                    Mix_PlayChannel(-1,sounds["hit"],0);
                    break;
                }
            }
            if(!test)
            {
                ++it;
            }
        }
    }
}
void SceneMain::updateenemies(float deltaTime)
{
    auto currentTime=SDL_GetTicks();
    for(auto it=enemies.begin();it!=enemies.end();)
    {
        auto oneenemy=*it;
        oneenemy->position.y+=oneenemy->speed* deltaTime;
        if(oneenemy->position.y>=game.getScreenHeight())
        {
            delete oneenemy;
            it=enemies.erase(it);
            //SDL_Log("delete enemy");
        }
        else
        {
            /*SDL_Rect pl={static_cast<int>(player.position.x),static_cast<int>(player.position.y),
                player.width,player.height};
            SDL_Rect en={static_cast<int>(oneenemy->position.x),static_cast<int>(oneenemy->position.y),
                oneenemy->width,oneenemy->height};
            if(SDL_HasIntersection(&pl,&en) && dead==false)
            {
                player.health-=oneenemy->damage;
                enemykill(oneenemy);
                it=enemies.erase(it);
            }放updateplayer里*/
            if(currentTime-oneenemy->lastTime>=oneenemy->cooldown && dead==false)
            {
                enemyshoot(oneenemy);
                oneenemy->lastTime=currentTime;
    
            }
            if(oneenemy->health<=0)
            {
                enemykill(oneenemy);
                it=enemies.erase(it);
            }
            else{
                ++it;
            }
        }
    }
}


void SceneMain::renderexplosion()
{
    for(auto oneexplosion:explosions)
    {
        SDL_Rect ex={(oneexplosion->currentframe*copyexplosion.width),0,copyexplosion.width,copyexplosion.height};
        SDL_Rect dr={static_cast<int>(oneexplosion->position.x),static_cast<int>(oneexplosion->position.y),
        oneexplosion->width,oneexplosion->height};
        SDL_RenderCopy(game.getren(), oneexplosion->texture, &ex, &dr);
    }
}

void SceneMain::renderitem()
{
    for(auto oneitem:items)
    {
        SDL_Rect district = {static_cast<int>(oneitem->position.x), static_cast<int>(oneitem->position.y),oneitem->width ,oneitem->height};
        SDL_RenderCopy(game.getren(), oneitem->texture, NULL, &district);
    }
}

void SceneMain::renderbullet()
{
    for(auto onebullet:bullets)
    {
        SDL_Rect district = {static_cast<int>(onebullet->position.x), static_cast<int>(onebullet->position.y),onebullet->width ,onebullet->height};
        SDL_RenderCopy(game.getren(), onebullet->texture, NULL, &district);
    }
}

void SceneMain::renderenemy()
{
    for(auto oneenemy:enemies)
    {
        SDL_Rect district = {static_cast<int>(oneenemy->position.x), static_cast<int>(oneenemy->position.y),oneenemy->width ,oneenemy->height};
        SDL_RenderCopy(game.getren(), oneenemy->texture, NULL, &district);
    } 
}
void SceneMain::renderenemybullet()
{
    for(auto oneenemybullet:enemybullets)
    {
        SDL_Rect district ={static_cast<int>(oneenemybullet->position.x),
            static_cast<int>(oneenemybullet->position.y),
            oneenemybullet->width,
            oneenemybullet->height};
            auto angle=atan2(oneenemybullet->direction.y,oneenemybullet->direction.x)*180/M_PI-90;
        SDL_RenderCopyEx(game.getren(), oneenemybullet->texture, NULL, &district,angle,NULL,SDL_FLIP_NONE);
        
    }
}

void SceneMain::enemykill(Enemy *oneenemy)
{
    auto cu=SDL_GetTicks();
    auto explosion=new Explosion(copyexplosion);
    explosion->position.x=oneenemy->position.x+oneenemy->width/2-copyexplosion.width/2;
    explosion->position.y=oneenemy->position.y+oneenemy->height/2-copyexplosion.height/2;
    explosion->starttime=cu;
    explosions.push_back(explosion);
    Mix_PlayChannel(30,sounds["enemyexplosion"],0);
    player.score+=10;
    if(dis(gen)<0.5f)
    {
        auto onehealthitem=new Item(copyhealthitem);
        onehealthitem->position.x=oneenemy->position.x+oneenemy->width/2-copyhealthitem.width/2;
        onehealthitem->position.y=oneenemy->position.y+oneenemy->height/2-copyhealthitem.height/2;
        float angle=dis(gen)*2*M_PI;
        onehealthitem->direction.x=cos(angle);
        onehealthitem->direction.y=sin(angle);
        items.push_back(onehealthitem);
    }
    delete oneenemy;
}

void SceneMain::renderhealthui()
{
    int x =20;
    int y =20;
    int size=30;
    int offset=40;
    SDL_SetTextureColorMod(healthui,100,100,100);
    for(int i=0,tmp=x;i<player.maxhealth;i++)
    {
        SDL_Rect dr={tmp,y,size,size};
        SDL_RenderCopy(game.getren(),healthui,NULL,&dr);
        tmp+=offset;
    }
    SDL_SetTextureColorMod(healthui,255,255,255);
    for(int i=0;i<player.health;i++)
    {
        SDL_Rect dr={x+i*offset,y,size,size};
        SDL_RenderCopy(game.getren(),healthui,NULL,&dr);
    
    }

    auto content="Score:"+std::to_string(player.score);
    SDL_Color color={255,255,255,255};
    SDL_Surface *surface=TTF_RenderUTF8_Blended(scorefont,content.c_str(),color);
    SDL_Texture *texture=SDL_CreateTextureFromSurface(game.getren(),surface);
    SDL_Rect dr={game.getScreenWidth()-surface->w-10,10,surface->w,surface->h};
    SDL_RenderCopy(game.getren(),texture,NULL,&dr);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);


}

void SceneMain::change(float deltaTime, float delay)
{
    if(dead){
    timer+=deltaTime;
    if(timer>delay)
    {
        game.changescene(new SceneEnd());
    }
}  
}