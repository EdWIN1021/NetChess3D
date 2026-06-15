#pragma once


//-----------------------------------------------------------------------------------------------
#include "Game/ChessPiece.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Core/XmlUtils.hpp"
#include "Engine/Core/Vertex.hpp"


//-----------------------------------------------------------------------------------------------
#include <vector>
#include <string>


//-----------------------------------------------------------------------------------------------
class VertexBuffer;
class IndexBuffer;


//-----------------------------------------------------------------------------------------------
class ChessPieceDefinition
{
public:
    ChessPieceDefinition();
    ~ChessPieceDefinition();

    void                                        LoadFromXmlElement( XmlElement const& element );
    ChessPieceType                              GetChessTypeFromName( std::string const& name );
    void                                        CreateVertexBuffers();
    void                                        CreateIndexBuffers();
    void                                        AddVertsForChessPiece();
    static void                                 InitializeDefinitions();
    static void                                 ClearDefinitions();
    static ChessPieceDefinition const*          GetDefinitionByType( ChessPieceType type );
    static std::vector< ChessPieceDefinition* > s_definitions;

    std::string                 m_name;
    ChessPieceType              m_type  = ChessPieceType::None;
    int                         m_count = 0;
    char                        m_symbol;

	std::vector< Vertex >       m_verts;
	std::vector< unsigned int > m_indices;

    VertexBuffer*               m_team1VertexBuffer = nullptr;
    IndexBuffer*                m_team1IndexBuffer  = nullptr;

    VertexBuffer*               m_team2VertexBuffer = nullptr;
    IndexBuffer*                m_team2IndexBuffer  = nullptr;
};
