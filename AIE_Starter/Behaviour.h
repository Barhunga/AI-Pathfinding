#pragma once
#include "Agent.h"

class Agent;

// Abstract base class for all actions
class Behaviour
{
public:
	virtual void Update(Agent* agent, float deltaTime) = 0;
	virtual void Draw() {}
	virtual void Enter(Agent* agent) {}
	virtual void Exit(Agent* agent) {}

	// used by UtilityAI to determine which behaviour to do
	virtual float Evaluate(Agent* agent) { return 0.0f; }
};

