#pragma once
#include "Texture.h"
class Item
{
public:
	enum class ItemType
	{
		mushroom,
		star,
		pow,
		leaf,
	};
	Item(const ItemType& itemType,const Point2f& pos);

	~Item();
	Item(const Item& other) = delete;
	Item& operator=(const Item& other) = delete;

	void Draw() const;
	bool PickUp(const Point2f& playerPos);
private:
	static Texture* m_pSpriteSheet;
	static int m_InstancesCounter;

	ItemType m_ItemType;
	Point2f m_Pos;
	Rectf m_ScrRect;
};

