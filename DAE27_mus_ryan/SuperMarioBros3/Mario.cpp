#include "pch.h"
#include "Mario.h"
#include <iostream>
#include "SoundManager.h"

Mario::Mario(const Point2f& startPos, const std::vector<std::vector<Point2f>>& Vertices, Texture* spritesheet) :
	m_PlayerForce{}, m_CenterPos{ startPos }, m_IsRight{}, m_IsGrounded{ false }, m_FrameNr{}, m_AccJumpSec{}, m_InvincibleTime{}, m_DebugMode{ false },
	m_SrcRectSprite{}, m_AccSec{}, m_MarioState{MarioState::none}, m_Physics{Vertices},m_pSpriteSheet{spritesheet}, m_MarioType{MarioType::small}
{
}

void Mario::Draw() const 
{
	Rectf dstRect{
		m_CenterPos.x - m_SrcRectSprite.width/2,
		m_CenterPos.y - m_SrcRectSprite.height/2,
		m_SrcRectSprite.width,
		m_SrcRectSprite.height
	};

	utils::SetColor(Color4f{ 0.f, 0.f, 0.f, 1.f });
	if (m_DebugMode)
	{
		utils::DrawRect(m_CenterPos.x - m_SrcRectSprite.width / 2, m_CenterPos.y - m_SrcRectSprite.height / 2, m_SrcRectSprite.width, m_SrcRectSprite.height);
		utils::DrawEllipse(m_CenterPos, 10, 10);
		m_Physics.DrawVectors(m_CenterPos);
	}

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

void Mario::Update(float elapsedSec,  const Uint8* pStates, const std::vector<Block*>& blocks, const std::vector<Enemy*>& enemies)
{
	HandlePlayerInput(pStates,elapsedSec);
	UpdateState(elapsedSec,blocks);
	Animate(elapsedSec);
	m_IsGrounded = m_Physics.CalcCollision(m_CenterPos,blocks,enemies);
	m_Physics.UpdateVelocity(m_CenterPos, elapsedSec);

}

bool Mario::IsDebugging()const noexcept
{
	return m_DebugMode;
}

bool Mario::IsAlive() noexcept
{
	if (m_Physics.GetNrLives() > 0)
	{
		return true;
	}
	return false;
}

void Mario::Animate(float elapsedSec)
{
	switch (m_MarioType)
	{
	case Mario::MarioType::big:
		switch (m_MarioState)
		{
		case Mario::MarioState::jumping:
			m_SrcRectSprite = Rectf{ 73.f,93.f,16.f,26.f };
			break;
		case Mario::MarioState::running:
			m_AccSec += elapsedSec;

			if (m_AccSec > (5.f / std::abs(m_Physics.GetPlayerSpeed().x)))
			{
				++m_FrameNr %= 3;
				m_AccSec -= 5.f / std::abs(m_Physics.GetPlayerSpeed().x);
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
			//std::cout << m_FrameNr << " " << m_AccSec <<  std::endl;
			m_SrcRectSprite.bottom = 93.f;
			m_SrcRectSprite.width = 16.f;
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
		break;
	case Mario::MarioType::small:
		switch (m_MarioState)
		{
		case Mario::MarioState::jumping:
			m_SrcRectSprite = Rectf{ 37.f,16.f,16.f,16.f };
			break;
		case Mario::MarioState::running:
			m_AccSec += elapsedSec;

			if (m_AccSec > (5.f / std::abs(m_Physics.GetPlayerSpeed().x)))
			{
				++m_FrameNr %= 2;
				m_AccSec -= 5.f / std::abs(m_Physics.GetPlayerSpeed().x);
			}
			switch (m_FrameNr)
			{
			case 0:
				m_SrcRectSprite.left = 3.f;
				break;
			case 1:
				m_SrcRectSprite.left = 20.f;
				break;
			default:
				m_SrcRectSprite.left = 3.f;
				break;
			}
			//std::cout << m_FrameNr << " " << m_AccSec <<  std::endl;
			m_SrcRectSprite.bottom = 16.f;
			m_SrcRectSprite.width = 15.f;
			m_SrcRectSprite.height = 16.f;
			break;
		case Mario::MarioState::ducking:
			m_SrcRectSprite = Rectf{ 3.f,16.f,15.f,16.f };
			break;
		case Mario::MarioState::none:
			m_SrcRectSprite = Rectf{ 3.f,16.f,15.f,16.f };
			break;
		default:
			break;
		}
		break;
	case Mario::MarioType::leaf:
		switch (m_MarioState)
		{
		case Mario::MarioState::jumping:
			m_SrcRectSprite = Rectf{ 105.f,350.f,21.f,28.f };
			break;
		case Mario::MarioState::running:
			m_AccSec += elapsedSec;

			if (m_AccSec > (5.f / std::abs(m_Physics.GetPlayerSpeed().x)))
			{
				++m_FrameNr %= 3;
				m_AccSec -= 5.f / std::abs(m_Physics.GetPlayerSpeed().x);
			}
			switch (m_FrameNr)
			{
			case 0:
				m_SrcRectSprite.left = 1.f;
				break;
			case 1:
				m_SrcRectSprite.left = 27.f;
				break;
			case 2:
				m_SrcRectSprite.left = 53.f;
				break;
			default:
				m_SrcRectSprite.left = 1.f;
				break;
			}
			//std::cout << m_FrameNr << " " << m_AccSec <<  std::endl;
			m_SrcRectSprite.bottom = 350.f;
			m_SrcRectSprite.width = 21.f;
			m_SrcRectSprite.height = 28.f;
			break;
		case Mario::MarioState::ducking:
			m_SrcRectSprite = Rectf{ 79.f,360.f,22.f,18.f };
			break;
		case Mario::MarioState::none:
			m_SrcRectSprite = Rectf{ 1.f,350.f,21.f,28.f };
			break;
		default:
			break;
		}
		break;
	case Mario::MarioType::star:
		switch (m_MarioState)
		{
		case Mario::MarioState::jumping:
			m_SrcRectSprite = Rectf{ 73.f,93.f,16.f,26.f };
			break;
		case Mario::MarioState::running:
			m_AccSec += elapsedSec;

			if (m_AccSec > (5.f / std::abs(m_Physics.GetPlayerSpeed().x)))
			{
				++m_FrameNr %= 3;
				m_AccSec -= 5.f / std::abs(m_Physics.GetPlayerSpeed().x);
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
			//std::cout << m_FrameNr << " " << m_AccSec <<  std::endl;
			m_SrcRectSprite.bottom = 93.f;
			m_SrcRectSprite.width = 16.f;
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
		break;
	default:
		break;
	}
	if (m_Physics.GetImmuneState())
	{
		m_InvincibleTime += elapsedSec;
		if (m_InvincibleTime > 0.1f)
		{
			m_SrcRectSprite = Rectf{ 76.f,0.f,2.f,2.f };
		}
		if (m_InvincibleTime > 0.2f)
		{
			m_InvincibleTime -= 0.2f;
		}
	}
}



void Mario::HandlePlayerInput(const Uint8* pStates, float elapsedSec)
{
	if (pStates[SDL_SCANCODE_RIGHT] or pStates[SDL_SCANCODE_D])
	{
		m_PlayerForce.x = 1050.f;
	}
	else if (pStates[SDL_SCANCODE_LEFT] or pStates[SDL_SCANCODE_A])
	{
		m_PlayerForce.x = -1050.f;
	}
	else
	{
		m_PlayerForce.x = 0.f;
	}

	if ((pStates[SDL_SCANCODE_DOWN] or pStates[SDL_SCANCODE_S])  and m_IsGrounded)
	{
		m_MarioState = MarioState::ducking;
		m_Physics.SetFriction(0.1f);
	}
	else
	{
		m_Physics.SetFriction(0.4f);
		m_MarioState = MarioState::none;
	}

	if ((pStates[SDL_SCANCODE_UP] or pStates[SDL_SCANCODE_W] or pStates[SDL_SCANCODE_SPACE]))
	{ 
		m_AccJumpSec += elapsedSec;
		if (m_IsGrounded)
		{
			m_CenterPos.y += 2.f;
			SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::jump);
			m_Physics.SetPlayerSpeed(Vector2f{ m_Physics.GetPlayerSpeed().x,140.f });
			m_IsGrounded = false;
		}
		if (m_AccJumpSec < 0.38f and m_AccJumpSec > 0.1f and m_Physics.GetPlayerSpeed().y > 0)
		{
			m_Physics.SetPlayerSpeed(Vector2f{ m_Physics.GetPlayerSpeed().x,170.f });
		}
		if (m_MarioType == MarioType::leaf and !m_IsGrounded and m_Physics.GetPlayerSpeed().y < 0)
		{
			m_Physics.SetPlayerSpeed(Vector2f{ m_Physics.GetPlayerSpeed().x,-70.f });
		}
	
		//std::cout << m_AccJumpSec << std::endl;
	}
	else
	{
		m_AccJumpSec = 0;
		
	}
	if(m_IsGrounded)
	{
		m_AccJumpSec = 0;
	}

	if (pStates[SDL_SCANCODE_R])
	{
		m_MarioState = MarioState::none;
		m_CenterPos = Point2f{ 20.f,500.f };
		m_Physics.SetPlayerSpeed(Vector2f{});
	}
	if (pStates[SDL_SCANCODE_M])
	{
		m_DebugMode = true;
	}
	if (pStates[SDL_SCANCODE_N])
	{
		m_DebugMode = false;
	}
	m_Physics.SetPlayerInput(m_PlayerForce);
}

void Mario::UpdateState(float elapsedSec, const std::vector<Block*>& blocks)
{
	if (m_MarioState != MarioState::ducking)
	{
		if (m_Physics.GetPlayerSpeed().y > 1 and !m_IsGrounded)m_MarioState = MarioState::jumping;
		else if (m_Physics.GetPlayerSpeed().x == 0)m_MarioState = MarioState::none;
		else m_MarioState = MarioState::running;
	}
	if (m_Physics.GetPlayerSpeed().x < 0)m_IsRight = false;
	if (m_Physics.GetPlayerSpeed().x > 0)m_IsRight = true;

	m_Physics.UpdateImmune(elapsedSec);
	switch (m_Physics.GetNrLives())
	{
	case 0:
			//reset level
		break;
	case 1:
		m_MarioType = MarioType::small;
		m_Physics.SetRadius(6.f);
		break;
	case 2:
		m_MarioType = MarioType::big;
		m_Physics.SetRadius(8.f);
	default:
		break;
	}

	for (int i{}; i < blocks.size(); i++)
	{
		switch (blocks[i]->PickUpItem(m_CenterPos))
		{
		case ItemType::mushroom:
			if (m_Physics.GetNrLives() == 1)
			{
				m_Physics.AddLife();
				m_MarioType = MarioType::big;
				SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::powerUp);
			}
			break;
		case ItemType::star:
			m_Physics.MakeImmune(10);
			SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::powerUp);
			break;
		case ItemType::pow:
			for (int j{}; j < blocks.size(); j++)
			{
				if (blocks[j]->GetType() == Block::BlockType::coin)
				{
					blocks[j]->ChangeType(Block::BlockType::brick);
				}
			}
			break;
		case ItemType::leaf:
			if (m_Physics.GetNrLives() == 2)
			{
				m_MarioType = MarioType::leaf;
				m_Physics.AddLife();
				SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::powerUp);

			}
			else
			{
				m_Physics.AddLife();
				SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::powerUp);
			}
			break;
		case ItemType::empty:
			break;
		default:
			break;
		}
	}
}

Point2f Mario::GetPos()const noexcept
{
	return m_CenterPos;
}
