#pragma once
#include "PoliceTypes.hxx"
#include <unordered_map>
#include <vector>
namespace Game::AI::Police {
struct IncidentRecord { CrimeEvent event; IncidentStatus status{IncidentStatus::Pending}; UnitId assignedUnit{}; };
class PoliceDispatch {
public:
 bool SubmitIncident(const CrimeEvent& e);
 bool AssignUnit(IncidentId incident,UnitId unit);
 bool SetStatus(IncidentId incident,IncidentStatus status);
 const IncidentRecord* Find(IncidentId id) const;
 std::vector<IncidentRecord> Pending() const;
private: std::unordered_map<IncidentId,IncidentRecord> incidents_;
};
}