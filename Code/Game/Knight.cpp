#include "Game/Knight.hpp"
#include "Game/ChessObject.hpp"
#include "Game/ChessPieceDefinition.hpp"
#include "Game/App.hpp"
#include "Game/Game.hpp"
#include "Game/ChessPlayer.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Core/Engine.hpp"
#include "Engine/Math/MathUtils.hpp"


//-----------------------------------------------------------------------------------------------
Knight::Knight( ChessPlayer* game, Vec3 const& position )
    : ChessPiece( game, position )
{
    m_definition = ChessPieceDefinition::GetDefinitionByType( ChessPieceType::Knight );
}


//-----------------------------------------------------------------------------------------------
void Knight::Update( float deltaSeconds )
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

	float height = sinf( t * PI );
	m_position.z = Interpolate( m_startPos.z, m_endPos.z, t ) + height * 2.0f;

	if ( m_elapsedTime >= m_moveDuration )
	{
		m_position = m_endPos;
		m_elapsedTime = 0.f;
	}
}


//-----------------------------------------------------------------------------------------------
void Knight::Render() const
{
    ChessPiece::Render();
}


//-----------------------------------------------------------------------------------------------
void Knight::GetValidMovesByDirection( std::vector<Move>& outMoves, IntVec2 const& start, IntVec2 const& direcrtion, int steps )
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
			regularMove.m_to = current;
			outMoves.push_back( regularMove );
		}
	}
}


//-----------------------------------------------------------------------------------------------
void Knight::GetMoves( std::vector<Move>& outMoves, IntVec2 const& from )
{
	GetValidMovesByDirection( outMoves, from, IntVec2( 2, 1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( 2, -1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -2, 1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -2, -1 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( 1, 2 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( 1, -2 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -1, 2 ), 1 );
	GetValidMovesByDirection( outMoves, from, IntVec2( -1, -2 ), 1 );
}

//-----------------------------------------------------------------------------------------------
void Knight::PrintInvalidMove( IntVec2 const& from, IntVec2 const& to, [[maybe_unused]] std::string const& fromSquare, [[maybe_unused]] std::string const& toSquare )
{
	int dx = abs( to.x - from.x );
	int dy = abs( to.y - from.y );
	bool isLShape = ( dx == 2 && dy == 1 ) || ( dx == 1 && dy == 2 );

	if ( !isLShape )
	{
		g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, "[ERROR] Knights must move in an L-shape (2 horizontal + 1 vertical, or 1 horizontal + 2 vertical)!" );
		return;
	}

	std::string upperCaseSquare = toSquare;
	upperCaseSquare [ 0 ] = static_cast< char >( toupper( upperCaseSquare [ 0 ] ) );
	ChessPiece* chessPiece = g_app->m_game->FindChessPieceByCoords( to );
	if ( chessPiece->m_owner == m_owner )
	{
		g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, Stringf( "[ERROR] Can't move to %s; that is occupied by your own %s!", upperCaseSquare.c_str(), chessPiece->m_definition->m_name.c_str() ) );
		return;
	}
}
