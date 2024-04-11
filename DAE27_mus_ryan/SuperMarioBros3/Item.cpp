#include "pch.h"
#include "Item.h"
#include "utils.h"

Texture* Item::m_pSpriteSheet{ nullptr };
int Item::m_InstancesCounter{ 0 };

Item::Item(const ItemType& itemType, const Point2f& pos) : m_ItemType{ itemType }, m_Pos{pos}
{
	switch (m_ItemType)
	{
	case Item::ItemType::mushroom:
		m_ScrRect = Rectf{};
		break;
	case Item::ItemType::star:
		m_ScrRect = Rectf{};
		break;
	case Item::ItemType::pow:
		m_ScrRect = Rectf{};
		break;
	case Item::ItemType::leaf:
		m_ScrRect = Rectf{};
		break;
	default:
		break;
	}

	if (Item::m_InstancesCounter == 0)
	{
		m_pSpriteSheet = new Texture{ "Items.png" };
	}
	m_InstancesCounter++;
}

Item::~Item()
{
	m_InstancesCounter--;
	if (m_InstancesCounter == 0)
	{
		delete m_pSpriteSheet;
		m_pSpriteSheet = nullptr;
	}
}

void Item::Draw() const
{
	m_pSpriteSheet->Draw(Rectf{ m_Pos.x,m_Pos.y,m_ScrRect.width,m_ScrRect.height }, m_ScrRect);
}

bool Item::PickUp(const Point2f& playerPos)
{
	return utils::GetDistance(m_Pos,playerPos) < 16.f;
}
