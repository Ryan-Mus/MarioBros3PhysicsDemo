#pragma once
#include "Enemy.h"
#include "Fireball.h"
class Piranha final: public Enemy 
{
public:
	Piranha(const Point2f& pos);
	

	virtual void Update(float elapsedSec) override;
	virtual void DrawCollision()const override;
	void Aim(const Point2f& targetPos);
	virtual void Draw() const override;
	Point2f GetFireballPos() const noexcept;
private:
	Fireball m_Bullet;
	float m_AccSec;
	bool m_IsAimingRight;
	bool m_IsShooting;
	bool m_IsMovingUp;
	Point2f m_StartPos;
	void Animate(const Point2f& targetPos);
	void Attack(const Point2f& targetPos);
};

