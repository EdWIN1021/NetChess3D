#pragma once


//-----------------------------------------------------------------------------------------------
#include "Game/Tile.hpp"
#include "Game/ChessObject.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Core/Vertex.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"


//-----------------------------------------------------------------------------------------------
#include <vector>


//-----------------------------------------------------------------------------------------------
class Game;

//-----------------------------------------------------------------------------------------------
class ChessBoard : public ChessObject
{
public:
    ChessBoard( Game* game );
    ~ChessBoard() override;

    void Update( float deltaSeconds ) override;
    void Render() const override;

private:
    void CreateTiles();

    Game*                       m_game         = nullptr;
    VertexBuffer*               m_vertexBuffer = nullptr;
    IndexBuffer*                m_indexBuffer  = nullptr;

    std::vector< Vertex >       m_verts;
    std::vector< unsigned int > m_indices;

    std::vector< Tile >         m_tiles;
};
