#include "Game.h"
#include "Tex.h"
#include "EntityManager.h"
#include "Levels.h"

#define TITLE_SCREEN 0
#define GAME_PLAY 1
#define GAME_OVER 2
#define VICTORY_SCREEN 3
#define CHALLENGE_SCREEN 4

#define DEV_BUILD

#define CAN_RUN_UPGRADE 0
#define CAN_SHIELD_UPGRADE 1
#define CAN_SHOOT_UPGRADE 2
#define CAN_OVERHEAL_UPGRADE 3
#define CAN_AUTOSHOOT_UPGRADE 4
#define CAN_MOVE_WHILE_SHIELD_UPGRADE 5

void Game::updateFrame(float deltaTime)
{
    // if(IsKeyPressed(KEY_SPACE)) changeScreen();

    switch (gameState)
    {
    case TITLE_SCREEN:
        titleScreen();
        break;

    case CHALLENGE_SCREEN:
        challengeScreen();
        break;

    case GAME_PLAY:
        gameplayScreen(deltaTime);
        break;

    case GAME_OVER:
        gameOverScreen();
        break;

    case VICTORY_SCREEN:
        victoryScreen();
        break;
    
    default:
        break;
    }
}

void Game::titleScreen()
{
    ClearBackground(SKYBLUE);

    if(IsKeyPressed(KEY_ENTER))
    {
        gameState = CHALLENGE_SCREEN;
        m_currentGameLevel = 1;
    }

    DrawText("Classy Clash", static_cast<float>(Tex::winSize[0])*0.33f, static_cast<float>(Tex::winSize[1])*0.33f, 50, WHITE);
    DrawText("(press Enter)", Tex::halfWinSize.x-70.f, Tex::halfWinSize.y+110.f, 30, YELLOW);
}

void Game::challengeScreen()
{
    ClearBackground(BLACK);

    DrawText(TextFormat("LEVEL %i",m_currentGameLevel), static_cast<float>(Tex::winSize[0])*0.33f, static_cast<float>(Tex::winSize[1])*0.25f, 50, WHITE);
    DrawText("Challenge: Kill 7 enemies", static_cast<float>(Tex::winSize[0])*0.15f, static_cast<float>(Tex::winSize[1])*0.45f, 50, RED);
    DrawText("(press Enter)", static_cast<float>(Tex::winSize[0])*0.33f, static_cast<float>(Tex::winSize[1])*0.7f, 30, YELLOW);
    
    if(IsKeyPressed(KEY_ENTER))
    {
        gameState = GAME_PLAY;

        // RESET ALL ENTITIES
        EntityMng::player.resetState();
        EntityMng::clearEntityPools();
        EntityMng::clearPropPool();
        EntityMng::spawnRandomEnemies();

        // LOAD LEVEL DATA
        m_CurrentLevelData = g_Levels[m_currentGameLevel-1];
        for(const auto& prop : m_CurrentLevelData.Props)
        {
            EntityMng::spawnProp(prop.Pos, prop.Data);
        }
        EntityMng::player.setWorldPos(m_CurrentLevelData.PlayerSpawnPos);

        g_PauseGame = false;
        SetMusicVolume(*m_CurrentLevelData.BackgroundMusic, m_CurrentLevelData.MusicVolume);
        PlayMusicStream(*m_CurrentLevelData.BackgroundMusic);
    }
}

void Game::gameplayScreen(float deltaTime)
{
    UpdateMusicStream(*m_CurrentLevelData.BackgroundMusic);

    ClearBackground(PURPLE);

    const int FPS{GetFPS()};

    // cursor
    Vector2 cursorPosition{GetMousePosition()};
    Color cursorColor{DARKBLUE};

    // GAME LOGIC BEGINS ==========================

    if(IsKeyPressed(KEY_P))
    {
        g_PauseGame = !g_PauseGame;
        if(g_PauseGame)
        {
            PauseMusicStream(*m_CurrentLevelData.BackgroundMusic);
            if(IsSoundPlaying(AudioManager::GetSound(SoundID::Menu_Close))) StopSound(AudioManager::GetSound(SoundID::Menu_Close));
            EntityMng::Events->DispatchEvent(EventID::GamePaused);
        }
        else
        {
            ResumeMusicStream(*m_CurrentLevelData.BackgroundMusic);
            if(IsSoundPlaying(AudioManager::GetSound(SoundID::Menu_Open))) StopSound(AudioManager::GetSound(SoundID::Menu_Open));
            EntityMng::Events->DispatchEvent(EventID::GameResumed);
        }
    }

    // ENTITIES TICK ========================
    if(!g_PauseGame)
    {
        EntityMng::tickEntities(deltaTime);
        EntityMng::checkCollisions();
    }

    if(IsKeyPressed(KEY_N)) EntityMng::logEntityArrayStatus();

    // update map position
    Vector2 mapPos = Vector2Scale(Vector2Subtract(EntityMng::player.getWorldPos(), g_MapPosCorrection), -1.f);
    // draw the map
    DrawTextureEx(*m_CurrentLevelData.MapTexture, mapPos, 0.0, Tex::MAP_SCALE, WHITE);

    // game over if dead
    if(!EntityMng::player.getAlive())
    {
        gameState = GAME_OVER;  // go to game over screen
        StopMusicStream(*m_CurrentLevelData.BackgroundMusic);
        gameOverScreen();
        return;
    }
    else if(EntityMng::player.getWinCondition())
    {
        StopMusicStream(*m_CurrentLevelData.BackgroundMusic);
        m_currentGameLevel++;

        if(m_currentGameLevel > g_LEVEL_COUNT)
        {
            gameState = VICTORY_SCREEN;
            victoryScreen();
        }
        else
        {
            gameState = CHALLENGE_SCREEN;
            challengeScreen();
        }

        return;
    }

    // ENTITIES RENDER =====================
    EntityMng::renderEntities();
    
    // draw player stats
    EntityMng::player.showStats();
    EntityMng::showPlayerScore();

    #ifdef DEV_BUILD
    if(IsKeyPressed(KEY_Z))
    {
        g_ShowDebugData = !g_ShowDebugData;
        EntityMng::Events->DispatchEvent(EventID::ToggleDebugData);
    }
    #endif
    
    // draw debug data
    if(g_ShowDebugData)
    {
        EntityMng::showEntitiesDebugData();

        DrawText(TextFormat("frameTime(ms): %01.02f",deltaTime*1000), 200.f, 125.f, 30, WHITE);
        DrawText(TextFormat("FPS: %02i",FPS), 200.f, 155.f, 30, WHITE);

        // draw map borders
        {
            Vector2 windowOriginWorPos = EntityMng::player.getWindowOriginWorPos();
            Vector2 knightHalfSize{EntityMng::player.getWidth()*0.5f, EntityMng::player.getHeight()*0.5f};
            Vector2 mapScaledSize{ Tex::texture_map.width * Tex::MAP_SCALE, Tex::texture_map.height * Tex::MAP_SCALE };

            // bound points absolute position (world pos)
            Vector2 topLeftBoundWorPos = Vector2Subtract(Tex::fullWinSize, knightHalfSize);
            Vector2 topRightBoundWorPos
            {
                (mapScaledSize.x - Tex::fullWinSize.x) - knightHalfSize.x,
                Tex::fullWinSize.y - knightHalfSize.y
            };
            Vector2 bottomLeftBoundWorPos
            {
                Tex::fullWinSize.x - knightHalfSize.x,
                (mapScaledSize.y - Tex::fullWinSize.y) - knightHalfSize.y
            };
            Vector2 bottomRightBoundWorPos
            {
                (mapScaledSize.x - Tex::fullWinSize.x) - knightHalfSize.x,
                (mapScaledSize.y - Tex::fullWinSize.y) - knightHalfSize.y
            };
            
            // bound points relative position (screen pos)
            Vector2 topLeftBoundScreenPos = Vector2Subtract(topLeftBoundWorPos, windowOriginWorPos);
            Vector2 topRightBoundScreenPos = Vector2Subtract(topRightBoundWorPos, windowOriginWorPos);
            Vector2 bottomLeftBoundScreenPos = Vector2Subtract(bottomLeftBoundWorPos, windowOriginWorPos);
            Vector2 bottomRightBoundScreenPos = Vector2Subtract(bottomRightBoundWorPos, windowOriginWorPos);

            // top horizontal
            DrawLine(topLeftBoundScreenPos.x, topLeftBoundScreenPos.y, topRightBoundScreenPos.x, topRightBoundScreenPos.y, YELLOW);
            // bottom horizontal
            DrawLine(bottomLeftBoundScreenPos.x, bottomLeftBoundScreenPos.y, bottomRightBoundScreenPos.x, bottomRightBoundScreenPos.y, YELLOW);
            // left vertical
            DrawLine(topLeftBoundScreenPos.x, topLeftBoundScreenPos.y, bottomLeftBoundScreenPos.x, bottomLeftBoundScreenPos.y, YELLOW);
            // right vertical
            DrawLine(topRightBoundScreenPos.x, topRightBoundScreenPos.y, bottomRightBoundScreenPos.x, bottomRightBoundScreenPos.y, YELLOW);
        }

        // create items
        if(IsKeyPressed(KEY_E)) EntityMng::spawnItem(Vector2Add(EntityMng::player.getWindowOriginWorPos(), cursorPosition), &COIN_ITEMDATA);

        // create enemies
        if(IsKeyPressed(KEY_R)) EntityMng::spawnEnemy(Vector2Add(EntityMng::player.getWindowOriginWorPos(), cursorPosition), &MADKNIGHT_ENEMYDATA);
        if(IsKeyPressed(KEY_T)) EntityMng::spawnEnemy(Vector2Add(EntityMng::player.getWindowOriginWorPos(), cursorPosition), &SLIME_ENEMYDATA);
        if(IsKeyPressed(KEY_Y)) EntityMng::spawnEnemy(Vector2Add(EntityMng::player.getWindowOriginWorPos(), cursorPosition), &RED_ENEMYDATA);
        if(IsKeyPressed(KEY_U)) EntityMng::spawnEnemy(Vector2Add(EntityMng::player.getWindowOriginWorPos(), cursorPosition), &GOBLIN_ENEMYDATA);

        // delete items
        if(IsKeyPressed(KEY_Q)) EntityMng::killItem();

        // delete enemies
        if(IsKeyPressed(KEY_F)) EntityMng::killEnemy();

        // get all player upgrades
        if(IsKeyPressed(KEY_ZERO)) EntityMng::player.cheatGetAllUpgrades();
        
        // get one upgrade
        if(IsKeyPressed(KEY_ONE)) EntityMng::player.cheatGetUpgrade(CAN_RUN_UPGRADE);
        if(IsKeyPressed(KEY_TWO)) EntityMng::player.cheatGetUpgrade(CAN_SHIELD_UPGRADE);
        if(IsKeyPressed(KEY_THREE)) EntityMng::player.cheatGetUpgrade(CAN_SHOOT_UPGRADE);
        if(IsKeyPressed(KEY_FOUR)) EntityMng::player.cheatGetUpgrade(CAN_OVERHEAL_UPGRADE);
        if(IsKeyPressed(KEY_FIVE)) EntityMng::player.cheatGetUpgrade(CAN_AUTOSHOOT_UPGRADE);
        if(IsKeyPressed(KEY_SIX)) EntityMng::player.cheatGetUpgrade(CAN_MOVE_WHILE_SHIELD_UPGRADE);

        // win or die
        if(IsKeyPressed(KEY_K)) EntityMng::player.cheatActivateWinCondition();
        if(IsKeyPressed(KEY_H)) EntityMng::player.cheatKillPlayer();

        // cursor affects player
        if(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
        {
            cursorColor = YELLOW;
            if(CheckCollisionRecs(Rectangle{cursorPosition.x - 5.f, cursorPosition.y - 5.f, 10, 10}, EntityMng::player.getCollisionRec()))
            {
                EntityMng::player.addHealth(30.f*deltaTime);
            }
        }
        else if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            cursorColor = YELLOW;
            if(CheckCollisionRecs(Rectangle{cursorPosition.x - 5.f, cursorPosition.y - 5.f, 10, 10}, EntityMng::player.getCollisionRec()))
            {
                EntityMng::player.takeDamage(30.f*deltaTime);
            }
        }
        
        // draw cursor coordinates
        DrawText(TextFormat("mX: %01.01f",cursorPosition.x), 55.f, 215.f, 30, WHITE);
        DrawText(TextFormat("mY: %01.01f",cursorPosition.y), 55.f, 245.f, 30, WHITE);

        // reset level with key
        if(IsKeyPressed(KEY_J))
        {
            EntityMng::player.resetState();
            EntityMng::clearEntityPools();
            EntityMng::spawnRandomEnemies();
            g_PauseGame = false;
            g_ShowDebugData = false;
            return;
        }
        
    }

    // draw transparent black square and game paused text when game is paused
    if(g_PauseGame)
    {
        DrawRectangle(0, 0, Tex::winSize[0], Tex::winSize[1], Color{0,0,0,125});
        DrawText("game paused", Tex::winSize[0]-220, 60, 30, WHITE);
    }

    // draw cursor
    DrawCircleV(cursorPosition, 10, cursorColor);

    // GAME LOGIC ENDS =================================

}

void Game::gameOverScreen()
{
    ClearBackground(BLACK);

    if(IsKeyPressed(KEY_H))     // resurrect player
    {
        EntityMng::player.resurrect();
        gameState = GAME_PLAY;
        PlayMusicStream(*m_CurrentLevelData.BackgroundMusic);
    }
    else if(IsKeyPressed(KEY_J))    // reset level
    {
        gameState = CHALLENGE_SCREEN;
    }
    else if(IsKeyPressed(KEY_ENTER))    // reset and return to title screen
    {
        EntityMng::player.resetState();
        EntityMng::clearEntityPools();
        m_currentGameLevel = 0;
        gameState = TITLE_SCREEN;
    }

    DrawText("Game Over!", Tex::halfWinSize.x-200.f, Tex::halfWinSize.y-20.f, 60, WHITE);
    DrawText("(press J to try again)", 70.f, Tex::halfWinSize.y+110.f, 20, YELLOW);
    DrawText("(press Enter to return to title screen)", 70.f, Tex::halfWinSize.y+140.f, 20, YELLOW);
}

void Game::victoryScreen()
{
    ClearBackground(BLUE);

    if(IsKeyPressed(KEY_J))    // reset level
    {
        m_currentGameLevel--;
        gameState = CHALLENGE_SCREEN;
    }
    else if(IsKeyPressed(KEY_ENTER))    // reset and return to title screen
    {
        EntityMng::player.resetState();
        EntityMng::clearEntityPools();
        m_currentGameLevel = 0;
        gameState = TITLE_SCREEN;
    }

    DrawText("You won!", Tex::halfWinSize.x-200.f, Tex::halfWinSize.y-20.f, 60, YELLOW);
    DrawText("(press J to reset the level)", 70.f, Tex::halfWinSize.y+110.f, 20, YELLOW);
    DrawText("(press Enter to return to title screen)", 70.f, Tex::halfWinSize.y+140.f, 20, YELLOW);
}

void Game::changeScreen()
{
    gameState++;
    if(gameState > 4) gameState = 0;
}