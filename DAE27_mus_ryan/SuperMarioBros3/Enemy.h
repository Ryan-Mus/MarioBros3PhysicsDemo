#pragma once
#include "texture.h"
class Enemy
{
public:
	enum class EnemyType
	{
		Goomba,
		Paragoomba,
		Piranha,
	};
	explicit Enemy(EnemyType enemyType, const Point2f& pos);

	virtual void Draw() const;
	EnemyType GetEnemyType() const;
	virtual void Update(float elapsedSec) = 0;
	virtual Rectf GetCollisionBox() const;
	void SetPauze(bool isPauzed);
	void SetTexture(Texture* spritesheet);
	bool IsAlive();
	
protected:
	static Texture* m_pSpriteSheet;
	EnemyType m_EnemyType;
	Point2f m_Pos;
	Rectf m_ScrRect;
	bool m_IsPauzed;
	bool m_IsAlive;

};

