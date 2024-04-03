#include "pch.h"
#include "Mario.h"
#include <iostream>

Mario::Mario(Texture* spritesheet, const Point2f& startPos) :
	m_Velocity{}, m_CenterPos{ startPos }, m_IsRight{}, m_IsGrounded{ false }, m_FrameNr{},
	m_SrcRectSprite{}, m_PrevPos{}, m_AccSec{}, m_MarioState{MarioState::none}
{
	m_pSpriteSheet = new Texture{ "Mario&LuigiSpritesheet.png" };
}

Mario::~Mario()
{
	delete m_pSpriteSheet;
	m_pSpriteSheet = nullptr;
}

Mario::Mario(const Mario& other)
{
}

Mario& Mario::operator=(const Mario& other)
{
	// TODO: insert return statement here
}

void Mario::Draw() 
{
	Rectf dstRect{
		m_CenterPos.x - m_SrcRectSprite.width/2,
		m_CenterPos.y - m_SrcRectSprite.height/2,
		m_SrcRectSprite.width,
		m_SrcRectSprite.height
	};
	utils::SetColor(Color4f{ 0.f, 0.f, 0.f, 1.f });

	utils::DrawRect(m_CenterPos.x - m_SrcRectSprite.width / 2, m_CenterPos.y - m_SrcRectSprite.height / 2, m_SrcRectSprite.width, m_SrcRectSprite.height);
	utils::DrawLine(m_CenterPos, Point2f{ m_CenterPos.x + m_Velocity.x / 10.f, m_CenterPos.y + m_Velocity.y / 10.f });

	glPushMatrix();
	if (m_IsRight)
	{
		glTranslatef(m_CenterPos.x, m_CenterPos.y, 0);
		glScalef(-1.f, 1.f, 1.f);
		glTranslatef(-m_CenterPos.x, -m_CenterPos.y, 0);
		
	}
	m_pSpriteSheet->Draw(dstRect, m_SrcRectSprite);
	glPopMatrix();


}

void Mario::Update(float elapsedSec, std::vector<std::vector<Point2f>> vertices, const Uint8* pStates)
{
	m_PrevPos = m_CenterPos;
	const float gravity{ 500.f };
	if (!m_IsGrounded)
	{
		//m_Velocity.y -= gravity*elapsedSec;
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
		m_SrcRectSprite = Rectf{73.f,93.f,16.f,26.f };
		break;
	case Mario::MarioState::running:
		m_AccSec += elapsedSec;

		if (m_AccSec > (5.f / std::abs(m_Velocity.x)))
		{
			++m_FrameNr %= 3;
			m_AccSec -= 5.f/std::abs(m_Velocity.x);
		}
		switch (m_FrameNr)
		{
		case 0:
			m_SrcRectSprite.left = 1.f;
			break;
		case 1: 
			m_SrcRectSprite.left = 19.f;
			break;
		case 2:
			m_SrcRectSprite.left = 37.f;
			break;
		default:
			m_SrcRectSprite.left = 1.f;
			break;
		}
		std::cout << m_FrameNr << " " << m_AccSec <<  std::endl;
		m_SrcRectSprite.bottom = 93.f;
		m_SrcRectSprite.width = 14.f;
		m_SrcRectSprite.height = 27.f;
		break;
	case Mario::MarioState::ducking:
		m_SrcRectSprite = Rectf{ 54.f,100.f,16.f,20.f };
		break;
	case Mario::MarioState::none:
		m_SrcRectSprite = Rectf{ 1.f,93.f,14.f,27.f };
		break;
	default:
		break;
	}
}

void Mario::CheckCollision(std::vector<std::vector<Point2f>> Vertices)
{
	Point2f RayPDownLeftStart{ m_CenterPos.x - m_SrcRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPDownLeftEnd{ m_CenterPos.x - m_SrcRectSprite.width / 2,m_CenterPos.y - m_SrcRectSprite.height / 2 };
	Point2f RayPDownRightStart{ m_CenterPos.x + m_SrcRectSprite.width / 2,m_CenterPos.y };
	Point2f RayPDownRightEnd{ m_CenterPos.x + m_SrcRectSprite.width / 2,m_CenterPos.y - m_SrcRectSprite.height / 2 };

	Point2f RayPUpLeftStart{ m_CenterPos.x - m_SrcRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPUpLeftEnd{ m_CenterPos.x - m_SrcRectSprite.width / 2,m_CenterPos.y + m_SrcRectSprite.height / 2 };
	Point2f RayPUpRightStart{ m_CenterPos.x + m_SrcRectSprite.width / 2 ,m_CenterPos.y };
	Point2f RayPUpRightEnd{ m_CenterPos.x + m_SrcRectSprite.width / 2,m_CenterPos.y + m_SrcRectSprite.height / 2 };

	Point2f RayPLeftUpStart{ m_CenterPos.x ,m_CenterPos.y + m_SrcRectSprite.height / 2 - 2 };
	Point2f RayPLeftUpEnd{ m_CenterPos.x - m_SrcRectSprite.width / 2 - 2,m_CenterPos.y + m_SrcRectSprite.height / 2 - 2 };
	Point2f RayPLeftDownStart{ m_CenterPos.x,m_CenterPos.y - m_SrcRectSprite.height / 2 + 2 };
	Point2f RayPLeftDownEnd{ m_CenterPos.x - m_SrcRectSprite.width / 2 - 2,m_CenterPos.y - m_SrcRectSprite.height / 2 + 2 };

	Point2f RayPRightUpStart{ m_CenterPos.x ,m_CenterPos.y + m_SrcRectSprite.height / 2 - 2 };
	Point2f RayPRightUpEnd{ m_CenterPos.x + m_SrcRectSprite.width / 2 + 2,m_CenterPos.y + m_SrcRectSprite.height / 2 - 2 };
	Point2f RayPRightDownStart{ m_CenterPos.x,m_CenterPos.y - m_SrcRectSprite.height / 2 + 2 };
	Point2f RayPRightDownEnd{ m_CenterPos.x + m_SrcRectSprite.width / 2 + 2,m_CenterPos.y - m_SrcRectSprite.height / 2 + 2 };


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
				m_CenterPos.y = highestCollisionY + m_SrcRectSprite.height / 2;
			}
			//std::cout << "Down collision:" << hitinfoDownLeft.intersectPoint.y << "/" << hitinfoDownRight.intersectPoint.y << "/" << m_Velocity << std::endl;
		}
		else if (hitinfoUpLeft.intersectPoint.y != 0 or hitinfoUpRight.intersectPoint.y != 0)
		{
			if(hitinfoUpLeft.intersectPoint.y != 0 and hitinfoUpRight.intersectPoint.y != 0)
			{ 
				float lowestCollisionY = std::min(hitinfoUpLeft.intersectPoint.y, hitinfoUpRight.intersectPoint.y);
				if (lowestCollisionY != 0)
				{
					m_CenterPos.y = lowestCollisionY - m_SrcRectSprite.height / 2;
					m_Velocity.y = 0;
				}
			}
			else
			{
				m_CenterPos.y = hitinfoUpLeft.intersectPoint.y + hitinfoUpRight.intersectPoint.y - m_SrcRectSprite.height / 2;
				m_Velocity.y = 0;
			}
			//std::cout << "Up collision:" << hitinfoUpLeft.intersectPoint.y << "/" << hitinfoUpRight.intersectPoint.y << "/" << m_Velocity << std::endl;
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

	if ((pStates[SDL_SCANCODE_DOWN] or pStates[SDL_SCANCODE_S]) )//and m_IsGrounded)
	{
		m_MarioState = MarioState::ducking;
		m_Velocity.y = -100.f;
	}
	else
	{
		m_MarioState = MarioState::none;
	}

	if ((pStates[SDL_SCANCODE_UP] or pStates[SDL_SCANCODE_W] or pStates[SDL_SCANCODE_SPACE]))//and m_IsGrounded)
	{
		
		m_Velocity.y = 100.f;
		m_IsGrounded = false;
	}
	if (pStates[SDL_SCANCODE_R])
	{
		m_MarioState = MarioState::none;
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
	if (m_MarioState != MarioState::ducking)
	{
		if (m_Velocity.y > 0)m_MarioState = MarioState::jumping;
		else if (m_Velocity.x == 0)m_MarioState = MarioState::none;
		else m_MarioState = MarioState::running;
		
	}
	if (m_Velocity.x < 0)m_IsRight = false;
	if (m_Velocity.x > 0)m_IsRight = true;
}

Point2f Mario::GetPos()
{
	return m_CenterPos;
}
