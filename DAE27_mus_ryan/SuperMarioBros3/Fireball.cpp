#include "pch.h"
#include "Fireball.h"

Fireball::Fireball(const Point2f& pos):m_Pos{pos},m_Frame{},m_AccSec{},m_Velocity{}
{
	m_Texture = new Texture{ "Fireball.png" };
}

Fireball::~Fireball()
{
	delete m_Texture;
	m_Texture = nullptr;
}

void Fireball::Draw() const
{
	m_Texture->Draw(Rectf{ m_Pos.x,m_Pos.y,m_Texture->GetWidth() / 4,m_Texture->GetHeight() }, Rectf{ m_Frame * m_Texture->GetWidth() / 4,0,m_Texture->GetWidth() / 4,m_Texture->GetHeight() });
}

void Fireball::Update(float elapsedSec)
{
	m_AccSec += elapsedSec;
	m_Pos += m_Velocity * elapsedSec;
	if (m_AccSec > 0.25f)
	{
		m_AccSec -= 0.25f;
		m_Frame++;
		m_Frame %= 4;
	}
}

void Fireball::Shoot(const Point2f& spawnPoint,const Point2f& target)
{
	float speed{ 50.f };
	m_Pos = spawnPoint;
	m_Velocity *= 0;
	if (target.x > m_Pos.x)m_Velocity.x = speed;
	if(target.y > m_Pos.y)m_Velocity.y = speed;
	if (target.x < m_Pos.x)m_Velocity.x = -speed;
	if (target.y < m_Pos.y)m_Velocity.y = -speed;
	if (m_Velocity.y > 0 and abs(m_Pos.x - target.x) < 20.f) m_Velocity.x = 0;
}
