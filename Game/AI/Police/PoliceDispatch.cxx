#include "PoliceDispatch.hxx"
namespace Game::AI::Police {
bool PoliceDispatch::SubmitIncident(const CrimeEvent& e){if(!e.id||incidents_.contains(e.id))return false;incidents_.emplace(e.id,IncidentRecord{e});return true;}
bool PoliceDispatch::AssignUnit(IncidentId id,UnitId u){auto i=incidents_.find(id);if(i==incidents_.end()||!u||i->second.status!=IncidentStatus::Pending)return false;i->second.assignedUnit=u;i->second.status=IncidentStatus::Assigned;return true;}
bool PoliceDispatch::SetStatus(IncidentId id,IncidentStatus s){auto i=incidents_.find(id);if(i==incidents_.end())return false;i->second.status=s;return true;}
const IncidentRecord* PoliceDispatch::Find(IncidentId id)const{auto i=incidents_.find(id);return i==incidents_.end()?nullptr:&i->second;}
std::vector<IncidentRecord> PoliceDispatch::Pending()const{std::vector<IncidentRecord> out;for(auto& [id,r]:incidents_)if(r.status==IncidentStatus::Pending)out.push_back(r);return out;}
}