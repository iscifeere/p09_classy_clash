#include "AudioManager.h"

std::array<Sound, static_cast<size_t>(SoundID::Count)> AudioManager::m_Sounds{};
std::array<Music, static_cast<size_t>(MusicID::Count)> AudioManager::m_MusicThemes{};
std::unordered_map<EventID, SoundID> AudioManager::m_EventSoundID{};

void AudioManager::Init()
{
    InitAudioDevice();

    // LOADING AUDIO RESOURCES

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

    m_MusicThemes[static_cast<size_t>(MusicID::QE2)] = LoadMusicStream("../assets/music/QE2.wav");
    m_MusicThemes[static_cast<size_t>(MusicID::Conflict)] = LoadMusicStream("../assets/music/Conflict.wav");
    m_MusicThemes[static_cast<size_t>(MusicID::Mirage)] = LoadMusicStream("../assets/music/Mirage.wav");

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
}

void AudioManager::Shutdown()
{
    for(Sound& s : m_Sounds) UnloadSound(s);
    for(Music& m : m_MusicThemes) UnloadMusicStream(m);

    m_EventSoundID = {};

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

const Music& AudioManager::GetMusic(MusicID musicID)
{
    return m_MusicThemes[static_cast<size_t>(musicID)];
}