#include "pch.h"
#include "Physics.h"
#include "utils.h"
#include <iostream>

Physics::Physics(const std::vector<std::vector<Point2f>>& mapVertices):
    m_MapVertices{mapVertices}, m_Mass{1},m_BounceEnemy{0.5f},m_DynFriction{0.5f},m_StatFriction{0.5f},
    m_Radius{10},m_vFriction{},m_vGravity{0,-500}, m_vNormal{}, m_vPlayerInput{},m_vReactForce{},m_Velocity{}
{
}

void Physics::CalcCollision(const Point2f& pos)
{
    int collisionCounter{};
    m_vReactForce = Vector2f{0, 0};
    m_vFriction = Vector2f{0, 0 };
    for (int i{}; i < m_MapVertices.size(); i++)
    {
        for (int j{ 1 }; j <= m_MapVertices[i].size(); j++)
        {
            Point2f prevVertice{ m_MapVertices[i][j - 1] };
            if (j == m_MapVertices[i].size())
            {
                if (IsCloseToLine(pos, prevVertice, m_MapVertices[i][0]))
                {
                    //std::cout << "Collision normal: " << m_vNormal << std::endl;
                    m_Velocity = m_vNormal.DotProduct(m_Velocity) * m_vNormal;
                    CalcForces(prevVertice, m_MapVertices[i][0]);
                    collisionCounter++;
                }
            }
            else if (IsCloseToLine(pos, prevVertice, m_MapVertices[i][j]))
            {
                //std::cout << "Collision normal: " << m_vNormal << std::endl;
                m_Velocity -= m_vNormal.DotProduct(m_Velocity) * m_vNormal;
                CalcForces(prevVertice, m_MapVertices[i][j]);
                collisionCounter++;
            }
        }
    }
    std::cout << "collisionCount: " << collisionCounter << std::endl;
}

void Physics::UpdatePos(Point2f& pos, float elapsedSec)
{
    //std::cout << "Force: " << GetTotalForce() << std::endl;
    if(GetTotalForce().SquaredLength() > 100)
    {
        m_Velocity += GetTotalForce() / m_Mass * elapsedSec;
        ///if(m_Velocity.Length() > 200) m_Velocity -= GetTotalForce() / m_Mass * elapsedSec;
    }
    if (m_Velocity.SquaredLength() < 1)
    {
        m_Velocity = Vector2f{ 0,0 };
    }
    //std::cout << "Velocity: " << m_Velocity << std::endl;
    pos = pos + m_Velocity * elapsedSec;
}

void Physics::DrawVectors(const Point2f& pos) const
{
    float scale{5};
    utils::SetColor(Color4f{ 1.f,0.f,0.f,1.f });
    utils::DrawLine(pos, pos + m_Velocity);
    utils::SetColor(Color4f{ 0.f,0.f,1.f,1.f });
    utils::DrawLine(pos, pos + m_vGravity/scale);
    utils::SetColor(Color4f{ 0.f,1.f,0.f,1.f });
    utils::DrawLine(pos, pos + m_vFriction/scale);
    utils::SetColor(Color4f{ 1.f,0.f,1.f,1.f });
    utils::DrawLine(pos, pos + m_vReactForce/scale);
    utils::SetColor(Color4f{ 0.f,0.f,0.f,1.f });
    utils::DrawLine(pos, pos + m_vPlayerInput/scale);
    utils::SetColor(Color4f{ 1.f,1.f,1.f,1.f });
    utils::DrawLine(pos, pos + GetTotalForce()/scale);
}

void Physics::SetPlayerInput(const Vector2f& playerForce)
{
    m_vPlayerInput = playerForce;
}

Vector2f Physics::GetPlayerSpeed() const
{
    return  m_Velocity;
}

void Physics::SetPlayerSpeed(const Vector2f& velocity)
{
    m_Velocity = velocity;
}

Vector2f Physics::GetTotalForce() const
{
    return m_vFriction + m_vGravity + m_vPlayerInput + m_vReactForce;
}

void Physics::CalcForces(const Point2f& lineStart, const Point2f& lineEnd)
{
    Vector2f lineVector(lineStart, lineEnd);
    lineVector = lineVector.Normalized();
    Vector2f totNormalForce{};

    totNormalForce += (m_vNormal.DotProduct(m_vGravity) * -m_vNormal);
    totNormalForce += (m_vNormal.DotProduct(m_vPlayerInput) * -m_vNormal);

    m_vReactForce += totNormalForce;

    if (m_Velocity.SquaredLength() > 1)
    {
        if (m_Velocity.DotProduct(lineVector) >= 0) m_vFriction -= (totNormalForce.Length() * m_DynFriction) * lineVector;
        else m_vFriction += (totNormalForce.Length() * m_DynFriction) * lineVector;
    }
    else
    {
        if (((GetTotalForce().DotProduct(lineVector) * lineVector).SquaredLength()) < totNormalForce.SquaredLength() * pow(m_StatFriction,2))
        {
            m_vFriction -= (GetTotalForce().DotProduct(lineVector) * lineVector);
        }
        else
        {
            if (GetTotalForce().DotProduct(lineVector) >= 0)m_vFriction -= (totNormalForce.Length() * m_StatFriction) * lineVector;
            else m_vFriction += (totNormalForce.Length() * m_StatFriction) * lineVector;
        }
    }
    //std::cout << "All forces:\nFriction: " << m_vFriction << std::endl << "Gravity: " << m_vGravity << std::endl << "Reactforce: " << m_vReactForce << std::endl << "playerforce: " << m_vPlayerInput << std::endl;
}

bool Physics::IsCloseToLine(const Point2f& pos, const Point2f& lineStart, const Point2f& lineEnd)
{
    Vector2f lineVector(lineStart, lineEnd);
    Vector2f pointVector(lineStart, pos);
    
    float t = lineVector.DotProduct(pointVector) / lineVector.SquaredLength();
    t = std::max(0.0f, std::min(1.0f, t));
 
    Point2f closestPoint = Point2f{ lineStart.x + t * (lineEnd.x - lineStart.x), lineStart.y + t * (lineEnd.y - lineStart.y) };

    if (Vector2f(pos, closestPoint).Length() <= m_Radius)
    {
        m_vNormal = lineVector.Orthogonal().Normalized();
        if (pointVector.DotProduct(m_vNormal) < 0) m_vNormal = -m_vNormal;
    
        return true;
    }
    else return false;
}
