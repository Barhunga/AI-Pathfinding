#pragma once
#include "Behaviour.h"

class FollowBehaviour : public Behaviour
{
	virtual void Update(Agent* agent, float deltaTime) override;
	virtual float Evaluate(Agent* agent) override;
	virtual void Enter(Agent* agent) override;
	virtual void Exit(Agent* agent) override;
private:
	glm::vec2 lastTargetPosition;
};

