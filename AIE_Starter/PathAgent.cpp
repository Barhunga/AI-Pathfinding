#include "PathAgent.h"

PathAgent::~PathAgent()
{
	delete m_currentNode;
	m_currentNode = nullptr;
}

void PathAgent::Update(float deltaTime)
{
	if (m_path.empty()) return;

	// Calculate distance to next node and unit vector/direction to that node
	
	float distance;
	// Get vector to the target
	glm::vec2 direction = m_path[m_currentIndex]->position - m_position;
	// Distance is the magnitude of the vector to the target
	distance = sqrt(pow(direction.x, 2) + pow(direction.y, 2)); 
	// Get unit vector direction of the vector to the target
	// Normalise the vector
	if (distance != 0)
	{
		direction.x /= distance;
		direction.y /= distance;
	}
	
	// Subtract speed * deltaTime from the distance (how much we're going to move this frame)
	distance -= m_speed * deltaTime;

	// If distance > 0 then we’ll move towards the target node. Add speed*deltaTime*unit vector to our position
	if (distance > 0) 
	{
		m_position += m_speed * deltaTime * direction; 
	}
	// Otherwise we’ve overshot the node. Subtract one from currentIndex (path is backwards) 
	else
	{ 
		m_currentIndex--; 
		// If we’ve reached the end of our path, snap to the final node and empty the path so future updates do nothing.
		if(m_currentIndex == -1)
		{
			SetNode(m_path[0]);
			m_path.clear();
		}
		// Or if we have a next node, the updated distance tells us how far we’ve overshot the node if we invert it. 
		else
		{
			// Find the unit vector from our previous node to the new next node.
			direction = glm::normalize(m_path[m_currentIndex]->position - m_position);
			// Move along this vector by the overshoot distance.
			m_position += -distance * direction;
			m_currentNode = m_path[m_currentIndex];
		}
	}
}

bool PathAgent::GoToNode(Node* node)
{
	// check if the path exists to avoid undefined behaviour on next check
	if (!m_path.empty()) {
		// return if the node trying to be reached is already the final node in the existing path
		if (node == m_path[0]) {
			return true; // path not updated but still valid
		}
	}
	std::vector<Node*> path = NodeMap::AStarSearch(m_currentNode, node);
	if (!path.empty()) {
		m_path = path;
		m_currentIndex = m_path.size() - 1;
		return true;
	}
	else return false;
}

void PathAgent::Draw()
{
	DrawCircle((int)m_position.x, (int)m_position.y, 8, m_colour);
}

void PathAgent::SetNode(Node* node)
{
	if (node != nullptr) {
		m_currentNode = node;
		m_position = node->position;
	}
}
