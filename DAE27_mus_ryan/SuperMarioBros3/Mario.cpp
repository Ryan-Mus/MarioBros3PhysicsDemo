#include "pch.h"
#include "Mario.h"
#include <iostream>

Mario::Mario(Texture* spritesheet, const Point2f& startPos) :
	m_Velocity{}, m_CenterPos{ startPos }, m_IsRight{}, m_IsGrounded{ false },
	m_pSpriteSheet{ spritesheet }, m_ScrRectSprite{}, m_PrevPos{}
,m_MarioState{MarioState::none}
{
}

Mario::~Mario()
{
	m_pSpriteSheet = nullptr;
}

void Mario::Draw() const
{
	Point2f RayPDownLeftStart{ m_CenterPos.x - m_ScrRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPDownLeftEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2,m_CenterPos.y - m_ScrRectSprite.height / 2 };
	Point2f RayPDownRightStart{ m_CenterPos.x + m_ScrRectSprite.width / 2,m_CenterPos.y };
	Point2f RayPDownRightEnd{ m_CenterPos.x + m_ScrRectSprite.width / 2,m_CenterPos.y - m_ScrRectSprite.height / 2 };

	Point2f RayPUpLeftStart{ m_CenterPos.x - m_ScrRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPUpLeftEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2,m_CenterPos.y + m_ScrRectSprite.height / 2 };
	Point2f RayPUpRightStart{ m_CenterPos.x + m_ScrRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPUpRightEnd{ m_CenterPos.x + m_ScrRectSprite.width / 2,m_CenterPos.y + m_ScrRectSprite.height / 2 };

	Point2f RayPLeftUpStart{ m_CenterPos.x ,m_CenterPos.y + m_ScrRectSprite.height / 2 - 2 };
	Point2f RayPLeftUpEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2-2,m_CenterPos.y + m_ScrRectSprite.height / 2 - 2 };
	Point2f RayPLeftDownStart{ m_CenterPos.x,m_CenterPos.y - m_ScrRectSprite.height / 2 + 2 };
	Point2f RayPLeftDownEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2-2,m_CenterPos.y - m_ScrRectSprite.height / 2 + 2 };

	Point2f RayPRightUpStart{ m_CenterPos.x ,m_CenterPos.y + m_ScrRectSprite.height / 2 - 2 };
	Point2f RayPRightUpEnd{ m_CenterPos.x + m_ScrRectSprite.width / 2 + 2,m_CenterPos.y + m_ScrRectSprite.height / 2 - 2 };
	Point2f RayPRightDownStart{ m_CenterPos.x,m_CenterPos.y - m_ScrRectSprite.height / 2 + 2 };
	Point2f RayPRightDownEnd{ m_CenterPos.x + m_ScrRectSprite.width / 2 + 2,m_CenterPos.y - m_ScrRectSprite.height / 2 + 2 };

	utils::SetColor(Color4f{ 0.f,1.f,0.f,1.f });
	utils::DrawLine(RayPDownLeftStart, RayPDownLeftEnd);
	utils::DrawLine(RayPDownRightStart, RayPDownRightEnd);
	utils::SetColor(Color4f{ 1.f,0.f,0.f,1.f });
	utils::DrawLine(RayPUpLeftStart, RayPUpLeftEnd);
	utils::DrawLine(RayPUpRightStart, RayPUpRightEnd);
	utils::SetColor(Color4f{ 0.f,0.f,1.f,1.f });
	utils::DrawLine(RayPLeftUpStart, RayPLeftUpEnd);
	utils::DrawLine(RayPRightUpStart, RayPRightUpEnd);
	utils::DrawLine(RayPLeftDownStart, RayPLeftDownEnd);
	utils::DrawLine(RayPRightDownStart, RayPRightDownEnd);


	Rectf dstRect{
		m_CenterPos.x - m_ScrRectSprite.width/2,
		m_CenterPos.y - m_ScrRectSprite.height/2,
		m_ScrRectSprite.width,
		m_ScrRectSprite.height
	};
	if (m_IsRight)
	{
		glPushMatrix();
		//m_pSpriteSheet->Draw(dstRect, m_ScrRectSprite);
		//utils::DrawRect(Rectf{ m_CenterPos.x - 8.f,m_CenterPos.y - 16.f,16.f,32.f });
		utils::SetColor(Color4f{ 0.f,0.f,0.f,1.f });
		utils::DrawLine(m_CenterPos, Point2f{ m_CenterPos.x + m_Velocity.x/10.f  , m_CenterPos.y + m_Velocity.y/10.f });
		glPopMatrix();
	}
	else
	{
		utils::SetColor(Color4f{ 0.f,0.f,0.f,1.f });
		//utils::DrawRect(Rectf{ m_CenterPos.x - 8.f,m_CenterPos.y - 16.f,16.f,32.f });
		utils::DrawLine(m_CenterPos, Point2f{ m_CenterPos.x + m_Velocity.x/10.f  , m_CenterPos.y + m_Velocity.y/10.f });
		//m_pSpriteSheet->Draw(dstRect, m_ScrRectSprite);
	}
}

void Mario::Update(float elapsedSec, std::vector<std::vector<Point2f>> vertices, const Uint8* pStates)
{
	m_PrevPos = m_CenterPos;
	const float gravity{ 500.f };
	if (!m_IsGrounded)
	{
		m_Velocity.y -= gravity*elapsedSec;
	}
	else
	{
		//m_Velocity.y = 0;
	}
	m_CenterPos += m_Velocity * elapsedSec;

	Move(pStates);
	CheckCollision(vertices);
	UpdateState();
	Animate(elapsedSec);

}

void Mario::Animate(float elapsedSec)
{
	switch (m_MarioState)
	{
	case Mario::MarioState::jumping:
		m_ScrRectSprite = Rectf{0.f,0.f,16.f,32.f };
		break;
	case Mario::MarioState::running:
		m_ScrRectSprite = Rectf{ 0.f,0.f,16.f,32.f };
		break;
	case Mario::MarioState::ducking:
		m_ScrRectSprite = Rectf{ 0.f,0.f,16.f,32.f };
		break;
	case Mario::MarioState::none:
		m_ScrRectSprite = Rectf{ 0.f,0.f,16.f,32.f };
		break;
	default:
		break;
	}
}

void Mario::CheckCollision(std::vector<std::vector<Point2f>> Vertices)
{
	Point2f RayPDownLeftStart{ m_CenterPos.x - m_ScrRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPDownLeftEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2,m_CenterPos.y - m_ScrRectSprite.height / 2 };
	Point2f RayPDownRightStart{ m_CenterPos.x + m_ScrRectSprite.width / 2,m_CenterPos.y };
	Point2f RayPDownRightEnd{ m_CenterPos.x + m_ScrRectSprite.width / 2,m_CenterPos.y - m_ScrRectSprite.height / 2 };

	Point2f RayPUpLeftStart{ m_CenterPos.x - m_ScrRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPUpLeftEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2,m_CenterPos.y + m_ScrRectSprite.height / 2 };
	Point2f RayPUpRightStart{ m_CenterPos.x + m_ScrRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPUpRightEnd{ m_CenterPos.x + m_ScrRectSprite.width / 2,m_CenterPos.y + m_ScrRectSprite.height / 2 };

	Point2f RayPLeftUpStart{ m_CenterPos.x ,m_CenterPos.y + m_ScrRectSprite.height / 2 - 2 };
	Point2f RayPLeftUpEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2 - 2,m_CenterPos.y + m_ScrRectSprite.height / 2 - 2 };
	Point2f RayPLeftDownStart{ m_CenterPos.x,m_CenterPos.y - m_ScrRectSprite.height / 2 + 2 };
	Point2f RayPLeftDownEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2 - 2,m_CenterPos.y - m_ScrRectSprite.height / 2 + 2 };

	Point2f RayPRightUpStart{ m_CenterPos.x ,m_CenterPos.y + m_ScrRectSprite.height / 2 - 2 };
	Point2f RayPRightUpEnd{ m_CenterPos.x + m_ScrRectSprite.width / 2 + 2,m_CenterPos.y + m_ScrRectSprite.height / 2 - 2 };
	Point2f RayPRightDownStart{ m_CenterPos.x,m_CenterPos.y - m_ScrRectSprite.height / 2 + 2 };
	Point2f RayPRightDownEnd{ m_CenterPos.x + m_ScrRectSprite.width / 2 + 2,m_CenterPos.y - m_ScrRectSprite.height / 2 + 2 };


	utils::HitInfo hitinfoDownLeft{};
	utils::HitInfo hitinfoDownRight{};
	utils::HitInfo hitinfoUpLeft{};
	utils::HitInfo hitinfoUpRight{};
	utils::HitInfo hitinfoLeftUp{};
	utils::HitInfo hitinfoLeftDown{};
	utils::HitInfo hitinfoRightUp{};
	utils::HitInfo hitinfoRightDown{};

	bool grounded{ false };
	for (std::vector<Point2f> objectvertices : Vertices)
	{
		utils::Raycast(objectvertices, RayPDownLeftStart, RayPDownLeftEnd, hitinfoDownLeft);
		utils::Raycast(objectvertices, RayPDownRightStart, RayPDownRightEnd, hitinfoDownRight);

		utils::Raycast(objectvertices, RayPUpLeftStart, RayPUpLeftEnd, hitinfoUpLeft);
		utils::Raycast(objectvertices, RayPUpRightStart,RayPUpRightEnd,hitinfoUpRight);

		utils::Raycast(objectvertices, RayPLeftUpStart, RayPLeftUpEnd, hitinfoLeftUp);
		utils::Raycast(objectvertices, RayPLeftDownStart, RayPLeftDownEnd, hitinfoLeftDown);

		utils::Raycast(objectvertices, RayPRightUpStart, RayPLeftUpEnd, hitinfoRightUp);
		utils::Raycast(objectvertices, RayPRightDownStart, RayPRightDownEnd, hitinfoRightDown);

		if ((hitinfoDownLeft.intersectPoint.y != 0 or hitinfoDownRight.intersectPoint.y != 0))
		{
			grounded = true;

			float highestCollisionY = std::max(hitinfoDownLeft.intersectPoint.y, hitinfoDownRight.intersectPoint.y);
			if (highestCollisionY != 0)
			{
				m_CenterPos.y = highestCollisionY + m_ScrRectSprite.height / 2;
			}
			std::cout << "Down collision:" << hitinfoDownLeft.intersectPoint.y << "/" << hitinfoDownRight.intersectPoint.y << "/" << m_Velocity << std::endl;
		}
		else if (hitinfoUpLeft.intersectPoint.y != 0 or hitinfoUpRight.intersectPoint.y != 0)
		{
			if(hitinfoUpLeft.intersectPoint.y != 0 and hitinfoUpRight.intersectPoint.y != 0)
			{ 
				float lowestCollisionY = std::min(hitinfoUpLeft.intersectPoint.y, hitinfoUpRight.intersectPoint.y);
				if (lowestCollisionY != 0)
				{
					m_CenterPos.y = lowestCollisionY - m_ScrRectSprite.height / 2;
					m_Velocity.y = 0;
				}
			}
			else
			{
				m_CenterPos.y = hitinfoUpLeft.intersectPoint.y + hitinfoUpRight.intersectPoint.y - m_ScrRectSprite.height / 2;
				m_Velocity.y = 0;
			}
			std::cout << "Up collision:" << hitinfoUpLeft.intersectPoint.y << "/" << hitinfoUpRight.intersectPoint.y << "/" << m_Velocity << std::endl;
		}
		//if (hitinfoLeftUp.intersectPoint.x != 0 or hitinfoLeftDown.intersectPoint.x != 0)
		//{
		//	float highestCollisionX = std::max(hitinfoLeftUp.intersectPoint.x, hitinfoLeftDown.intersectPoint.x);
		//	//m_CenterPos.x = highestCollisionX + m_ScrRectSprite.width / 2;
		//	std::cout << "Left collision:" << hitinfoLeftUp.intersectPoint.x << "/" << hitinfoLeftDown.intersectPoint.x << "/" << m_Velocity << std::endl;
		//}
		//else if (hitinfoRightUp.intersectPoint.x != 0 or hitinfoRightDown.intersectPoint.x != 0)
		//{
		//	float highestCollisionX = std::max(hitinfoRightUp.intersectPoint.x, hitinfoRightDown.intersectPoint.x);
		//	//m_CenterPos.x = highestCollisionX + m_ScrRectSprite.width / 2;
		//	std::cout << "Right collision:" << hitinfoRightUp.intersectPoint.x<< "/" << hitinfoRightDown.intersectPoint.x << "/" << m_Velocity << std::endl;
		//}
	}
	m_IsGrounded = grounded;
}

void Mario::Move(const Uint8* pStates)
{
	if (pStates[SDL_SCANCODE_RIGHT] or pStates[SDL_SCANCODE_D])
	{
		m_Velocity.x = 100.f;
	}
	else if (pStates[SDL_SCANCODE_LEFT] or pStates[SDL_SCANCODE_A])
	{
		m_Velocity.x = -100.f;
	}
	else
	{
		m_Velocity.x = 0.f;
	}
	if ((pStates[SDL_SCANCODE_DOWN] or pStates[SDL_SCANCODE_S]) and m_IsGrounded)
	{
		m_MarioState = MarioState::ducking;
	}
	if ((pStates[SDL_SCANCODE_UP] or pStates[SDL_SCANCODE_W] or pStates[SDL_SCANCODE_SPACE])and m_IsGrounded)
	{
		
		m_Velocity.y = 300.f;
		m_IsGrounded = false;
	}
	if (pStates[SDL_SCANCODE_R])
	{
		m_CenterPos = Point2f{ 20.f,500.f };
		m_Velocity = Vector2f{};
	}
	if (m_CenterPos.y < -10.f)
	{
		m_CenterPos = Point2f{ 20.f,500.f };
		m_Velocity = Vector2f{};
	}
}

void Mario::UpdateState()
{
	if (m_Velocity.y > 0)m_MarioState = MarioState::jumping;
	else if (m_Velocity.x == 0)m_MarioState = MarioState::none;
	if (m_Velocity.x > 0)m_IsRight = true;
	else m_IsRight = false;
}

Point2f Mario::GetPos()
{
	return m_CenterPos;
}
