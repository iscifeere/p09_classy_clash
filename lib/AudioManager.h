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

enum class MusicID
{
    QE2,
    Conflict,
    Mirage,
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
    static const Music& GetMusic(MusicID musicID);

private:
    static std::array<Sound, static_cast<size_t>(SoundID::Count)> m_Sounds;
    static std::array<Music, static_cast<size_t>(MusicID::Count)> m_MusicThemes;
    static std::unordered_map<EventID, SoundID> m_EventSoundID;

};

#endif