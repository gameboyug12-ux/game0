#pragma once
#include "PoliceTypes.hxx"
namespace Game::AI::Police {
class IPoliceWorld {
public:
 virtual ~IPoliceWorld()=default;
 virtual bool IsEntityValid(EntityId) const=0;
 virtual Vec3 GetPosition(EntityId) const=0;
 virtual bool CanSee(EntityId observer, EntityId target) const=0;
 virtual bool CanHear(EntityId observer, const Vec3& point) const=0;
 virtual void MoveTo(EntityId entity,const Vec3& point)=0;
 virtual bool HasReached(EntityId entity,const Vec3& point,float tolerance) const=0;
 virtual void StopMovement(EntityId entity)=0;
 virtual bool TryArrest(EntityId officer,EntityId suspect)=0;
 virtual void StartTransport(EntityId officer,EntityId suspect)=0;
};
}