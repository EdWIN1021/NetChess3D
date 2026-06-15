#pragma once


//-----------------------------------------------------------------------------------------------
#include "ChessPiece.hpp"
#include "Game/ChessObject.hpp"


//-----------------------------------------------------------------------------------------------
class Game;
class ChessPlayer;


//-----------------------------------------------------------------------------------------------
class Pawn : public ChessPiece
{
public:
    Pawn( ChessPlayer* owner, Vec3 const& position );
    ~Pawn() override;

    void Update( float deltaSeconds ) override;
    void Render() const override;
    void PrintInvalidMove( IntVec2 const& from, IntVec2 const& to, std::string const& fromSquare, std::string const& toSquare ) override;
    void GetMoves( std::vector<Move>& outMoves, IntVec2 const& from ) override;
};
