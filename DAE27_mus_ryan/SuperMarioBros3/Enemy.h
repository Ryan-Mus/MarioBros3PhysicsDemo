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
	~Enemy();
	explicit Enemy(const Enemy& other) = default;
	Enemy& operator=(const Enemy& other) = default;
	explicit Enemy(Enemy&& other) = default;
	Enemy& operator=(Enemy&& other) = default;

	virtual void Draw() const;
	EnemyType GetEnemyType() const;
	virtual void Update(float elapsedSec) = 0;
	virtual Rectf GetCollisionBox() const;
	void SetPauze(bool isPauzed);
protected:
	EnemyType m_EnemyType;
	Point2f m_Pos;
	Rectf m_ScrRect;
	bool m_IsPauzed;
	static Texture* m_pSpriteSheet;
private:
	static int m_InstanceCounter;
};

