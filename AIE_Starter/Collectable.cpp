#include "Collectable.h"
#include "raylib.h"

Collectable::Collectable(float x, float y)
{
	m_position.x = x;
	m_position.y = y;
}

void Collectable::Draw()
{
	DrawCircle((int)m_position.x, (int)m_position.y, 3, Color{ 191, 139, 255, 255 });
}