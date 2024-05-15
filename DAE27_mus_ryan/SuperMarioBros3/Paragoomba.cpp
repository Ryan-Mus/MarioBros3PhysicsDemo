#include "pch.h"
#include "Paragoomba.h"
#include <iostream>
Paragoomba::Paragoomba(const Point2f& pos, const Vector2f& velocity) :Goomba{ pos,velocity }, m_Lives{ 2 }, m_JumpTime{}, m_CanJump{true}
{
	m_EnemyType = EnemyType::Paragoomba;
	m_ScrRect = Rectf{ 88.f,0.f,16.f,16.f };
	m_StartFrame = Rectf{ 88.f,0.f,16.f,16.f };
}


void Paragoomba::Update(float elapsedSec)
{
	const float delay{ 4.f };
	if (!m_IsPauzed)
	{
		if (m_CanJump)
		{
			m_JumpTime += elapsedSec;
		}
		float gravity{ 300.f };

		m_Velocity.y -= gravity * elapsedSec;
		m_Pos += m_Velocity * elapsedSec;

		if (m_JumpTime > delay and m_CanJump)
		{
			//std::cout << "Jump ParaGoomba\n";
			m_JumpTime -= delay;
			m_Pos.y += 2.f;
			m_Velocity.y += 150.f;
		}
		Animate(elapsedSec);
	}
}

void Paragoomba::Draw() const
{
	Goomba::Draw();
}

void Paragoomba::Hit()
{
	m_Lives--;
	m_CanJump = false;
	if (m_Lives <= 0)
	{
		Die();
	}
	//std::cout << "Paragoomba hit: " << m_Lives << " lives\n";
}
