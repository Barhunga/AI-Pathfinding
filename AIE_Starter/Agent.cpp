#include "Agent.h"
#include "Behaviour.h"

Agent::~Agent()
{
    delete m_current;
    delete m_nodeMap;
    delete m_target;
    m_current = nullptr;
    m_nodeMap = nullptr;
    m_target = nullptr;
}

void Agent::Update(float deltaTime)
{
    if (m_current)
        m_current->Update(this, deltaTime);
    m_pathAgent.Update(deltaTime);
}

void Agent::Draw()
{
    m_pathAgent.Draw();
    m_current->Draw();
}

bool Agent::GoTo(Node* node)
{
    return m_pathAgent.GoToNode(node);
}

void Agent::SetNode(Node* node)
{
    m_pathAgent.SetNode(node);
}

void Agent::Reset()
{
    m_pathAgent.GetPath().clear();
}
