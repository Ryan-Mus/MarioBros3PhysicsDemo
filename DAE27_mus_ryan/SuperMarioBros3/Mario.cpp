#include "pch.h"
#include "Mario.h"

Mario::Mario(Texture* spritesheet, const Point2f& startPos) :
	m_Velocity{}, m_CenterPos{ startPos }, m_IsRight{},m_IsGrounded{false},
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
	if (m_IsRight)
	{
		glPushMatrix();
		//m_pSpriteSheet->Draw(dstRect, m_ScrRectSprite);
		utils::DrawRect(Rectf{ m_CenterPos.x - 8.f,m_CenterPos.y - 16.f,16.f,32.f });
		utils::DrawLine(m_CenterPos, Point2f{ m_CenterPos.x + m_Velocity.x/10.f  , m_CenterPos.y + m_Velocity.y/10.f });
		glPopMatrix();
	}
	else
	{
		utils::DrawRect(Rectf{ m_CenterPos.x - 8.f,m_CenterPos.y - 16.f,16.f,32.f });
		utils::DrawLine(m_CenterPos, Point2f{ m_CenterPos.x + m_Velocity.x/10.f  , m_CenterPos.y + m_Velocity.y/10.f });
		//m_pSpriteSheet->Draw(dstRect, m_ScrRectSprite);
	}
}

void Mario::Update(float elapsedSec, std::vector<std::vector<Point2f>> vertices, const Uint8* pStates)
{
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

	if (m_Velocity.Length() == 0)
	{
		m_MarioState = MarioState::none;
	}
	std::cout << m_IsRight << std::endl;
}

void Mario::Animate(float elapsedSec)
{
	switch (m_MarioState)
	{
	case Mario::MarioState::jumping:
		m_ScrRectSprite = Rectf{0.f,0.f,16.f,32.f };
		break;
	case Mario::MarioState::falling:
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
			m_IsGrounded = false;
			utils::Raycast(objectvertices, RayPLeftStart, RayPLeftEnd, hitinfoLeft);
			utils::Raycast(objectvertices, RayPRightStart, RayPRightEnd, hitinfoRight);
		}
		if (hitinfoLeft.normal.Length() != 0)
		{
			m_IsGrounded = true;
			m_CenterPos.y = hitinfoLeft.intersectPoint.y + m_ScrRectSprite.height/2+1.f;
		}
		else if (hitinfoRight.normal.Length() != 0)
		{
			m_IsGrounded = true;
			m_CenterPos.y = hitinfoRight.intersectPoint.y + m_ScrRectSprite.height/2+1.f;
		}
	}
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
