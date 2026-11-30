#include "AudioManager.h"

std::array<Sound, static_cast<size_t>(SoundID::Count)> AudioManager::m_Sounds{};
std::unordered_map<EventID, SoundID> AudioManager::m_EventSoundID{};

Sound AudioManager::SfxEnemy_Killed_1{};
Sound AudioManager::SfxDash_1{};
Sound AudioManager::SfxPunch_1{};
Sound AudioManager::SfxPunch_3{};
Sound AudioManager::SfxShoot_1{};
Sound AudioManager::SfxSlash_2{};
Sound AudioManager::SfxShield_1{};
Sound AudioManager::SfxShield_4{};
Sound AudioManager::SfxExplosion_2{};
Sound AudioManager::SfxCharge_Up_1{};
Sound AudioManager::SfxHealth{};
Sound AudioManager::SfxHeart_Pick_Up{};
Sound AudioManager::SfxBlocked{};
Sound AudioManager::SfxCoin_1{};
Sound AudioManager::SfxCoin_2{};
Sound AudioManager::SfxBonus_1{};
Sound AudioManager::SfxBonus_2{};
Sound AudioManager::SfxBonus_3{};
Sound AudioManager::SfxBonus_5{};
Sound AudioManager::SfxToggle_Option_2{};
Sound AudioManager::SfxToggle_Option_3{};
Sound AudioManager::SfxMisc_1{};
Sound AudioManager::SfxMisc_2{};
Sound AudioManager::SfxMisc_4{};
Sound AudioManager::SfxMisc_5{};

Music AudioManager::Bgm_Conflict{};
Music AudioManager::Bgm_Mirage{};
Music AudioManager::Bgm_QE2{};

void AudioManager::Init()
{
    InitAudioDevice();

    // SETTING UP SOUNDS

    // for(Sound& s : m_Sounds) s = LoadSound("../assets/sfx/Blocked.wav");

    m_Sounds[static_cast<size_t>(SoundID::PlayerHit_0)] = LoadSound("../assets/sfx/Player_Hit_0.wav");
    m_Sounds[static_cast<size_t>(SoundID::Player_Killed)] = LoadSound("../assets/sfx/Player_Killed.wav");
    m_Sounds[static_cast<size_t>(SoundID::Enemy_Killed_1)] = LoadSound("../assets/sfx/Enemy_Killed_1.wav");
    m_Sounds[static_cast<size_t>(SoundID::Punch_2)] = LoadSound("../assets/sfx/Punch_2.wav");
    m_Sounds[static_cast<size_t>(SoundID::Punch_4)] = LoadSound("../assets/sfx/Punch_4.wav");
    m_Sounds[static_cast<size_t>(SoundID::Shoot_2)] = LoadSound("../assets/sfx/Shoot_2.wav");
    m_Sounds[static_cast<size_t>(SoundID::Slash_1)] = LoadSound("../assets/sfx/Slash_1.wav");
    m_Sounds[static_cast<size_t>(SoundID::Shield_2)] = LoadSound("../assets/sfx/Shield_2.wav");
    m_Sounds[static_cast<size_t>(SoundID::Shield_3)] = LoadSound("../assets/sfx/Shield_3.wav");
    m_Sounds[static_cast<size_t>(SoundID::Explosion_1)] = LoadSound("../assets/sfx/Explosion_1.wav");
    m_Sounds[static_cast<size_t>(SoundID::Health)] = LoadSound("../assets/sfx/Health.wav");
    m_Sounds[static_cast<size_t>(SoundID::Heart_Pick_Up)] = LoadSound("../assets/sfx/Heart_Pick_Up.wav");
    m_Sounds[static_cast<size_t>(SoundID::Coin_1)] = LoadSound("../assets/sfx/Coin_1.wav");
    m_Sounds[static_cast<size_t>(SoundID::Bonus_4)] = LoadSound("../assets/sfx/Bonus_4.wav");
    m_Sounds[static_cast<size_t>(SoundID::Menu_Open)] = LoadSound("../assets/sfx/Menu_Open.wav");
    m_Sounds[static_cast<size_t>(SoundID::Menu_Close)] = LoadSound("../assets/sfx/Menu_Close.wav");
    m_Sounds[static_cast<size_t>(SoundID::Toggle_Option_1)] = LoadSound("../assets/sfx/Toggle_Option_1.wav");
    m_Sounds[static_cast<size_t>(SoundID::Misc_3)] = LoadSound("../assets/sfx/Misc_3.wav");
    m_Sounds[static_cast<size_t>(SoundID::Misc_6)] = LoadSound("../assets/sfx/Misc_6.wav");


    // MAPPING EVENTS TO SOUNDS

    m_EventSoundID[EventID::PlayerWeaponSwap] = SoundID::Misc_3;
    m_EventSoundID[EventID::PlayerSwordAttack] = SoundID::Slash_1;
    m_EventSoundID[EventID::PlayerShootAttack] = SoundID::Shoot_2;
    m_EventSoundID[EventID::PlayerShield] = SoundID::Shield_3;
    m_EventSoundID[EventID::PlayerMagicShield] = SoundID::Shield_2;
    m_EventSoundID[EventID::PlayerTookDamage] = SoundID::PlayerHit_0;
    m_EventSoundID[EventID::PlayerKilled] = SoundID::Player_Killed;
    m_EventSoundID[EventID::HeartCollected] = SoundID::Health;
    m_EventSoundID[EventID::CoinCollected] = SoundID::Coin_1;
    m_EventSoundID[EventID::GemCollected] = SoundID::Heart_Pick_Up;
    m_EventSoundID[EventID::EnemySpottedPlayer] = SoundID::Misc_6;
    m_EventSoundID[EventID::EnemyMeleeAttack] = SoundID::Punch_2;
    m_EventSoundID[EventID::EnemyShootAttack] = SoundID::Shoot_2;
    m_EventSoundID[EventID::EnemyKilled] = SoundID::Enemy_Killed_1;
    m_EventSoundID[EventID::MeleeAttackHit] = SoundID::Punch_4;
    m_EventSoundID[EventID::ProjectileHit] = SoundID::Explosion_1;
    m_EventSoundID[EventID::GamePaused] = SoundID::Menu_Open;
    m_EventSoundID[EventID::GameResumed] = SoundID::Menu_Close;
    m_EventSoundID[EventID::CheatActivated] = SoundID::Bonus_4;
    m_EventSoundID[EventID::ToggleDebugData] = SoundID::Toggle_Option_1;


    SfxEnemy_Killed_1 = LoadSound("../assets/sfx/Enemy_Killed_1.wav");
    SfxDash_1 = LoadSound("../assets/sfx/Dash_1.wav");
    SfxPunch_1 = LoadSound("../assets/sfx/Punch_1.wav");
    SfxPunch_3 = LoadSound("../assets/sfx/Punch_3.wav");
    SfxShoot_1 = LoadSound("../assets/sfx/Shoot_1.wav");
    SfxSlash_2 = LoadSound("../assets/sfx/Slash_2.wav");
    SfxShield_1 = LoadSound("../assets/sfx/Shield_1.wav");
    SfxShield_4 = LoadSound("../assets/sfx/Shield_4.wav");
    SfxExplosion_2 = LoadSound("../assets/sfx/Explosion_2.wav");
    SfxCharge_Up_1 = LoadSound("../assets/sfx/Charge_Up_1.wav");
    SfxHealth = LoadSound("../assets/sfx/Health.wav");
    SfxHeart_Pick_Up = LoadSound("../assets/sfx/Heart_Pick_Up.wav");
    SfxBlocked = LoadSound("../assets/sfx/Blocked.wav");
    SfxCoin_1 = LoadSound("../assets/sfx/Coin_1.wav");
    SfxCoin_2 = LoadSound("../assets/sfx/Coin_2.wav");
    SfxBonus_1 = LoadSound("../assets/sfx/Bonus_1.wav");
    SfxBonus_2 = LoadSound("../assets/sfx/Bonus_2.wav");
    SfxBonus_3 = LoadSound("../assets/sfx/Bonus_3.wav");
    SfxBonus_5 = LoadSound("../assets/sfx/Bonus_5.wav");
    SfxToggle_Option_2 = LoadSound("../assets/sfx/Toggle_Option_2.wav");
    SfxToggle_Option_3 = LoadSound("../assets/sfx/Toggle_Option_3.wav");
    SfxMisc_1 = LoadSound("../assets/sfx/Misc_1.wav");
    SfxMisc_2 = LoadSound("../assets/sfx/Misc_2.wav");
    SfxMisc_4 = LoadSound("../assets/sfx/Misc_4.wav");
    SfxMisc_5 = LoadSound("../assets/sfx/Misc_5.wav");

    Bgm_Conflict = LoadMusicStream("../assets/music/Conflict.wav");
    Bgm_Mirage = LoadMusicStream("../assets/music/Mirage.wav");
    Bgm_QE2 = LoadMusicStream("../assets/music/QE2.wav");
}

void AudioManager::Shutdown()
{
    for(Sound& s : m_Sounds) UnloadSound(s);

    UnloadSound(SfxEnemy_Killed_1);
    UnloadSound(SfxDash_1);
    UnloadSound(SfxPunch_1);
    UnloadSound(SfxPunch_3);
    UnloadSound(SfxShoot_1);
    UnloadSound(SfxSlash_2);
    UnloadSound(SfxShield_1);
    UnloadSound(SfxShield_4);
    UnloadSound(SfxExplosion_2);
    UnloadSound(SfxCharge_Up_1);
    UnloadSound(SfxHealth);
    UnloadSound(SfxHeart_Pick_Up);
    UnloadSound(SfxBlocked);
    UnloadSound(SfxCoin_1);
    UnloadSound(SfxCoin_2);
    UnloadSound(SfxBonus_1);
    UnloadSound(SfxBonus_2);
    UnloadSound(SfxBonus_3);
    UnloadSound(SfxBonus_5);
    UnloadSound(SfxToggle_Option_2);
    UnloadSound(SfxToggle_Option_3);
    UnloadSound(SfxMisc_1);
    UnloadSound(SfxMisc_2);
    UnloadSound(SfxMisc_4);
    UnloadSound(SfxMisc_5);

    UnloadMusicStream(Bgm_Conflict);
    UnloadMusicStream(Bgm_Mirage);
    UnloadMusicStream(Bgm_QE2);

    CloseAudioDevice();
}

void AudioManager::PlayEventSound(EventID event)
{
    PlaySound(m_Sounds[ static_cast<size_t>(m_EventSoundID[event]) ]);
}

std::string AudioManager::GetName()
{
    return "AudioManager";
}

const Sound& AudioManager::GetSound(SoundID soundID)
{
    return m_Sounds[static_cast<size_t>(soundID)];
}