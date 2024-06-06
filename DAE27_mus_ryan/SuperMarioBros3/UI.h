#pragma once
#include "Texture.h"
class UI
{
public:
	static UI& getInstance();

	void DrawUI() const;
	void DrawPopUp() const;
	void DrawPauze() const;

	void Update(float elapsedSec);

	void Score(const Point2f& scorePos,int score);
	void AddCoin() noexcept;

	void SetTexturse(Texture* UItexture);

	void Reset() noexcept;
private:
	explicit UI();

	
	void DrawNumbers() const;

	Texture* m_UIsprite;
	Rectf m_HudScrRect;
	Rectf m_PopUpScrRect;
	Rectf m_PopUpDstRect;

	int m_Score;
	int m_Coins;
	int m_Time;

	float m_AccSec;
	float m_PopUpSec;

	bool m_DrawPopUp;

};

