#pragma once


//-----------------------------------------------------------------------------------------------
#include "ChessPiece.hpp"
#include "Game/ChessObject.hpp"


//-----------------------------------------------------------------------------------------------
class ChessPlayer;


//-----------------------------------------------------------------------------------------------
class Queen : public ChessPiece
{
public:
    Queen( ChessPlayer* owner, Vec3 const& position );
    ~Queen() override = default;

    void Update( float deltaSeconds ) override;
    void Render() const override;

	void GetValidMovesByDirection( std::vector<Move>& outMoves, IntVec2 const& start, IntVec2 const& direcrtion, int steps ) override;
	void GetMoves( std::vector<Move>& outMoves, IntVec2 const& from ) override;
	void PrintInvalidMove( IntVec2 const& from, IntVec2 const& to, std::string const& fromSquare, std::string const& toSquare ) override;
};
