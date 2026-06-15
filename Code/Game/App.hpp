#pragma once


//-----------------------------------------------------------------------------------------------
#include "Engine/Core/EventSystem.hpp"


//-----------------------------------------------------------------------------------------------
class Game;
class Camera;
class App;
class NamedStrings;

extern App* g_app;


//-----------------------------------------------------------------------------------------------
class App
{
public:
    App();
    ~App();

    void        RunMainLoop();
    void        RunFrame();
    void        ResetGame();
    void        Update();
    void        UpdateFromKeyboard();
    void        Render() const;
    void        SetIsQuitting();
    bool        IsQuitting() const;
    static bool Event_Quit( EventArgs& args );
    static bool Event_SetTimeScale( EventArgs& args );


    bool  m_isDebugMode = false;
    bool  m_isQuitting  = false;
    Game* m_game;
};
