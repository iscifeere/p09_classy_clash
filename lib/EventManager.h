#ifndef EVENT_MANAGER_H
#define EVENT_MANAGER_H

#include <string>
#include <array>
#include <vector>
#include <unordered_map>

enum class EventID
{
    PlayerWeaponSwap,
    PlayerSwordAttack,
    PlayerShootAttack,
    PlayerShield,
    PlayerMagicShield,
    PlayerTookDamage,
    PlayerKilled,
    HeartCollected,
    CoinCollected,
    GemCollected,
    EnemySpottedPlayer,
    EnemyMeleeAttack,
    EnemyShootAttack,
    EnemyKilled,
    MeleeAttackHit,
    ProjectileHit,
    GamePaused,
    GameResumed,
    CheatActivated,
    ToggleDebugData,
    Count
};

struct Subscriber
{
    const std::string* OwnerName = nullptr;
    void(*EventLogic)(EventID) = nullptr;
};

class EventManager
{
public:
    EventManager() = default;

    void Init();
    void Shutdown();

    static Subscriber CreateSubscriber(const std::string& ownerName, void(*logic)(EventID));
    void SubscribeToEvent(EventID event, const Subscriber& newSub);
    // void SubscribeToEvent(EventID event, const std::vector<Subscriber>& newSubList); // TODO
    // void SubscribeToEvent(const std::vector<EventID>& eventList, const Subscriber& newSub); // TODO
    // void SubscribeToEvent(const std::vector<EventID>& eventList, const std::vector<Subscriber>& newSubList); // TODO
    void DesubscribeFromEvent(EventID event, const std::string& subOwnerName);
    // void DesubscribeFromEvent(EventID event, const std::vector<std::string>& subOwnerNameList); // TODO
    // void DesubscribeFromEvent(const std::vector<EventID>& eventList, const std::string& subOwnerName); // TODO
    // void DesubscribeFromEvent(const std::vector<EventID>& eventList, const std::vector<std::string>& subOwnerNameList); // TODO
    void DispatchEvent(EventID event) const;

    std::string GetEventName(EventID event) const;

private:
    void SortEventSubscribers(size_t eventIndex);
    void SortEventSubscribers(size_t eventIndex, size_t startIndex);
    void PrintEventSubscribers(size_t eventIndex) const;
    void SetEventName(EventID event, const std::string& eventName);

    std::array<std::string, static_cast<size_t>(EventID::Count)> m_EventNames{};
    std::array<std::vector<Subscriber>, static_cast<size_t>(EventID::Count)> m_EventSubscribers{};
    
};

#endif