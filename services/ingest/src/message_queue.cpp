#include "message_queue.h"

// Template implementation in header file
// This file is a placeholder for explicit template instantiations if needed

namespace edgeflow {

// Explicit template instantiations for common types
// This improves compile times and reduces code bloat

// For Protocol Buffer messages
#include "sensor.pb.h"
template class MessageQueue<sensor::SensorReading>;

// For strings
template class MessageQueue<std::string>;

}  // namespace edgeflow
