#include "Game/Bishop.hpp"
#include "Game/ChessObject.hpp"
#include "Game/ChessPiece.hpp"
#include "Game/ChessPieceDefinition.hpp"
#include "Game/App.hpp"
#include "Game/Game.hpp"

//-----------------------------------------------------------------------------------------------
#include "Engine/Math/MathUtils.hpp"
#include <Engine/Core/Engine.hpp>


//-----------------------------------------------------------------------------------------------
Bishop::Bishop( ChessPlayer* owner, Vec3 const& position )
    : ChessPiece( owner, position )
{
    m_definition = ChessPieceDefinition::GetDefinitionByType( ChessPieceType::Bishop );
}


//-----------------------------------------------------------------------------------------------
Bishop::~Bishop()
{
}


//-----------------------------------------------------------------------------------------------
void Bishop::Update( float deltaSeconds )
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
void Bishop::Render() const
{
    ChessPiece::Render();
}


//-----------------------------------------------------------------------------------------------
void Bishop::GetMoves( std::vector< Move >& outMoves, IntVec2 const& from )
{
	GetValidMovesByDirection( outMoves, from, IntVec2( 1, 1 ),   8 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -1, -1 ), 8 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -1, 1 ),  8 );
	GetValidMovesByDirection( outMoves, from, IntVec2( 1, -1 ),  8 );
}


//-----------------------------------------------------------------------------------------------
void Bishop::GetValidMovesByDirection( std::vector<Move>& outMoves, IntVec2 const& start, IntVec2 const& direcrtion, int steps )
{
	IntVec2 current = start;
	for ( int i = 0; i < steps; ++ i )
	{
		current += direcrtion;
		if ( current.x < 0 || current.x > 7 || current.y < 0 || current.y > 7 )
		{
			break;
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
			regularMove.m_to   = current;
			outMoves.push_back( regularMove );
		}
	}
}


//-----------------------------------------------------------------------------------------------
void Bishop::PrintInvalidMove( IntVec2 const& from, IntVec2 const& to, [[maybe_unused]] std::string const& fromSquare, std::string const& toSquare )
{
	int dx = abs( to.x - from.x );
	int dy = abs( to.y - from.y );

	if ( dx != dy )
	{
		g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, "[ERROR] Bishop can only move diagonally!" );
		return;
	}

	std::string upperCaseSquare = toSquare;
	upperCaseSquare [ 0 ] = static_cast< char >( toupper( upperCaseSquare [ 0 ] ) );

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

		if ( i != steps - 1 )
		{
			int col = static_cast< int >( chessPiece->m_position.x );
			int row = static_cast< int >( chessPiece->m_position.y );
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, Stringf( "[ERROR] Can't move through %s at %c%d", chessPiece->m_definition->m_name.c_str(), ( char ) ( 'A' + col ), row + 1 ) );
			return;
		}

		if ( chessPiece->m_owner == m_owner )
		{
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, Stringf( "[ERROR] Can't move to %s; that is occupied by your own %s!", upperCaseSquare.c_str(), chessPiece->m_definition->m_name.c_str() ) );
			return;
		}
	}
}

