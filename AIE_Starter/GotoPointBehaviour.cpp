#include "GotoPointBehaviour.h"

void GotoPointBehaviour::Update(Agent* agent, float deltaTime)
{
    // Read mouseclicks, left for start node, right for end node
    if (IsMouseButtonPressed(1))
    {
        Vector2 mousePos = GetMousePosition();
        agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(mousePos.x, mousePos.y)));
    }
    if (IsMouseButtonPressed(0))
    {
        Vector2 mousePos = GetMousePosition();
        agent->SetNode(agent->GetNodeMap()->GetClosestNode(glm::vec2(mousePos.x, mousePos.y)));
        agent->Reset();
    }
}

void GotoPointBehaviour::Draw()
{
    DrawText("Right click to move to position", 0, 260, 22, DARKGRAY);
    DrawText("Left click to reset to new position", 0, 286, 22, DARKGRAY);
}
