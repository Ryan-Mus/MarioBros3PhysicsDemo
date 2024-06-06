#include "pch.h"
#include "UI.h"
#include "utils.h"

UI& UI::getInstance()
{
    static UI instance;
    return instance;
}

void UI::SetTexturse(Texture* UItexture)
{
    m_UIsprite = UItexture;
}

void UI::Reset() noexcept
{
    m_Score = 0;
    m_Coins = 0;
    m_Time = 300;
    m_UIsprite = nullptr;
}

UI::UI():m_Score{},m_Coins{},m_Time{300},m_AccSec{},m_UIsprite{nullptr},m_DrawPopUp{false},m_PopUpSec{}
{
    m_HudScrRect = Rectf{ 12.f,128.f,152.f,28.f };
    m_PopUpScrRect = Rectf{ 60.f,88.f,13.f,10.f };
    m_PopUpDstRect = Rectf{ 0.f,0.f,13.f,10.f };
}
void UI::DrawUI() const
{
    utils::SetColor(Color4f{ 0.f,0.f,0.f,1.f, });
    utils::FillRect({ Rectf{0.f,0.f,1000.f,75.f} });
    glPushMatrix();
    glScalef(2.f, 2.f, 1.f);
    m_UIsprite->Draw(Rectf{ 5.f,5.f,m_HudScrRect.width,m_HudScrRect.height }, m_HudScrRect);
    m_UIsprite->Draw(Rectf{ m_HudScrRect.width + 50.f,4.5f,74.f,30.f }, Rectf{ 171.f,127.f,74.f,30.f });
    DrawNumbers();
    glPopMatrix();
}

void UI::DrawPopUp() const
{
    if (m_DrawPopUp)
    {
        m_UIsprite->Draw(m_PopUpDstRect, m_PopUpScrRect);
    }
}

void UI::DrawPauze() const
{
    glPushMatrix();
    glScalef(2.f, 2.f, 1.f);
    m_UIsprite->Draw(Rectf{ 100,120,72.f,16.f }, Rectf{ 159.f,324.f,72.f,16.f });
    glPopMatrix();
}

void UI::DrawNumbers() const
{
    Texture Score{ std::to_string(m_Score),"font.ttf",8,Color4f{0.f,0.f,0.f,1.f} };
    Score.Draw(Point2f{ 70.f,11.f });
    Texture Time{ std::to_string(m_Time),"font.ttf",8,Color4f{0.f,0.f,0.f,1.f} };
    Time.Draw(Point2f{130.5f,11.f});
    Texture Coins{ std::to_string(m_Coins),"font.ttf",8,Color4f{0.f,0.f,0.f,1.f} };
    Coins.Draw(Point2f{138.5f,19.f});
}

void UI::Update(float elapsedSec)
{
    float PopUpFloatSpeed{ 60.f };
    m_AccSec += elapsedSec;
    if (m_DrawPopUp)
    {
        m_PopUpSec += elapsedSec;
        m_PopUpDstRect.bottom += PopUpFloatSpeed * elapsedSec;
        if (m_PopUpSec >= 0.6f)
        {
            m_PopUpSec = 0.f;
            m_DrawPopUp = false;
        }
    }
    if (m_AccSec >= 1.f)
    {
        m_AccSec -= 1;
        m_Time--;
    }
}

void UI::Score(const Point2f& scorePos,int score)
{
    m_Score += score;
    m_DrawPopUp = true;

    m_PopUpDstRect.left = scorePos.x;
    m_PopUpDstRect.bottom = scorePos.y;

    if (score <= 100)
    {
        m_PopUpScrRect.left = 60.f;
        m_PopUpScrRect.width = 13.f;
        m_PopUpDstRect.width = 13.f;
    }
    else if (score <= 1000)
    {
        m_PopUpScrRect.left = 120.f;
        m_PopUpScrRect.width = 15.f;
        m_PopUpDstRect.width = 15.f;
    }
    else
    {
        return;
    }
}

void UI::AddCoin() noexcept
{
    m_Coins++;
}
