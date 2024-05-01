#pragma once
#include "vector2f.h"
#include "texture.h"
class Fireball
{
public:
	explicit Fireball(const Point2f& pos);
	~Fireball();
	explicit Fireball(const Fireball& other) = delete;
	explicit Fireball(Fireball&& other) = delete;
	Fireball& operator=(const Fireball& other) = delete;
	Fireball& operator=(Fireball&& other) = delete;

	void Draw() const;
	void Update(float elapsedSec);
	void Shoot(const Point2f& spawnPoint, const Point2f& target);
private:
	Point2f m_Pos;
	Vector2f m_Velocity;
	int m_Frame;
	float m_AccSec;
	Texture* m_Texture;
};

