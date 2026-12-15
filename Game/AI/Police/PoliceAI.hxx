#pragma once
#include "PoliceWorld.hxx"
#include <optional>
namespace Game::AI::Police {
class PoliceAI {
public:
 PoliceAI(EntityId officer, IPoliceWorld& world, PoliceConfig config={});
 void Tick(float dt);
 void SetPatrolDestination(Vec3 point);
 void RespondTo(const CrimeEvent& event);
 void Investigate(Vec3 point);
 void StartPursuit(EntityId suspect);
 void ReportLostVisual();
 void BeginArrest(EntityId suspect);
 void BeginTransport(EntityId suspect);
 void ReturnToPost(Vec3 post);
 void Disable();
 PoliceState State() const noexcept{return state_;}
 EntityId Officer() const noexcept{return officer_;}
private:
 void SetState(PoliceState s);
 void UpdatePursuit(float dt);
 EntityId officer_; IPoliceWorld& world_; PoliceConfig config_;
 PoliceState state_{PoliceState::Idle}; EntityId suspect_{};
 Vec3 destination_{}, lastKnown_{}; float elapsed_{}, unseen_{}, searchElapsed_{};
};
}