#include "pch.h"
#include "Physics.h"
#include "utils.h"
#include <iostream>
#include "Paragoomba.h"
#include "Piranha.h"
#include "SoundManager.h"
#include "UI.h"

Physics::Physics(const std::vector<std::vector<Point2f>>& mapVertices):
    m_MapVertices{mapVertices}, m_Mass{1},m_DynFriction{0.4f},m_StatFriction{0.5f},m_CollisionCounter{},m_Lives{2},
    m_Radius{10},m_vFriction{},m_vGravity{0,-600}, m_vNormal{}, m_vPlayerInput{},m_vReactForce{},m_Velocity{},m_IsImmune{false}, m_ImmuneTime{0}
{
}

bool Physics::CalcCollision(const Point2f& pos, const std::vector<Block*>& blocks, const std::vector<Enemy*>& enemies)
{
    bool groundCollision{false};
    m_CollisionCounter = 0;
    m_vReactForce = Vector2f{0, 0};
    m_vFriction = Vector2f{0, 0 };
    for (int i{}; i < m_MapVertices.size(); i++)
    {
        for (int j{ 1 }; j < m_MapVertices[i].size(); j++)
        {
            Point2f prevVertice{ m_MapVertices[i][j - 1] };
            if (IsCloseToLine(pos, prevVertice, m_MapVertices[i][j]))
            {
                //std::cout << "Collision normal: " << m_vNormal << std::endl;
                Bounce(0);
                CalcForces(prevVertice, m_MapVertices[i][j]);
                m_CollisionCounter++;
                if (m_vNormal.y < 0)
                {
                    //std::cout << "ground\n";
                    groundCollision = true;
                }
            }
        }
    }
    if (HandleBlockCollision(pos, blocks))
    {
        groundCollision = true;
    }
    if (!m_IsImmune)
    {
        HandleEnemyCollision(pos, enemies);
    }
    
      
    //std::cout << "collisionCount: " << m_CollisionCounter << std::endl;
    return groundCollision;
}

void Physics::UpdateVelocity(Point2f& pos, float elapsedSec)
{
    //std::cout << "Force: " << GetTotalForce() << std::endl;
    float maxSpeedX{ 125.f };
    if(GetTotalForce().SquaredLength() > 100.f)
    {
        m_Velocity += GetTotalForce() / m_Mass * elapsedSec;
        if(abs(m_Velocity.x) > maxSpeedX) m_Velocity.x = std::copysign(maxSpeedX, m_Velocity.x);
    }
    if (m_Velocity.SquaredLength() <= 0.f)
    {
        m_Velocity = Vector2f{ 0,0 };
    }
    //std::cout << "Velocity: " << m_Velocity << std::endl;
    pos = pos + m_Velocity * elapsedSec;
}

void Physics::DrawVectors(const Point2f& pos) const
{
    float scale{8};
    utils::SetColor(Color4f{ 1.f,0.f,0.f,1.f });
    utils::DrawLine(pos, pos + m_Velocity/scale);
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

void Physics::SetRadius(float radius) noexcept
{
    m_Radius = radius;
}

void Physics::SetFriction(float friction) noexcept
{
    m_DynFriction = friction;
    m_StatFriction = friction + 0.1f;
}

Vector2f Physics::GetPlayerSpeed() const noexcept
{
    return  m_Velocity;
}

void Physics::SetPlayerSpeed(const Vector2f& velocity)
{
    m_Velocity = velocity;
}

void Physics::MakeImmune(float time)
{
    m_IsImmune = true;
    m_ImmuneTime = time;
}

void Physics::UpdateImmune(float elapsedSec)
{
    if (m_IsImmune)
    {
        m_ImmuneTime -= elapsedSec;
        if (m_ImmuneTime < 0)
        {
            m_IsImmune = false;
        }
    }
}

bool Physics::GetImmuneState()const noexcept
{
    return m_IsImmune;
}

int Physics::GetNrLives()const noexcept
{
    return m_Lives;
}

void Physics::AddLife() noexcept
{
    m_Lives++;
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

    if (m_vNormal.DotProduct(m_vGravity) > 0) totNormalForce += -(m_vNormal.DotProduct(m_vGravity) * m_vNormal);
    if (m_vNormal.DotProduct(m_vPlayerInput) > 0)totNormalForce += -(m_vNormal.DotProduct(m_vPlayerInput) * m_vNormal);

    m_vReactForce += totNormalForce;

        if (m_Velocity.SquaredLength() > 1.f)
        {
            if (m_Velocity.DotProduct(lineVector) >= 0) m_vFriction -= (totNormalForce.Length() * m_DynFriction) * lineVector;
            else m_vFriction += (totNormalForce.Length() * m_DynFriction) * lineVector;
        }
        else
        {
            if (((GetTotalForce().DotProduct(lineVector) * lineVector).SquaredLength()) < totNormalForce.SquaredLength() * m_StatFriction)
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
    return IsCloseToLine(pos, lineStart, lineEnd, m_Radius);
}

bool Physics::IsCloseToLine(const Point2f& pos, const Point2f& lineStart, const Point2f& lineEnd, float distance)
{
    Vector2f lineVector(lineStart, lineEnd);
    Vector2f pointVector(lineStart, pos);

    float t = lineVector.DotProduct(pointVector) / lineVector.SquaredLength();
    t = std::max(0.0f, std::min(1.0f, t));

    Point2f closestPoint = Point2f{ lineStart.x + t * (lineEnd.x - lineStart.x), lineStart.y + t * (lineEnd.y - lineStart.y) };

    if (Vector2f(pos, closestPoint).Length() <= distance)
    {
        m_vNormal = lineVector.Orthogonal().Normalized();
        if (Vector2f(pos, closestPoint).DotProduct(m_vNormal) < 0)
        {
            m_vNormal = -m_vNormal;
        }
        return true;
    }
    else return false;
}

void Physics::Bounce(float bounceFactor)
{
    m_Velocity -= (1+bounceFactor) * (m_vNormal.DotProduct(m_Velocity) * m_vNormal);
}

void Physics::LoseLife()
{
    m_Lives--;
    if (m_Lives > 0)
    {
        SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::powerDown);
    }
    if (m_Lives == 0)
    {
        SoundManager::getInstance().StopBackground();
        SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::lost);
    }
    MakeImmune(2.5f);
}

bool Physics::HandleBlockCollision(const Point2f& pos, const std::vector<Block*>& blocks)
{
    bool groundCollision{};
    for (int i{}; i < blocks.size(); i++)
    {
        Block::BlockType blockType{ blocks[i]->GetType() };

        Point2f LeftBottom{ blocks[i]->GetLeftBottom() };
        Point2f RightBottom{ blocks[i]->GetLeftBottom().x + blocks[i]->GetScrRect().width,blocks[i]->GetLeftBottom().y };
        Point2f LeftTop{ blocks[i]->GetLeftBottom().x,blocks[i]->GetLeftBottom().y + blocks[i]->GetScrRect().height };
        Point2f RightTop{ blocks[i]->GetLeftBottom().x + blocks[i]->GetScrRect().width,blocks[i]->GetLeftBottom().y + blocks[i]->GetScrRect().height };

        m_vNormal = Vector2f{ 0,0 };

        switch (blockType)
        {

        case Block::BlockType::coin:
            if (utils::GetDistance(pos, Point2f{ (LeftBottom.x + RightTop.x) / 2,(LeftBottom.y + RightTop.y) / 2 }) < 16.f)
            {
                blocks[i]->ChangeType(Block::BlockType::none);
                SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::coin);
                UI::getInstance().AddCoin();
            }
            break;
        case Block::BlockType::brick:
            if (IsCloseToLine(pos, Point2f{ LeftTop.x + 1,LeftTop.y }, Point2f{ RightTop.x - 1,RightTop.y })) //top
            {
                Bounce(0);
                CalcForces(LeftTop, RightTop);
                m_CollisionCounter++;

            }
            if (IsCloseToLine(pos, Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y }))//bottom
            {
                Bounce(0.5f);
                CalcForces(LeftBottom, RightBottom);
                m_CollisionCounter++;
                blocks[i]->SetIsHit(true);
            }
            if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y + 2.5f }))//left
            {
                Bounce(0);
                CalcForces(LeftTop, LeftBottom);
                m_CollisionCounter++;
            }
            if (IsCloseToLine(pos, Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y + 2.5f }))//right
            {
                Bounce(0);
                CalcForces(RightTop, RightBottom);
                m_CollisionCounter++;
            }
            break;
        case Block::BlockType::note:
            if (IsCloseToLine(pos, Point2f{ LeftTop.x + 1,LeftTop.y }, Point2f{ RightTop.x - 1,RightTop.y }))//top
            {
                Bounce(0.9f);
                CalcForces(LeftTop, RightTop);
                m_CollisionCounter++;
                
            }
            if (IsCloseToLine(pos, Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y }))//bottom
            {
                Bounce(0.5f);
                CalcForces(LeftBottom, RightBottom);
                m_CollisionCounter++;
                blocks[i]->SetIsHit(true);
            }
            if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y + 2.5f }))//left
            {
                Bounce(0);
                CalcForces(LeftTop, LeftBottom);
                m_CollisionCounter++;
            }
            if (IsCloseToLine(pos, Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y + 2.5f }))//right
            {
                Bounce(0);
                CalcForces(RightTop, RightBottom);
                m_CollisionCounter++;
            }
            break;
        case Block::BlockType::lucky:
            if (IsCloseToLine(pos, Point2f{ LeftTop.x + 1,LeftTop.y }, Point2f{ RightTop.x - 1,RightTop.y }))//top
            {
                Bounce(0);
                CalcForces(LeftTop, RightTop);
                m_CollisionCounter++;
            }
            if (IsCloseToLine(pos, Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y }))//bottom
            {
                Bounce(0.5f);
                CalcForces(LeftBottom, RightBottom);
                m_CollisionCounter++;
                blocks[i]->SetIsHit(true);
            }
            if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y + 2.5f }))//left
            {
                Bounce(0);
                CalcForces(LeftTop, LeftBottom);
                m_CollisionCounter++;
            }
            if (IsCloseToLine(pos, Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y + 2.5f }))//right
            {
                Bounce(0);
                CalcForces(RightTop, RightBottom);
                m_CollisionCounter++;
            }
            break;
        case Block::BlockType::empty:
            if (IsCloseToLine(pos, Point2f{ LeftTop.x + 1,LeftTop.y }, Point2f{ RightTop.x - 1,RightTop.y })) //top
            {
                Bounce(0);
                CalcForces(LeftTop, RightTop);
                m_CollisionCounter++;

            }
            if (IsCloseToLine(pos, Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y }))//bottom
            {
                Bounce(0.5f);
                CalcForces(LeftBottom, RightBottom);
                m_CollisionCounter++;
            }
            if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y + 2.5f }))//left
            {
                Bounce(0);
                CalcForces(LeftTop, LeftBottom);
                m_CollisionCounter++;
            }
            if (IsCloseToLine(pos, Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y + 2.5f }))//right
            {
                Bounce(0);
                CalcForces(RightTop, RightBottom);
                m_CollisionCounter++;
            }
            break;
        case Block::BlockType::none:
            break;
        default:
            break;
        }
        if (m_vNormal.y < 0)
        {
            //std::cout << "blockground\n";
            groundCollision = true;
        }
    }
    return groundCollision;
}

bool Physics::HandleEnemyCollision(const Point2f& pos, const std::vector<Enemy*>& Enemies)
{
    for (Enemy* enemies : Enemies)
    {
        Enemy::EnemyType enemyType{ enemies->GetEnemyType()};

        Point2f LeftBottom{ enemies->GetCollisionBox().left,enemies->GetCollisionBox().bottom};
        Point2f RightBottom{ enemies->GetCollisionBox().left+enemies->GetCollisionBox().width,enemies->GetCollisionBox().bottom};
        Point2f LeftTop{ enemies->GetCollisionBox().left,enemies->GetCollisionBox().bottom+enemies->GetCollisionBox().height};
        Point2f RightTop{ enemies->GetCollisionBox().left + enemies->GetCollisionBox().width,enemies->GetCollisionBox().bottom+enemies->GetCollisionBox().height };

        if (utils::GetDistance(LeftBottom, pos) < 300) enemies->SetPauze(false);
        else enemies->SetPauze(true);
        if (enemies->IsAlive())
        {
            switch (enemyType)
            {
            case Enemy::EnemyType::Goomba:
                if (IsCloseToLine(pos, Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y }))//bottom
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";

                }
                else if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y }))//left
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";
                }
                else if (IsCloseToLine(pos, Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y }))//right
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";
                }
                else if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y }, Point2f{ RightTop.x,RightTop.y })) //top
                {
                    Bounce(0.7f);
                    static_cast<Goomba*>(enemies)->Die();
                    SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::stomp);
                    m_CollisionCounter++;
                    //std::cout << "Goomba killed\n";
                }
                break;
            case Enemy::EnemyType::Paragoomba:
                if (IsCloseToLine(pos, Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y }))//bottom
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";

                }
                else if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y }))//left
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";
                }
                else if (IsCloseToLine(pos, Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y }))//right
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";
                }
                else if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y }, Point2f{ RightTop.x,RightTop.y })) //top
                {
                    Bounce(0.7f);
                    static_cast<Paragoomba*>(enemies)->Hit();
                    SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::stomp);
                    m_CollisionCounter++;
                    //std::cout << "Goomba killed\n";
                }
                break;
            case Enemy::EnemyType::Piranha:
                if (IsCloseToLine(pos, Point2f{ LeftBottom.x + 1,LeftBottom.y }, Point2f{ RightBottom.x - 1,RightBottom.y }))//bottom
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";

                }
                else if (IsCloseToLine(pos, Point2f{ LeftTop.x,LeftTop.y - 2.5f }, Point2f{ LeftBottom.x,LeftBottom.y }))//left
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";
                }
                else if (IsCloseToLine(pos, Point2f{ RightTop.x,RightTop.y - 2.5f }, Point2f{ RightBottom.x ,RightBottom.y }))//right
                {
                    m_CollisionCounter++;
                    LoseLife();
                    //std::cout << "you got hit\n";
                }
                if (utils::GetDistance(pos, static_cast<Piranha*>(enemies)->GetFireballPos()) < (m_Radius+1.f))
                {
                    LoseLife();
                }
                break;
            default:
                break;
            }
        }
    }
    return false;
}
