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
	Enemy(EnemyType enemyType, const Point2f& pos);
	~Enemy();
	Enemy(const Enemy& other) = default;
	Enemy& operator=(const Enemy& other) = default;
	Enemy(Enemy&& other) = default;
	Enemy& operator=(Enemy&& other) = default;

	void Draw() const;
	EnemyType GetEnemyType() const;
	virtual void Update(float elapsedSec) = 0;
	virtual Rectf GetCollisionBox() const;
protected:
	EnemyType m_EnemyType;
	Point2f m_Pos;
	Rectf m_ScrRect;
private:
	static Texture* m_pSpriteSheet;
	static int m_InstanceCounter;
};

