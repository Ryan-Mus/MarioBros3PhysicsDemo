#pragma once
class Enemy
{
public:
	Enemy();

	virtual void Draw() const = 0;
	virtual void Update(float elapsedSec) = 0;
protected:
	Point2f m_Pos;
	Rectf m_ScrRect;
private:
	
};

