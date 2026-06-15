#include "Game/Game.hpp"
#include "Game/ChessPlayer.hpp"
#include "Game/App.hpp"
#include "Game/Pawn.hpp"
#include "Game/Rook.hpp"
#include "Game/King.hpp"
#include "Game/Bishop.hpp"
#include "Game/Queen.hpp"
#include "Game/Knight.hpp"
#include "Game/ChessBoard.hpp"
#include "Game/ChessPieceDefinition.hpp"
#include "Game/ChessMatch.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Core/Vertex.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/Camera.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Renderer/DebugRenderSystem.hpp"
#include "Engine/Renderer/ConstantBuffer.hpp"


//-----------------------------------------------------------------------------------------------
#include <vector>
#include <Windows.h>
#include "Engine/Math/MathUtils.hpp"


//-----------------------------------------------------------------------------------------------
Game::Game()
{
    m_screenCamera = new Camera();
    m_clock        = new Clock( Clock::GetSystemClock() );


    m_worldCamera = new Camera();
    m_worldCamera->SetCameraToRenderTransform( Mat44::MakeCameraToRenderTransform() );


    g_engine->m_render->SetRasterizerMode( RasterizerMode::SOLID_CULL_BACK );
    g_engine->m_input->SetCursorMode( CursorMode::FPS );
    LoadAndRegisterTexture( "Data/Images/TestUV.png", "TestUV" );


    m_perFrameCBO = g_engine->m_render->CreateConstantBuffer( sizeof( PerFrameConstants ) );

    // ChessPieceDefinition
    ChessPieceDefinition::InitializeDefinitions();

    // Shader
    m_shader = g_engine->m_render->CreateShaderAndComplie( "Data/Shaders/BlinnPhong" );

    ChessPlayer* player1   = new ChessPlayer( this );
    player1->m_position    = Vec3( 4.f, -2.41f, 6.41f );
    player1->m_orientation = EulerAngles( 90.f, 45.f, 0.f );
    player1->m_team        = "Blue";
    player1->m_playerIndex = static_cast< int >( m_chessPlayers.size() );
    m_chessPlayers.push_back( player1 );

    ChessPlayer* player2   = new ChessPlayer( this );
    player2->m_position    = Vec3( 4.f, 10.41f, 6.41f );
    player2->m_orientation = EulerAngles( -90.f, 45.f, 0.f );
    player2->m_team        = "Green";
    player2->m_playerIndex = static_cast< int >( m_chessPlayers.size() );
    m_chessPlayers.push_back( player2 );

    // ChessMatch
    m_chessMatch = new ChessMatch( this );

    // ChessBoard
    ChessObject* chessBoard   = new ChessBoard( this );
    chessBoard->m_orientation = EulerAngles( 90.f, 0.f, 0.f );
    m_chess.push_back( chessBoard );

    SpawnChess();

    // Event
    SubscribeEventCallbackFunction( "ChessMove", Event_ChessMove );
    SubscribeEventCallbackFunction( "ChessOverride", Event_ChessOverride );
    PrintGameStateToConsole();
}


//-----------------------------------------------------------------------------------------------
Game::~Game()
{
    ChessPieceDefinition::ClearDefinitions();
    DestroyChess();
    DestroyChessPlayers();

    delete m_perFrameCBO;
    m_perFrameCBO = nullptr;

    delete m_chessMatch;
    m_chessMatch = nullptr;

    delete m_screenCamera;
    m_screenCamera = nullptr;

    delete m_worldCamera;
    m_worldCamera = nullptr;

    delete m_clock;
    m_clock = nullptr;
}


//-----------------------------------------------------------------------------------------------
void Game::BeginFrame()
{
    m_perFrameConstants.c_time = static_cast< float >( m_clock->GetTotalSeconds() );
    SetPerFrameConstants();
}


//-----------------------------------------------------------------------------------------------
void Game::EndFrame()
{
}

//-----------------------------------------------------------------------------------------------
void Game::Update()
{
    if( m_currentGameMode == GAME_MODE_ATTRACT )
    {
        g_engine->m_input->SetCursorMode( CursorMode::POINTER );
        UpdateAttractMode();
    }

    if( m_currentGameMode == GAME_MODE_PLAYING )
    {
        UpdateFromKeyboard();
        UpdateFromController();
        UpdateChess();
        m_chessMatch->Update();
        DestroyCapturedChess();

        // Screen Text	
        std::string debugMessage = Stringf( "DebugInt=%d; render mode is %s", m_perFrameConstants.c_debugInt, GetDebugModeMessage().c_str() );
        DebugAddMessage( debugMessage, 0.0f, Rgba8::CATPPUCCIN_GREEN );

        std::string gameState = Stringf( "CameraMode (F4): %s | GameState: %s", GetCameraMode().c_str(), GetGameState().c_str() );
        DebugAddMessage( gameState, 0.0f, Rgba8::CATPPUCCIN_SKY );

        std::string fps = Stringf( "FPS: %6.2f", m_clock->GetFrameRate() );
        DebugAddScreenText( fps, AABB2( Vec2( 0.f, 0.f ), Vec2( 1600.f, 800.f ) ), 15.f, Vec2( 0.99f, 0.99f ), 0.f, Rgba8::CATPPUCCIN_SKY );
    }

    UpdateCameras();
}

//-----------------------------------------------------------------------------------------------
void Game::UpdateFromKeyboard()
{
    if( g_engine->m_input->WasKeyJustPressed( KEYCODE_ESC ) )
    {
        m_nextGameMode = GAME_MODE_ATTRACT;
    }

    if( g_engine->m_input->WasKeyJustPressed( KEYCODE_F4 ) )
    {
        if( m_cameraMode == CameraMode::Auto )
        {
            m_freeCameraPosition    = m_chessMatch->m_currentPlayer->m_position;
            m_freeCameraOrientation = m_chessMatch->m_currentPlayer->m_orientation;
        }
        m_cameraMode = static_cast< CameraMode >( ( static_cast< int >( m_cameraMode ) + 1 ) % static_cast< int >( CameraMode::Count ) );
    }


    if( g_engine->m_input->WasKeyJustPressed( '0' ) )
    {
        m_perFrameConstants.c_debugInt = NormalRendering;
    }

    if( g_engine->m_input->WasKeyJustPressed( '1' ) )
    {
        m_perFrameConstants.c_debugInt = DiffuseTexel;
    }

    if( g_engine->m_input->WasKeyJustPressed( '2' ) )
    {
        m_perFrameConstants.c_debugInt = NormalTexel;
    }

    if( g_engine->m_input->WasKeyJustPressed( '3' ) )
    {
        m_perFrameConstants.c_debugInt = UVTexCoords;
    }

    if( g_engine->m_input->WasKeyJustPressed( '4' ) )
    {
        m_perFrameConstants.c_debugInt = WorldTangents;
    }

    if( g_engine->m_input->WasKeyJustPressed( '5' ) )
    {
        m_perFrameConstants.c_debugInt = WorldBitangents;
    }

    if( g_engine->m_input->WasKeyJustPressed( '6' ) )
    {
        m_perFrameConstants.c_debugInt = WorldNormals;
    }

    if( g_engine->m_input->WasKeyJustPressed( '7' ) )
    {
        m_perFrameConstants.c_debugInt = WorldNormalMapNormals;
    }

    if( g_engine->m_input->WasKeyJustPressed( '8' ) )
    {
        m_perFrameConstants.c_debugInt = Surfacebasedlighting;
    }

    if( g_engine->m_input->WasKeyJustPressed( '9' ) )
    {
        m_perFrameConstants.c_debugInt = NormalMappedLighting;
    }
}


//-----------------------------------------------------------------------------------------------
void Game::UpdateFromController()
{
}


//-----------------------------------------------------------------------------------------------
void Game::UpdateCameras()
{
    switch( m_cameraMode )
    {
        case CameraMode::Auto:
            {
                m_worldCamera->SetPosition( m_chessMatch->m_currentPlayer->m_position );
                m_worldCamera->SetOrientation( m_chessMatch->m_currentPlayer->m_orientation );
                break;
            }

        case CameraMode::Overhead:
            {
                m_worldCamera->SetPosition( Vec3( 4.0f, 4.0f, 8.f ) );
                m_worldCamera->SetOrientation( EulerAngles( 90.0f, 90.0f, 0.f ) );
                break;
            }

        case CameraMode::Free:
            {
                UpdateFreeCamera();
                m_worldCamera->SetPosition( m_freeCameraPosition );
                m_worldCamera->SetOrientation( m_freeCameraOrientation );
            }
    }

    m_worldCamera->SetPerspectiveView( g_engine->m_config.m_windowConfig.m_clientAspect, 60.f, 0.1f, 100.0f );
    m_screenCamera->SetOrthographicView( Vec2( 0.f, 0.f ), Vec2( 1600.f, 800.f ) );
}


//-----------------------------------------------------------------------------------------------
void Game::UpdateFreeCamera()
{
    float deltaSeconds     = static_cast< float >( m_clock->GetDeltaSeconds() );
    Vec2  cursorDelta      = g_engine->m_input->GetCursorClientDelta();
    float mouseSensitivity = 0.075f;

    float speed       = 1.0f;
    float rotateSpeed = 180.f;
    Vec3  direction   = Vec3::ZERO;

    Mat44 orientationMatrix = m_freeCameraOrientation.GetAsMatrix_IFwd_JLeft_KUp();
    Vec3  forwardVector     = orientationMatrix.GetIBasis3D();
    Vec3  leftVector        = orientationMatrix.GetJBasis3D();


    if( g_engine->m_input->IsKeyDown( KEYCODE_SHIFT ) )
    {
        speed *= 15.f;
    }

    if( g_engine->m_input->IsKeyDown( 'S' ) )
    {
        direction -= forwardVector;
    }

    if( g_engine->m_input->IsKeyDown( 'W' ) )
    {
        direction += forwardVector;
    }

    if( g_engine->m_input->IsKeyDown( 'A' ) )
    {
        direction += leftVector;
    }

    if( g_engine->m_input->IsKeyDown( 'D' ) )
    {
        direction -= leftVector;
    }

    if( g_engine->m_input->IsKeyDown( 'Q' ) )
    {
        m_freeCameraOrientation.m_rollDegrees -= deltaSeconds * rotateSpeed;
    }

    if( g_engine->m_input->IsKeyDown( 'E' ) )
    {
        m_freeCameraOrientation.m_rollDegrees += deltaSeconds * rotateSpeed;
    }

    float newYaw   = m_freeCameraOrientation.m_yawDegrees - cursorDelta.x * mouseSensitivity;
    float newPitch = GetClamped( m_freeCameraOrientation.m_pitchDegrees + cursorDelta.y * mouseSensitivity, -85.f, 85.f );
    float newRoll  = GetClamped( m_freeCameraOrientation.m_rollDegrees, -45.f, 45.f );

    m_freeCameraOrientation = EulerAngles( newYaw, newPitch, newRoll );


    if( direction.GetLengthSquared() > 1.0f )
    {
        direction = direction.GetNormalized();
    }

    m_freeCameraVelocity = direction * speed;
    m_freeCameraPosition += m_freeCameraVelocity * deltaSeconds;
}


//-----------------------------------------------------------------------------------------------
void Game::RenderChessMatch() const
{
    m_chessMatch->Render();
}


//-----------------------------------------------------------------------------------------------
void Game::Render() const
{
    g_engine->m_render->ClearScreen( Rgba8( 36, 39, 58 ) );
    if( m_currentGameMode == GAME_MODE_ATTRACT )
    {
        RenderAttractMode();
        return;
    }

    g_engine->m_render->BeginCamera( *m_worldCamera );
    g_engine->m_render->BindShader( m_shader );
    RenderChess();
    RenderChessMatch();
    g_engine->m_render->BindShader( g_engine->m_render->m_defaultShader );
    g_engine->m_render->EndCamera( *m_worldCamera );

    DebugRenderWorld( *m_worldCamera );
    DebugRenderScreen( *m_screenCamera );
}


//-----------------------------------------------------------------------------------------------
void Game::UpdateAttractMode()
{
    if( g_engine->m_input->WasKeyJustPressed( KEYCODE_SPACE ) )
    {
        m_nextGameMode = GAME_MODE_PLAYING;
    }

    if( g_engine->m_input->WasKeyJustPressed( KEYCODE_ESC ) )
    {
        g_app->SetIsQuitting();
    }
}


//-----------------------------------------------------------------------------------------------
void Game::RenderAttractMode() const
{
    g_engine->m_render->BeginCamera( *m_screenCamera );

    std::vector< Vertex > textVerts;
    AABB2                 bounds = AABB2( Vec2( 0.f, 0.f ), Vec2( 1600.f, 800.f ) );

    BitmapFont* font = g_engine->m_render->m_loadedFontsByName [ "SquirrelFixedFont" ];
    g_engine->m_render->BindTexture( &font->GetTexture() );

    font->AddVertsForTextInBox2D( textVerts, "Attract Mode", bounds, 100.f, Rgba8::CATPPUCCIN_SKY, 1.f, Vec2( 0.5f, 0.5f ), SHRINK_TO_FIT );
    g_engine->m_render->DrawVertexArray( textVerts );
    g_engine->m_render->BindTexture( nullptr );

    g_engine->m_render->EndCamera( *m_screenCamera );
}


//-----------------------------------------------------------------------------------------------
void Game::DestroyChess()
{
    for( int chessIndex = 0; chessIndex < static_cast< int >( m_chess.size() ); ++chessIndex )
    {
        if( m_chess [ chessIndex ] )
        {
            delete m_chess [ chessIndex ];
            m_chess [ chessIndex ] = nullptr;
        }
    }
}


//-----------------------------------------------------------------------------------------------
void Game::DestroyCapturedChess()
{
    for( int chessIndex = 0; chessIndex < static_cast< int >( m_chess.size() ); ++chessIndex )
    {
        if( !m_chess [ chessIndex ] )
        {
            continue;
        }

        if( m_chess [ chessIndex ]->m_isDestroyed )
        {
            delete m_chess [ chessIndex ];
            m_chess [ chessIndex ] = nullptr;
        }
    }
}


//-----------------------------------------------------------------------------------------------
void Game::LoadAndRegisterTexture( char const* imageFilePath, std::string const& textureName )
{
    Texture* texture = g_engine->m_render->CreateOrGetTextureFromFile( imageFilePath );
    GUARANTEE_OR_DIE( texture, Stringf( "LoadAndRegisterTexture - Couldn't load texture with path: %s", imageFilePath ) )
    g_engine->m_render->m_loadedTexturesByName [ textureName ] = texture;
}


//-----------------------------------------------------------------------------------------------
void Game::DestroyChessPlayers()
{
    for( int chessPlayerIndex = 0; chessPlayerIndex < static_cast< int >( m_chessPlayers.size() ); ++chessPlayerIndex )
    {
        if( !m_chessPlayers [ chessPlayerIndex ] )
        {
            continue;
        }
        delete m_chessPlayers [ chessPlayerIndex ];
        m_chessPlayers [ chessPlayerIndex ] = nullptr;
    }
    m_chessPlayers.clear();
}


//-----------------------------------------------------------------------------------------------
void Game::UpdateChess()
{
    float deltaSeconds = static_cast< float >( m_clock->GetDeltaSeconds() );
    for( int entityIndex = 0; entityIndex < static_cast< int >( m_chess.size() ); ++entityIndex )
    {
        if( m_chess [ entityIndex ] )
        {
            ChessObject* entity = m_chess [ entityIndex ];
            entity->Update( deltaSeconds );
        }
    }
}


//-----------------------------------------------------------------------------------------------
void Game::RenderChess() const
{
    for( int entityIndex = 0; entityIndex < static_cast< int >( m_chess.size() ); ++entityIndex )
    {
        if( m_chess [ entityIndex ] )
        {
            ChessObject* entity = m_chess [ entityIndex ];
            entity->Render();
        }
    }
}


//-----------------------------------------------------------------------------------------------
void Game::SpawnChess()
{
    for( int playerIndex = 0; playerIndex < static_cast< int >( m_chessPlayers.size() ); playerIndex ++ )
    {
        ChessPlayer* chessPlayer = m_chessPlayers [ playerIndex ];
        for( int chessPieceDefIndex = 0; chessPieceDefIndex < static_cast< int >( ChessPieceDefinition::s_definitions.size() ); ++chessPieceDefIndex )
        {
            ChessPieceDefinition const* chessPieceDefinition = ChessPieceDefinition::s_definitions [ chessPieceDefIndex ];
            switch( chessPieceDefinition->m_type )
            {
                case ChessPieceType::King:
                    {
                        ChessObject* king = new King( chessPlayer, Vec3( 4.5f, chessPlayer->m_playerIndex == 0 ? 0.5f : 7.5f, 0.0f ) );
                        if( chessPlayer->m_playerIndex == 0 )
                        {
                            king->m_orientation = EulerAngles( 90.f, 0.f, 0.f );
                        }
                        else
                        {
                            king->m_orientation = EulerAngles( -90.f, 0.f, 0.f );
                        }
                        m_chess.push_back( king );
                        break;
                    }

                case ChessPieceType::Queen:
                    {
                        ChessObject* queen = new Queen( chessPlayer, Vec3( 3.5f, chessPlayer->m_playerIndex == 0 ? 0.5f : 7.5f, 0.0f ) );
                        if( chessPlayer->m_playerIndex == 0 )
                        {
                            queen->m_orientation = EulerAngles( 90.f, 0.f, 0.f );
                        }
                        else
                        {
                            queen->m_orientation = EulerAngles( -90.f, 0.f, 0.f );
                        }
                        m_chess.push_back( queen );
                        break;
                    }

                case ChessPieceType::Rook:
                    {
                        for( int chessIndex = 0; chessIndex < chessPieceDefinition->m_count; ++chessIndex )
                        {
                            ChessObject* rook = new Rook( chessPlayer, Vec3( 0.5f + static_cast< float >( chessIndex ) * 7.f, chessPlayer->m_playerIndex == 0 ? 0.5f : 7.5f, 0.0f ) );
                            if( chessPlayer->m_playerIndex == 0 )
                            {
                                rook->m_orientation = EulerAngles( 90.f, 0.f, 0.f );
                            }
                            else
                            {
                                rook->m_orientation = EulerAngles( -90.f, 0.f, 0.f );
                            }
                            m_chess.push_back( rook );
                        }
                        break;
                    }

                case ChessPieceType::Knight:
                    {
                        for( int chessIndex = 0; chessIndex < chessPieceDefinition->m_count; ++chessIndex )
                        {
                            ChessObject* knight = new Knight( chessPlayer, Vec3( 1.5f + static_cast< float >( chessIndex ) * 5.f, chessPlayer->m_playerIndex == 0 ? 0.5f : 7.5f, 0.0f ) );
                            if( chessPlayer->m_playerIndex == 0 )
                            {
                                knight->m_orientation = EulerAngles( 90.f, 0.f, 0.f );
                            }
                            else
                            {
                                knight->m_orientation = EulerAngles( -90.f, 0.f, 0.f );
                            }
                            m_chess.push_back( knight );
                        }
                        break;
                    }

                case ChessPieceType::Bishop:
                    {
                        for( int chessIndex = 0; chessIndex < chessPieceDefinition->m_count; ++chessIndex )
                        {
                            ChessObject* bishop = new Bishop( chessPlayer, Vec3( 2.5f + static_cast< float >( chessIndex ) * 3.f, chessPlayer->m_playerIndex == 0 ? 0.5f : 7.5f, 0.0f ) );
                            if( chessPlayer->m_playerIndex == 0 )
                            {
                                bishop->m_orientation = EulerAngles( 90.f, 0.f, 0.f );
                            }
                            else
                            {
                                bishop->m_orientation = EulerAngles( -90.f, 0.f, 0.f );
                            }
                            m_chess.push_back( bishop );
                        }
                        break;
                    }

                case ChessPieceType::Pawn:
                    {
                        for( int chessIndex = 0; chessIndex < chessPieceDefinition->m_count; ++chessIndex )
                        {
                            ChessObject* pawn = new Pawn( chessPlayer, Vec3( 0.5f + static_cast< float >( chessIndex ), chessPlayer->m_playerIndex == 0 ? 1.5f : 6.5f, 0.0f ) );
                            if( chessPlayer->m_playerIndex == 0 )
                            {
                                pawn->m_orientation = EulerAngles( 90.f, 0.f, 0.f );
                            }
                            else
                            {
                                pawn->m_orientation = EulerAngles( -90.f, 0.f, 0.f );
                            }
                            m_chess.push_back( pawn );
                        }
                        break;
                    }
            }
        }
    }
}


//-----------------------------------------------------------------------------------------------
void Game::SpawnChess( ChessObject* chessPiece )
{
    for ( int chessIndex = 0; chessIndex < static_cast< int >( m_chess.size() ); ++ chessIndex )
    {
        if ( m_chess [ chessIndex ] == nullptr ) 
        {
            m_chess [ chessIndex ] = chessPiece;
            return;
        }
    }
    m_chess.push_back( chessPiece );
}


//-----------------------------------------------------------------------------------------------
void Game::PrintGameStateToConsole()
{
    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, "=====================================" );
    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, Stringf( "Player #%d (%s) -- it's your move!", m_chessMatch->m_currentPlayer->m_playerIndex, m_chessMatch->m_currentPlayer->m_playerIndex == 0 ? "Blue" : "Green" ) );
    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_BLUE, Stringf( "Game state is: %s Player's Turn", m_chessMatch->m_currentPlayer->m_playerIndex == 0 ? "First" : "Second" ) );
    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_BLUE, "  ABCDEFGH  " );
    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_BLUE, " +--------+" );

    for( int y = 7; y >= 0; --y )
    {
        std::string prefix  = Stringf( "%d|", y + 1 );
        std::string postfix = Stringf( "|%d", y + 1 );
        std::string infix   = "";
        for( int x = 0; x < 8; ++x )
        {
            ChessPiece* chessPiece = FindChessPieceByEndPosCoord( IntVec2( x, y ) );
            if( chessPiece )
            {
                infix += chessPiece->m_owner->m_playerIndex == 0 ? chessPiece->m_definition->m_symbol : static_cast< char >( std::tolower( chessPiece->m_definition->m_symbol ) );
            }
            else
            {
                infix += ".";
            }
        }
        g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_BLUE, prefix + infix + postfix );
    }
    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_BLUE, " +--------+ " );
    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_BLUE, "  ABCDEFGH  " );
}


//-----------------------------------------------------------------------------------------------
std::string Game::GetCameraMode()
{
    switch( m_cameraMode )
    {
        case CameraMode::Auto:
            {
                return "Auto";
            }

        case CameraMode::Overhead:
            {
                return "Overhead";
            }

        case CameraMode::Free:
            {
                return "Free";
            }
    }
    return "Unknown";
}


//-----------------------------------------------------------------------------------------------
std::string Game::GetDebugModeMessage()
{
    switch( m_perFrameConstants.c_debugInt )
    {
        case DiffuseTexel:
            return "Diffuse Texel Only";
        case NormalTexel:
            return "Normal Map Texel Only";
        case UVTexCoords:
            return "UV TexCoords Only (U)";
		case WorldTangents:
            return "Vertex Tangents: transformed, into World space (T)";
		case WorldBitangents:
			return "Vertex Bitangents: transformed, into World space (B)";
        case WorldNormals:
			return "Vertex Normals: transformed, into World space (N)";
        case WorldNormalMapNormals:
            return "Pixel Normal is World space (decoded, transformed)";
        case Surfacebasedlighting: 
            return "Light strength (vs. vertex/surface normals only)";
		case NormalMappedLighting:
			return "Light strength (vs. pixel normal in world space)";

        default:
            return "Lit (including normal maps)";
    }
}


//-----------------------------------------------------------------------------------------------
ChessPiece* Game::FindChessPieceByCoords( IntVec2 const& coord )
{
    for( int chessIndex = 0; chessIndex < static_cast< int >( m_chess.size() ); ++chessIndex )
    {
        if( !m_chess [ chessIndex ] || m_chess [ chessIndex ]->m_isDestroyed )
        {
            continue;
        }

        if( m_chess [ chessIndex ]->m_position.x == static_cast< float >( coord.x ) + 0.5f && m_chess [ chessIndex ]->m_position.y == static_cast< float >( coord.y ) + 0.5f )
        {
            return dynamic_cast< ChessPiece* >( m_chess [ chessIndex ] );
        }
    }
    return nullptr;
}


//-----------------------------------------------------------------------------------------------
ChessPiece* Game::FindChessPieceByEndPosCoord( IntVec2 const& coord )
{
    for( int chessIndex = 0; chessIndex < static_cast< int >( m_chess.size() ); ++chessIndex )
    {
        ChessPiece* chessPiece = dynamic_cast< ChessPiece* >( m_chess [ chessIndex ] );

        if( !chessPiece || chessPiece->m_isDestroyed )
        {
            continue;
        }

        if( chessPiece->m_endPos.x == static_cast< float >( coord.x ) + 0.5f && chessPiece->m_endPos.y == static_cast< float >( coord.y ) + 0.5f )
        {
            return chessPiece;
        }
    }
    return nullptr;
}


//-----------------------------------------------------------------------------------------------
bool Game::Event_ChessMove( EventArgs& args )
{
    Game* game = g_app->m_game;
    GUARANTEE_OR_DIE( g_engine->m_devConsole, Stringf( "DevConsole is null" ) );
    std::string from       = args.GetValue( "from", "" );
    std::string to         = args.GetValue( "to", "" );
    bool        isTeleport = args.GetValue( "teleport", false );
    std::string promoteTo  = args.GetValue( "promoteTo", "" );

    if ( !game->IsValidArgumenet( "from", from ) || !game->IsValidArgumenet( "to", to ) )
    {
        return false;
    }
    
    if ( from == to )
    {
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "The from=%s and to %s coordinates cannot be the same square!", from.c_str(), to.c_str() ) );
        return false;
    }

    return game->ChessMove( from, to, promoteTo, isTeleport );
}


//-----------------------------------------------------------------------------------------------
bool Game::Event_ChessOverride( EventArgs& args )
{
   // R...K..RPPPPPPPP................................ppppppppr...k..r
   // RNBQKBNRPPPPPPPP................................pppppppprnbqkbnr
   // "rnbqkbnrppp.pppp........Pp................PP.PPPPRNBQKBNR"
	//std::string board = args.GetValue( "board",
	//								   "R...K..R"
	//								   ".PPQ..k."
	//								   ".p..B..."
	//								   "........"
	//								   "..ppP..."
	//								   "........"
	//								   ".P....N."
	//								   "r...k..r"
	//);

    Game* game = g_app->m_game;
    std::string board = args.GetValue( "board", "" );
    if ( board.empty() || board.size() != 64 )
    {
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "board argument must contain exactly 64 characters." ) );
        g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, Stringf( "  Example: ChessOverride board=RNBQKBNRPPPPPPPP................................pppppppprnbqkbnr " ) );
        return false;
    }

	for ( int i = 0; i < static_cast< int >( board.size() ); ++ i )
	{
        unsigned char c = static_cast< unsigned char >( std::toupper( static_cast< unsigned char >( board [ i ] ) ) );
		if ( c != 'R' &&
			 c != 'N' &&
			 c != 'B' &&
			 c != 'Q' &&
			 c != 'K' &&
			 c != 'P' &&
			 c != '.' )
        {
            g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "Invalid ChessBoard character." ) );
            return false;
        }
    }

    game->ChessOverride( board );
    return true;
}


//-----------------------------------------------------------------------------------------------
void Game::SetPerFrameConstants()
{
    g_engine->m_render->CopyCPUToGPU( &m_perFrameConstants, sizeof( PerFrameConstants ), m_perFrameCBO );
    g_engine->m_render->BindConstantBuffer( 1, m_perFrameCBO );
}



//-----------------------------------------------------------------------------------------------
ChessPiece* Game::FindOpponentPieceByType( ChessPieceType type )
{
	for ( int chessIndex = 0; chessIndex < static_cast< int >( m_chess.size() ); ++chessIndex )
	{
        ChessPiece* piece = dynamic_cast< ChessPiece* >( m_chess [ chessIndex ] );
        if ( !piece || piece->m_isDestroyed )
		{
			continue;
		}

        if ( piece->m_definition->m_type == type && piece->m_owner != m_chessMatch->m_currentPlayer )
		{
            return piece;
		}
	}
	return nullptr;
}


//-----------------------------------------------------------------------------------------------
bool Game::ChessMove( std::string& from, std::string& to, std::string promoteTo, bool isTeleport )
{
    if ( m_isMatchComplete )
    {
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "Can only use ChessMove command when it is someone's turn to move." ) );
        return false;
    }

    IntVec2     fromCoord = GetCoordsFromSquare( from );
    IntVec2     toCoord = GetCoordsFromSquare( to );

    ChessPiece* fromPiece = FindChessPieceByCoords( fromCoord );
    ChessPiece* toPiece = FindChessPieceByCoords( toCoord );

    bool moveExecuted = false;
	ChessPiece* king = nullptr;


    if ( !fromPiece )
    {
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "There is no piece at %s", from.c_str() ) );
        return false;
    }

    if ( fromPiece->m_owner != m_chessMatch->m_currentPlayer )
    {
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "The %s at %s belongs to player #%d (%s); it is currently player #%d (%s)'s turn.", fromPiece->m_definition->m_name.c_str(), from.c_str(), fromPiece->m_owner->m_playerIndex, fromPiece->m_owner->m_team.c_str(), m_chessMatch->m_currentPlayer->m_playerIndex, m_chessMatch->m_currentPlayer->m_team.c_str() ) );
        return false;
    }

    if ( toPiece && fromPiece->m_owner == toPiece->m_owner )
    {
		g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "Cannot move to %s, since it is occupied by your own %s", to.c_str(), toPiece->m_definition->m_name.c_str() ) );
		return false;
    }

    if ( isTeleport )
    {
        fromPiece->m_startPos = fromPiece->m_position;
		fromPiece->m_endPos = Vec3( static_cast< float >( toCoord.x ) + 0.5f, static_cast< float >( toCoord.y ) + 0.5f, 0.f );
        g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, Stringf( "Player %d (%s) moves %s from %s to %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_owner->m_team.c_str(), fromPiece->m_definition->m_name.c_str(), from.c_str(), to.c_str() ) );
       
        if ( toPiece && toPiece->m_owner != fromPiece->m_owner )
        {
            toPiece->m_isDestroyed = true;
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_MAUVE, Stringf( "Player #%d (%s) captured Player #%d (%s)'s %s at %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_definition->m_name.c_str(), toPiece->m_owner->m_playerIndex, toPiece->m_owner->m_team.c_str(), toPiece->m_definition->m_name.c_str(), to.c_str() ) );
        
			if ( toPiece->m_definition->m_type == ChessPieceType::King )
			{
				king = toPiece;
			}
        }
        moveExecuted = true;
    }
    else
    {
        std::vector< IntVec2 > moves;
        std::vector< Move > newMoves;

        std::vector< MovementType > movements;
        fromPiece->GetMoves( newMoves, fromCoord );
        for ( int i = 0; i < static_cast< int >( newMoves.size() ); ++ i )
        {
            if ( newMoves [ i ].m_from != fromCoord || newMoves [ i ].m_to != toCoord )
            {
                continue;
            }

            Move move = newMoves [ i ];
            if ( move.m_type == MovementType::Regular )
            {
                fromPiece->m_startPos = fromPiece->m_position;
                fromPiece->m_endPos = Vec3( static_cast< float >( toCoord.x ) + 0.5f, static_cast< float >( toCoord.y ) + 0.5f, 0.f );
                g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, Stringf( "Player %d (%s) moves %s from %s to %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_owner->m_team.c_str(), fromPiece->m_definition->m_name.c_str(), from.c_str(), to.c_str() ) );

                if ( move.m_capture )
                {
                    fromPiece->m_startPos = fromPiece->m_position;
                    fromPiece->m_endPos = Vec3( static_cast< float >( toCoord.x ) + 0.5f, static_cast< float >( toCoord.y ) + 0.5f, 0.f );
                    move.m_capture->m_isDestroyed = true;
                    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_MAUVE, Stringf( "Player #%d (%s) captured Player #%d (%s)'s %s at %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_definition->m_name.c_str(), toPiece->m_owner->m_playerIndex, toPiece->m_owner->m_team.c_str(), toPiece->m_definition->m_name.c_str(), to.c_str() ) );
                    if ( move.m_capture->m_definition->m_type == ChessPieceType::King )
                    {
                        king = move.m_capture;
                    }
                }
                moveExecuted = true;
                m_chessMatch->m_currentPlayer->m_lastMove = move;
                break;
            }
			else if ( move.m_type == MovementType::TwoSquare )
			{
				fromPiece->m_startPos = fromPiece->m_position;
				fromPiece->m_endPos = Vec3( static_cast< float >( toCoord.x ) + 0.5f, static_cast< float >( toCoord.y ) + 0.5f, 0.f );
				g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, Stringf( "Player %d (%s) moves %s from %s to %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_owner->m_team.c_str(), fromPiece->m_definition->m_name.c_str(), from.c_str(), to.c_str() ) );
				moveExecuted = true;
                m_chessMatch->m_currentPlayer->m_lastMove = move;
                break;
			}
            else if ( move.m_type == MovementType::Promote )
            {
                if ( promoteTo.empty() )
                {
                    g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "[ERROR] Cannot promote pawn without required argument \"promoteTo=queen\" or similar" ) );
                    break;
                }
                else if ( promoteTo != "queen" && promoteTo != "knight" && promoteTo != "rook" && promoteTo != "bishop" )
                {
                    g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "promoteTo=%s piece type invalid; must be one of: queen, knight, rook, bishop", promoteTo.c_str() ) );
                    break;
                }

                fromPiece->m_startPos = fromPiece->m_position;
                fromPiece->m_endPos = Vec3( static_cast< float >( toCoord.x ) + 0.5f, static_cast< float >( toCoord.y ) + 0.5f, 0.f );
                g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, Stringf( "Player %d (%s) moves %s from %s to %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_owner->m_team.c_str(), fromPiece->m_definition->m_name.c_str(), from.c_str(), to.c_str() ) );

                if ( move.m_capture )
                {
                    fromPiece->m_startPos = fromPiece->m_position;
                    fromPiece->m_endPos = Vec3( static_cast< float >( toCoord.x ) + 0.5f, static_cast< float >( toCoord.y ) + 0.5f, 0.f );
                    move.m_capture->m_isDestroyed = true;
                    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_MAUVE, Stringf( "Player #%d (%s) captured Player #%d (%s)'s %s at %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_definition->m_name.c_str(), move.m_capture->m_owner->m_playerIndex, move.m_capture->m_owner->m_team.c_str(), move.m_capture->m_definition->m_name.c_str(), to.c_str() ) );
                    if ( move.m_capture->m_definition->m_type == ChessPieceType::King )
                    {
                        king = move.m_capture;
                    }
                }

                fromPiece->m_isDestroyed = true;
                if ( promoteTo == "queen" )
                {
                    ChessObject* queen = new Queen( fromPiece->m_owner, Vec3( static_cast< int >( toCoord.x ) + 0.5f, static_cast< int >( toCoord.y ) + 0.5f, 0.f ) );
                    queen->m_orientation = EulerAngles( fromPiece->m_owner->m_playerIndex == 0 ? 90.f : -90.f, 0.f, 0.f );
                    SpawnChess( queen );
                }
                else if ( promoteTo == "rook" )
                {
                    ChessObject* rook = new Rook( fromPiece->m_owner, Vec3( static_cast< int >( toCoord.x ) + 0.5f, static_cast< int >( toCoord.y ) + 0.5f, 0.f ) );
                    rook->m_orientation = EulerAngles( fromPiece->m_owner->m_playerIndex == 0 ? 90.f : -90.f, 0.f, 0.f );
                    SpawnChess( rook );
                }
                else if ( promoteTo == "bishop" )
                {
                    ChessObject* bishop = new Bishop( fromPiece->m_owner, Vec3( static_cast< int >( toCoord.x ) + 0.5f, static_cast< int >( toCoord.y ) + 0.5f, 0.f ) );
                    bishop->m_orientation = EulerAngles( fromPiece->m_owner->m_playerIndex == 0 ? 90.f : -90.f, 0.f, 0.f );
                    SpawnChess( bishop );
                }
                else if ( promoteTo == "knight" )
                {
                    ChessObject* knight = new Knight( fromPiece->m_owner, Vec3( static_cast< int >( toCoord.x ) + 0.5f, static_cast< int >( toCoord.y ) + 0.5f, 0.f ) );
                    knight->m_orientation = EulerAngles( fromPiece->m_owner->m_playerIndex == 0 ? 90.f : -90.f, 0.f, 0.f );
                    SpawnChess( knight );
                }
                g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_YELLOW, Stringf( "  Pawn at %s was promoted to %s!", to.c_str(), promoteTo.c_str() ) );
                moveExecuted = true;
                m_chessMatch->m_currentPlayer->m_lastMove = move;
                break;
            }
            else if ( move.m_type == MovementType::EnPassant )
            {
                fromPiece->m_startPos = fromPiece->m_position;
                fromPiece->m_endPos = Vec3( static_cast< float >( toCoord.x ) + 0.5f, static_cast< float >( toCoord.y ) + 0.5f, 0.f );
                g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, Stringf( "Player %d (%s) moves %s from %s to %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_owner->m_team.c_str(), fromPiece->m_definition->m_name.c_str(), from.c_str(), to.c_str() ) );

                if ( move.m_capture )
                {
                    move.m_capture->m_isDestroyed = true;
                    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_MAUVE, Stringf( "Player #%d (%s) captured Player #%d (%s)'s %s at %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_definition->m_name.c_str(), move.m_capture->m_owner->m_playerIndex, move.m_capture->m_owner->m_team.c_str(), move.m_capture->m_definition->m_name.c_str(), to.c_str() ) );
                }
                m_chessMatch->m_currentPlayer->m_lastMove = move;
                moveExecuted = true;
                break;
            }
            else if ( move.m_type == MovementType::Castling )
            {
                fromPiece->m_startPos = fromPiece->m_position;
                fromPiece->m_endPos = Vec3( static_cast< float >( toCoord.x ) + 0.5f, static_cast< float >( toCoord.y ) + 0.5f, 0.f );
                g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, Stringf( "Player %d (%s) moves %s from %s to %s", fromPiece->m_owner->m_playerIndex, fromPiece->m_owner->m_team.c_str(), fromPiece->m_definition->m_name.c_str(), from.c_str(), to.c_str() ) );

                if ( toCoord.x == 6 )
                {
                    move.m_rook->m_startPos = move.m_rook->m_position;
                    move.m_rook->m_endPos = Vec3( static_cast< float >( toCoord.x - 1 ) + 0.5f, move.m_rook->m_startPos.y, 0.f );
                    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_YELLOW, Stringf( "   Castling Kingside; rook at %s moves to %s", GetSquareFromPos( move.m_rook->m_startPos.x, move.m_rook->m_startPos.y ).c_str(), GetSquareFromPos( move.m_rook->m_endPos.x, move.m_rook->m_endPos.y ).c_str() ) );
                }
                else
                {
                    move.m_rook->m_startPos = move.m_rook->m_position;
                    move.m_rook->m_endPos = Vec3( static_cast< float >( toCoord.x + 1 ) + 0.5f, move.m_rook->m_startPos.y, 0.f );
                    g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_YELLOW, Stringf( "   Castling Kingside; rook at %s moves to %s", GetSquareFromPos( move.m_rook->m_startPos.x, move.m_rook->m_startPos.y ).c_str(), GetSquareFromPos( move.m_rook->m_endPos.x, move.m_rook->m_endPos.y ).c_str() ) );
                }
                m_chessMatch->m_currentPlayer->m_lastMove = move;
                moveExecuted = true;
                break;
            }
        }
    }


	if ( !moveExecuted )
	{
		fromPiece->PrintInvalidMove( fromCoord, toCoord, from, to );
	}
	else
	{
		if ( king )
		{
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_PEACH, Stringf( "#########################################################################" ) );
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_PEACH, Stringf( "Player #%d (%s) has won the match!", m_chessMatch->m_currentPlayer->m_playerIndex, m_chessMatch->m_currentPlayer->m_team.c_str() ) );
			g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_PEACH, Stringf( "#########################################################################" ) );
			m_cameraMode = CameraMode::Overhead;
			m_isMatchComplete = true;
		}
		else
		{
			m_chessMatch->m_currentPlayer = m_chessPlayers [ ( m_chessMatch->m_currentPlayer->m_playerIndex + 1 ) % m_chessPlayers.size() ];
			PrintGameStateToConsole();
		}
	}

    return true;
}


//-----------------------------------------------------------------------------------------------
void Game::ChessOverride( std::string& board )
{
    for ( int i = 0; i < static_cast< int > ( board.size() ); ++ i )
	{
        IntVec2 coords = GetCoordsFromIndex( i );
        ChessPiece* chessPiece = FindChessPieceByCoords( coords );
        switch ( board [ i ] ) 
        {
            case '.': 
            {
                if ( chessPiece )
                {
                    chessPiece->m_isDestroyed = true;
                }
                break;
            }

            case 'R':
			case 'r':
            {
                if ( chessPiece )
                {
                    if ( chessPiece->m_definition->m_type != ChessPieceType::Rook )
                    {
                        chessPiece->m_isDestroyed = true;
						ChessObject* rook = new Rook( board [ i ] == 'R' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
						rook->m_orientation = EulerAngles( board [ i ] == 'R' ? 90.f : -90.f, 0.f, 0.f );
						SpawnChess( rook );
                    }
                    else
                    {
                        chessPiece->m_owner = board [ i ] == 'R' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ];
                        chessPiece->m_orientation = EulerAngles( board [ i ] == 'R' ? 90.f : -90.f, 0.f, 0.f );
                    }
                }
                else 
                {
                    ChessObject* rook = new Rook( board [ i ] == 'R' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
                    rook->m_orientation = EulerAngles( board [ i ] == 'R' ? 90.f : -90.f, 0.f, 0.f );
                    SpawnChess( rook );
                }
                break;
            }

            case 'N':
			case 'n':
			{
				if ( chessPiece )
				{
                    if ( chessPiece->m_definition->m_type != ChessPieceType::Knight )
					{
						chessPiece->m_isDestroyed = true;
						ChessObject* knight = new Knight( board [ i ] == 'N' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
                        knight->m_orientation = EulerAngles( board [ i ] == 'N' ? 90.f : -90.f, 0.f, 0.f );
						SpawnChess( knight );
					}
					else
					{
						chessPiece->m_owner = board [ i ] == 'N' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ];
                        chessPiece->m_orientation = EulerAngles( board [ i ] == 'N' ? 90.f : -90.f, 0.f, 0.f );
					}
				}
				else
				{
                    ChessObject* knight = new Knight( board [ i ] == 'N' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
                    knight->m_orientation = EulerAngles( board [ i ] == 'N' ? 90.f : -90.f, 0.f, 0.f );
                    SpawnChess( knight );
				}
				break;
			}

			case 'B':
			case 'b':
			{
				if ( chessPiece )
				{
                    if ( chessPiece->m_definition->m_type != ChessPieceType::Bishop )
					{
						chessPiece->m_isDestroyed = true;
						ChessObject* bishop = new Bishop( board [ i ] == 'B' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
						bishop->m_orientation = EulerAngles( board [ i ] == 'B' ? 90.f : -90.f, 0.f, 0.f );
						SpawnChess( bishop );
					}
					else
					{
                        chessPiece->m_owner = board [ i ] == 'B' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ];
                        chessPiece->m_orientation = EulerAngles( board [ i ] == 'B' ? 90.f : -90.f, 0.f, 0.f );
					}
				}
				else
				{
                    ChessObject* bishop = new Bishop( board [ i ] == 'B' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
                    bishop->m_orientation = EulerAngles( board [ i ] == 'B' ? 90.f : -90.f, 0.f, 0.f );
                    SpawnChess( bishop );
				}
				break;
			}

			case 'Q':
			case 'q':
			{
				if ( chessPiece )
				{
                    if ( chessPiece->m_definition->m_type != ChessPieceType::Queen )
					{
						chessPiece->m_isDestroyed = true;
						ChessObject* queen = new Queen( board [ i ] == 'Q' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
						queen->m_orientation = EulerAngles( board [ i ] == 'Q' ? 90.f : -90.f, 0.f, 0.f );
						SpawnChess( queen );
					}
					else
					{
						chessPiece->m_owner = board [ i ] == 'Q' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ];
                        chessPiece->m_orientation = EulerAngles( board [ i ] == 'Q' ? 90.f : -90.f, 0.f, 0.f );
					}
				}
				else
				{
                    ChessObject* queen = new Queen( board [ i ] == 'Q' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
                    queen->m_orientation = EulerAngles( board [ i ] == 'Q' ? 90.f : -90.f, 0.f, 0.f );
					SpawnChess( queen );
				}
				break;
			}

			case 'K':
			case 'k':
			{
				if ( chessPiece )
				{
                    if ( chessPiece->m_definition->m_type != ChessPieceType::King )
					{
						chessPiece->m_isDestroyed = true;
						ChessObject* king = new King( board [ i ] == 'K' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
						king->m_orientation = EulerAngles( board [ i ] == 'K' ? 90.f : -90.f, 0.f, 0.f );
						SpawnChess( king );
					}
					else
					{
                        chessPiece->m_owner = board [ i ] == 'K' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ];
                        chessPiece->m_orientation = EulerAngles( board [ i ] == 'K' ? 90.f : -90.f, 0.f, 0.f );
					}
				}
				else
				{
                    ChessObject* king = new King( board [ i ] == 'K' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
                    king->m_orientation = EulerAngles( board [ i ] == 'K' ? 90.f : -90.f, 0.f, 0.f );
                    SpawnChess( king );
				}
				break;
			}

			case 'P':
			case 'p':
			{
				if ( chessPiece )
				{
                    if ( chessPiece->m_definition->m_type != ChessPieceType::Pawn )
					{
						chessPiece->m_isDestroyed = true;
						ChessObject* pawn = new Pawn( board [ i ] == 'P' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
						pawn->m_orientation = EulerAngles( board [ i ] == 'P' ? 90.f : -90.f, 0.f, 0.f );
						SpawnChess( pawn );
					}
					else
					{
                        chessPiece->m_owner = board [ i ] == 'P' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ];
                        chessPiece->m_orientation = EulerAngles( board [ i ] == 'P' ? 90.f : -90.f, 0.f, 0.f );
					}
				}
				else
				{
                    ChessObject* pawn = new Pawn( board [ i ] == 'P' ? m_chessPlayers [ 0 ] : m_chessPlayers [ 1 ], Vec3( static_cast< int >( coords.x ) + 0.5f, static_cast< int >( coords.y ) + 0.5f, 0.f ) );
                    pawn->m_orientation = EulerAngles( board [ i ] == 'P' ? 90.f : -90.f, 0.f, 0.f );
					SpawnChess( pawn );
				}
				break;
			}
        }
	}

    PrintGameStateToConsole();
}


//-----------------------------------------------------------------------------------------------
bool Game::IsValidArgumenet( std::string const& argName, std::string const& value )
{
    if ( value.empty() ) 
    {
		g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, "Illegal chess move; must have from= and to= arguments" );
        g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, "  Example: ChessMove from=e2 to=e4" );
        return false;
    }

    if ( value.size() != 2 ) 
    {
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "Illegal \"%s=\" square \"%s\"; must be two-letter [Column][Rank]", argName.c_str(), value.c_str() ) );
        g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, "  Examples: E2, E4; A1 is bottom left and H8 is top-right" );
		return false;
    }

	if ( std::toupper( value [ 0 ] ) < 'A' || std::toupper( value [ 0 ] ) > 'H' )
	{
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "Illegal \"%s=\" square \"%s\"; must be two-letter [Column][Rank]", argName.c_str(), value.c_str() ) );
        g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, "  Examples: E2, E4; A1 is bottom left and H8 is top-right" );
		return false;
	}

	if ( value [ 1 ] < '1' || value [ 1 ] > '8' )
	{
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, Stringf( "Illegal \"%s=\" square \"%s\"; must be two-letter [Column][Rank]", argName.c_str(), value.c_str() ) );
        g_engine->m_devConsole->AddLine( Rgba8::CATPPUCCIN_GREEN, "  Examples: E2, E4; A1 is bottom left and H8 is top-right" );
		return false;
	}

    return true;
}



//-----------------------------------------------------------------------------------------------
IntVec2 Game::GetCoordsFromSquare( std::string const& square )
{
    std::string upperCaseSquare = square;
    upperCaseSquare [ 0 ] = static_cast< char >( toupper( square [ 0 ] ) );
    int squareIndex = m_square [ upperCaseSquare ];
    return IntVec2( squareIndex % 8, squareIndex / 8 );
}


//-----------------------------------------------------------------------------------------------
IntVec2 Game::GetCoordsFromIndex( int index )
{
    return IntVec2( index % 8, index / 8 );
}


//-----------------------------------------------------------------------------------------------
std::string Game::GetSquareFromPos( float x, float y )
{
	IntVec2 coords = IntVec2( static_cast< int >( x ), static_cast< int >( y ) );
    return Stringf( "%c%d", 'A' + coords.x, coords.y + 1 );
}


//-----------------------------------------------------------------------------------------------
std::string Game::GetGameState()
{
    if( m_isMatchComplete )
    {
        return "Match Complete";
    }

    if( m_chessMatch->m_currentPlayer->m_playerIndex == 0 )
    {
        return "First Player's Turn";
    }

    if( m_chessMatch->m_currentPlayer->m_playerIndex == 0 )
    {
        return "Second Player's Turn";
    }

    return "Unknown State";
}
