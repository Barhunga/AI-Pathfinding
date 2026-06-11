#include "FreeMoveBehaviour.h"

void FreeMoveBehaviour::Update(Agent* agent, float deltaTime)
{
	static int cellSize = agent->GetNodeMap()->GetCellSize();

	switch (m_type) {
	case HOLD:
		// Read key presses for directional movement
		if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
		{
			agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x, agent->GetPosition().y - cellSize)));
		}
		if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
		{
			agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x, agent->GetPosition().y + cellSize)));
		}
		if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
		{
			agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x - cellSize, agent->GetPosition().y)));
		}
		if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
		{
			agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x + cellSize, agent->GetPosition().y)));
		}
		break;

	case SWITCH:
		// buffer movement direction
		if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP))
		{
			m_buffer = UP;
		}
		if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN))
		{
			m_buffer = DOWN;
		}
		if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))
		{
			m_buffer = LEFT;
		}
		if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT))
		{
			m_buffer = RIGHT;
		}

		// move in last successful direction 
		switch (m_direction) {
		case UP:
			if (!agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x, agent->GetPosition().y - cellSize))))
				m_direction = FIRST; // stop if we hit a wall
			break;
		case DOWN:
			if (!agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x, agent->GetPosition().y + cellSize))))
				m_direction = FIRST;
			break;
		case LEFT:
			if (!agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x - cellSize, agent->GetPosition().y))))
				m_direction = FIRST;
			break;
		case RIGHT:
			if (!agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x + cellSize, agent->GetPosition().y))))
				m_direction = FIRST;
			break;
		default:
			break;
		}

		// attempt to switch direction
		switch (m_buffer) {
		case UP:
			if (agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x, agent->GetPosition().y - cellSize))))
			{
				m_direction = UP; // update successful direction
				m_buffer = FIRST; // clear buffer 
			}
			break;
		case DOWN:
			if (agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x, agent->GetPosition().y + cellSize))))
			{
				m_direction = DOWN;
				m_buffer = FIRST;
			}
			break;
		case LEFT:
			if (agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x - cellSize, agent->GetPosition().y))))
			{
				m_direction = LEFT;
				m_buffer = FIRST;
			}
			break;
		case RIGHT:
			if (agent->GoTo(agent->GetNodeMap()->GetClosestNode(glm::vec2(agent->GetPosition().x + cellSize, agent->GetPosition().y))))
			{
				m_direction = RIGHT;
				m_buffer = FIRST;
			}
			break;
		default:
			break;
		}
		break;

	default:
		break;
	}
}

void FreeMoveBehaviour::Draw()
{
	DrawText("WASD/Arrow Keys to move", 0, 260, 22, DARKGRAY);
}
