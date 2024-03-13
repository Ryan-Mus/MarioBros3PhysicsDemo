#include "pch.h"
#include "SquareSmiley.h"
#include "utils.h"
#include <iostream>

SquareSmiley::SquareSmiley(const Point2f& pos): m_Velocity{}
{
	
	m_Bounds = Rectf{ pos.x,pos.y,10.f,10.f};
}

SquareSmiley::~SquareSmiley()
{
}

void SquareSmiley::Draw() const
{
	utils::FillRect(m_Bounds);
}

void SquareSmiley::Update(float elapsedSec,const std::vector<std::vector<Point2f>>& vertices)
{
	Point2f RayPLeftStart{ m_Bounds.left,m_Bounds.bottom + m_Bounds.height };
	Point2f RayPLeftEnd{ m_Bounds.left,m_Bounds.bottom-1};
	Point2f RayPRightStart{ m_Bounds.left+m_Bounds.width,m_Bounds.bottom + m_Bounds.height };
	Point2f RayPRightEnd{ m_Bounds.left + m_Bounds.width,m_Bounds.bottom - 1 };
	utils::HitInfo hitinfoLeft{};
	utils::HitInfo hitinfoRight{};
	for (std::vector<Point2f> objectvertices : vertices)
	{
		if (hitinfoLeft.normal.Length() == 0 and hitinfoRight.normal.Length() == 0)
		{
			utils::Raycast(objectvertices, RayPLeftStart, RayPLeftEnd, hitinfoLeft);
			utils::Raycast(objectvertices, RayPRightStart, RayPRightEnd, hitinfoRight);
		}
	}
	

	float gravity{1.f};
	m_Velocity.y -= gravity;

	if (hitinfoLeft.normal.Length() != 0)
	{
		m_Velocity.y = 0;
		m_Bounds.bottom = hitinfoLeft.intersectPoint.y;
	}
	else if(hitinfoRight.normal.Length() != 0)
	{
		m_Velocity.y = 0;
		m_Bounds.bottom = hitinfoRight.intersectPoint.y;
	}

	m_Bounds.left += m_Velocity.x * elapsedSec;
	m_Bounds.bottom += m_Velocity.y * elapsedSec;

}

void SquareSmiley::SetPosition(const Point2f& newPos)
{
	m_Bounds.left = newPos.x;
	m_Bounds.bottom = newPos.y;
}

void SquareSmiley::SetPosition(float left, float bottom)
{
	SetPosition(Point2f{ left,bottom });
}

Point2f SquareSmiley::GetPosition()
{
	return Point2f{ m_Bounds.left,m_Bounds.bottom };
}
