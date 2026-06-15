#pragma once


//-----------------------------------------------------------------------------------------------

#include "Game/ChessPiece.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Core/EventSystem.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Math/Vec3.hpp"


//-----------------------------------------------------------------------------------------------
#include <string>
#include <vector>
#include "GameCommon.hpp"


//-----------------------------------------------------------------------------------------------
class Camera;
class Clock;
class ChessObject;
class ChessPlayer;
class Shader;
class ChessMatch;
class ConstantBuffer;
struct Vertex;


//-----------------------------------------------------------------------------------------------
enum DebugMode
{
    NormalRendering,
    DiffuseTexel,
    NormalTexel,
    UVTexCoords,
    WorldTangents,
    WorldBitangents,
    WorldNormals,
    WorldNormalMapNormals,
    Surfacebasedlighting,
    NormalMappedLighting
};


//-----------------------------------------------------------------------------------------------
enum GameMode
{
    GAME_MODE_ATTRACT,
    GAME_MODE_PLAYING,
};


//-----------------------------------------------------------------------------------------------
struct PerFrameConstants
{
    float c_time;
    int   c_debugInt;
    float c_debugFloat;
    float pad0;
};


//-----------------------------------------------------------------------------------------------
enum class CameraMode
{
    Auto,
    Free,
    Overhead,
    Count
};



//-----------------------------------------------------------------------------------------------
class Game
{
public:
    Game();
    ~Game();

	void         BeginFrame();
	void         EndFrame();
	void         Update();
	void         UpdateFromKeyboard();
	void         UpdateFromController();
	void         UpdateCameras();
	void         UpdateFreeCamera();
	void         UpdateAttractMode();
	void         UpdateChess();
	void         RenderChessMatch() const;
	void         Render() const;
	void         RenderAttractMode() const;
	void         RenderChess() const;
	void         SpawnChess();
	void         SpawnChess( ChessObject* chessPiece );
	void         DestroyChess();
	void         DestroyCapturedChess();
	void         DestroyChessPlayers();
	void         LoadAndRegisterTexture( char const* imageFilePath, std::string const& textureName );
	void         SetPerFrameConstants();
	bool         ChessMove( std::string& from, std::string& to, std::string promoteTo, bool isTeleport = false );
	void         ChessOverride( std::string& board );
	bool         IsValidArgumenet( std::string const& argName, std::string const& value );
    ChessPiece*  FindOpponentPieceByType( ChessPieceType type );


    IntVec2     GetCoordsFromSquare( std::string const& square );
    IntVec2     GetCoordsFromIndex( int index );
    std::string GetSquareFromPos( float x, float y );
    std::string GetGameState();
    ChessPiece* FindChessPieceByCoords( IntVec2 const& coord );
    ChessPiece* FindChessPieceByEndPosCoord( IntVec2 const& coord );

    void PrintGameStateToConsole();

    static bool Event_ChessMove( EventArgs& args );
    static bool Event_ChessOverride( EventArgs& args );

private:
    std::string GetCameraMode();
    std::string GetDebugModeMessage();

public:
    std::vector< ChessPlayer* > m_chessPlayers;
    Clock*                      m_clock           = nullptr;
    GameMode                    m_nextGameMode    = GAME_MODE_ATTRACT;
    GameMode                    m_currentGameMode = GAME_MODE_ATTRACT;
    std::vector< ChessObject* > m_chess;
    Shader*                     m_shader           = nullptr;
    Vec3                        m_sunDirection     = Vec3( 3.f, 1.0f, -2.0f );
    float                       m_sunIntensity     = 0.85f;
    float                       m_ambientIntensity = 0.35f;

    std::map< std::string, int > m_square =
    {
        { "A8", 56 }, { "B8", 57 }, { "C8", 58 }, { "D8", 59 }, { "E8", 60 }, { "F8", 61 }, { "G8", 62 }, { "H8", 63 },
        { "A7", 48 }, { "B7", 49 }, { "C7", 50 }, { "D7", 51 }, { "E7", 52 }, { "F7", 53 }, { "G7", 54 }, { "H7", 55 },
        { "A6", 40 }, { "B6", 41 }, { "C6", 42 }, { "D6", 43 }, { "E6", 44 }, { "F6", 45 }, { "G6", 46 }, { "H6", 47 },
        { "A5", 32 }, { "B5", 33 }, { "C5", 34 }, { "D5", 35 }, { "E5", 36 }, { "F5", 37 }, { "G5", 38 }, { "H5", 39 },
        { "A4", 24 }, { "B4", 25 }, { "C4", 26 }, { "D4", 27 }, { "E4", 28 }, { "F4", 29 }, { "G4", 30 }, { "H4", 31 },
        { "A3", 16 }, { "B3", 17 }, { "C3", 18 }, { "D3", 19 }, { "E3", 20 }, { "F3", 21 }, { "G3", 22 }, { "H3", 23 },
        { "A2", 8 },  { "B2", 9  }, { "C2", 10 }, { "D2", 11 }, { "E2", 12 }, { "F2", 13 }, { "G2", 14 }, { "H2", 15 },
        { "A1", 0 },  { "B1", 1  }, { "C1", 2  }, { "D1", 3  }, { "E1", 4  }, { "F1", 5  }, { "G1", 6  }, { "H1", 7  },
    };

private:
    Camera*           m_screenCamera;
    Camera*           m_worldCamera;
    CameraMode        m_cameraMode = CameraMode::Auto;
    Vec3              m_freeCameraPosition;
    bool              m_isMatchComplete = false;
    EulerAngles       m_freeCameraOrientation;
    Vec3              m_freeCameraVelocity;
    ChessMatch*       m_chessMatch  = nullptr;
    ConstantBuffer*   m_perFrameCBO = nullptr;
    PerFrameConstants m_perFrameConstants;
};
