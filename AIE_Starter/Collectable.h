#pragma once
#include <glm/glm.hpp>

class Collectable
{
public:
	Collectable(float x, float y);
	void Draw();

	glm::vec2 GetPosition() { return m_position; }

private:
	glm::vec2 m_position;
};

