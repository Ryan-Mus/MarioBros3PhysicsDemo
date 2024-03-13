#pragma once
#include "Vector2f.h"
#include <vector>
class SquareSmiley
{
public:
	SquareSmiley(const Point2f& pos);
	~SquareSmiley();

	void Draw()const;
	void Update(float elapsedSec,const std::vector<std::vector<Point2f>>& vertices);
	void SetPosition(const Point2f& newPos);
	void SetPosition(float left, float bottom);
	Point2f GetPosition();

private:
	
	Rectf m_Bounds;
	Vector2f m_Velocity;
};

