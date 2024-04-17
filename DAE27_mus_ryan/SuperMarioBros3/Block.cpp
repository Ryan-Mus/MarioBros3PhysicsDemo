#include "pch.h"
#include "Block.h"

Texture* Block::m_pSpriteSheet{ nullptr };
int Block::m_InstanceCounter{ 0 };

Block::Block(const BlockType& blockType, const Point2f& pos): m_BlockType{blockType},m_LeftBottom{pos}
,m_ScrRect{},m_CumSec{},m_NrFrames{},m_Frame{},m_IsHit{}
{
	if (m_InstanceCounter == 0)
	{
		m_pSpriteSheet = new Texture{ "Stage Tiles.png" };
	}
	m_InstanceCounter++;
}

Block::~Block()
{
	m_InstanceCounter--;
	if (m_InstanceCounter == 0)
	{
		delete m_pSpriteSheet;
		m_pSpriteSheet = nullptr;
	}
}

void Block::Draw() const
{
	Block::m_pSpriteSheet->Draw(Rectf{ m_LeftBottom.x,m_LeftBottom.y,m_ScrRect.width,m_ScrRect.height }, m_ScrRect);
}

void Block::Update(float elapsedSec)
{
	Animate(elapsedSec);
}

void Block::SetIsHit(bool isHit)
{
	m_IsHit = isHit;
}

void Block::ChangeType(const BlockType& newBlockType)
{
	m_BlockType = newBlockType;
}

Block::BlockType Block::GetType() const
{
	return m_BlockType;
}

Point2f Block::GetLeftBottom() const
{
	return m_LeftBottom;
}

Rectf Block::GetScrRect() const
{
	return m_ScrRect;
}

void Block::Animate(float elapsedSec)
{
	m_CumSec += elapsedSec;
	switch (m_BlockType)
	{
	case Block::BlockType::coin:
		m_NrFrames = 5;
		if (m_CumSec > 0.15f)
		{
			m_CumSec -= 0.15f;
			++m_Frame %= m_NrFrames;
		}
		m_ScrRect = Rectf
		{953.f + 17*m_Frame
		,69.f,16.f,16.f};
		break;
	case Block::BlockType::brick:
		m_NrFrames = 4;
		if (m_CumSec > 0.25f)
		{
			m_CumSec -= 0.25f;
			++m_Frame %= m_NrFrames;
		}
		m_ScrRect = Rectf
		{ 1038.f + 17 * m_Frame
		,1.f,16.f,16.f };
		break;
	case Block::BlockType::note:
		m_NrFrames = 3;
		if (m_CumSec > 0.3f)
		{
			m_CumSec -= 0.3f;
			
			++m_Frame %= m_NrFrames;
		}
		m_ScrRect = Rectf
		{ 1038.f + 17 * m_Frame
		,103.f,16.f,16.f };
		break;
	case Block::BlockType::lucky:
		m_NrFrames = 4;
		if (m_CumSec > 0.25f)
		{
			m_CumSec -= 0.25f;
			++m_Frame %= m_NrFrames;
		}
		m_ScrRect = Rectf
		{ 1140.f + 17.f * m_Frame
		,1.f,16.f,16.f };
		break;
	case Block::BlockType::empty:
		m_ScrRect = Rectf
		{ 1021.f,18.f,16.f,16.f };
		break;
	default:
		break;
	}
}