#ifndef GAME_LEVEL_H
#define GAME_LEVEL_H

#include "Prop.h"
#include <vector>
#include "Tex.h"
#include "AudioManager.h"

struct GameLevel
{
    struct PropBlueprint
    {
        Vector2 Pos{};
        const propData* Data{&SIGN_PROPDATA};
    };
    std::vector<PropBlueprint> Props{};

    const Texture2D* MapTexture{&Tex::texture_map};
    const Music* BackgroundMusic{&AudioManager::GetMusic(MusicID::Conflict)};
    float MusicVolume{1.f};

    Vector2 PlayerSpawnPos{};
};

#endif