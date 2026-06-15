#pragma once


//-----------------------------------------------------------------------------------------------
#include "ChessPiece.hpp"


//-----------------------------------------------------------------------------------------------
class ChessPlayer;


//-----------------------------------------------------------------------------------------------
class King : public ChessPiece
{
public:
    King( ChessPlayer* owner, Vec3 const& position );
    ~King() override;

    void Update( float deltaSeconds ) override;
    void Render() const override;

    void GetMoves( std::vector< Move >& outMoves, IntVec2 const& from ) override;
    void GetValidMovesByDirection( std::vector<Move>& outMoves, IntVec2 const& start, IntVec2 const& direcrtion, int steps ) override;
    void PrintInvalidMove( IntVec2 const& from, IntVec2 const& to, std::string const& fromSquare, std::string const& toSquare ) override;
};
