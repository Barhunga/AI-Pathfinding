#pragma once

#include "Pathfinding.h"
#include <string>
#include <iostream>
#include <algorithm>
#include "raylib.h"
#include "Collectable.h"

using namespace AIForGames;

class NodeMap
{
    int m_width, m_height;
    float m_cellSize;
    Color m_cellColor = DARKGREEN;
    Color m_wallColor = GRAY;
    Color m_connectionColor = DARKBLUE;

    Node** m_nodes;

    std::vector<Collectable> m_collectables;

public:
    ~NodeMap();
    void Initialise(std::vector<std::string> asciiMap, int cellSize);
    Node* GetNode(int x, int y) { return m_nodes[x + m_width * y]; }
    Node* GetClosestNode(glm::vec2 worldPos);
    Node* GetRandomNode();
    float GetCellSize() { return m_cellSize; }
    std::vector<Collectable>& GetCollectables() { return m_collectables; }
    void Draw();

    static std::vector<Node*> AStarSearch(Node* startNode, Node* endNode);
    static float Heuristic(Node* target, Node* endNode);
    static void DrawPath(std::vector<Node*> path, Color pathColour);
};

