#include "rest_server.h"
#include <iostream>
#include <sstream>

namespace edgeflow {

RestServer::RestServer(
    int port,
    std::shared_ptr<DeviceManager> device_manager,
    std::shared_ptr<MessageQueue<SensorReading>> message_queue)
    : port_(port)
    , server_(std::make_unique<httplib::Server>())  // Q14: make_unique
    , device_manager_(device_manager)
    , message_queue_(message_queue)
{
    setup_routes();
}

// Q13: Custom destructor ensures server stops cleanly
RestServer::~RestServer() {
    if (is_running_) {
        stop();
    }
}

void RestServer::setup_routes() {
    server_->Get("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("{\"status\":\"ok\"}", "application/json");
    });

    server_->Post("/devices", [this](const httplib::Request& req, httplib::Response& res) {
        // Simplified JSON parsing for demo
        Device device;
        device.device_id = "device-" + std::to_string(device_manager_->get_device_count() + 1);
        device.name = "IoT Device";
        device.type = "sensor";
        
        device_manager_->register_device(device);
        
        res.set_content("{\"success\":true,\"device_id\":\"" + device.device_id + "\"}", 
                        "application/json");
    });

    server_->Get("/devices", [this](const httplib::Request&, httplib::Response& res) {
        auto ids = device_manager_->get_all_device_ids();
        
        std::ostringstream oss;
        oss << "{\"devices\":[";
        for (size_t i = 0; i < ids.size(); ++i) {
            oss << "\"" << ids[i] << "\"";
            if (i < ids.size() - 1) oss << ",";
        }
        oss << "],\"count\":" << ids.size() << "}";
        
        res.set_content(oss.str(), "application/json");
    });

    server_->Post("/readings", [this](const httplib::Request& req, httplib::Response& res) {
        SensorReading reading;
        reading.device_id = "demo-device";
        reading.timestamp_ms = std::chrono::system_clock::now().time_since_epoch().count() / 1000000;
        reading.value = 25.5f;
        reading.unit = "celsius";
        
        message_queue_->push(reading);
        
        res.set_content("{\"success\":true}", "application/json");
    });
}

void RestServer::start() {
    is_running_ = true;
    std::cout << "Starting REST server on port " << port_ << std::endl;
    server_->listen("0.0.0.0", port_);
}

void RestServer::stop() {
    if (is_running_) {
        server_->stop();
        is_running_ = false;
    }
}

}  // namespace edgeflow
