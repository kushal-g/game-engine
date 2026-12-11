#include <core/events.hpp>
#include <utility>

namespace core {
    SubscriberID EventQueue::subscribe(EventType type, std::function<void(const Event &)> callback) {
        SubscriberID newSubscriberId = this->subscribers.size();
        this->subscribers.push_back({
            .subscriberId = newSubscriberId,
            .isActive = true,
            .callback = std::move(callback),
            .eventType = type
        });

        this->eventSubscribers[type].insert(newSubscriberId);
        return newSubscriberId;
    }

    void EventQueue::enqueue(Event event) {
        this->queue.push_back(event);
    }

    bool EventQueue::unsubscribe(SubscriberID id) {
        Subscriber &subscriber = this->subscribers[id];
        if (!subscriber.isActive) {
            return false;
        }
        subscriber.isActive = false;
        this->eventSubscribers[subscriber.eventType].erase(id);
        return true;
    }

    std::size_t EventQueue::pending() const {
        return this->queue.size();
    }

    std::size_t EventQueue::dispatch() {
        size_t eventsProcessed = 0;
        const auto numEventsToProcess = this->queue.size();

        while (eventsProcessed != numEventsToProcess) {
            auto event = this->queue.front();

            for (auto &subscriberId : this->eventSubscribers[event.type]) {
                this->subscribers[subscriberId].callback(event);
            }
            eventsProcessed++;
            this->queue.pop_front();
        }

        return eventsProcessed;
    }
}
