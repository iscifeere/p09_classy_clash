#include <iostream>
#include "raylib.h"
#include "EventManager.h"

void EventManager::Init()
{
    // set default name for all events
    for(int i{0} ; i < static_cast<int>(EventID::Count) ; ++i)
    {
        m_EventNames[i] = TextFormat("UnnamedEvent_%i", i);
    }

    SetEventName(EventID::HeartCollected, "HeartCollected");
    SetEventName(EventID::CoinCollected, "CoinCollected");
    SetEventName(EventID::GemCollected, "GemCollected");
    SetEventName(EventID::EnemyKilled, "EnemyKilled");

    std::cout << "[EVENTS] Initialized event manager instance" << std::endl;
}

void EventManager::Shutdown()
{
    for(auto& name : m_EventNames) name = {};
    for(auto& subList : m_EventSubscribers) subList = {};

    std::cout << "[EVENTS] Shutdown event manager instance" << std::endl;
}

Subscriber EventManager::CreateSubscriber(const std::string& ownerName, void(*eventLogic)(EventID))
{
    return {&ownerName, eventLogic};
}

void EventManager::SortEventSubscribers(size_t eventIndex)
{
    // std::cout << "[EVENTS] Sorting " << m_EventNames[eventIndex] << " event subscriber list..." << std::endl;

    auto& subscriberList{m_EventSubscribers[eventIndex]};
    size_t lastFoundElement{};

    for(size_t i{0} ; i < subscriberList.size() ; ++i)
    {
        if(subscriberList[i].OwnerName == nullptr)
        {
            if(lastFoundElement < i) lastFoundElement = i;
            for(size_t k{lastFoundElement+1} ; k < subscriberList.size() ; ++k)
            {
                if(subscriberList[k].OwnerName != nullptr)
                {
                    subscriberList[i] = subscriberList[k];
                    subscriberList[k] = {};
                    lastFoundElement = k;
                    break;
                }
                else if(k == subscriberList.size() - 1)
                {
                    return;
                }
            }
        }
    }
}

void EventManager::SortEventSubscribers(size_t eventIndex, size_t startIndex)
{
    // std::cout << "[EVENTS] Sorting " << m_EventNames[eventIndex] << " event subscriber list..." << std::endl;

    auto& subscriberList{m_EventSubscribers[eventIndex]};
    size_t lastFoundElement{};

    for(size_t i{startIndex} ; i < subscriberList.size() ; ++i)
    {
        if(subscriberList[i].OwnerName == nullptr)
        {
            if(lastFoundElement < i) lastFoundElement = i;
            for(size_t k{lastFoundElement+1} ; k < subscriberList.size() ; ++k)
            {
                if(subscriberList[k].OwnerName != nullptr)
                {
                    subscriberList[i] = subscriberList[k];
                    subscriberList[k] = {};
                    lastFoundElement = k;
                    break;
                }
                else if(k == subscriberList.size() - 1)
                {
                    return;
                }
            }
        }
    }
}

void EventManager::PrintEventSubscribers(size_t eventIndex) const
{
    const auto& subscriberList{m_EventSubscribers[eventIndex]};

    std::cout << "[EVENTS] Printing subscribers to " << m_EventNames[eventIndex] << ":\n";

    for(size_t i{0} ; i < subscriberList.size() ; ++i)
    {
        if(subscriberList[i].OwnerName != nullptr)
        {
            std::cout << "[EVENTS] sub[" << i << "]: " << *subscriberList[i].OwnerName << "\n";
        }
        else
        {
            std::cout << "[EVENTS] sub[" << i << "]: NO_SUBSCRIBER\n";
        }
    }
}

void EventManager::SubscribeToEvent(EventID event, const Subscriber& newSub)
{
    size_t eventIndex{static_cast<size_t>(event)};
    for(auto& sub : m_EventSubscribers[eventIndex])
    {
        if(sub.OwnerName == nullptr)
        {
            sub = newSub;
            std::cout << "[EVENTS] " << *newSub.OwnerName << " subscribed to " << m_EventNames[eventIndex] << " event successfully" << std::endl;
            return;
        }
        if(*sub.OwnerName == *newSub.OwnerName)
        {
            std::cout << "[EVENTS] Subscribe error: " << *newSub.OwnerName << " is already subscribed to " << m_EventNames[eventIndex] << " event!" << std::endl;
            return;
        }
    }
    m_EventSubscribers[eventIndex].push_back(newSub);
    std::cout << "[EVENTS] " << *newSub.OwnerName << " subscribed to " << m_EventNames[eventIndex] << " event successfully" << std::endl;
}

void EventManager::DesubscribeFromEvent(EventID event, const std::string& subOwnerName)
{
    size_t eventIndex{static_cast<size_t>(event)};
    auto& subscriberList{m_EventSubscribers[eventIndex]};
    for(size_t i{0} ; i < subscriberList.size() ; ++i)
    {
        if(subscriberList[i].OwnerName == nullptr) break;
        if(*subscriberList[i].OwnerName == subOwnerName)
        {
            // PrintEventSubscribers(eventIndex);
            // std::cout << "[EVENTS] Removing " << *subscriberList[i].OwnerName << " from subscribers to " << m_EventNames[eventIndex] << " event..." << std::endl;
            subscriberList[i] = {};
            // PrintEventSubscribers(eventIndex);
            SortEventSubscribers(eventIndex, i);
            // PrintEventSubscribers(eventIndex);
            std::cout << "[EVENTS] " << subOwnerName << " desubscribed from " << m_EventNames[eventIndex] << " event successfully" << std::endl;
            return;
        }
    }
    std::cout << "[EVENTS] Desubscribe error: Could not find subscriber from " << subOwnerName << " to " << m_EventNames[eventIndex] << " event!" << std::endl;
}

void EventManager::DispatchEvent(EventID event) const
{
    size_t eventIndex{static_cast<size_t>(event)};

    std::cout << "[EVENTS] Event dispatched: " << m_EventNames[eventIndex] << ". Notifying subscribers: ";
    for(const auto& sub : m_EventSubscribers[eventIndex])
    {
        if(sub.OwnerName == nullptr) break;
        std::cout << *sub.OwnerName << " ";
    }
    std::cout << "." << std::endl;

    for(const auto& sub : m_EventSubscribers[eventIndex])
    {
        if(sub.OwnerName == nullptr) break;
        sub.EventLogic(event);
    }
}

std::string EventManager::GetEventName(EventID event) const
{
    return m_EventNames[static_cast<size_t>(event)];
}

void EventManager::SetEventName(EventID event, const std::string& eventName)
{
    m_EventNames[static_cast<size_t>(event)] = eventName;
}