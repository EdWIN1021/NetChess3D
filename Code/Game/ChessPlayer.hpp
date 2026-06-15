#pragma once


//-----------------------------------------------------------------------------------------------
#include "Game/ChessObject.hpp"


//-----------------------------------------------------------------------------------------------
#include <string>
#include "GameCommon.hpp"


//-----------------------------------------------------------------------------------------------
class Camera;
class Game;


//-----------------------------------------------------------------------------------------------
class ChessPlayer
{
public:
    ChessPlayer( Game* game );
    ~ChessPlayer();

    void  Update();
    void  Render() const;

    Vec3            m_position;
    Vec3            m_velocity;
    EulerAngles     m_orientation;
    EulerAngles     m_angularVelocity;
    Game*           m_game  = nullptr;
    Vec3            m_scale = Vec3( 1.0f, 1.0f, 1.0f );
    Rgba8           m_color = Rgba8::WHITE;
    std::string     m_team;
    int             m_playerIndex = 0;
    Move            m_lastMove;
};
