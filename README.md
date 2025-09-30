# EchoStrike - Electronic Warfare Simulation

## Overview

EchoStrike is a comprehensive C++20 electronic warfare simulation that demonstrates modern radar systems, aircraft behavior, and sophisticated electronic jamming techniques using DRFM (Digital Radio Frequency Memory) technology.

## Features

### ✅ **Phase 1: Foundation & Core Data Structures**
- **Vector2D Class**: Complete 2D mathematics with C++20 features
- **RadarTarget Interface**: Polymorphic design with RAII principles
- **Aircraft Implementation**: Full aircraft behavior with movement and state management
- **SimulationEngine**: Thread-safe target management with smart pointers

### ✅ **Phase 2: Core Radar-Jamming Logic**
- **Radar System**: Pulse emission, echo processing, and range calculation
- **DRFM Jamming**: Multiple false targets at different apparent ranges
- **Electronic Warfare**: False targets appearing 1.5-5km beyond actual positions
- **Real-Time Detection**: Radar identifies "JAMMING DETECTED - false target"

### ✅ **Phase 3: Dynamics & Visualization**
- **Console Display**: 120x30 ASCII grid with 1km/character scale
- **Frame-Based Animation**: Real-time aircraft movement visualization
- **Visual Radar Cycles**: `*` pulses, `+` echoes, `X` jammed echoes
- **Real-Time Battlefield**: Multiple aircraft with distinct flight patterns

### ✅ **Phase 4: Advanced Concurrency**
- **ThreadSafeQueue**: Mutex-protected queue with condition variables
- **Background Processing**: Separate std::thread for radar echo processing
- **Asynchronous Operations**: Queue-based communication between threads
- **Thread Safety**: Proper cleanup and resource management

## Electronic Warfare Demonstration

The simulation demonstrates **DRFM jamming** where:
- **F-35 Lightning II** creates **4 echoes**: 1 real + 3 false targets
- **False targets appear at greater ranges**: 51.2km, 52.5km, 53.7km vs actual 49.7km
- **Radar detects deception**: Shows "JAMMING DETECTED - false target" messages

## Modern C++ Features Demonstrated

### Core Language Features
- **C++20 Standard**: Constexpr functions, enhanced type safety
- **RAII Principles**: Smart pointers throughout (std::unique_ptr, std::shared_ptr)
- **Move Semantics**: Efficient resource transfer
- **Polymorphism**: Virtual interfaces with proper inheritance

### Advanced Features
- **Multithreading**: std::thread, std::mutex, std::condition_variable, std::atomic
- **Template Metaprogramming**: ThreadSafeQueue<T> works with any type
- **Exception Safety**: Proper cleanup in destructors
- **Signal Handling**: Graceful Ctrl+C handling for thread cleanup

## File Structure & Learning Path

### Foundation Files
1. **`Vector2D.h/cpp`** - Mathematical foundation (vectors, positions, velocities)
2. **`RadarTarget.h`** - Interface definition for radar-detectable objects
3. **`Aircraft.h/cpp`** - Aircraft implementation with movement and jamming

### Core Systems
4. **`Radar.h/cpp`** - Radar system for detection and pulse emission
5. **`SimulationEngine.h/cpp`** - Manages all objects in the simulation
6. **`Display.h/cpp`** - Console-based visualization system

### Advanced Features
7. **`ThreadSafeQueue.h`** - Thread-safe communication for multithreading
8. **`main.cpp`** - Main simulation loop tying everything together

### Documentation
9. **`OBSERVATIONS.md`** - Detailed code analysis and learning observations
10. **`.gitignore`** - Proper exclusion of build files

## Building and Running

### Prerequisites
- C++20 compatible compiler (GCC 10+, Clang 10+, MSVC 19.29+)
- CMake 3.16 or higher
- Git

### Build Instructions
```bash
# Clone and navigate to project
git clone <repository-url>
cd echostrike

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build the project
make

# Run the simulation
./bin/EchoStrike
```

### Controls
- **Automatic**: Simulation runs for ~150 frames showing complete radar cycle
- **Interactive**: Press Ctrl+C to exit early
- **Visual**: Watch real-time console display of aircraft movement and radar detection

## Learning Outcomes

### For C++ Beginners
1. **Object-Oriented Programming**: Classes, inheritance, polymorphism
2. **Modern C++ Syntax**: Smart pointers, move semantics, RAII
3. **Basic Algorithms**: Vector mathematics, coordinate systems
4. **Code Organization**: Header/implementation separation

### For Intermediate Developers
1. **Design Patterns**: Factory, Strategy, Observer patterns
2. **Template Programming**: Generic ThreadSafeQueue implementation
3. **Resource Management**: Memory management without leaks
4. **Error Handling**: Exception safety and defensive programming

### For Advanced Developers
1. **Multithreading**: Thread safety, synchronization primitives
2. **Performance Optimization**: Lock-free algorithms where possible
3. **System Architecture**: Complex system coordination
4. **Real-Time Systems**: Frame-based animation and timing

## Electronic Warfare Concepts

### DRFM (Digital Radio Frequency Memory) Jamming
- **Capture**: Incoming radar pulses are digitized and stored
- **Modify**: Pulses are delayed and modified to create false targets
- **Transmit**: Modified pulses are retransmitted to confuse radar
- **Effect**: Radar sees multiple targets where only one aircraft exists

### Range Deception
- **Principle**: Delayed echoes appear farther away than actual position
- **Implementation**: Artificial time delays in echo responses
- **Result**: Radar calculates incorrect target positions and ranges

## Performance Characteristics

- **Memory Efficient**: Smart pointers prevent memory leaks
- **Thread Safe**: Proper synchronization for concurrent access
- **Real-Time Capable**: Frame-based processing for smooth animation
- **Scalable**: Architecture supports additional object types and systems

## Future Extensions

The modular architecture makes it easy to add:
- **Missile systems** with their own radar signatures
- **Ship-based radar** with different detection characteristics
- **Ground-based air defense** systems
- **Weather effects** on radar propagation
- **3D visualization** with SDL/OpenGL
- **Network multiplayer** capabilities

---

**EchoStrike** successfully demonstrates production-quality C++ while providing an educational and visually compelling electronic warfare simulation!