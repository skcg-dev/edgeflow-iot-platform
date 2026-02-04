#pragma once

#include <string>
#include <memory>
#include "httplib.h"
#include "message_queue.h"
#include "device_manager.h"

namespace edgeflow {

// Simple sensor reading structure
struct SensorReading {
    std::string device_id;
    int64_t timestamp_ms;
    float value;
    std::string unit;
};

// Demonstrates Q13-Q14: Smart pointers and custom destructors
class RestServer {
public:
    explicit RestServer(
        int port,
        std::shared_ptr<DeviceManager> device_manager,
        std::shared_ptr<MessageQueue<SensorReading>> message_queue
    );

    // Q13: Custom destructor for cleanup
    ~RestServer();

    void start();
    void stop();

private:
    void setup_routes();

    int port_;
    std::unique_ptr<httplib::Server> server_;  // Q14: unique_ptr
    std::shared_ptr<DeviceManager> device_manager_;  // Q14: shared_ptr
    std::shared_ptr<MessageQueue<SensorReading>> message_queue_;
    bool is_running_{false};
};

}  // namespace edgeflow
