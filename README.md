# EdgeFlow IoT Platform

A modern cloud-native IoT edge computing platform for real-time sensor data processing with high-performance C++, microservices architecture, and production-grade observability.

## 🚀 Project Overview

**EdgeFlow** demonstrates cutting-edge software engineering practices combining:
- **High-Performance C++** with modern features (C++17/20/23)
- **Multi-protocol device integration** (MQTT, Bluetooth, Serial)
- **RESTful microservices** transitioning to gRPC
- **Production observability** (metrics, logging, tracing)
- **Cloud-native deployment** (Docker, Kubernetes)

## 🏗️ Architecture

```
┌─────────────────────────────────────────────────────────┐
│                  REST API Gateway                        │
│           (cpp-httplib, C++ microservice)               │
└───────────────┬─────────────────────────────────────────┘
                │
        ┌───────┴────────┐
        │                │
┌───────▼──────┐  ┌─────▼────────┐
│ Ingest Svc   │  │  Query Svc   │
│  (C++)       │  │   (C++)      │
│ • MQTT       │  │ • Database   │
│ • Protobuf   │  │ • Analytics  │
└──────┬───────┘  └──────┬───────┘
       │                 │
       │ Message Queue   │
       │ (Thread-safe)   │
       │                 │
┌──────▼─────────────────▼────────┐
│         Database Layer          │
│    (MySQL/SQLite + Cache)       │
└─────────────────────────────────┘
```

## 🎯 Current Status (Week 0)

### ✅ Completed
- [x] Project structure initialized
- [x] Interview preparation complete (all technical Q&A filled)
- [x] Documentation framework

### 🚧 In Progress (Day 1-3)
- [ ] CMake build system
- [ ] REST API endpoints (cpp-httplib)
- [ ] MQTT client integration
- [ ] Template message queue
- [ ] Unit test framework

### 📋 Upcoming (Week 1)
- Multi-threading with condition variables
- Smart pointer refactoring (unique_ptr, shared_ptr)
- STL container showcase
- Protocol Buffers integration
- Docker containerization

## 🛠️ Technology Stack

### Phase 1: Foundation (Weeks 0-3)
- **Language:** C++17/20 with modern features
- **Build System:** CMake (transitioning to Bazel in Phase 2)
- **REST Framework:** cpp-httplib (header-only)
- **MQTT:** Eclipse Paho C++
- **Protocol:** Protocol Buffers v3
- **Database:** SQLite/MySQL with connection pooling
- **Testing:** Google Test + Google Mock
- **CI/CD:** GitHub Actions
- **Containerization:** Docker multi-stage builds

### Phase 2: Modern Stack (Weeks 4-6)
- **Build System:** Bazel
- **RPC:** gRPC
- **C++ Features:** Ranges, Coroutines, Concepts (C++20/23)
- **Orchestration:** Kubernetes + Helm
- **Service Mesh:** Linkerd (mTLS)

### Phase 3: Production Grade (Weeks 7-12)
- **Observability:** Prometheus, Grafana, Jaeger, OpenTelemetry
- **Messaging:** NATS JetStream
- **Performance:** Lock-free structures, SIMD
- **ML:** ONNX Runtime
- **GitOps:** ArgoCD
- **Chaos:** Chaos Mesh

## 🚀 Quick Start

### Prerequisites
```bash
# Install dependencies (Ubuntu/Debian)
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libssl-dev \
    libpaho-mqttpp-dev \
    libgtest-dev \
    protobuf-compiler \
    libprotobuf-dev
```

### Build
```bash
# Clone repository
git clone https://github.com/yourusername/edgeflow-iot-platform.git
cd edgeflow-iot-platform

# Build with CMake
mkdir build && cd build
cmake ..
make -j$(nproc)

# Run tests
ctest --output-on-failure
```

### Run
```bash
# Start ingestion service
./build/services/ingest/ingest_service

# In another terminal, start query service
./build/services/query/query_service

# Test REST API
curl -X POST http://localhost:8080/devices \
  -H "Content-Type: application/json" \
  -d '{"device_id": "sensor-001", "type": "temperature"}'
```

## 📊 Features

### ✅ Implemented
- Template-based message queue with thread safety
- Smart pointer resource management
- STL container optimization examples
- Custom RAII wrappers

### 🚧 In Development
- REST API endpoints
- MQTT device integration
- Protocol Buffer parsing
- Database connection pooling

### 📋 Planned
- Multi-threading patterns (producer-consumer)
- Performance benchmarks
- Observability stack integration
- Kubernetes deployment

## 🎓 Learning Objectives

This project demonstrates:
1. **Modern C++:** Smart pointers, RAII, STL mastery, templates
2. **Concurrency:** Multi-threading, lock-free structures, atomics
3. **System Design:** Microservices, message queues, caching
4. **DevOps:** CI/CD, Docker, Kubernetes, monitoring
5. **Production Engineering:** Logging, metrics, tracing, chaos engineering

## 📝 Project Evolution

### Week-by-Week Progress
- **Week 0-1:** CMake + REST + MQTT + Basic features
- **Week 2-3:** Database + Observability + CI/CD + Docker
- **Week 4-6:** Bazel + gRPC + C++20/23 + Kubernetes
- **Week 7-12:** Performance + Chaos + ML + GitOps

## 🤝 Contributing

This is a personal learning project, but suggestions and code reviews are welcome!

## 📄 License

MIT License - See LICENSE file for details

## 🔗 Links

- **Documentation:** [docs/architecture.md](docs/architecture.md)
- **API Reference:** Coming soon
- **Blog Posts:** Coming soon

---

**Status:** 🟢 Active Development  
**Interview Ready:** Week 2  
**Production Ready:** Week 12
