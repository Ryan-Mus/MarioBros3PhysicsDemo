#pragma once
#include "Texture.h"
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
	};
	explicit Block(const BlockType& blockType, const Point2f& pos);

	void Draw() const;
	void Update(float elapsedSec);

	void SetIsHit(bool isHit);
	void ChangeType(const BlockType& newBlockType);
	void SetTexture(Texture* spriteSheet);
	BlockType GetType()const;
	Point2f GetLeftBottom()const;
	Rectf GetScrRect()const;

private:
	static Texture* m_pSpriteSheet;
	BlockType m_BlockType;
	Rectf m_ScrRect;
	Point2f m_LeftBottom;

	int m_NrFrames;
	float m_CumSec;
	int m_Frame;

	bool m_IsHit;

	void Animate(float elapsedSec);
};

