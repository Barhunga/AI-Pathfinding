#pragma once
#include "PathAgent.h"

class Behaviour;

class Agent
{
public:
    Agent() {}
    Agent(NodeMap* _nodeMap, Behaviour* _behaviour) : m_current(_behaviour), m_nodeMap(_nodeMap), m_color({ 255, 255, 0, 255 }) {}
    ~Agent();

    Color pathColour;

    void Update(float deltaTime);
    void Draw();

    bool GoTo(Node* node);
    void SetNode(Node* node);
    void SetSpeed(float speed) { m_pathAgent.SetSpeed(speed); }
    void SetColour(Color colour) { m_pathAgent.SetColour(colour); }
    NodeMap* GetNodeMap() { return m_nodeMap; }
    std::vector<Node*>& GetPath() { return m_pathAgent.GetPath(); }
    glm::vec2 GetPosition() { return m_pathAgent.GetPosition(); }
    Agent* GetTarget() { return m_target; }
    void SetTarget(Agent* target) { m_target = target; }
    bool PathComplete() { return m_pathAgent.GetPath().empty(); }
    void Reset();
    void SetPathColour(Color colour) { pathColour = colour; }

private:
    PathAgent m_pathAgent;
    Behaviour* m_current;
    NodeMap* m_nodeMap;
    Color m_color;
    Agent* m_target;
};

