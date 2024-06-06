#include "pch.h"
#include "Goomba.h"
#include "utils.h"
#include "UI.h"
#include <iostream>

Goomba::Goomba(const Point2f& pos, const Vector2f& velocity): Enemy(EnemyType::Goomba,pos), m_Velocity{velocity},m_Frame{}
,m_AccSec{}
{
	m_ScrRect = Rectf{0.f,0.f,16.f,16.f};
	m_StartFrame = Rectf{ 0.f,0.f,16.f,16.f };
}

void Goomba::Update(float elapsedSec)
{
	if (!m_IsPauzed)
	{
		float gravity{ 300.f };

		m_Velocity.y -= gravity * elapsedSec;
		m_Pos += m_Velocity * elapsedSec;
		Animate(elapsedSec);
	}
}
void Goomba::DrawCollision() const
{
	Point2f LeftBottom{ GetCollisionBox().left,GetCollisionBox().bottom };
	Point2f RightBottom{ GetCollisionBox().left + GetCollisionBox().width,GetCollisionBox().bottom };
	Point2f LeftTop{ GetCollisionBox().left,GetCollisionBox().bottom + GetCollisionBox().height };
	Point2f RightTop{ GetCollisionBox().left + GetCollisionBox().width,GetCollisionBox().bottom + GetCollisionBox().height };

	utils::DrawLine(Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y });
	utils::DrawLine(Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y });
	utils::DrawLine(Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y });
	utils::DrawLine(Point2f{ LeftTop.x,LeftTop.y }, Point2f{ RightTop.x,RightTop.y });
}
void Goomba::CalcMapCollision(std::vector<std::vector<Point2f>>& vertices)
{
	Point2f rayDownLeft1{m_Pos.x,m_Pos.y+m_ScrRect.height/2};
	Point2f rayDownLeft2{m_Pos.x,m_Pos.y - 1 };
	Point2f rayDownRight1{m_Pos.x+m_ScrRect.width,m_Pos.y+m_ScrRect.height/2};
	Point2f rayDownRight2{m_Pos.x + m_ScrRect.width,m_Pos.y - 1 };
	Point2f rayLeft1{m_Pos.x+m_ScrRect.width/2,m_Pos.y + m_ScrRect.height / 2 + 1};
	Point2f rayLeft2{ m_Pos.x  - 1,m_Pos.y + m_ScrRect.height / 2 + 1 };
	Point2f rayRight1{ m_Pos.x + m_ScrRect.width / 2,m_Pos.y + m_ScrRect.height / 2 + 1 };
	Point2f rayRight2{ m_Pos.x + m_ScrRect.width / 2 +1,m_Pos.y + m_ScrRect.height / 2 + 1 };

	utils::HitInfo downLeft{};
	utils::HitInfo downRight{};
	utils::HitInfo left{};
	utils::HitInfo right{};

	if (m_IsAlive)
	{
		for (int i{}; i < vertices.size(); i++)
		{
			if (utils::Raycast(vertices[i], rayDownRight1, rayDownRight2, downRight))
			{
				m_Velocity.y = 0;
				m_Pos.y = downRight.intersectPoint.y;
				
				
				//std::cout << "Hit Down Right\n";
			}
			if (utils::Raycast(vertices[i], rayDownLeft1, rayDownLeft2, downLeft))
			{
				m_Velocity.y = 0;
				m_Pos.y = downLeft.intersectPoint.y;
				//std::cout << "Hit Down Left \n";
			}
			
			if (utils::Raycast(vertices[i], rayLeft1, rayLeft2, left))
			{
				m_Velocity.x = -m_Velocity.x;
				//std::cout << "Hit Left\n";

			}
			if (utils::Raycast(vertices[i], rayRight1, rayRight2, right))
			{
				m_Velocity.x = -m_Velocity.x;
				//std::cout << "Hit Left\n";
			}
		}
	}
	//std::cout << m_Pos.x << ": " << m_Pos.y << std::endl;
}
void Goomba::Die()
{
	m_IsAlive = false;
	m_Velocity = Vector2f{ 0.f,80.f };
	UI::getInstance().Score(m_Pos,100);
}

Rectf Goomba::GetCollisionBox() const noexcept
{
	return Enemy::GetCollisionBox();
}


void Goomba::Animate(float elapsedSec)
{
	m_AccSec += elapsedSec;
	if (m_AccSec > 0.2f)
	{
		m_AccSec -= 0.2f;
		m_Frame = ++m_Frame % 2;

		if (!m_IsAlive)
		{
			m_ScrRect = m_StartFrame;
			m_ScrRect.left += 32.f;
		}
		else
		{
			switch (m_Frame)
			{
			case 0:
				m_ScrRect = m_StartFrame;
				break;
			case 1:
				m_ScrRect.left += 16.f;
				break;
			default:
				break;
			}
		}
		
	}
}

