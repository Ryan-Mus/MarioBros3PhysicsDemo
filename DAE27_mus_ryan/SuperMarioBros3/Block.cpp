#include "pch.h"
#include "Block.h"

Texture* Block::m_pSpriteSheet{ nullptr };


Block::Block(const BlockType& blockType, const ItemType& itemType, const Point2f& pos): m_BlockType{blockType},m_LeftBottom{pos}
,m_ScrRect{},m_CumSec{},m_NrFrames{},m_Frame{},m_IsHit{}, m_Item{itemType,pos}
{
}


void Block::Draw() const
{
	Block::m_pSpriteSheet->Draw(Rectf{ m_LeftBottom.x,m_LeftBottom.y,m_ScrRect.width,m_ScrRect.height }, m_ScrRect);
	m_Item.Draw();
}

void Block::Update(float elapsedSec, std::vector<std::vector<Point2f>>& vertices)
{
	Animate(elapsedSec);
	m_Item.Update(elapsedSec);
	m_Item.CalcMapCollision(vertices);
}

void Block::SetIsHit(bool isHit)
{
	m_IsHit = isHit;
	if (isHit)
	{
		m_Item.Spawn();
		if (m_BlockType == BlockType::lucky)
		{
			m_BlockType = BlockType::empty;
		}
	}
}

void Block::ChangeType(const BlockType& newBlockType)
{
	m_BlockType = newBlockType;
}

void Block::SetTexture(Texture* blockspriteSheet, Texture* itemspritesheet)
{
	Block::m_pSpriteSheet = blockspriteSheet;
	m_Item.SetTexture(itemspritesheet);
}

ItemType Block::PickUpItem(const Point2f& playerpos)
{
	return m_Item.PickUp(playerpos);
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
	case Block::BlockType::none:
		m_ScrRect = Rectf{ 943.f,69.f,1.f,1.f };
		break;
	default:
		break;
	}
}