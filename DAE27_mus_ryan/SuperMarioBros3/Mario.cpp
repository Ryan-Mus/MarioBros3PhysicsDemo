#include "pch.h"
#include "Mario.h"

Mario::Mario(Texture* spritesheet, const Point2f& startPos) :
	m_Velocity{}, m_CenterPos{ startPos }, IsRight{},
m_pSpriteSheet{ spritesheet }, m_ScrRectSprite{}
,m_MarioState{MarioState::none}
{
}

Mario::~Mario()
{
	m_pSpriteSheet = nullptr;
}

void Mario::Draw() const
{
	Rectf dstRect{
		m_CenterPos.x - m_ScrRectSprite.width/2,
		m_CenterPos.y - m_ScrRectSprite.height/2,
		m_ScrRectSprite.width,
		m_ScrRectSprite.height
	};
	if (IsRight)
	{
		glPushMatrix();
		glRotatef(180.f, 0, 0, 1);
		m_pSpriteSheet->Draw(dstRect, m_ScrRectSprite);
		glPopMatrix();
	}
	else
	{
		m_pSpriteSheet->Draw(dstRect, m_ScrRectSprite);
	}
}

void Mario::Update(float elapsedSec, std::vector<std::vector<Point2f>> vertices, const Uint8* pStates)
{
	const float gravity{ 1.f };
	m_CenterPos += m_Velocity * elapsedSec;
	Move(pStates);
	CheckCollision(vertices);
	Animate(elapsedSec);

	if (m_Velocity.Length() == 0)
	{
		m_MarioState = MarioState::none;
	}
}

void Mario::Animate(float elapsedSec)
{
	switch (m_MarioState)
	{
	case Mario::MarioState::jumping:
		m_ScrRectSprite = Rectf{};
		break;
	case Mario::MarioState::falling:
		m_ScrRectSprite = Rectf{};
		break;
	case Mario::MarioState::ducking:
		m_ScrRectSprite = Rectf{};
		break;
	case Mario::MarioState::none:
		m_ScrRectSprite = Rectf{};
		break;
	default:
		break;
	}
}

void Mario::CheckCollision(std::vector<std::vector<Point2f>> Vertices)
{
	Point2f RayPLeftStart{ m_CenterPos.x - m_ScrRectSprite.width / 2 ,m_CenterPos.y + m_ScrRectSprite.height / 2 };
	Point2f RayPLeftEnd{ m_CenterPos.x - m_ScrRectSprite.width / 2,m_CenterPos.y - m_ScrRectSprite.height / 2 - 1.f};
	Point2f RayPRightStart{ m_CenterPos.x + m_ScrRectSprite.width/2,m_CenterPos.y + m_ScrRectSprite.height / 2 };
	Point2f RayPRightEnd{ m_CenterPos.x + m_ScrRectSprite.width/2,m_CenterPos.y - m_ScrRectSprite.height / 2 -1.f};
	utils::HitInfo hitinfoLeft{};
	utils::HitInfo hitinfoRight{};
	for (std::vector<Point2f> objectvertices : Vertices)
	{
		if (hitinfoLeft.normal.Length() == 0 and hitinfoRight.normal.Length() == 0)
		{
			utils::Raycast(objectvertices, RayPLeftStart, RayPLeftEnd, hitinfoLeft);
			utils::Raycast(objectvertices, RayPRightStart, RayPRightEnd, hitinfoRight);
		}
		if (hitinfoLeft.normal.Length() != 0)
		{
			m_Velocity.y = 0;
			m_CenterPos.y = hitinfoRight.intersectPoint.y - m_ScrRectSprite.height;
		}
		else if (hitinfoRight.normal.Length() != 0)
		{
			m_Velocity.y = 0;
			m_CenterPos.y = hitinfoRight.intersectPoint.y - m_ScrRectSprite.height;
		}
	}
}

void Mario::Move(const Uint8* pStates)
{
	if (pStates[SDL_SCANCODE_RIGHT] or pStates[SDL_SCANCODE_D])
	{
		m_Velocity.x = 20.f;
	}
	if (pStates[SDL_SCANCODE_LEFT] or pStates[SDL_SCANCODE_A])
	{
		m_Velocity.x = -20.f;
	}
	if (pStates[SDL_SCANCODE_DOWN] or pStates[SDL_SCANCODE_S])
	{
		m_MarioState = MarioState::ducking;
	}
	if (pStates[SDL_SCANCODE_UP] or pStates[SDL_SCANCODE_W] or pStates[SDL_SCANCODE_SPACE])
	{
		if (m_MarioState != MarioState::jumping and m_MarioState != MarioState::falling)
		{
			m_Velocity.y = 10.f;
		}
	}
}
