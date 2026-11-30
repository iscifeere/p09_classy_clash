#ifndef LEVELS_H
#define LEVELS_H

#include "GameLevel.h"
#include <array>

inline const size_t g_LEVEL_COUNT{3};
inline std::array<GameLevel, g_LEVEL_COUNT> g_Levels =
{
    GameLevel
    {
        .Props =
        {
            GameLevel::PropBlueprint{Vector2{1584.f, 1184.f}, &ROCK_PROPDATA},
            GameLevel::PropBlueprint{Vector2{1184.f, 1584.f}, &LOG_PROPDATA},
            GameLevel::PropBlueprint{Vector2{2184.f, 1584.f}, &SIGN_PROPDATA},
            GameLevel::PropBlueprint{Vector2{4049.f, 1757.f}, &SIGN_PROPDATA},
            GameLevel::PropBlueprint{Vector2{4048.f, 3293.f}, &SIGN_PROPDATA},
            GameLevel::PropBlueprint{Vector2{3048.f, 2293.f}, &TREE_PROPDATA}
        },
        .MapTexture = &Tex::texture_map,
        .BackgroundMusic = &AudioManager::GetMusic(MusicID::QE2),
        .MusicVolume = 0.65f
    },
    GameLevel
    {
        .MapTexture = &Tex::texture_map_2,
        .BackgroundMusic = &AudioManager::GetMusic(MusicID::Conflict),
        .MusicVolume = 0.6f
    },
    GameLevel
    {
        .BackgroundMusic = &AudioManager::GetMusic(MusicID::Mirage),
        .MusicVolume = 0.9f
    }
};

#endif