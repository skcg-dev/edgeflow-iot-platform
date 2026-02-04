#include <iostream>
#include <csignal>
#include <memory>
#include "rest_server.h"
#include "device_manager.h"
#include "message_queue.h"

// Q14: Demonstrating smart pointer usage throughout
using namespace edgeflow;

std::unique_ptr<RestServer> g_server;

void signal_handler(int signal) {
    std::cout << "Shutting down..." << std::endl;
    if (g_server) {
        g_server->stop();
    }
    exit(0);
}

int main() {
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    std::cout << "EdgeFlow Ingest Service - Interview Demo Project\n";
    std::cout << "================================================\n\n";
    std::cout << "Demonstrates:\n";
    std::cout << "- Q12: Template MessageQueue<T>\n";
    std::cout << "- Q13: Custom destructors in RestServer\n";
    std::cout << "- Q14: Smart pointers (unique_ptr, shared_ptr, use_count)\n";
    std::cout << "- Q15-17: STL containers (std::map for device registry)\n\n";

    // Q14: Create shared resources
    auto device_manager = std::make_shared<DeviceManager>();
    auto message_queue = std::make_shared<MessageQueue<SensorReading>>();

    std::cout << "DeviceManager ref count: " << device_manager.use_count() << "\n";
    std::cout << "MessageQueue ref count: " << message_queue.use_count() << "\n\n";

    // Q14: Create server with unique_ptr
    g_server = std::make_unique<RestServer>(8080, device_manager, message_queue);

    std::cout << "After creating RestServer:\n";
    std::cout << "DeviceManager ref count: " << device_manager.use_count() << "\n";
    std::cout << "MessageQueue ref count: " << message_queue.use_count() << "\n\n";

    std::cout << "Starting server on http://0.0.0.0:8080\n";
    std::cout << "Try: curl http://localhost:8080/health\n\n";

    // This blocks until stopped
    g_server->start();

    return 0;
}
