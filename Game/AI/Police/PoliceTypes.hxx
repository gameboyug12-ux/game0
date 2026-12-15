#pragma once
#include <cstdint>
#include <cmath>

namespace Game::AI::Police {
using EntityId = std::uint64_t;
using IncidentId = std::uint64_t;
using UnitId = std::uint64_t;

struct Vec3 { float x{}, y{}, z{}; };
inline float DistanceSquared(const Vec3& a, const Vec3& b) noexcept {
    const float dx=a.x-b.x, dy=a.y-b.y, dz=a.z-b.z;
    return dx*dx+dy*dy+dz*dz;
}
enum class PoliceState : std::uint8_t { Idle, Patrol, Respond, Investigate, Pursuit, Search, Arrest, Transport, ReturnToPost, Disabled };
enum class UnitType : std::uint8_t { Officer, PatrolCar, SWAT, Helicopter };
enum class IncidentType : std::uint8_t { Disturbance, Theft, Assault, Robbery, Shooting, VehicleCrime, WantedSuspect };
enum class IncidentPriority : std::uint8_t { Low, Normal, High, Critical };
enum class IncidentStatus : std::uint8_t { Pending, Assigned, Active, Resolved, Cancelled };

struct CrimeEvent {
    IncidentId id{};
    IncidentType type{IncidentType::Disturbance};
    IncidentPriority priority{IncidentPriority::Normal};
    Vec3 position{};
    EntityId suspect{};
    float reportedAt{};
};
struct SuspectObservation {
    EntityId entity{};
    Vec3 position{};
    Vec3 velocity{};
    bool visible{};
    float confidence{};
};
struct PoliceConfig {
    float perceptionInterval{0.15f};
    float suspectMemorySeconds{12.0f};
    float searchDurationSeconds{25.0f};
    float arrestRange{2.0f};
    float searchRadius{18.0f};
};
}
