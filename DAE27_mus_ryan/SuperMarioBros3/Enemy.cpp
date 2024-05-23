#include "pch.h"
#include "Enemy.h"
#include <iostream>

Texture* Enemy::m_pSpriteSheet{ nullptr };

Enemy::Enemy(EnemyType enemyType, const Point2f& pos) :m_Pos{ pos }, m_ScrRect{}, m_EnemyType{enemyType}, m_IsPauzed{true},m_IsAlive{true}
{
}

void Enemy::Draw() const
{
	m_pSpriteSheet->Draw(Rectf{ m_Pos.x,m_Pos.y,m_ScrRect.width,m_ScrRect.height }, m_ScrRect);
}

Enemy::EnemyType Enemy::GetEnemyType() const
{
	return m_EnemyType;
}
Rectf Enemy::GetCollisionBox() const noexcept
{
	return Rectf(m_Pos.x, m_Pos.y, m_ScrRect.width, m_ScrRect.height);
}

void Enemy::SetPauze(bool isPauzed)noexcept
{
	m_IsPauzed = isPauzed;
}

void Enemy::SetTexture(Texture* spritesheet)
{
	m_pSpriteSheet = spritesheet;
}

bool Enemy::IsAlive()const noexcept
{
	return m_IsAlive;
}
