#pragma once
#include "vector2f.h"
#include "texture.h"
class Fireball
{
public:
	explicit Fireball(const Point2f& pos);

	void Draw() const;
	void DrawCollision() const;
	void Update(float elapsedSec);
	void Shoot(const Point2f& spawnPoint, const Point2f& target);

	Point2f GetPos()const noexcept;
	void SetTexture(Texture* texture);
private:
	Point2f m_Pos;
	Vector2f m_Velocity;
	int m_Frame;
	float m_AccSec;
	static Texture* m_pTexture;
};

