#ifndef GAME_LEVEL_H
#define GAME_LEVEL_H

#include "Prop.h"
#include <vector>
#include "Tex.h"
#include "AudioManager.h"
#include "EnemyData.h"

struct GameLevel
{
    struct PropBlueprint
    {
        Vector2 Pos{};
        const propData* Data{&SIGN_PROPDATA};
    };
    struct EnemySpawnRate
    {
        // EnemyType EnemyType{EnemyType::ENEMY_SLIME};
        const enemyData* EnemyData{&SLIME_ENEMYDATA};
        int SpawnRate{100}; // spawn rate percentage, must be between 1 and 100
    };

    std::vector<PropBlueprint> Props{};
    std::vector<EnemySpawnRate> Enemies{};
    Vector2 PlayerSpawnPos{};
    int NumberOfEnemies{20};

    const Texture2D* MapTexture{&Tex::texture_map};
    const Music* BackgroundMusic{&AudioManager::GetMusic(MusicID::Conflict)};
    float MusicVolume{1.f};
};

#endif