#pragma once
#include "Texture.h"
#include "Item.h"
class Block final
{	
public:
	enum class BlockType
	{
		coin,
		brick,
		note,
		lucky,
		empty,
		none,
	};
	explicit Block(const BlockType& blockType,const ItemType& itemType, const Point2f& pos);

	void Draw() const;
	void DrawCollision() const;
	void Update(float elapsedSec, std::vector<std::vector<Point2f>>& vertices);

	void SetIsHit(bool isHit) noexcept;
	void ChangeType(const BlockType& newBlockType) noexcept;
	void SetTexture(Texture* blockspriteSheet, Texture* itemspritesheet);
	ItemType PickUpItem(const Point2f& playerpos);
	BlockType GetType()const noexcept;
	Point2f GetLeftBottom()const noexcept;
	Rectf GetScrRect()const noexcept;

private:
	static Texture* m_pSpriteSheet;

	Item m_Item;
	BlockType m_BlockType;
	Rectf m_ScrRect;
	Point2f m_LeftBottom;

	int m_NrFrames;
	float m_CumSec;
	int m_Frame;

	bool m_IsHit;

	void Animate(float elapsedSec);
};

