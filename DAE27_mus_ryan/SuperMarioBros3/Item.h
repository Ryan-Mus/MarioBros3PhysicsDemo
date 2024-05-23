#pragma once
#include "Texture.h"
#include "vector2f.h"
#include <vector>

enum class ItemType
{
	mushroom,
	star,
	pow,
	leaf,
	empty
};

class Item
{
	
public:
	
	explicit Item(const ItemType& itemType,const Point2f& pos);

	void Draw() const;
	void DrawCollision() const;
	void Update(float elapsedSec);
	void CalcMapCollision(std::vector<std::vector<Point2f>>& vertices);
	ItemType PickUp(const Point2f& playerPos);
	void Spawn();
	void SetTexture(Texture* spritesheet);
private:
	static Texture* m_pSpriteSheet;
	static int m_InstancesCounter;

	ItemType m_ItemType;
	Vector2f m_Velocity;
	Point2f m_Pos;
	Rectf m_ScrRect;
	bool m_IsPicked;
	bool m_IsSpawned;
};

