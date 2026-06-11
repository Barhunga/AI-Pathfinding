#pragma once
#include "Behaviour.h"

class GotoPointBehaviour : public Behaviour
{
public:
	virtual void Update(Agent* agent, float deltaTime) override;
	virtual void Draw() override;
};

