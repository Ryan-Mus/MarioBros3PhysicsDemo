#include "pch.h"
#include "Item.h"
#include "utils.h"
#include "UI.h"

Texture* Item::m_pSpriteSheet{ nullptr };
int Item::m_InstancesCounter{ 0 };

Item::Item(const ItemType& itemType, const Point2f& pos) : m_ItemType{ itemType }, m_Pos{pos}, m_IsPicked{false}, m_IsSpawned{false},m_Velocity{50,0}
{
	switch (m_ItemType)
	{
	case ItemType::mushroom:
		m_ScrRect = Rectf{1.f,24.f,16.f,16.f};
		break;
	case ItemType::star:
		m_ScrRect = Rectf{90.f,24.f,16,16.f};
		break;
	case ItemType::pow:
		m_ScrRect = Rectf{19.f,24.f,16,16.f};
		m_Velocity.x = 0;
		break;
	case ItemType::leaf:
		m_ScrRect = Rectf{55.f,24.f,16.f,16.f};
		break;
	case ItemType::empty:
		m_IsPicked = true;
	default:
		break;
	}
}

void Item::Draw() const
{
	if (m_IsSpawned and !m_IsPicked)
	{
		m_pSpriteSheet->Draw(Rectf{ m_Pos.x,m_Pos.y,m_ScrRect.width,m_ScrRect.height }, m_ScrRect);
	}
	else if (m_ItemType == ItemType::pow and m_IsPicked)
	{
		Rectf scrRect{ 37.f,24.f,16.f,16.f };
		m_pSpriteSheet->Draw(Rectf{ m_Pos.x,m_Pos.y,scrRect.width,scrRect.height }, scrRect);
	}
}

void Item::DrawCollision() const
{
	utils::DrawEllipse(Point2f{ m_Pos.x + m_ScrRect.width / 2,m_Pos.y + m_ScrRect.height/2 }, 10.f, 10.f);
}

void Item::Update(float elapsedSec)
{
	if (m_IsSpawned and !m_IsPicked and m_ItemType != ItemType::pow)
	{
		m_Velocity.y -= 500.f * elapsedSec;
		m_Pos += m_Velocity * elapsedSec;
	}
}



void Item::CalcMapCollision(std::vector<std::vector<Point2f>>& vertices)
{
	Point2f rayDownLeft1{ m_Pos.x,m_Pos.y + m_ScrRect.height / 2 };
	Point2f rayDownLeft2{ m_Pos.x,m_Pos.y - 1 };
	Point2f rayDownRight1{ m_Pos.x + m_ScrRect.width,m_Pos.y + m_ScrRect.height / 2 };
	Point2f rayDownRight2{ m_Pos.x + m_ScrRect.width,m_Pos.y - 1 };
	Point2f rayLeft1{ m_Pos.x + m_ScrRect.width / 2,m_Pos.y + m_ScrRect.height / 2 + 1 };
	Point2f rayLeft2{ m_Pos.x - 1,m_Pos.y + m_ScrRect.height / 2 + 1 };
	Point2f rayRight1{ m_Pos.x + m_ScrRect.width / 2,m_Pos.y + m_ScrRect.height / 2 + 1 };
	Point2f rayRight2{ m_Pos.x + m_ScrRect.width / 2 + 1,m_Pos.y + m_ScrRect.height / 2 + 1 };

	utils::HitInfo downLeft{};
	utils::HitInfo downRight{};
	utils::HitInfo left{};
	utils::HitInfo right{};

	if (m_IsSpawned and !m_IsPicked)
	{
		for (int i{}; i < vertices.size(); i++)
		{
			if (utils::Raycast(vertices[i], rayDownLeft1, rayDownLeft2, downLeft))
			{
				m_Velocity.y = 0;
				m_Pos.y = downLeft.intersectPoint.y;
				//std::cout << "Hit Down Left \n";
			}
			if (utils::Raycast(vertices[i], rayDownRight1, rayDownRight2, downRight))
			{
				m_Velocity.y = 0;
				m_Pos.y = downRight.intersectPoint.y;
				//std::cout << "Hit Down Right\n";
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

ItemType Item::PickUp(const Point2f& playerPos)
{
	if (m_IsSpawned)
	{
		if (!m_IsPicked)
		{
			if (utils::GetDistance(Point2f{ m_Pos.x + m_ScrRect.width / 2,m_Pos.y + m_ScrRect.height / 2 }, playerPos) < 20.f)
			{
				m_IsPicked = true;
				UI::getInstance().Score(m_Pos,1000);
				return m_ItemType;
			}
		}
		else return ItemType::empty;
	}
	return ItemType::empty;

}

void Item::Spawn()
{
	if(!m_IsSpawned)
	{
		m_Pos.y += 16.f;
		m_IsSpawned = true;
	}
}

void Item::SetTexture(Texture* spritesheet)
{
	Item::m_pSpriteSheet = spritesheet;
}
