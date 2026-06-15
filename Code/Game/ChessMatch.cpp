#include "Game/ChessMatch.hpp"
#include "Game/ChessPlayer.hpp"
#include "Game/Game.hpp"


//-----------------------------------------------------------------------------------------------
ChessMatch::ChessMatch( Game* game )
    : m_game( game )
{
    m_currentPlayer = m_game->m_chessPlayers [ 0 ];
}


//-----------------------------------------------------------------------------------------------
void ChessMatch::Update()
{
    m_currentPlayer->Update();
}


//-----------------------------------------------------------------------------------------------
void ChessMatch::Render() const
{
    m_currentPlayer->Render();
}
