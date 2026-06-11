#include "SelectorBehaviour.h"

SelectorBehaviour::~SelectorBehaviour()
{
	delete m_b1;
	delete m_b2;
	m_b1 = nullptr;
	m_b2 = nullptr;
	m_selected = nullptr;
}

void SelectorBehaviour::Update(Agent* agent, float deltaTime)
{
	if (glm::distance(agent->GetPosition(), agent->GetTarget()->GetPosition()) < agent->GetNodeMap()->GetCellSize() * 4)
	{
		if (m_selected != m_b2)
			SetBehaviour(m_b2, agent);
	}
	else
		SetBehaviour(m_b1, agent);

	m_selected->Update(agent, deltaTime);
}

void SelectorBehaviour::SetBehaviour(Behaviour* b, Agent* agent)
{
	if (m_selected != b)
	{
		if(m_selected != nullptr)
			m_selected->Exit(agent);
		m_selected = b;
		m_selected->Enter(agent);
	}
}
