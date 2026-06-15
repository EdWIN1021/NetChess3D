#pragma once


//-----------------------------------------------------------------------------------------------
#include "Game/ChessObject.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Math/IntVec2.hpp"
#include <vector>
#include <string>
#include "Game.hpp"
#include "GameCommon.hpp"


//-----------------------------------------------------------------------------------------------
class ChessPieceDefinition;




//-----------------------------------------------------------------------------------------------
class ChessPiece : public ChessObject
{
public:
    ChessPiece( ChessPlayer* owner, Vec3 const& position );
    ~ChessPiece() override;

    void                        Update( float deltaSeconds ) override;
    void                        Render() const override;
    virtual void                GetValidMovesByDirection( std::vector< Move >& outMoves, IntVec2 const& start, IntVec2 const& direcrtion, int steps );
    virtual void                PrintInvalidMove( IntVec2 const& from, IntVec2 const& to, std::string const& fromSquare, std::string const& toSquare ) = 0;
    virtual void                GetMoves( std::vector< Move >& outMoves, IntVec2 const& from ) = 0;

    ChessPieceDefinition const* m_definition;
    Vec3                        m_endPos       = Vec3::ZERO;
    Vec3                        m_startPos     = Vec3::ZERO;
    float                       m_moveDuration = 0.5f;
    float                       m_elapsedTime  = 0.f;
	bool                        m_isMoved      = false;
};
