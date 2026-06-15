#include "Game/Pawn.hpp"
#include "Game/Game.hpp"
#include "Game/ChessPlayer.hpp"
#include "Game/ChessObject.hpp"
#include "Game/ChessPieceDefinition.hpp"
#include "Game/App.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Math/MathUtils.hpp"
#include <Engine/Core/Engine.hpp>


//-----------------------------------------------------------------------------------------------
Pawn::Pawn( ChessPlayer* owner, Vec3 const& position )
	: ChessPiece( owner, position )
{
	m_definition = ChessPieceDefinition::GetDefinitionByType( ChessPieceType::Pawn );
}


//-----------------------------------------------------------------------------------------------
Pawn::~Pawn()
{
}


//-----------------------------------------------------------------------------------------------
void Pawn::Update( float deltaSeconds )
{
    if( m_position == m_endPos || m_endPos == Vec3::ZERO )
    {
        m_elapsedTime = 0.f;
        return;
    }
    m_elapsedTime += deltaSeconds;
    float t       = SmoothStep3( m_elapsedTime / m_moveDuration );
    m_position.x  = Interpolate( m_startPos.x, m_endPos.x, t );
    m_position.y  = Interpolate( m_startPos.y, m_endPos.y, t );

    if( m_elapsedTime >= m_moveDuration )
    {
        m_position    = m_endPos;
        m_elapsedTime = 0.f;
    }
}


//-----------------------------------------------------------------------------------------------
void Pawn::Render() const
{
    ChessPiece::Render();
}


//-----------------------------------------------------------------------------------------------
void Pawn::GetMoves( std::vector<Move>& outMoves, IntVec2 const& from )
{
	int dir = m_owner->m_playerIndex == 0 ? 1 : -1;
	IntVec2 forward = IntVec2( from.x, from.y + dir );
	ChessPiece* toPiece = g_app->m_game->FindChessPieceByCoords( forward );
	if ( !toPiece )
	{
		if ( forward.y == 0 || forward.y == 7 )
		{
			Move promoteMove;
			promoteMove.m_type = MovementType::Promote;
			promoteMove.m_from = from;
			promoteMove.m_to = forward;
			outMoves.push_back( promoteMove );
		}
		else
		{
			Move forwardMove;
			forwardMove.m_type = MovementType::Regular;
			forwardMove.m_from = from;
			forwardMove.m_to = forward;
			outMoves.push_back( forwardMove );
			if ( from.y == 1 || from.y == 6 )
			{
				IntVec2 twoForward = IntVec2( from.x, from.y + dir * 2 );
				if ( !g_app->m_game->FindChessPieceByCoords( twoForward ) )
				{
					Move twoSquareMove;
					twoSquareMove.m_type = MovementType::TwoSquare;
					twoSquareMove.m_from = from;
					twoSquareMove.m_to = twoForward;
					outMoves.push_back( twoSquareMove );
				}
			}
		}
	}

	IntVec2 diagLeft = IntVec2( from.x - 1, from.y + dir );
	IntVec2 diagRight = IntVec2( from.x + 1, from.y + dir );
	for ( IntVec2 diag : { diagLeft, diagRight } )
	{
		ChessPiece* piece = g_app->m_game->FindChessPieceByCoords( diag );
		IntVec2 stepBack = diag + ( m_owner->m_playerIndex == 0 ? IntVec2( 0, -1 ) : IntVec2( 0, 1 ) );
		ChessPiece* backPiece = g_app->m_game->FindChessPieceByCoords( stepBack );
		if ( !piece && backPiece && backPiece->m_owner != m_owner && backPiece->m_definition->m_type == ChessPieceType::Pawn )
		{
			ChessPlayer* opponent = m_owner == g_app->m_game->m_chessPlayers [ 0 ]
				? g_app->m_game->m_chessPlayers [ 1 ]
				: g_app->m_game->m_chessPlayers [ 0 ];
			if ( opponent->m_lastMove.m_type == MovementType::TwoSquare
				 && opponent->m_lastMove.m_to == stepBack )
			{
				Move captureMove = Move();
				captureMove.m_type = MovementType::EnPassant;
				captureMove.m_from = from;
				captureMove.m_to = diag;
				captureMove.m_capture = backPiece;
				outMoves.push_back( captureMove );
			}
		}

		if ( piece && piece->m_owner != m_owner )
		{
			if ( diag.y == 0 || diag.y == 7 )
			{
				Move promoteMove;
				promoteMove.m_type = MovementType::Promote;
				promoteMove.m_from = from;
				promoteMove.m_to = diag;
				promoteMove.m_capture = piece;
				outMoves.push_back( promoteMove );
			}
			else
			{
				Move captureMove = Move();
				captureMove.m_type = MovementType::Regular;
				captureMove.m_from = from;
				captureMove.m_to = diag;
				captureMove.m_capture = piece;
				outMoves.push_back( captureMove );
			}
		}
	}
}



//-----------------------------------------------------------------------------------------------
void Pawn::PrintInvalidMove( IntVec2 const& from, IntVec2 const& to, [[maybe_unused]] std::string const& fromSquare, std::string const& toSquare )
{
	int dir = m_owner->m_playerIndex == 0 ? 1 : -1;
	int dx = to.x - from.x;
	int dy = to.y - from.y;

	if ( dy * dir <= 0 )
	{
		g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, "[ERROR] Pawns must always move forward (and only diagonally when capturing!)" );
		return;
	}


	if ( abs( dy ) == 2 && from.y != 1 && from.y != 6 )
	{
		g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, "[ERROR] a pawn an only forward 1 square (or 2 square initially, or diagonally only when capturing" );
		return;
	}

	if ( dx == 1 && dy == dir )
	{
		ChessPiece* chessPiece = g_app->m_game->FindChessPieceByCoords( to );
		if ( !chessPiece ) 
		{
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, "[ERROR] a pawn an only forward 1 square (or 2 square initially, or diagonally only when capturing" );
			return;
		}
	}

	if ( abs( dy ) > 2 )
	{
		g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, "[ERROR] Pawns can only move 1 square forward (or 2 squares initially)" );
		return;
	}


	int steps = std::max( abs( dx ), abs( dy ) );
	IntVec2 direction = ( to - from ) / steps;
	IntVec2 current = from;

	std::string upperCaseSquare = toSquare;
	upperCaseSquare [ 0 ] = static_cast< char >( toupper( upperCaseSquare [ 0 ] ) );
	for ( int i = 0; i < steps; ++ i )
	{
		current += direction;
		ChessPiece* chessPiece = g_app->m_game->FindChessPieceByCoords( current );
		if ( !chessPiece )
		{
			continue;
		}

		if ( i != steps - 1 && steps == 2 )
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
		else
		{
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_RED, Stringf( "[ERROR] Can't move to %s; that is occupied by other's %s!", upperCaseSquare.c_str(), chessPiece->m_definition->m_name.c_str() ) );
			return;
		}
	}
}

