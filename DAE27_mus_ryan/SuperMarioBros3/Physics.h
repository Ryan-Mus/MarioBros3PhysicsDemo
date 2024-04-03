#pragma once
#include <vector>
#include "vector2f.h"
class Physics
{
public:
	Physics();

	bool CheckCollision() const;
	void UpdatePos(Point2f& pos);
	void CalcForces();

private:
	std::vector<std::vector<Point2f>> m_MapVertices;
	Point2f m_Pos;
	float m_Radius;
	float m_FrictionFactor;
	float m_Mass;

	Vector2f m_vPlayerInput;
	Vector2f m_vGravity;
	Vector2f m_vFriction;
	Vector2f m_vReactForce;

	Vector2f m_vNormal;

	Vector2f GetTotalForce();
	

};

