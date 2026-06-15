#pragma once


//-----------------------------------------------------------------------------------------------
#include "Engine/Math/IntVec2.hpp"


//-----------------------------------------------------------------------------------------------
class ChessPiece;


//-----------------------------------------------------------------------------------------------
enum class ChessPieceType
{
	King,
	Queen,
	Rook,
	Bishop,
	Knight,
	Pawn,
	None,
};


//-----------------------------------------------------------------------------------------------
enum class MovementType
{
	Regular,
	Capture,
	Promote,
	Castling,
	EnPassant,
	TwoSquare,
	Invalid,
};


//-----------------------------------------------------------------------------------------------
struct Move
{
	MovementType m_type = MovementType::Invalid;
	IntVec2      m_from;
	IntVec2      m_to;
	ChessPiece* m_capture = nullptr;
	ChessPiece* m_rook    = nullptr;
};
