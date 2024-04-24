#pragma once
#include "Enemy.h"
#include "Vector2f.h"
#include <vector>
class Goomba: public Enemy 
{
public:
	Goomba(const Point2f& pos, const Vector2f& velocity);

	virtual void Update(float elapsedSec) override;
	void CalcMapCollision( std::vector<std::vector<Point2f>>& vertices);
	void Die();
	Rectf GetCollisionBox()const override;
private:

	Vector2f m_Velocity;
	int m_Frame;
	float m_AccSec;
	bool m_IsAlive;
	bool m_IsPauzed;
	void Animate(float elapsedSec);
};

