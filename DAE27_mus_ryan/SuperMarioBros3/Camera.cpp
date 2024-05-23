#include "pch.h"
#include "Camera.h"
#include <iostream>

Camera::Camera(float screenWidth, float screenHeight): m_ScreenHeight{screenHeight}, m_ScreenWidth{screenWidth}
{
}

void Camera::Aim(float levelW, float levelH, const Point2f& trackCenter)
{
	Point2f bottomleft{ trackCenter.x - m_ScreenWidth/4 ,trackCenter.y - m_ScreenHeight/4 };

	if (trackCenter.x < m_ScreenWidth / 4)
	{
		bottomleft.x = 0;
	}
	if (trackCenter.x > levelW - m_ScreenWidth/4)
	{
		bottomleft.x = levelW - m_ScreenWidth/2;
	}
	if (trackCenter.y < levelH + m_ScreenHeight / 4)
	{
		bottomleft.y = levelH;
	}
	if (trackCenter.y > 2*levelH - m_ScreenHeight / 4)
	{
		bottomleft.y = 2*levelH - m_ScreenHeight/2;
	}
	//std::cout << bottomleft.x << " " << bottomleft.y << std::endl;
	glPushMatrix();
	glScalef(2.f, 2.f, 2.f);
	glTranslatef(-bottomleft.x, -bottomleft.y,0);
}

Point2f Camera::Reset() noexcept
{
	glPopMatrix();
	return Point2f{ m_ScreenHeight,m_ScreenWidth };
}
