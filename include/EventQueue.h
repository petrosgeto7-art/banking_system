/*
 * EventQueue.h — Min-Heap Priority Queue for Simulation Events
 * ================================================================
 * Schedules timed events (spawn, remove, field toggle) in timestamp order.
 *
 * Why priority queue?
 *   Events must fire in chronological order regardless of insertion order.
 *   Min-heap: O(log n) insert, O(log n) extract-min.
 *   Alternative sorted array: O(n) insert, O(1) extract.
 *   Heap is superior for frequent insertions.
 *
 * Implementation uses std::priority_queue with custom comparator.
 */
#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

#include <queue>
#include <vector>
#include <functional>

enum class EventType {
    SPAWN_PARTICLE,
    REMOVE_PARTICLE,
    TOGGLE_FIELD,
    SNAPSHOT,
    CUSTOM
};

struct SimulationEvent {
    float timestamp;
    EventType type;
    int targetId;
    float x, y;
    float mass;
    int order;

    SimulationEvent(float t, EventType type, int id = -1,
                    float x = 0, float y = 0, float mass = 10.0f)
        : timestamp(t), type(type), targetId(id), x(x), y(y), mass(mass), order(0) {}

    bool operator>(const SimulationEvent& other) const {
        if (timestamp == other.timestamp) return order > other.order;
        return timestamp > other.timestamp;
    }
};

class EventQueue {
private:
    std::priority_queue<SimulationEvent, std::vector<SimulationEvent>,
                       std::greater<SimulationEvent>> heap_;
    int counter_;

public:
    EventQueue() : counter_(0) {}

    /** Add event. O(log n). */
    void push(SimulationEvent event) {
        event.order = counter_++;
        heap_.push(event);
    }

    /** Remove and return earliest event. O(log n). */
    SimulationEvent pop() {
        SimulationEvent top = heap_.top();
        heap_.pop();
        return top;
    }

    /** View earliest event without removing. O(1). */
    const SimulationEvent& peek() const {
        return heap_.top();
    }

    /** Pop all events with timestamp <= currentTime. O(k log n). */
    std::vector<SimulationEvent> processUntil(float currentTime) {
        std::vector<SimulationEvent> fired;
        while (!heap_.empty() && heap_.top().timestamp <= currentTime) {
            fired.push_back(heap_.top());
            heap_.pop();
        }
        return fired;
    }

    bool empty() const { return heap_.empty(); }
    int size() const { return (int)heap_.size(); }

    void clear() {
        while (!heap_.empty()) heap_.pop();
        counter_ = 0;
    }
};

#endif
