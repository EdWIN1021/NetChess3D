#pragma once


//-----------------------------------------------------------------------------------------------
class ChessMatch;
class ChessPlayer;
class Game;


//-----------------------------------------------------------------------------------------------
class ChessMatch
{
public:
	ChessMatch( Game* game );
	~ChessMatch() = default;

	void Update();
	void Render() const;

	ChessPlayer* m_currentPlayer = nullptr;
	Game*        m_game          = nullptr;
};
