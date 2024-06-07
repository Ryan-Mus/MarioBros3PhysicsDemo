#pragma once
#include <vector>
#include "vector2f.h"
#include "Block.h"
#include "Enemy.h"
class Physics
{
public:
	explicit Physics(const std::vector<std::vector<Point2f>>& mapVertices);

	bool CalcCollision(const Point2f& pos, const std::vector<Block*>& blocks, const std::vector<Enemy*>& enemies);
	void UpdateVelocity(Point2f& pos, float elapsedSec);
	void DrawVectors(const Point2f& pos) const;

	void SetPlayerInput(const Vector2f& playerForce);
	void SetRadius(float radius) noexcept;
	void SetFriction(float friction) noexcept;
	Vector2f GetPlayerSpeed() const noexcept;
	void SetPlayerSpeed(const Vector2f& velocity);
	void MakeImmune(float time);
	void UpdateImmune(float elapsedSec);
	bool GetImmuneState()const noexcept;
	int GetNrLives()const noexcept;
	void AddLife() noexcept;

private:
	std::vector<std::vector<Point2f>> m_MapVertices;
	
	float m_Radius;
	float m_DynFriction;
	float m_StatFriction;
	const float m_Mass;

	int m_CollisionCounter;

	bool m_IsImmune;
	float m_ImmuneTime;

	int m_Lives;
	
	Vector2f m_Velocity;

	Vector2f m_vPlayerInput;
	Vector2f m_vGravity;
	Vector2f m_vFriction;
	Vector2f m_vReactForce;

	Vector2f m_vNormal;

	Vector2f GetTotalForce() const;
	void CalcForces(const Point2f& lineStart, const Point2f& lineEnd);
	bool IsCloseToLine(const Point2f& pos, const Point2f& lineStart, const Point2f& lineEnd);
	bool IsCloseToLine(const Point2f& pos, const Point2f& lineStart, const Point2f& lineEnd, float distance);
	
	void Bounce(float bounceFactor);
	void LoseLife();
	bool HandleBlockCollision(const Point2f& pos, const std::vector<Block*>& blocks);
	bool HandleEnemyCollision(const Point2f& pos, const std::vector<Enemy*>& enemies);
};

