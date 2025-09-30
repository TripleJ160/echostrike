#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <optional>

/**
 * @brief Thread-safe queue for radar echo processing
 *
 * This is the "communication channel" between the main simulation thread and
 * the radar processing thread. It allows safe passing of RadarEcho objects
 * between threads without data races or corruption.
 *
 * This class demonstrates:
 * - Thread-safe operations with std::mutex (prevents race conditions)
 * - Condition variables for thread synchronization (efficient waiting)
 * - RAII principles with proper locking (automatic unlock when scope ends)
 * - Modern C++ concurrency features (C++11 threading primitives)
 * - Template programming (works with any data type)
 *
 * Phase 4: Advanced multithreading implementation
 *
 * Why we need thread-safe communication:
 * - Main thread: Handles simulation, user input, display updates
 * - Radar thread: Processes echoes, calculates ranges, intensive computations
 * - Need safe way to pass data between them without conflicts
 * - Queue allows "fire and forget" - main thread doesn't wait for processing
 *
 * Real-world analogy: Like a mailbox - one person puts letters in, postal worker takes them out, both can work independently.
 */
template<typename T>
class ThreadSafeQueue {
public:
    /**
     * @brief Constructor
     */
    ThreadSafeQueue() = default;

    /**
     * @brief Destructor
     */
    ~ThreadSafeQueue() = default;

    // Disable copying, enable moving
    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue(ThreadSafeQueue&&) noexcept = default;
    ThreadSafeQueue& operator=(ThreadSafeQueue&&) noexcept = default;

    /**
     * @brief Push an item to the queue (thread-safe)
     * @param item Item to push
     *
     * Producer thread calls this to add items to the queue.
     * Automatically notifies any waiting consumer threads.
     *
     * Thread safety: Uses std::lock_guard (RAII - automatically unlocks)
     * Performance: Uses move semantics to avoid unnecessary copies
     * Synchronization: Notifies waiting threads when item is added
     */
    void push(T item) {
        std::lock_guard<std::mutex> lock(m_mutex);  // RAII: locks mutex, auto-unlocks at scope end
        m_queue.push(std::move(item));              // Move item into queue (no copying)
        m_condition.notify_one();                   // Wake up one waiting thread
    }

    /**
     * @brief Pop an item from the queue (thread-safe, blocking)
     * @return Item from queue, or std::nullopt if queue is empty and closed
     *
     * Consumer thread calls this to get items from the queue.
     * Blocks (waits) if queue is empty until item is available.
     *
     * Thread safety: Uses std::unique_lock (can be unlocked during wait)
     * Synchronization: Waits efficiently using condition_variable
     * Graceful shutdown: Returns nullopt when queue is closed
     */
    std::optional<T> pop() {
        std::unique_lock<std::mutex> lock(m_mutex);  // Can unlock during wait

        // Wait for item to become available or queue to be closed
        m_condition.wait(lock, [this]() {
            return !m_queue.empty() || m_closed;    // Lambda capture of 'this'
        });

        if (m_closed && m_queue.empty()) {
            return std::nullopt;  // Queue closed and empty
        }

        T item = std::move(m_queue.front());        // Move item out of queue
        m_queue.pop();                              // Remove from underlying queue
        return item;                                // Return the item
    }

    /**
     * @brief Try to pop an item from the queue (non-blocking)
     * @return Item from queue, or std::nullopt if queue is empty
     */
    std::optional<T> tryPop() {
        std::lock_guard<std::mutex> lock(m_mutex);

        if (m_queue.empty()) {
            return std::nullopt;
        }

        T item = std::move(m_queue.front());
        m_queue.pop();
        return item;
    }

    /**
     * @brief Check if queue is empty (thread-safe)
     * @return true if queue is empty
     */
    bool empty() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.empty();
    }

    /**
     * @brief Get queue size (thread-safe)
     * @return Number of items in queue
     */
    size_t size() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.size();
    }

    /**
     * @brief Clear all items from queue (thread-safe)
     */
    void clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        std::queue<T> empty;
        std::swap(m_queue, empty);
    }

    /**
     * @brief Close the queue (no more items can be added)
     * This will cause all waiting pop() calls to return std::nullopt
     */
    void close() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_closed = true;
        m_condition.notify_all();  // Wake up all waiting threads
    }

    /**
     * @brief Check if queue is closed
     * @return true if queue is closed
     */
    bool isClosed() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_closed;
    }

private:
    mutable std::mutex m_mutex;              // Protects queue access
    std::condition_variable m_condition;     // For thread synchronization
    std::queue<T> m_queue;                   // Underlying queue
    bool m_closed{false};                    // Whether queue is closed
};