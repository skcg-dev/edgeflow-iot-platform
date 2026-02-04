#pragma once

#include <string>
#include <map>
#include <vector>
#include <memory>
#include <mutex>

namespace edgeflow {

// Simple device structure for interview demo
struct Device {
    std::string device_id;
    std::string name;
    std::string type;
};

struct DeviceInfo {
    Device device;
    bool is_active{true};
    int64_t last_seen_ms{0};
};

// Demonstrates Q15-Q17: STL container selection
class DeviceManager {
public:
    DeviceManager() = default;
    ~DeviceManager() = default;

    bool register_device(const Device& device);
    std::shared_ptr<DeviceInfo> get_device(const std::string& device_id) const;
    std::vector<std::string> get_all_device_ids() const;
    size_t get_device_count() const;

private:
    mutable std::mutex mutex_;
    std::map<std::string, std::shared_ptr<DeviceInfo>> devices_;
};

}  // namespace edgeflow
