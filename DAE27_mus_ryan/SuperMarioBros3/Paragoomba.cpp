#include "pch.h"
#include "Paragoomba.h"
#include "UI.h"
#include <iostream>
Paragoomba::Paragoomba(const Point2f& pos, const Vector2f& velocity) :Goomba{ pos,velocity }
, m_Lives{ 2 }, m_JumpTime{}, m_CanJump{true},m_WingScrRect{ Rectf{ 135.f,1.f,9.f,14.f } }, m_AccSec{}
{
	m_EnemyType = EnemyType::Paragoomba;
	m_ScrRect = Rectf{ 88.f,0.f,16.f,16.f };
	m_StartFrame = Rectf{ 88.f,0.f,16.f,16.f };
}


void Paragoomba::Update(float elapsedSec)
{
	const float delay{ 2.5f };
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
		Paragoomba::Animate(elapsedSec);
	}
}

void Paragoomba::Draw() const
{
	
	if (m_Lives > 1)
	{
		m_pSpriteSheet->Draw(Rectf{ m_Pos.x+10.f,m_Pos.y+10.f,9.f,14.f }, m_WingScrRect);
		glPushMatrix();
		
		glTranslatef(m_Pos.x+8.f, m_Pos.y+8.f, 0);
			glScalef(-1.f, 1.f, 1.f);
			glTranslatef(-m_Pos.x-8.f, -m_Pos.y-8.f, 0);

	
		m_pSpriteSheet->Draw(Rectf{ m_Pos.x + 10.f,m_Pos.y + 10.f,9.f,14.f }, m_WingScrRect);
		glPopMatrix();
	}
	Goomba::Draw();
}

void Paragoomba::Hit()
{
	m_Lives--;
	m_CanJump = false;
	if (m_Lives <= 0)
	{
		Die();
		return;
	}
	UI::getInstance().Score(m_Pos, 100);
	//std::cout << "Paragoomba hit: " << m_Lives << " lives\n";
}

void Paragoomba::Animate(float elapsedSec)
{
	m_AccSec += elapsedSec;
	Goomba::Animate(elapsedSec);
	if (m_AccSec > 0.25f)
	{
		m_WingScrRect.left = 144.f;
	}
	if (m_AccSec > 0.5f)
	{
		m_AccSec -= 0.5f;
		m_WingScrRect.left = 135.f;
	}

}
