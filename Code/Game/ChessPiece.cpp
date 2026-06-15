#include "Game/ChessPiece.hpp"
#include "Game/ChessPieceDefinition.hpp"

//-----------------------------------------------------------------------------------------------
#include "ChessPlayer.hpp"
#include "Engine/Core/Engine.hpp"


//-----------------------------------------------------------------------------------------------
ChessPiece::ChessPiece( ChessPlayer* owner, Vec3 const& position )
    : ChessObject( owner, position )
{
    m_endPos = m_position;
}


//-----------------------------------------------------------------------------------------------
ChessPiece::~ChessPiece()
{
}


//-----------------------------------------------------------------------------------------------
void ChessPiece::Update( [[maybe_unused]] float deltaSeconds )
{
}


//-----------------------------------------------------------------------------------------------
void ChessPiece::Render() const
{
    Mat44 modelToWorldTransform = GetModelToWorldTransform();

    // Texture* testUVTexture = g_engine->m_render->GetLoadedTextureByName( "TestUV" );
    // g_engine->m_render->BindTexture( testUVTexture );

    if( m_owner->m_playerIndex == 0 )
    {
        Texture* texture       = g_engine->m_render->CreateOrGetTextureFromFile( "Data/Images/Textures/240{A011}.jpg" );
        Texture* normalTexture = g_engine->m_render->CreateOrGetTextureFromFile( "Data/Images/Textures/240_norm{A011}.jpg" );

        g_engine->m_render->BindTexture( texture );
        g_engine->m_render->BindTexture( normalTexture, TEXTURE_SLOT_NORMAL );
        g_engine->m_render->SetModelConstants( modelToWorldTransform );
        g_engine->m_render->DrawIndexedVertexBuffer( m_definition->m_team1VertexBuffer, m_definition->m_team1IndexBuffer, static_cast< unsigned int >( m_definition->m_indices.size() ) );
        g_engine->m_render->BindTexture( nullptr );
        g_engine->m_render->BindTexture( nullptr, TEXTURE_SLOT_NORMAL );
    }

    if( m_owner->m_playerIndex == 1 )
    {
        Texture* texture       = g_engine->m_render->CreateOrGetTextureFromFile( "Data/Images/Textures/220{A011}.jpg" );
        Texture* normalTexture = g_engine->m_render->CreateOrGetTextureFromFile( "Data/Images/Textures/220_norm{A011}.jpg" );
        g_engine->m_render->BindTexture( texture );
        g_engine->m_render->BindTexture( normalTexture, TEXTURE_SLOT_NORMAL );
        g_engine->m_render->SetModelConstants( modelToWorldTransform );
        g_engine->m_render->DrawIndexedVertexBuffer( m_definition->m_team2VertexBuffer, m_definition->m_team2IndexBuffer, static_cast< unsigned int >( m_definition->m_indices.size() ) );
        g_engine->m_render->BindTexture( nullptr );
        g_engine->m_render->BindTexture( nullptr, TEXTURE_SLOT_NORMAL );
    }
}

void ChessPiece::GetValidMovesByDirection( [[maybe_unused]] std::vector< Move >& outMoves, [[maybe_unused]] IntVec2 const& start, [[maybe_unused]] IntVec2 const& direcrtion, [[maybe_unused]] int steps )
{

}
