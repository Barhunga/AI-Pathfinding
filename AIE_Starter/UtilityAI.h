#pragma once
#include "Behaviour.h"
class UtilityAI : public Behaviour
{
private:
    std::vector<Behaviour*> m_behaviours;
    Behaviour* currentBehaviour;

public:
    UtilityAI(std::vector<Behaviour*> behaviours) : m_behaviours(behaviours) {}
    ~UtilityAI();
    virtual void Update(Agent* agent, float deltaTime) override;
};

