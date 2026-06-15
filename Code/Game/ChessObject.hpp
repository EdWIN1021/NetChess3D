#pragma once


//-----------------------------------------------------------------------------------------------
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/Rgba8.hpp"


//-----------------------------------------------------------------------------------------------
class ChessPlayer;


//-----------------------------------------------------------------------------------------------
class ChessObject
{
public:
    ChessObject() = default;
    ChessObject( ChessPlayer* owner, Vec3 const& position );
    virtual ~ChessObject();

    virtual void  Update( float deltaSeconds ) = 0;
    virtual void  Render() const = 0;
    virtual Mat44 GetModelToWorldTransform() const;

    Vec3         m_position;
    Vec3         m_velocity;
    EulerAngles  m_orientation;
    EulerAngles  m_angularVelocity;
    Rgba8        m_color       = Rgba8::WHITE;
    ChessPlayer* m_owner       = nullptr;
    bool         m_isDestroyed = false;
};
