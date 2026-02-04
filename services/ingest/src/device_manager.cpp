#include "device_manager.h"
#include <algorithm>

namespace edgeflow {

bool DeviceManager::register_device(const Device& device) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    // Q15: Using std::map for O(log n) lookup and automatic sorting
    auto info = std::make_shared<DeviceInfo>();
    info->device = device;
    info->is_active = true;
    
    devices_[device.device_id] = info;
    return true;
}

std::shared_ptr<DeviceInfo> DeviceManager::get_device(const std::string& device_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = devices_.find(device_id);
    if (it != devices_.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<std::string> DeviceManager::get_all_device_ids() const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    // Q17: std::map keys are already sorted and unique
    std::vector<std::string> ids;
    ids.reserve(devices_.size());
    
    for (const auto& pair : devices_) {
        ids.push_back(pair.first);
    }
    
    return ids;
}

size_t DeviceManager::get_device_count() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return devices_.size();
}

}  // namespace edgeflow
