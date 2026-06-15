#include "Game/King.hpp"
#include "Game/ChessObject.hpp"
#include "Game/ChessPieceDefinition.hpp"
#include "Game/App.hpp"
#include "Game/Game.hpp"
#include <Engine/Math/MathUtils.hpp>
#include <Engine/Core/Engine.hpp>
#include "Rook.hpp"


//-----------------------------------------------------------------------------------------------
King::King( ChessPlayer* owner, Vec3 const& position )
    : ChessPiece( owner, position )
{
    m_definition = ChessPieceDefinition::GetDefinitionByType( ChessPieceType::King );
}


//-----------------------------------------------------------------------------------------------
King::~King()
{
}


//-----------------------------------------------------------------------------------------------
void King::Update( float deltaSeconds )
{
	if ( m_position == m_endPos || m_endPos == Vec3::ZERO )
	{
		m_elapsedTime = 0.f;
		return;
	}
	m_elapsedTime += deltaSeconds;
	float t = SmoothStep3( m_elapsedTime / m_moveDuration );
	m_position.x = Interpolate( m_startPos.x, m_endPos.x, t );
	m_position.y = Interpolate( m_startPos.y, m_endPos.y, t );

	if ( m_elapsedTime >= m_moveDuration )
	{
		m_position = m_endPos;
		m_elapsedTime = 0.f;
	}
}


//-----------------------------------------------------------------------------------------------
void King::Render() const
{
    ChessPiece::Render();
}


void King::GetMoves( std::vector< Move >& outMoves, IntVec2 const& from )
{
	GetValidMovesByDirection( outMoves, from, IntVec2( 1, 1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -1, -1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -1, 1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( 1, -1 ), 1 );

	GetValidMovesByDirection( outMoves, from, IntVec2( 0, 1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( 0, -1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -1, 0 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( 1, 0 ), 1 );


	if ( !m_isMoved )
	{
		IntVec2 current = from;
		for ( int i = 0; i < 2; ++ i )
		{
			current += IntVec2( 1, 0 );
			ChessPiece* piece = g_app->m_game->FindChessPieceByCoords( current );
			if ( piece )
			{
				break;
			}
		}

		Rook* rightRook = dynamic_cast< Rook* >( g_app->m_game->FindChessPieceByCoords( current + IntVec2( 1, 0 ) ) );
		if ( rightRook && !rightRook->m_isMoved && rightRook->m_owner == m_owner )
		{
			Move castling;
			castling.m_type    = MovementType::Castling;
			castling.m_from    = from;
			castling.m_to      = current;
			castling.m_rook    = rightRook;
			outMoves.push_back( castling );
		}

		current = from;
		for ( int i = 0; i < 3; ++ i )
		{
			current += IntVec2( -1, 0 );
			ChessPiece* piece = g_app->m_game->FindChessPieceByCoords( current );
			if ( piece )
			{
				break;
			}
		}

		Rook* leftRook = dynamic_cast< Rook* >( g_app->m_game->FindChessPieceByCoords( current + IntVec2( -1, 0 ) ) );
		if ( leftRook && !leftRook->m_isMoved && leftRook->m_owner == m_owner )
		{
			Move castling;
			castling.m_type = MovementType::Castling;
			castling.m_from = from;
			castling.m_to   = current + IntVec2( 1, 0 );
			castling.m_rook = leftRook;
			outMoves.push_back( castling );
		}
	}
}



//-----------------------------------------------------------------------------------------------
void King::GetValidMovesByDirection( std::vector<Move>& outMoves, IntVec2 const& start, IntVec2 const& direcrtion, int steps )
{
	IntVec2 current = start;
	for ( int i = 0; i < steps; ++i )
	{
		current += direcrtion;
		if ( current.x < 0 || current.x > 7 || current.y < 0 || current.y > 7 )
		{
			break;
		}
		ChessPiece* opponentKing = g_app->m_game->FindOpponentPieceByType( ChessPieceType::King );
		if ( opponentKing )
		{
			IntVec2 kingCoord = IntVec2( ( int ) ( opponentKing->m_position.x - 0.5f ), ( int ) ( opponentKing->m_position.y - 0.5f ) );
			int dx = abs( current.x - kingCoord.x );
			int dy = abs( current.y - kingCoord.y );
			if ( dx <= 1 && dy <= 1 )
			{
				break;
			}
		}

		ChessPiece* piece = g_app->m_game->FindChessPieceByCoords( current );
		if ( piece )
		{
			if ( piece->m_owner != m_owner )
			{
				Move regularMove;
				regularMove.m_type = MovementType::Regular;
				regularMove.m_from = start;
				regularMove.m_to = current;
				regularMove.m_capture = piece;
				outMoves.push_back( regularMove );
			}
			break;
		}
		else
		{
			Move regularMove;
			regularMove.m_type = MovementType::Regular;
			regularMove.m_from = start;
			regularMove.m_to = current;
			outMoves.push_back( regularMove );
		}
	}
}


//-----------------------------------------------------------------------------------------------
void King::PrintInvalidMove( IntVec2 const& from, IntVec2 const& to, [[maybe_unused]] std::string const& fromSquare, std::string const& toSquare )
{
	int dx = abs( to.x - from.x );
	int dy = abs( to.y - from.y );
	if ( dx > 1 || dy > 1 )
	{
		g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, "[ERROR] King can only move one square, unless casting!" );
		return;
	}

	std::string upperCaseSquare = toSquare;
	upperCaseSquare [ 0 ] = static_cast< char >( toupper( upperCaseSquare [ 0 ] ) );

	ChessPiece* opponentKing = g_app->m_game->FindOpponentPieceByType( ChessPieceType::King );
	if ( opponentKing )
	{
		IntVec2 kingCoord = IntVec2( ( int ) ( opponentKing->m_position.x - 0.5f ), ( int ) ( opponentKing->m_position.y - 0.5f ) );
		int kdx = abs( to.x - kingCoord.x );
		int kdy = abs( to.y - kingCoord.y );
		if ( kdx <= 1 && kdy <= 1 )
		{
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, Stringf( "[ERROR] Can't move to %s; A king cannot move to be adjacent (orthogonal or diagonal) to another king!", upperCaseSquare.c_str() ) );
			return;
		}
	}

	int steps = std::max( dx, dy );
	IntVec2 direction = ( to - from ) / steps;
	IntVec2 current = from;

	for ( int i = 0; i < steps; ++ i )
	{
		current += direction;
		ChessPiece* chessPiece = g_app->m_game->FindChessPieceByCoords( current );
		if ( !chessPiece )
		{
			continue;
		}


		if ( chessPiece->m_owner == m_owner )
		{
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, Stringf( "[ERROR] Can't move to %s; that is occupied by your own %s!", upperCaseSquare.c_str(), chessPiece->m_definition->m_name.c_str() ) );
			return;
		}
	}
}
