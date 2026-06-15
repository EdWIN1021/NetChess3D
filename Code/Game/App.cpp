#include "Game/App.hpp"
#include "Game/Game.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/Clock.hpp"
#include "Engine/Input/InputSystem.hpp"
#include "Engine/Renderer/Renderer.hpp"
#include "Engine/Renderer/DebugRenderSystem.hpp"

#include "Engine/Math/AABB2.hpp"


//-----------------------------------------------------------------------------------------------
App* g_app = nullptr;


//-----------------------------------------------------------------------------------------------
App::App()
{
    EngineConfig config;
    config.m_windowConfig.m_clientAspect = 2.f;
    config.m_windowConfig.m_windowTitle  = "NetChess3D";

    Clock::CreateSystemClock();

    g_engine = new Engine( config );
    g_engine->Startup();

    g_engine->m_render->CreateOrGetTextureFromFile( "Data/Fonts/SquirrelFixedFont.png" );
    g_engine->m_render->CreateOrGetBitmapFont( "Data/Fonts/SquirrelFixedFont", "SquirrelFixedFont" );

    DebugRenderConfig debugRenderConfig;
    DebugRenderSystemStartup( debugRenderConfig );

    m_game = new Game();

    SubscribeEventCallbackFunction( "Quit", Event_Quit );
    SubscribeEventCallbackFunction( "TimeScale", Event_SetTimeScale );
}


//-----------------------------------------------------------------------------------------------
App::~App()
{
    delete m_game;
    m_game = nullptr;

    delete g_engine;
    g_engine = nullptr;

    DebugRenderSystemShutdown();
    Clock::DestroySystemClock();
}


//-----------------------------------------------------------------------------------------------
void App::RunMainLoop()
{
    while( !IsQuitting() )
    {
        RunFrame();
    }
}


//-----------------------------------------------------------------------------------------------
void App::RunFrame()
{
    Clock::GetSystemClock().TickSystemClock();

    g_engine->BeginFrame();
    DebugRenderBeginFrame();
    m_game->BeginFrame();

    Update();
    Render();

    m_game->EndFrame();
    DebugRenderEndFrame();
    g_engine->EndFrame();
}


//-----------------------------------------------------------------------------------------------
void App::Update()
{
    if( m_game->m_currentGameMode != m_game->m_nextGameMode )
    {
        m_game->m_currentGameMode = m_game->m_nextGameMode;

        if( m_game->m_currentGameMode == GAME_MODE_ATTRACT )
        {
            ResetGame();
        }
    }

    UpdateFromKeyboard();

    bool lostFocus = !g_engine->m_window->HasFocus();
    if( lostFocus || g_engine->m_devConsole->IsOpen() )
    {
        g_engine->m_input->SetCursorMode( CursorMode::POINTER );
    }
    else
    {
        g_engine->m_input->SetCursorMode( CursorMode::FPS );
    }

    if( m_game )
    {
        m_game->Update();
    }
}


//-----------------------------------------------------------------------------------------------
void App::Render() const
{
    if( m_game )
    {
        m_game->Render();
    }

    if( g_engine->m_devConsole->GetMode() == OPEN_FULL )
    {
        AABB2 devConsoleBound = AABB2( Vec2( 0.f, 0.f ), Vec2( 1600.f, 800.f ) );
        g_engine->m_devConsole->Render( devConsoleBound );
    }
}


//-----------------------------------------------------------------------------------------------
void App::UpdateFromKeyboard()
{
    if( g_engine->m_input->WasKeyJustPressed( KEYCODE_TILDE ) )
    {
        g_engine->m_devConsole->ToggleOpen( OPEN_FULL );
        g_engine->m_input->SetCursorMode( CursorMode::POINTER );
    }

    if( g_engine->m_input->WasKeyJustPressed( 'O' ) )
    {
        m_game->m_clock->StepSingleFrame();
    }

    if( g_engine->m_input->WasKeyJustPressed( 'P' ) )
    {
        m_game->m_clock->TogglePause();
    }

    if( g_engine->m_input->IsKeyDown( 'T' ) )
    {
        m_game->m_clock->SetTimeScale( 0.1 );
    }

    if( g_engine->m_input->WasKeyJustReleased( 'T' ) )
    {
        m_game->m_clock->SetTimeScale( 1 );
    }

    if( g_engine->m_input->WasKeyJustPressed( KEYCODE_F8 ) )
    {
        ResetGame();
    }
}


//-----------------------------------------------------------------------------------------------
void App::SetIsQuitting()
{
    m_isQuitting = true;
}


//-----------------------------------------------------------------------------------------------
bool App::IsQuitting() const
{
    return m_isQuitting;
}


//-----------------------------------------------------------------------------------------------
void App::ResetGame()
{
    delete m_game;
    m_game = nullptr;
    m_game = new Game();
}


//-----------------------------------------------------------------------------------------------
bool App::Event_Quit( [[maybe_unused]] EventArgs& args )
{
    g_app->SetIsQuitting();
    return true;
}


//-----------------------------------------------------------------------------------------------
bool App::Event_SetTimeScale( EventArgs& args )
{
    if( !g_engine->m_devConsole || !g_engine->m_devConsole->IsOpen() )
    {
        return false;
    }

    float scale = args.GetValue( "Scale", -1.f );

    if( scale < 0.f )
    {
        g_engine->m_devConsole->AddLine( DevConsole::ERROR_COLOR, "[Error] Set the time scale by typing: TimeScale Scale=0.1" );

        return false;
    }

    g_app->m_game->m_clock->SetTimeScale( scale );
    return true;
}
