#ifndef ENTITYMNG_H
#define ENTITYMNG_H

#include "raylib.h"
#include "EventManager.h"
#include "Item.h"
#include "Character.h"
#include "Enemy.h"
#include "GenericEntity.h"
#include "Prop.h"
#include "Knockback.h"
#include "Attacks.h"
#include <array>
#include <variant>
#include <functional>
#include "GameLevel.h"

using EntityVariant = std::variant<Character*, Enemy*, Item*, GenEntity*, Prop*, SwordSlash*>;

class EntityMng
{
public:
    EntityMng() = delete;       // no constructor = un-instantiable --> "static class"

    static Character player;
    static Character* getPlayerPtr(){ return &player; }
    static EventManager* Events;
    
    static void init(EventManager& events){
        Events = &events;
        player.init();   // necessary because textures and window dimensions were not assigned previous to this
    }

    static void spawnEnemy(Vector2 pos, const enemyData* enemy_data);
    static void killEnemy();
    static void tickEnemies(float deltaTime);
    static void showEnemiesDebugData();

    static void spawnItem(Vector2 pos, const itemData* item_data);
    static void killItem();
    static void tickItems(float deltaTime);
    static void showItemsDebugData();

    static void spawnProyectile(Vector2 pos, Vector2 direction, bool isEnemy);
    static void tickProyectiles(float deltaTime);
    static void checkProyectileCollisions();
    static void showProyectilesDebugData();
    
    static void spawnProp(Vector2 pos, const propData* prop_data);
    static void showPropsDebugData();
    static void checkPropCollisions();
    
    static void spawnAttack(Vector2 pos, float damage);
    static void checkAttackCollisions();

    static void createKnockbackForce(Vector2 direction, float magnitude, BaseCharacter* targetCharacter);

    static void tickEntities(float deltaTime);
    static void checkCollisions();
    static void checkEntityMapBoundsCollisions();
    static void checkEnemyCollisions();
    static void showEntitiesDebugData();
    static void renderEntities();
    static void clearEntityPools();
    static void clearPropPool();
    static void logEntityArrayStatus();

    static void showPlayerScore();
    static void spawnRandomEnemies();
    static void spawnLevelEnemies(const GameLevel& level);
    static void spawnLevelProps(const GameLevel& level);

    static Enemy* getNearestEnemy(Enemy* this_enemy);
    static Enemy* getNearestEnemyByType(Enemy* this_enemy);
    static Enemy* getNearestEnemyByType(Enemy* this_enemy, EnemyType p_EnemyType);
    static Enemy* getNearestChasingEnemyByType(Enemy* this_enemy);
    
    static Enemy& getActiveEnemyAtIndex(size_t index);
    static GenEntity& getActiveProjectileAtIndex(size_t index);

    static void forEachActiveEnemy(std::function<void(Enemy&)> func);
    static void forEachActiveProjectile(std::function<void(GenEntity&)> func);

private:
    static const int ITEM_ARR_SIZE{20};
    static const int ENEMY_ARR_SIZE{60};
    static const int PROYECTILE_ARR_SIZE{ENEMY_ARR_SIZE};
    static const int PROP_ARR_SIZE{20};
    static const int ATTACK_ENTITY_ARR_SIZE{5};
    static const int ENTITY_ARR_SIZE{ITEM_ARR_SIZE+ENEMY_ARR_SIZE+PROYECTILE_ARR_SIZE+PROP_ARR_SIZE+ATTACK_ENTITY_ARR_SIZE};
    static const int KNOCKBACK_ARR_SIZE{10};

    // static entity object pools
    static std::array<Enemy, ENEMY_ARR_SIZE> enemyPool;
    static std::array<Item, ITEM_ARR_SIZE> itemPool;
    static std::array<GenEntity, PROYECTILE_ARR_SIZE> proyectilePool;
    static std::array<Prop, PROP_ARR_SIZE> propPool;
    static std::array<SwordSlash, ATTACK_ENTITY_ARR_SIZE> attackEntityPool;

    static std::array<EntityVariant, ENTITY_ARR_SIZE> activeEntities;
    static size_t i_EntitiesEnd;
    static size_t i_EnemiesStart;
    static size_t i_EnemiesEnd;
    static size_t i_ProyectilesStart;
    static size_t i_ProyectilesEnd;
    static size_t i_AttacksStart;
    static size_t i_AttacksEnd;

    static std::array<KnockbackForce, KNOCKBACK_ARR_SIZE> m_knockbackPool;  // knockback force pool for testing
};

#endif