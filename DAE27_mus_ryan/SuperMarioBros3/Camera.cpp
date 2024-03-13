#include "pch.h"
#include "Camera.h"

Camera::Camera(float screenWidth, float screenHeight): m_ScreenHeight{screenHeight}, m_ScreenWidth{screenWidth}
{
}

void Camera::Aim(float levelW, float levelH, const Point2f& trackCenter)
{
	Point2f bottomleft{ trackCenter.x - m_ScreenWidth / 2,trackCenter.y - m_ScreenHeight / 2 };

	/*if (trackCenter.x < m_ScreenWidth / 2)
	{
		bottomleft.x = 0;
	}
	if (trackCenter.x > levelW - m_ScreenWidth/2)
	{
		bottomleft.x = levelW - m_ScreenWidth;
	}
	if (trackCenter.y < m_ScreenHeight / 2)
	{
		bottomleft.y = 0;
	}
	if (trackCenter.y > levelH - m_ScreenHeight / 2)
	{
		bottomleft.y = levelH - m_ScreenHeight;
	}*/

	glPushMatrix();
	glTranslatef(-bottomleft.x, -bottomleft.y, 0.f);
}

Point2f Camera::Reset()
{
	glPopMatrix();
	return Point2f{ m_ScreenHeight,m_ScreenWidth };
}
