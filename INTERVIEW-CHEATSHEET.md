# EdgeFlow Interview Quick Reference

## 30-Second Pitch
"EdgeFlow is an IoT platform I built to prepare for technical interviews. It demonstrates C++17, templates, smart pointers, and STL containers with a working REST API for device management."

## Live Demo Script (2 minutes)

```bash
# Terminal 1: Start service
cd edgeflow-iot-platform/build
./bin/ingest_service

# Shows:
# - Template MessageQueue<T>
# - Smart pointer reference counts
# - System starting on port 8080

# Terminal 2: Test API
curl localhost:8080/health              # Health check
curl localhost:8080/devices             # Empty list
curl -X POST localhost:8080/devices     # Register device-1
curl localhost:8080/devices             # Shows ["device-1"]
```

## Interview Question Rapid Fire

### Q12: Explain Templates
"I implemented MessageQueue<T> as a generic thread-safe queue. The same code works for SensorReading objects and strings. Template instantiation happens at compile time."
**Show**: `services/ingest/include/message_queue.h`

### Q13: When Need Custom Destructor?
"When managing resources that aren't automatically cleaned up. In RestServer, I need to stop the HTTP server explicitly before destruction to avoid port leaks."
**Show**: `services/ingest/src/rest_server.cpp` lines 20-24

### Q14: Smart Pointers - Explain use_count()
"I use shared_ptr for DeviceManager because both main() and RestServer need access. The use_count() increases from 1 to 2 when RestServer is created, proving shared ownership."
**Show**: Run the binary and point to console output

### Q15: STL Container Example
"I used std::map for the device registry. It provides O(log n) lookups and automatic sorting of device IDs by key."
**Show**: `services/ingest/src/device_manager.cpp` lines 6-15

### Q16: How to Select STL Container?
"I chose std::map over std::unordered_map because:
1. Need sorted device IDs for reporting
2. Device count < 10K, so O(log n) is acceptable
3. Better cache locality for iteration"
**Show**: Comments in `device_manager.h` lines 37-41

### Q17: Sorting with Uniqueness
"std::map keys are already sorted and unique, so get_all_device_ids() just iterates without needing std::sort() + std::unique(). This is O(n) instead of O(n log n)."
**Show**: `services/ingest/src/device_manager.cpp` lines 28-39

## Code Highlights to Mention

### 1. Template Metaprogramming
```cpp
template <typename T>
class MessageQueue { /* ... */ };

// Works with any type:
MessageQueue<SensorReading> sensor_queue;
MessageQueue<std::string> message_queue;
```

### 2. Smart Pointer Mastery
```cpp
// Exclusive ownership
std::unique_ptr<RestServer> g_server = std::make_unique<RestServer>(...);

// Shared ownership
auto device_manager = std::make_shared<DeviceManager>();
std::cout << "Ref count: " << device_manager.use_count();  // Check refs
```

### 3. STL Container Selection
```cpp
// Chose map for sorted keys
std::map<std::string, std::shared_ptr<DeviceInfo>> devices_;

// vs unordered_map which would be O(1) but unsorted
// std::unordered_map<std::string, ...> devices_;  // NOT used
```

### 4. Thread Safety
```cpp
bool register_device(const Device& device) {
    std::lock_guard<std::mutex> lock(mutex_);  // RAII locking
    devices_[device.device_id] = std::make_shared<DeviceInfo>();
    return true;
}
```

### 5. Custom Destructor (RAII)
```cpp
~RestServer() {
    if (is_running_) {
        stop();  // Clean up HTTP server
    }
}
```

## Project Stats
- **Language**: C++17
- **Build System**: CMake 3.15+
- **Dependencies**: cpp-httplib (header-only), pthreads
- **LOC**: ~500 lines
- **Build Time**: 3 seconds
- **Components**: 3 classes, 3 headers, 3 source files

## Key Differentiators
1. ✅ **Working Code**: Not just theory, it runs and serves HTTP
2. ✅ **Interview Focused**: Every class answers specific questions
3. ✅ **Modern C++**: Uses C++17 features, smart pointers, move semantics
4. ✅ **Production Patterns**: Thread-safe, RAII, dependency injection
5. ✅ **Testable**: REST API can be curled to verify behavior

## If Asked to Extend It
"I can add:
- Unit tests with Google Test
- Protocol Buffers for binary serialization
- Docker containerization
- MQTT for IoT device communication
- Kubernetes deployment
- gRPC for service-to-service communication"

## Weakness Questions

**Q: Why not use Protocol Buffers?**
"I started with it but encountered namespace issues with protobuf 3.21. For interview purposes, simple structs demonstrate the same concepts - OOP, smart pointers, STL - without build complexity. In production, I'd use protobuf or flatbuffers."

**Q: Why not async I/O?**
"cpp-httplib uses thread-per-request which is simple and sufficient for demos. For production scale, I'd use asio or libuv for async I/O with an event loop."

**Q: Where are the tests?**
"I focused on demonstrating core C++ concepts first. Next step is adding Google Test for unit tests and integration tests. The architecture is designed for testability with dependency injection."

## Resume Bullet Points
```
• Developed EdgeFlow IoT platform in C++17 with REST API for device management
• Implemented template-based thread-safe message queue demonstrating generic programming
• Designed using smart pointers (unique_ptr, shared_ptr) and STL containers (map, vector)
• Built with CMake, follows RAII and dependency injection patterns
```

## GitHub README Snippet
```markdown
# EdgeFlow IoT Platform

C++17 IoT device management platform demonstrating modern C++ practices:
- **Template metaprogramming**: Generic MessageQueue<T>
- **Smart pointers**: unique_ptr, shared_ptr with reference counting
- **STL containers**: map for O(log n) sorted device registry
- **Thread safety**: Mutex-protected shared resources
- **REST API**: HTTP endpoints for device registration and querying

## Quick Start
\`\`\`bash
mkdir build && cd build
cmake .. && make
./bin/ingest_service
# Test: curl localhost:8080/health
\`\`\`
```

---

## Final Checklist Before Interview

- [x] Can build from scratch in < 5 minutes
- [x] Can explain every design decision
- [x] Know exact line numbers for key concepts
- [x] Tested all REST endpoints
- [x] Understand reference counting behavior
- [x] Can articulate STL container trade-offs
- [x] Ready to live-code similar patterns

**You're ready!** 🚀
