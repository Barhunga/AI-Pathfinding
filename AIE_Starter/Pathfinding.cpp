#include "Pathfinding.h"


AIForGames::Node::Node(float x, float y)
{
	position.x = x;
	position.y = y;
}

void AIForGames::Node::ConnectTo(Node* other, float cost)
{
	connections.push_back(Edge(other, cost));
}

