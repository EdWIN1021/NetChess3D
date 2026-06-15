#include "Game/ChessBoard.hpp"
#include <d3d11.h>

//-----------------------------------------------------------------------------------------------
#include "Engine/Math/AABB3.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"


//-----------------------------------------------------------------------------------------------
ChessBoard::ChessBoard( Game* game )
    : m_game( game )
{
    CreateTiles();
}


//-----------------------------------------------------------------------------------------------
ChessBoard::~ChessBoard()
{
    delete m_vertexBuffer;
    m_vertexBuffer = nullptr;

    delete m_indexBuffer;
    m_indexBuffer = nullptr;
}


//-----------------------------------------------------------------------------------------------
void ChessBoard::Update( [[maybe_unused]] float deltaSeconds )
{
}


//-----------------------------------------------------------------------------------------------
void ChessBoard::Render() const
{
    Texture* texture       = g_engine->m_render->CreateOrGetTextureFromFile( "Data/Images/Textures/237{A011}.jpg" );
    Texture* normalTexture = g_engine->m_render->CreateOrGetTextureFromFile( "Data/Images/Textures/237_norm{A011}.jpg" );

    g_engine->m_render->BindTexture( texture );
    g_engine->m_render->BindTexture( normalTexture, TEXTURE_SLOT_NORMAL );
    g_engine->m_render->DrawIndexedVertexBuffer( m_vertexBuffer, m_indexBuffer, static_cast< unsigned int >( m_indices.size() ) );
    g_engine->m_render->BindTexture( nullptr );
    g_engine->m_render->BindTexture( nullptr, TEXTURE_SLOT_NORMAL );
}


//-----------------------------------------------------------------------------------------------
void ChessBoard::CreateTiles()
{
    float margin = 1.0f / 3.0f;


    for( int y = 0; y < 8; ++y )
    {
        for( int x = 0; x < 8; ++x )
        {
            Tile tile     = Tile( IntVec2( x, y ) );
            tile.m_bounds = AABB3( static_cast< float >( x ), static_cast< float >( y ), -margin, static_cast< float >( x ) + 1.0f, static_cast< float >( y ) + 1, 0.f );
            m_tiles.push_back( tile );
        }
    }

    for( int y = 0; y < 8; ++y )
    {
        for( int x = 0; x < 8; ++x )
        {
            int  tileIndex = y * 8 + x;
            Tile tile      = m_tiles [ tileIndex ];
            AddVertsForAABB3D( m_verts, m_indices, tile.m_bounds, ( ( x + y ) % 2 ) == 0 ? Rgba8::BLACK : Rgba8::WHITE );
        }
    }

    AddVertsForAABB3D( m_verts, m_indices, AABB3( -margin, -margin, -0.6f, 8.f + margin, 8.f + margin, -0.1f ), Rgba8( 110, 115, 141 ) );

    unsigned int vertexBufferStride = sizeof( Vertex );
    unsigned int vertexBufferSize   = static_cast< unsigned int >( m_verts.size() ) * vertexBufferStride;
    m_vertexBuffer                  = g_engine->m_render->CreateVertexBuffer( vertexBufferSize, vertexBufferStride );
    g_engine->m_render->CopyCPUToGPU( m_verts.data(), static_cast< unsigned int >( m_verts.size() ) * sizeof( Vertex ), m_vertexBuffer );

    unsigned int indexBufferStride = sizeof( unsigned int );
    unsigned int indexBufferSize   = static_cast< unsigned int >( m_indices.size() ) * indexBufferStride;

    m_indexBuffer = g_engine->m_render->CreateIndexBuffer( indexBufferSize, indexBufferStride );
    g_engine->m_render->CopyCPUToGPU( m_indices.data(), static_cast< unsigned int >( m_indices.size() ) * sizeof( unsigned int ), m_indexBuffer );
}
