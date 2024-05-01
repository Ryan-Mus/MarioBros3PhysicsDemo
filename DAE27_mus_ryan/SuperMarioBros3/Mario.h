#pragma once
#include "texture.h"
#include "vector2f.h"
#include <vector>
#include "utils.h"
#include <iostream>
#include "Physics.h"
#include "SoundEffect.h"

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
public:
	explicit Mario(const Point2f& startPos, const std::vector<std::vector<Point2f>>& Vertices);
	~Mario();
	explicit Mario(const Mario& other) = delete;
	explicit Mario(Mario&& other) = delete;
	Mario& operator=(const Mario& other) = delete;
	Mario& operator=(Mario&& other) = delete;

	void Draw() ;
	void Update(float elapsedSec, const Uint8* pStates, const std::vector<Block*>& blocks, const std::vector<Enemy*>& Enemy);
	
	Point2f GetPos();
private:
	Point2f m_CenterPos;;
	Vector2f m_PlayerForce;

	Texture* m_pSpriteSheet;
	
	MarioState m_MarioState;
	bool m_IsRight;
	bool m_IsGrounded;

	Rectf m_SrcRectSprite;
	float m_AccSec;
	int m_FrameNr;

	Physics m_Physics;

	SoundEffect* m_SoundJump;

	void Animate(float elapsedSec);
	void HandlePlayerInput(const Uint8* pStates);
	void UpdateState();
};

