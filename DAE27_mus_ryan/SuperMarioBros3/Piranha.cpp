#include "pch.h"
#include "Piranha.h"
#include "utils.h"

Piranha::Piranha(const Point2f& pos) :Enemy(EnemyType::Piranha, pos), m_AccSec{}, m_Bullet{ Point2f{pos.x + 4,pos.y + 20} }, m_StartPos{ pos },
m_IsMovingUp{ false }, m_IsAimingRight{}, m_IsShooting{ true }
{
	m_ScrRect= Rectf{96.f,144.f,16.f,32.f};
}

void Piranha::Update(float elapsedSec)
{
	if (!m_IsPauzed)
	{
		m_AccSec += elapsedSec;
		if (m_AccSec > 2.5f)
		{
			float speed{ 70.f };
			if (m_IsMovingUp)m_Pos.y += speed * elapsedSec;
			else m_Pos.y -= speed * elapsedSec;
		}
		m_Bullet.Update(elapsedSec);
	}
}

void Piranha::DrawCollision() const
{
	Point2f LeftBottom{ GetCollisionBox().left,GetCollisionBox().bottom };
	Point2f RightBottom{ GetCollisionBox().left + GetCollisionBox().width,GetCollisionBox().bottom };
	Point2f LeftTop{ GetCollisionBox().left,GetCollisionBox().bottom + GetCollisionBox().height };
	Point2f RightTop{ GetCollisionBox().left + GetCollisionBox().width,GetCollisionBox().bottom + GetCollisionBox().height };

	utils::DrawLine(Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y });
	utils::DrawLine(Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y });
	utils::DrawLine(Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y });
	utils::DrawLine(Point2f{ LeftTop.x,LeftTop.y }, Point2f{ RightTop.x,RightTop.y });

	m_Bullet.DrawCollision();
}

void Piranha::Aim(const Point2f& targetPos)
{
	Animate(targetPos);
	Attack(targetPos);
}

void Piranha::Draw() const
{
	Point2f CenterPos{m_Pos.x+m_ScrRect.width/2,m_Pos.y + m_ScrRect.height / 2 +1};
	m_Bullet.Draw();
	glPushMatrix();
	if (!m_IsAimingRight)
	{
		glTranslatef(CenterPos.x, CenterPos.y, 0);
		glScalef(-1.f, 1.f, 1.f);
		glTranslatef(-CenterPos.x, -CenterPos.y, 0);
	}
	Enemy::m_pSpriteSheet->Draw(Rectf{ m_Pos.x,m_Pos.y,m_ScrRect.width,m_ScrRect.height }, m_ScrRect);
	glPopMatrix();
	Enemy::m_pSpriteSheet->Draw(Rectf{ m_StartPos.x-m_ScrRect.width/2,m_StartPos.y,32.f,32.f}, Rectf{ 309.f,240.f,32.f,32.f });
}

Point2f Piranha::GetFireballPos() const noexcept
{
	return m_Bullet.GetPos();
}

void Piranha::Animate(const Point2f& targetPos)
{
	bool isUp{};
	bool isAbove{};
	if (m_Pos.x > targetPos.x) m_IsAimingRight = true;
	else m_IsAimingRight = false;

	if (m_Pos.y > targetPos.y)isUp = false;
	else isUp = true;

	if (isUp and abs(m_Pos.x - targetPos.x) < 20.f)
	{
		isAbove = true;
		isUp = false;
	}
	else isAbove = false;

	int frame{2*!isAbove + 2*isUp + !m_IsShooting };
	m_ScrRect.left = 96.f + frame * 16.f;

	if (m_Pos.y < m_StartPos.y and !m_IsMovingUp)
	{
		m_IsMovingUp = true;
		m_AccSec = 0.f;
	}
	if (m_Pos.y > m_StartPos.y+32.f and m_IsMovingUp)
	{
		m_IsMovingUp = false;
		m_AccSec = 0.f;
	}
}

void Piranha::Attack(const Point2f& targetPos)
{
	if (!m_IsMovingUp and m_AccSec > 0.5f and !m_IsShooting)
	{
		m_IsShooting = true;
		m_Bullet.Shoot(Point2f{ m_Pos.x + 4,m_Pos.y + 20 },targetPos);
	}
	if (m_AccSec < 2.0f)
	{
		m_IsShooting = false;
	}
}
