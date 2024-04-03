#pragma once
#include "texture.h"
#include "vector2f.h"
#include <vector>
#include "utils.h"
#include <iostream>
class Mario final
{
	enum class MarioState
	{
		jumping,
		running,
		ducking,
		none,
	};
public:
	Mario(Texture* spritesheet, const Point2f& startPos);
	~Mario();
	Mario(const Mario& other) = delete;
	Mario& operator=(const Mario& other) = delete;


	void Draw() ;
	void Update(float elapsedSec, std::vector<std::vector<Point2f>> Vertices, const Uint8* pStates);
	
	Point2f GetPos();
private:
	Point2f m_CenterPos;
	Point2f m_PrevPos;
	Vector2f m_Velocity;

	Texture* m_pSpriteSheet;
	
	MarioState m_MarioState;
	bool m_IsRight;
	bool m_IsGrounded;

	Rectf m_SrcRectSprite;
	float m_AccSec;
	int m_FrameNr;


	void Animate(float elapsedSec);
	void CheckCollision(std::vector<std::vector<Point2f>> Vertices);
	void Move(const Uint8* pStates);
	void UpdateState();
};

