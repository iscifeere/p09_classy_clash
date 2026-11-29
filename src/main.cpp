#include <iostream>
#include "raylib.h"
#include "raymath.h"
#include "Tex.h"
#include "AudioManager.h"
#include "EntityManager.h"
#include "GameEngine.h"
#include "Character.h"
#include "Prop.h"
#include "Enemy.h"
#include "Item.h"
#include "GenericEntity.h"
#include "Knockback.h"
#include <string>
#include <cmath>
#include "Game.h"

const char *prev_dir{ GetWorkingDirectory() };
const char *app_dir{ GetApplicationDirectory() };

// test
// void testFunc(EventID event)
// {
//     size_t eventIndex = static_cast<size_t>(event);
//     std::cout << "event test function, event: " << eventIndex << std::endl;
// }
// void test2Func(EventID event)
// {

// }

int main(void) {

    int windowDimensions[2]{ 768 , 768 }; // width , height
    Tex::winSize[0] = windowDimensions[0];
    Tex::winSize[1] = windowDimensions[1];
    Tex::halfWinSize = Vector2{static_cast<float>(Tex::winSize[0])*0.5f,static_cast<float>(Tex::winSize[1])*0.5f};
    Tex::fullWinSize = Vector2{static_cast<float>(windowDimensions[0]), static_cast<float>(windowDimensions[1])};
    
    InitWindow(windowDimensions[0], windowDimensions[1], "ClassyClash");

    // LOAD ASSETS | change working directory
    ChangeDirectory(app_dir);
    const std::string loadingAssetsDirectory{ GetWorkingDirectory() };

    Tex::loadTexturesArr();     // load every texture into memory
    AudioManager::Init();
    GameEngine engine{};
    engine.Init();
    EntityMng::init(engine.Events);

    // const std::string TEST_NAME{"EventTest"};   // test
    // const std::string TEST_NAME2{"EventTest2"};   // test

    // SET EVENT SUBSCRIBERS
    {
        Subscriber audioMngSub{EventManager::CreateSubscriber(AudioManager::GetName(), AudioManager::PlayEventSound)};
        // Subscriber testSub{EventManager::CreateSubscriber(TEST_NAME, testFunc)};   // test
        // Subscriber testSub2{EventManager::CreateSubscriber(TEST_NAME2, test2Func)};   // test

        engine.Events.SubscribeToEvent(EventID::PlayerWeaponSwap, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::PlayerSwordAttack, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::PlayerShootAttack, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::PlayerShield, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::PlayerMagicShield, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::PlayerTookDamage, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::PlayerKilled, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::HeartCollected, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::CoinCollected, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::GemCollected, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::EnemySpottedPlayer, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::EnemyMeleeAttack, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::EnemyShootAttack, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::EnemyKilled, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::MeleeAttackHit, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::ProjectileHit, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::GamePaused, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::GameResumed, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::CheatActivated, audioMngSub);
        engine.Events.SubscribeToEvent(EventID::ToggleDebugData, audioMngSub);
        // engine.Events.SubscribeToEvent(EventID::CoinCollected, testSub); // test
        // engine.Events.SubscribeToEvent(EventID::EnemyKilled, testSub);  // test
        // engine.Events.SubscribeToEvent(EventID::CoinCollected, testSub2); // test
        // engine.Events.SubscribeToEvent(EventID::EnemyKilled, testSub2);  // test
    }
    
    g_MapPosCorrection = {
        static_cast<float>(Tex::winSize[0])*0.5f - (Tex::texture_knight_idle.width/6)*Tex::MAP_SCALE*0.5f,
        static_cast<float>(Tex::winSize[1])*0.5f - Tex::texture_knight_idle.height*Tex::MAP_SCALE*0.5f
    };

    EntityMng::player.setWorldPos(Vector2Scale(Tex::halfWinSize, 2.f));

    EntityMng::spawnProp(Vector2{1584.f, 1184.f}, &ROCK_PROPDATA);
    EntityMng::spawnProp(Vector2{1184.f, 1584.f}, &LOG_PROPDATA);
    EntityMng::spawnProp(Vector2{2184.f, 1584.f}, &SIGN_PROPDATA);
    EntityMng::spawnProp(Vector2{4049.f, 1757.f}, &SIGN_PROPDATA);
    EntityMng::spawnProp(Vector2{4048.f, 3293.f}, &SIGN_PROPDATA);
    EntityMng::spawnProp(Vector2{3048.f, 2293.f}, &TREE_PROPDATA);

    // finish textures load | change to previous working directory
    ChangeDirectory(prev_dir);
    const std::string finishAssetsDirectory{ GetWorkingDirectory() };

    HideCursor();

    Game game{};

    SetTargetFPS(60);
    
    std::cout << "\nGAME LOOP START\n";
    std::cout << "=====================================================\n" << std::endl;

    while (!WindowShouldClose())
    {
        if(IsKeyPressed(KEY_M))
        {
            GetMasterVolume() > 0.f ? SetMasterVolume(0.f) : SetMasterVolume(1.f);
        }
        
        BeginDrawing();
        ClearBackground(RAYWHITE);

        const float dT{ GetFrameTime() }; // delta time

        game.updateFrame(dT);

        EndDrawing();
    }

    std::cout << "\n=====================================================\n";
    std::cout << "GAME LOOP END\n" << std::endl;

    // DELETE EVENT SUBSCRIBERS
    engine.Events.DesubscribeFromEvent(EventID::PlayerWeaponSwap, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::PlayerSwordAttack, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::PlayerShootAttack, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::PlayerShield, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::PlayerMagicShield, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::PlayerTookDamage, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::PlayerKilled, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::HeartCollected, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::CoinCollected, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::GemCollected, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::EnemySpottedPlayer, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::EnemyMeleeAttack, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::EnemyShootAttack, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::EnemyKilled, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::MeleeAttackHit, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::ProjectileHit, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::GamePaused, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::GameResumed, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::CheatActivated, AudioManager::GetName());
    engine.Events.DesubscribeFromEvent(EventID::ToggleDebugData, AudioManager::GetName());
    // engine.Events.DesubscribeFromEvent(EventID::CoinCollected, TEST_NAME);  // test
    // engine.Events.DesubscribeFromEvent(EventID::CoinCollected, TEST_NAME2);  // test
    // engine.Events.DesubscribeFromEvent(EventID::EnemyKilled, TEST_NAME);    // test
    // engine.Events.DesubscribeFromEvent(EventID::EnemyKilled, TEST_NAME2);    // test

    // UNLOAD ASSETS
    Tex::unloadTexturesArr();
    AudioManager::Shutdown();
    engine.Shutdown();

    CloseWindow();

    // PRINT WORKING DIRECTORIES
    // std::cout << "Original working dir : " << prev_dir << std::endl;
    // std::cout << "Original application dir : "<<  app_dir << std::endl;
    // std::cout << "Working dir while loading assets : " << loadingAssetsDirectory << std::endl;
    // std::cout << "Working dir after loading assets : " << finishAssetsDirectory << std::endl;

    return 0;
}