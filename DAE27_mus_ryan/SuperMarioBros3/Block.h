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
	Block(const BlockType& blockType, const Point2f& pos);

	~Block();
	Block(const Block& other) = delete;
	Block& operator=(const Block& other) = delete;

	void Draw() const;
	void Update(float elapsedSec);
	void ChangeType(const BlockType& newBlockType);

	
private:
	static Texture* m_pSpriteSheet;
	static int m_InstanceCounter; 

	BlockType m_BlockType;
	Rectf m_ScrRect;
	Point2f m_Pos;

	int m_NrFrames;
	float m_CumSec;
	int m_Frame;

	void Animate(float elapsedSec);
};

