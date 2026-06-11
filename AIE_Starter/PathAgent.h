#pragma once

#include "NodeMap.h"
using namespace AIForGames;

class PathAgent
{
private:
    glm::vec2 m_position;

    std::vector<Node*> m_path;
    int m_currentIndex;
    Node* m_currentNode;

    float m_speed;
    Color m_colour;

public:
    ~PathAgent();
    void Update(float deltaTime);
    bool GoToNode(Node* node);
    void Draw();
    void SetNode(Node* node);
    void SetSpeed(float speed) { m_speed = speed; }
    void SetColour(Color colour) { m_colour = colour; }
    std::vector<Node*>& GetPath() { return m_path; }
    glm::vec2 GetPosition() { return m_position; }
};

