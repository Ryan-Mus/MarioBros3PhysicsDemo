#pragma once
#include "Goomba.h"
class Paragoomba: public Goomba
{
public:
	explicit Paragoomba(const Point2f& pos, const Vector2f& velocity);
	virtual void Update(float elapsedSec) override;
	virtual void Draw() const override;
	void Hit();
private:
	int m_Lives;
	float m_JumpTime;
	bool m_CanJump;
	Rectf m_WingScrRect;
	float m_AccSec;
	virtual void Animate(float elapsedSec) override;
};

