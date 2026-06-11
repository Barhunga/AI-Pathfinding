#include "WanderBehaviour.h"

void WanderBehaviour::Update(Agent* agent, float deltaTime)
{
	if (agent->PathComplete())
	{
		agent->GoTo(agent->GetNodeMap()->GetRandomNode());
	}
}

float WanderBehaviour::Evaluate(Agent* agent)
{
	Agent* target = agent->GetTarget();
	float dist = glm::distance(target->GetPosition(), agent->GetPosition());

	float eval = dist;
	if (eval < 0)
		eval = 0;
	return eval;
}

void WanderBehaviour::Enter(Agent* agent)
{
	agent->SetSpeed(32);
	agent->SetColour({ 255, 255, 0, 255 }); // yellow
	agent->SetPathColour({ 255, 255, 0, 255 }); // yellow
}

void WanderBehaviour::Exit(Agent* agent)
{
	agent->Reset();
}
