#include "FollowBehaviour.h"

void FollowBehaviour::Update(Agent* agent, float deltaTime)
{
    // check if the agent has moved significantly from its last position
    // if so we want to repath towards it

    float dist = glm::distance(agent->GetTarget()->GetPosition(), lastTargetPosition);
    if (dist > agent->GetNodeMap()->GetCellSize()-2)
    {
        lastTargetPosition = agent->GetTarget()->GetPosition();
        agent->GoTo(agent->GetNodeMap()->GetClosestNode(lastTargetPosition));
    }
}

float FollowBehaviour::Evaluate(Agent* agent)
{
    Agent* target = agent->GetTarget();
    float dist = glm::distance(target->GetPosition(), agent->GetPosition());

    float eval = 8 * agent->GetNodeMap()->GetCellSize() - dist;
    if (eval < 0)
        eval = 0;
    return eval;
}

void FollowBehaviour::Enter(Agent* agent)
{
    agent->SetSpeed(60);
    agent->SetColour({ 255, 0, 0, 255 }); //red
    agent->SetPathColour({ 255, 0, 0, 255 }); //red
    agent->GoTo(agent->GetNodeMap()->GetClosestNode(agent->GetTarget()->GetPosition()));
}

void FollowBehaviour::Exit(Agent* agent)
{
    agent->Reset();
}
