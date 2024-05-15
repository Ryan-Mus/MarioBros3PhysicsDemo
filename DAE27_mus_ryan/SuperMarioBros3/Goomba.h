#pragma once
#include "Enemy.h"
#include "Vector2f.h"
#include <vector>
class Goomba: public Enemy 
{
public:
	explicit Goomba(const Point2f& pos, const Vector2f& velocity);

	virtual void Update(float elapsedSec) override;
	void CalcMapCollision( std::vector<std::vector<Point2f>>& vertices);
	void Die();
	Rectf GetCollisionBox()const override;
protected:
	Vector2f m_Velocity;
	int m_Frame;
	float m_AccSec;
	Rectf m_StartFrame;
	void Animate(float elapsedSec);
};

