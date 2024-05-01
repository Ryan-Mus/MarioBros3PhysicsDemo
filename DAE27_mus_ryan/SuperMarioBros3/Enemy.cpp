#include "pch.h"
#include "Enemy.h"
#include <iostream>

Texture* Enemy::m_pSpriteSheet{ nullptr };
int Enemy::m_InstanceCounter{ 0 };

Enemy::Enemy(EnemyType enemyType, const Point2f& pos) :m_Pos{ pos }, m_ScrRect{}, m_EnemyType{enemyType}, m_IsPauzed{true}
{
	
	if (m_InstanceCounter == 0)
	{
		m_pSpriteSheet = new Texture{ "Enemies.png" };
	}
	m_InstanceCounter++;
}

Enemy::~Enemy()
{
	m_InstanceCounter--;
	if (m_InstanceCounter == 0)
	{
		delete m_pSpriteSheet;
		m_pSpriteSheet = nullptr;
	}
}

void Enemy::Draw() const
{
	m_pSpriteSheet->Draw(Rectf{ m_Pos.x,m_Pos.y,m_ScrRect.width,m_ScrRect.height }, m_ScrRect);
}
Enemy::EnemyType Enemy::GetEnemyType() const
{
	return m_EnemyType;
}
Rectf Enemy::GetCollisionBox() const
{
	return Rectf(m_Pos.x, m_Pos.y, m_ScrRect.width, m_ScrRect.height);
}

void Enemy::SetPauze(bool isPauzed)
{
	m_IsPauzed = isPauzed;
}
