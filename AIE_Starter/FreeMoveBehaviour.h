#pragma once
#include "Behaviour.h"

enum MoveType {
	HOLD,
	SWITCH
};

class FreeMoveBehaviour : public Behaviour
{
public:	
	FreeMoveBehaviour() : m_type(HOLD) {}
	FreeMoveBehaviour(MoveType type) : m_type(type) {}

	virtual void Update(Agent* agent, float deltaTime) override;
	virtual void Draw() override;

private:
	MoveType m_type;

	enum Direction {
		FIRST,
		UP,
		DOWN,
		LEFT,
		RIGHT
	};
	Direction m_buffer = FIRST;
	Direction m_direction = FIRST;
};

