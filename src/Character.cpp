#include "Character.h"
#include "raymath.h"
#include <iostream>
#include "EntityManager.h"

#define CAN_RUN_UPGRADE 0
#define CAN_SHIELD_UPGRADE 1
#define CAN_SHOOT_UPGRADE 2
#define CAN_OVERHEAL_UPGRADE 3
#define CAN_AUTOSHOOT_UPGRADE 4
#define CAN_MOVE_WHILE_SHIELD_UPGRADE 5

void Character::init(){
    std::cout << "[Player init function (" << this << ") ]" << std::endl;

    windowWidth = Tex::winSize[0];
    windowHeight = Tex::winSize[1];
    frameWidth = texture->width / maxFrames;
    frameHeight = texture->height;

    scale = 8.f;
    speed = 10.f;

    std::cout << "window width & height: " << windowWidth << ", " << windowHeight << std::endl;
    std::cout << "frame width & height: " << frameWidth << ", " << frameHeight << std::endl;
    std::cout << "scale: " << scale << std::endl;
    std::cout << "speed: " << speed << std::endl;
}

Character::Character()
{
    std::cout << "\n[Player default constructor (" << this << ") ]" << std::endl;
    init();
}

Character::Character(Vector2 pos)
{
    init();
    worldPos = pos;
}

Vector2 Character::getScreenPos(){
    return Tex::halfWinSize;
}

Vector2 Character::getWindowOriginWorPos(){
    return Vector2Subtract( worldPos, Tex::halfWinSize );
}

// Vector2 Character::getPrevWorldPos(){
//     return Vector2Subtract( worldPos, movement );
// }

Rectangle Character::getCollisionRec(){
    Vector2 renderPos{getRenderPos()};
    float scaledWidth = frameWidth*scale;
    float scaledHeight = frameHeight*scale;

    return Rectangle{
        // displacement
        renderPos.x + ( scaledWidth * collisionBox.x ),
        renderPos.y + ( scaledHeight * collisionBox.y ),

        // scaling
        scaledWidth * collisionBox.width,
        scaledHeight * collisionBox.height
    };
}

Rectangle Character::getCollisionRecWorPos(){
    float scaledWidth = frameWidth*scale;
    float scaledHeight = frameHeight*scale;
    Vector2 worldPosTopLeft{
        worldPos.x - scaledWidth*0.5f,
        worldPos.y - scaledHeight*0.5f
    };

    return Rectangle{
        // displacement
        worldPosTopLeft.x + ( scaledWidth * collisionBox.x ),
        worldPosTopLeft.y + ( scaledHeight * collisionBox.y ),

        // scaling
        scaledWidth * collisionBox.width,
        scaledHeight * collisionBox.height
    };
}

Rectangle Character::getPrevCollisionRecWorPos(){
    float scaledWidth = frameWidth*scale;
    float scaledHeight = frameHeight*scale;
    Vector2 prevWorldPos{getPrevWorldPos()};
    Vector2 worldPosTopLeft{
        prevWorldPos.x - scaledWidth*0.5f,
        prevWorldPos.y - scaledHeight*0.5f
    };

    return Rectangle{
        // displacement
        worldPosTopLeft.x + ( scaledWidth * collisionBox.x ),
        worldPosTopLeft.y + ( scaledHeight * collisionBox.y ),

        // scaling
        scaledWidth * collisionBox.width,
        scaledHeight * collisionBox.height
    };
}

Rectangle Character::getHurtRec(){
    Vector2 renderPos{getRenderPos()};
    float scaledWidth = frameWidth*scale;
    float scaledHeight = frameHeight*scale;

    return Rectangle{
        // displacement
        renderPos.x + ( scaledWidth * hurtBox.x ),
        renderPos.y + ( scaledHeight * hurtBox.y ),

        // scaling
        scaledWidth * hurtBox.width,
        scaledHeight * hurtBox.height
    };
}

bool Character::tick(float deltaTime){

    if (!getAlive()) return false;    // if not alive, do nothing

    // ====== MOVEMENT ============
    velocity = {};          // reset velocity
    // direction vector for movement
    if(IsKeyDown(KEY_A)) velocity.x -= 1.0;
    if(IsKeyDown(KEY_D)) velocity.x += 1.0;
    if(IsKeyDown(KEY_W)) velocity.y -= 1.0;
    if(IsKeyDown(KEY_S)) velocity.y += 1.0;

    // run with SHIFT key if have run upgrade
    if(IsKeyDown(KEY_LEFT_SHIFT) && canRun && Vector2Length(velocity) != 0.f){
        updateTime = 1.f/24.f;  // when SHIFT -> faster animation
        speed = 14.f;
    } else {
        updateTime = 1.f/12.f;
        speed = 10.f;
    }

    if(isShielding)
    {
        // don't move with shield without said upgrade. If using bow then don't move
        if(!canMoveWhileShield || selectedWeaponSlot)
        {
            velocity = {};
        }
        else if(!selectedWeaponSlot)    // if using sword and shield then move slow
        {
            updateTime = 1.f/7.f;
            speed = 6.f;
        }
    }

    // ====== TICK AND VARIABLE RESETS ============
    BaseCharacter::tick(deltaTime);

    swordVariables.origin = {};
    swordVariables.offset = {};
    isAttacking = false;
    isShielding = false;
    swordVariables.rotation = {};

    // ==================================================================
    // ATTACK AND SHIELD
    // ==================================================================

    if( attackTimer >= 0.40f ) attackTimer = 0.f;
    else if(attackTimer > 0.f) attackTimer += deltaTime;

    if(IsKeyPressed(KEY_C))
    {
        selectedWeaponSlot = !selectedWeaponSlot;
        EntityMng::Events->DispatchEvent(EventID::PlayerWeaponSwap);
    }

    // shield
    if( (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) || IsKeyPressed(KEY_V)) && canShield && !isShielding )
    {
        if(selectedWeaponSlot) EntityMng::Events->DispatchEvent(EventID::PlayerMagicShield);
        else EntityMng::Events->DispatchEvent(EventID::PlayerShield);
    }
    if( (IsMouseButtonDown(MOUSE_RIGHT_BUTTON) || IsKeyDown(KEY_V)) && canShield )
    {
        swordVariables.rotation = -30.f;
        drawColor = YELLOW;
        invul = true;
        isShielding = true;
    }
    else
    {   
        // sword animation and shoot projectile
        if(IsMouseButtonDown(MOUSE_LEFT_BUTTON) || IsKeyDown(KEY_SPACE))
        {
            swordVariables.rotation = 35.f;
            
            if(attackTimer == 0.f)
            {
                if(!selectedWeaponSlot)     // 1st weapon selected, melee attack
                {
                    if( IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsKeyPressed(KEY_SPACE) )
                    {
                        isAttacking = true;
                        attackMelee();
                        attackTimer += deltaTime;
                    }
                }
                else    // 2nd weapon, shooting attack
                {
                    if(canAutoShoot)
                    {
                        shootProyectile();
                        attackTimer += deltaTime;
                    }
                    else
                    {
                        if( ( IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsKeyPressed(KEY_SPACE) ) && canShoot )
                        {
                            shootProyectile();      // if no autoshoot but can shoot
                            attackTimer += deltaTime;
                        }
                    }
                }
            }
        }
    }

    if(rightLeft > 0.f){
        swordVariables.origin = {0.f, weapon->height * scale};
        swordVariables.offset = {70.f, 110.f};
        Vector2 renderPos{getRenderPos()};

        weaponCollisionRec = {
            renderPos.x + swordVariables.offset.x,
            renderPos.y + swordVariables.offset.y - weapon->height * scale,
            weapon->width * scale,
            weapon->height * scale
        };
    } else{
        swordVariables.origin = {weapon->width * scale, weapon->height * scale};
        swordVariables.offset = {50.f, 110.f};
        Vector2 renderPos{getRenderPos()};

        weaponCollisionRec = {
            renderPos.x + swordVariables.offset.x - weapon->width * scale,
            renderPos.y + swordVariables.offset.y - weapon->height * scale,
            weapon->width * scale,
            weapon->height * scale
        };
        swordVariables.rotation *= -1;
    }

    return true;
}


void Character::deathSequence(){
    setAlive(false);
    EntityMng::Events->DispatchEvent(EventID::PlayerKilled);
}

void Character::addHealth( float healthAdd ){
    if(health + healthAdd < 100.f || canOverHeal) BaseCharacter::addHealth( healthAdd );
    else health = 100.f;
    setDrawColor(PINK);
}

void Character::checkWinCondition()
{
    winCondition = killedEnemies >= 7;
}

void Character::showDebugData(){
    Vector2 screenPos{getScreenPos()};
    Vector2 renderPos{getRenderPos( screenPos )};
    Rectangle collisionRec{getCollisionRec()};
    Rectangle hurtRec{getHurtRec()};

    // DrawRectangleLines(getWorldPos().x, getWorldPos().y, width*scale, height*scale, YELLOW); [SHOOTING AIM IDEA!!!]
    DrawRectangleLines(renderPos.x, renderPos.y, frameWidth*scale, frameHeight*scale, BLUE);    // sprite box
    DrawRectangleLines(hurtRec.x, hurtRec.y, hurtRec.width, hurtRec.height, RED);               // hurt box
    DrawRectangleLines(collisionRec.x, collisionRec.y, collisionRec.width, collisionRec.height, YELLOW);    // collision box
    DrawCircleV(screenPos, 5.f, BLUE);  // worldPos mark
    DrawText(TextFormat("X: %01.01f",worldPos.x), 55.f, 125.f, 30, WHITE);
    DrawText(TextFormat("Y: %01.01f",worldPos.y), 55.f, 155.f, 30, WHITE);
}

void Character::showStats(){

    Vector2 playerScreenPos{getScreenPos()};

    // draw health bar
    Rectangle healthBar{50.f, 45.f, 4.f * health, 40.f};
    if(health <= 100.f)
    {
        if( healthBarColor.r == 255 &&       // if color is WHITE
            healthBarColor.g == 255 &&
            healthBarColor.b == 255 &&
            healthBarColor.a == 255) healthBarColor = GREEN;

        DrawRectangle(healthBar.x, healthBar.y, 400.f, healthBar.height, BLACK);
        DrawRectangle(healthBar.x, healthBar.y, healthBar.width, healthBar.height, healthBarColor);
    }
    else if(health <= 300.f)
    {
        if( healthBarColor.r == 255 &&
            healthBarColor.g == 255 &&
            healthBarColor.b == 255 &&
            healthBarColor.a == 255) healthBarColor = BLUE;
        
        DrawRectangle(healthBar.x, healthBar.y, 400.f, healthBar.height, GREEN);
        DrawRectangle(healthBar.x, healthBar.y, ( healthBar.width - (4.f * 100.f) ) * 0.5f, healthBar.height, healthBarColor);
    } else{
        if( healthBarColor.r == 255 &&
            healthBarColor.g == 255 &&
            healthBarColor.b == 255 &&
            healthBarColor.a == 255) healthBarColor = BLUE;

        DrawRectangle(healthBar.x, healthBar.y, 400.f, healthBar.height, healthBarColor);
    }

    // draw weapon select slot
    if(!selectedWeaponSlot)
    {
        DrawRectangle(480, 45, 50, 50, YELLOW);
        DrawRectangle(540, 45, 50, 50, DARKBLUE);
    }
    else
    {
        DrawRectangle(480, 45, 50, 50, DARKBLUE);
        DrawRectangle(540, 45, 50, 50, YELLOW);
    }

    // draw weapons in select slot
    DrawTextureEx(*weapon, Vector2{490.f, 55.f}, 0.f, 2.f, WHITE);
    DrawTextureEx(Tex::texture_bow, Vector2{550.f, 55.f}, 0.f, 2.f, WHITE);

    // draw attack cooldown bar
    DrawRectangle(playerScreenPos.x - getWidth()*0.5f, playerScreenPos.y + getHeight()*0.5f, 100.f * attackTimer, 10.f, LIGHTGRAY);

    DrawText(TextFormat("Health: %01.01f",health), 55.f, 45.f, 40, WHITE);
    DrawText(TextFormat("Money: %i",moneyCount), 55.f, 80.f, 40, WHITE);
}

void Character::render(){
    BaseCharacter::render();

    Vector2 renderPos{getRenderPos()};

    // draw the sword
    Rectangle source{0.f, 0.f, static_cast<float>(weapon->width) * rightLeft, static_cast<float>(weapon->height)};
    Rectangle dest{renderPos.x + swordVariables.offset.x, renderPos.y + swordVariables.offset.y, weapon->width * scale, weapon->height * scale};
    if(!selectedWeaponSlot)     // only draw sword if melee attack selected
    {
        DrawTexturePro(*weapon, source, dest, swordVariables.origin, swordVariables.rotation, drawColor);
    }

    healthBarColor = drawColor;
    drawColor = WHITE;  // reset draw color
}

void Character::resurrect(){
    setHealth(100.f);
    setDrawColor(WHITE);    // reset color
    setAlive(true);
}

void Character::resetState(){
    setWorldPos(Vector2Scale(Tex::halfWinSize, 2.f));
    moneyCount = 0;
    killedEnemies = 0;
    winCondition = false;

    canRun = false;
    canShield = false;
    canShoot = false;
    canOverHeal = false;
    canAutoShoot = false;
    canMoveWhileShield = false;

    resurrect();
}

void Character::attackMelee()
{
    Vector2 direction = Vector2Normalize(Vector2Subtract( GetMousePosition(), getScreenPos() ));
    Vector2 position = Vector2Add(worldPos, Vector2Scale(direction, 100.f));
    EntityMng::spawnAttack(position, damagePerHit);
    EntityMng::Events->DispatchEvent(EventID::PlayerSwordAttack);
    direction.x < 0.f ? rightLeft = -1.f : rightLeft = 1.f;     // face towards the attack direction
}

void Character::shootProyectile(){
    Vector2 proyectileDirection{Vector2Subtract( GetMousePosition(), getScreenPos() )};
    EntityMng::spawnProyectile(worldPos, proyectileDirection, false);
    EntityMng::Events->DispatchEvent(EventID::PlayerShootAttack);
}

void Character::cheatGetAllUpgrades()
{
    canRun = true;
    canShield = true;
    canShoot = true;
    canOverHeal = true;
    canAutoShoot = true;
    canMoveWhileShield = true;

    EntityMng::Events->DispatchEvent(EventID::CheatActivated);
}

void Character::cheatGetUpgrade(int p_UpgradeChoice)
{
    switch (p_UpgradeChoice)
    {
    case CAN_RUN_UPGRADE:
        canRun = true;
        break;

    case CAN_SHIELD_UPGRADE:
        canShield = true;
        break;

    case CAN_SHOOT_UPGRADE:
        canShoot = true;
        break;

    case CAN_OVERHEAL_UPGRADE:
        canOverHeal = true;
        break;

    case CAN_AUTOSHOOT_UPGRADE:
        canAutoShoot = true;
        break;

    case CAN_MOVE_WHILE_SHIELD_UPGRADE:
        canMoveWhileShield = true;
        break;
    
    default:
        break;
    }

    EntityMng::Events->DispatchEvent(EventID::CheatActivated);
}

void Character::takeDamage(float damage)
{
    if(invul) return;

    health -= damage;
    if(health <= 0.f) deathSequence();
    
    drawColor = RED;
    invul = true;
    EntityMng::Events->DispatchEvent(EventID::PlayerTookDamage);
}