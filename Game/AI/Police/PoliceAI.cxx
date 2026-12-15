#include "PoliceAI.hxx"
#include <algorithm>
#include <cmath>
namespace Game::AI::Police {
PoliceAI::PoliceAI(EntityId id,IPoliceWorld& w,PoliceConfig c):officer_(id),world_(w),config_(c){}
void PoliceAI::SetState(PoliceState s){state_=s;elapsed_=0.f;}
void PoliceAI::SetPatrolDestination(Vec3 p){destination_=p;SetState(PoliceState::Patrol);}
void PoliceAI::RespondTo(const CrimeEvent& e){destination_=e.position;suspect_=e.suspect;SetState(PoliceState::Respond);}
void PoliceAI::Investigate(Vec3 p){destination_=p;SetState(PoliceState::Investigate);}
void PoliceAI::StartPursuit(EntityId s){if(!s)return;suspect_=s;if(world_.IsEntityValid(s))lastKnown_=world_.GetPosition(s);unseen_=0;SetState(PoliceState::Pursuit);}
void PoliceAI::ReportLostVisual(){if(state_==PoliceState::Pursuit)unseen_=config_.suspectMemorySeconds;}
void PoliceAI::BeginArrest(EntityId s){suspect_=s;SetState(PoliceState::Arrest);}
void PoliceAI::BeginTransport(EntityId s){suspect_=s;SetState(PoliceState::Transport);}
void PoliceAI::ReturnToPost(Vec3 p){destination_=p;SetState(PoliceState::ReturnToPost);}
void PoliceAI::Disable(){world_.StopMovement(officer_);SetState(PoliceState::Disabled);}
void PoliceAI::UpdatePursuit(float dt){
 if(!world_.IsEntityValid(suspect_)){SetState(PoliceState::Search);searchElapsed_=0;return;}
 if(world_.CanSee(officer_,suspect_)){lastKnown_=world_.GetPosition(suspect_);unseen_=0;}
 else unseen_+=dt;
 if(DistanceSquared(world_.GetPosition(officer_),lastKnown_)>config_.arrestRange*config_.arrestRange)
   world_.MoveTo(officer_,lastKnown_);
 if(unseen_>=config_.suspectMemorySeconds){destination_=lastKnown_;searchElapsed_=0;SetState(PoliceState::Search);}
}
void PoliceAI::Tick(float dt){
 if(!std::isfinite(dt)||dt<=0||!world_.IsEntityValid(officer_))return;
 dt=std::min(dt,0.25f);elapsed_+=dt;
 switch(state_){
 case PoliceState::Idle: case PoliceState::Disabled: world_.StopMovement(officer_);break;
 case PoliceState::Patrol: case PoliceState::Respond: case PoliceState::Investigate: case PoliceState::ReturnToPost:
   world_.MoveTo(officer_,destination_);
   if(world_.HasReached(officer_,destination_,1.5f)){world_.StopMovement(officer_);SetState(state_==PoliceState::ReturnToPost?PoliceState::Idle:PoliceState::Patrol);}break;
 case PoliceState::Pursuit:UpdatePursuit(dt);break;
 case PoliceState::Search:
   searchElapsed_+=dt;world_.MoveTo(officer_,destination_);
   if(searchElapsed_>=config_.searchDurationSeconds){world_.StopMovement(officer_);suspect_=0;SetState(PoliceState::Patrol);}break;
 case PoliceState::Arrest:
   if(!world_.IsEntityValid(suspect_)){SetState(PoliceState::Search);searchElapsed_=0;break;}
   if(DistanceSquared(world_.GetPosition(officer_),world_.GetPosition(suspect_))<=config_.arrestRange*config_.arrestRange){
     if(world_.TryArrest(officer_,suspect_)){world_.StartTransport(officer_,suspect_);SetState(PoliceState::Transport);}
   }else world_.MoveTo(officer_,world_.GetPosition(suspect_));break;
 case PoliceState::Transport:world_.StopMovement(officer_);break;
 }
}
}