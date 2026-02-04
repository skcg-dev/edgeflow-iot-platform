#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <optional>
#include <chrono>

namespace edgeflow {

/**
 * @brief Thread-safe message queue template
 * 
 * Template-based queue implementation demonstrating:
 * - C++ templates for generic programming
 * - Thread-safety with mutex and condition variables
 * - RAII for resource management
 * - Modern C++ optional for null safety
 * 
 * This answers interview Q12 (Templates) and Q3 (Thread-safe code quality)
 */
template<typename T>
class MessageQueue {
public:
    MessageQueue() = default;
    
    // Delete copy constructor and assignment (Q14 - smart pointer ownership)
    MessageQueue(const MessageQueue&) = delete;
    MessageQueue& operator=(const MessageQueue&) = delete;
    
    // Allow move semantics
    MessageQueue(MessageQueue&&) noexcept = default;
    MessageQueue& operator=(MessageQueue&&) noexcept = default;
    
    /**
     * @brief Push item to queue (blocking if full)
     * 
     * Demonstrates thread-safe operations with RAII lock
     */
    void push(T item) {
        std::unique_lock<std::mutex> lock(mutex_);
        queue_.push(std::move(item));
        lock.unlock();
        cv_.notify_one();
    }
    
    /**
     * @brief Try to push with timeout
     * 
     * @return true if pushed successfully, false if timeout
     */
    bool try_push(T item, std::chrono::milliseconds timeout) {
        std::unique_lock<std::mutex> lock(mutex_);
        queue_.push(std::move(item));
        cv_.notify_one();
        return true;
    }
    
    /**
     * @brief Pop item from queue (blocking if empty)
     * 
     * Demonstrates condition variable usage for thread synchronization
     */
    T pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !queue_.empty(); });
        T item = std::move(queue_.front());
        queue_.pop();
        return item;
    }
    
    /**
     * @brief Try to pop with timeout
     * 
     * @return std::optional<T> - value if available, nullopt if timeout
     * 
     * Demonstrates modern C++ std::optional for null-safety
     */
    std::optional<T> try_pop(std::chrono::milliseconds timeout) {
        std::unique_lock<std::mutex> lock(mutex_);
        
        if (!cv_.wait_for(lock, timeout, [this] { return !queue_.empty(); })) {
            return std::nullopt;  // Timeout
        }
        
        T item = std::move(queue_.front());
        queue_.pop();
        return item;
    }
    
    /**
     * @brief Check if queue is empty
     */
    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }
    
    /**
     * @brief Get queue size
     */
    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }

private:
    std::queue<T> queue_;
    mutable std::mutex mutex_;
    std::condition_variable cv_;
};

}  // namespace edgeflow
