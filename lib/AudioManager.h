#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <string>
#include <unordered_map>
#include "raylib.h"
#include "EventManager.h"

enum class SoundID
{
    PlayerHit_0,
    Player_Killed,
    Enemy_Killed_1,
    Punch_2,
    Punch_4,
    Shoot_2,
    Slash_1,
    Shield_2,
    Shield_3,
    Explosion_1,
    Health,
    Heart_Pick_Up,
    Coin_1,
    Bonus_4,
    Menu_Open,
    Menu_Close,
    Toggle_Option_1,
    Misc_3,
    Misc_6,
    Count
};

class AudioManager
{
public:
    AudioManager() = delete;

    static void Init();
    static void Shutdown();
    static void PlayEventSound(EventID event);

    static std::string GetName();
    static const Sound& GetSound(SoundID soundID);

    static Sound SfxEnemy_Killed_1;
    static Sound SfxDash_1;
    static Sound SfxPunch_1;
    static Sound SfxPunch_3;
    static Sound SfxShoot_1;
    static Sound SfxSlash_2;
    static Sound SfxShield_1;
    static Sound SfxShield_4;
    static Sound SfxExplosion_2;
    static Sound SfxCharge_Up_1;
    static Sound SfxHealth;
    static Sound SfxHeart_Pick_Up;
    static Sound SfxBlocked;
    static Sound SfxCoin_1;
    static Sound SfxCoin_2;
    static Sound SfxBonus_1;
    static Sound SfxBonus_2;
    static Sound SfxBonus_3;
    static Sound SfxBonus_5;
    static Sound SfxToggle_Option_2;
    static Sound SfxToggle_Option_3;
    static Sound SfxMisc_1;
    static Sound SfxMisc_2;
    static Sound SfxMisc_4;
    static Sound SfxMisc_5;

    static Music Bgm_Conflict;
    static Music Bgm_Mirage;
    static Music Bgm_QE2;

private:
    static std::array<Sound, static_cast<size_t>(SoundID::Count)> m_Sounds;
    static std::unordered_map<EventID, SoundID> m_EventSoundID;

};

#endif