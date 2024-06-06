#pragma once
#include "texture.h"
#include "vector2f.h"
#include <vector>
#include "utils.h"
#include <iostream>
#include "Physics.h"


class Mario final
{
	enum class MarioState
	{
		jumping,
		running,
		ducking,
		sliding,
		none,
	};

	enum class MarioType
	{
		big,
		small,
		leaf,
		star,
	};
public:
	explicit Mario(const Point2f& startPos, const std::vector<std::vector<Point2f>>& Vertices, Texture* spritesheet);

	void Draw() const;
	void Update(float elapsedSec, const Uint8* pStates, const std::vector<Block*>& blocks, const std::vector<Enemy*>& Enemy);
	bool IsDebugging()const noexcept;

	bool IsAlive() noexcept;
	
	Point2f GetPos()const noexcept;
private:
	Point2f m_CenterPos;;
	Vector2f m_PlayerForce;

	Texture* m_pSpriteSheet;
	
	MarioState m_MarioState;
	MarioType m_MarioType;
	bool m_IsRight;
	bool m_IsGrounded;
	float m_InvincibleTime;
	float m_AccJumpSec;

	Rectf m_SrcRectSprite;
	float m_AccSec;
	int m_FrameNr;

	Physics m_Physics;

	bool m_DebugMode;

	void Animate(float elapsedSec);
	void HandlePlayerInput(const Uint8* pStates,float elapsedSec);
	void UpdateState(float elapsedSec,const std::vector<Block*>& blocks);
};

