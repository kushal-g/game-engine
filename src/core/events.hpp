//
// Created by Kushal Garg on 12/11/26.
//

#ifndef ENGINECHALLENGEGRADER_EVENTS_HPP
#define ENGINECHALLENGEGRADER_EVENTS_HPP
#include <cstdint>
#include <functional>
#include <deque>
#include <set>
#include <unordered_set>

using EventType = int;
using SubscriberID = uint64_t;

namespace core {

    struct Event {
        EventType type;
        int payload;
    };

    struct Subscriber {
        SubscriberID subscriberId;
        bool isActive;
        std::function<void(const Event&)> callback;
        EventType eventType;
    };

    class EventQueue {
        std::deque<Event> queue;
        std::unordered_map<EventType, std::set<SubscriberID> > eventSubscribers;
        // we are using set<> as it keeps elements in ascending order. our intention is to dispatch in order of
        // subscription. Since subscriber ids are assigned incrementally, this will work
        std::vector<Subscriber> subscribers;

        public:
            SubscriberID subscribe(EventType type, std::function<void(const Event&)> callback);
            bool unsubscribe(SubscriberID id);
            void enqueue(Event event);
            std::size_t pending() const;
            std::size_t dispatch();
    };

}
#endif //ENGINECHALLENGEGRADER_EVENTS_HPP
