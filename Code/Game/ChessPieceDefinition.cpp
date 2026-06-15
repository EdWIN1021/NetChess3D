#include "Game/ChessPieceDefinition.hpp"
#include "Game/King.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Core/Engine.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/VertexUtils.hpp"
#include "Engine/Renderer/VertexBuffer.hpp"
#include "Engine/Renderer/IndexBuffer.hpp"
#include "Engine/Math/AABB3.hpp"


//-----------------------------------------------------------------------------------------------
std::vector< ChessPieceDefinition* > ChessPieceDefinition::s_definitions;


//-----------------------------------------------------------------------------------------------
ChessPieceDefinition::ChessPieceDefinition()
{
}

//-----------------------------------------------------------------------------------------------
ChessPieceDefinition::~ChessPieceDefinition()
{
    delete m_team1VertexBuffer;
    m_team1VertexBuffer = nullptr;

	delete m_team1IndexBuffer;
	m_team1IndexBuffer = nullptr;

	delete m_team2VertexBuffer;
    m_team2VertexBuffer = nullptr;

	delete m_team2IndexBuffer;
    m_team2IndexBuffer = nullptr;
}


//-----------------------------------------------------------------------------------------------
void ChessPieceDefinition::LoadFromXmlElement( XmlElement const& element )
{
    m_name   = ParseXmlAttribute( element, "name", m_name );
    m_type   = GetChessTypeFromName( ParseXmlAttribute( element, "name", "UNKNOW TYPE" ) );
    m_count  = ParseXmlAttribute( element, "count", m_count );
    m_symbol = ParseXmlAttribute( element, "symbol", m_symbol );
}


//-----------------------------------------------------------------------------------------------
ChessPieceType ChessPieceDefinition::GetChessTypeFromName( std::string const& name )
{
    if( name == "King" )   { return ChessPieceType::King;   }
    if( name == "Queen" )  { return ChessPieceType::Queen;  }
    if( name == "Rook" )   { return ChessPieceType::Rook;   }
    if( name == "Bishop" ) { return ChessPieceType::Bishop; }
    if( name == "Knight" ) { return ChessPieceType::Knight; }
    if( name == "Pawn" )   { return ChessPieceType::Pawn;   }

    return ChessPieceType::None;
}


//-----------------------------------------------------------------------------------------------
void ChessPieceDefinition::CreateVertexBuffers()
{
    unsigned int vertexBufferStride = sizeof( Vertex );
    unsigned int vertexBufferSize   = static_cast< unsigned int >( m_verts.size() ) * vertexBufferStride;

    m_team1VertexBuffer = g_engine->m_render->CreateVertexBuffer( vertexBufferSize, vertexBufferStride );
    g_engine->m_render->CopyCPUToGPU( m_verts.data(), static_cast< unsigned int >( m_verts.size() ) * sizeof( Vertex ), m_team1VertexBuffer );

    m_team2VertexBuffer = g_engine->m_render->CreateVertexBuffer( vertexBufferSize, vertexBufferStride );
    g_engine->m_render->CopyCPUToGPU( m_verts.data(), static_cast< unsigned int >( m_verts.size() ) * sizeof( Vertex ), m_team2VertexBuffer );
}


//-----------------------------------------------------------------------------------------------
void ChessPieceDefinition::CreateIndexBuffers()
{
    unsigned int indexBufferStride = sizeof( unsigned int );
    unsigned int indexBufferSize   = static_cast< unsigned int >( m_indices.size() ) * indexBufferStride;

    m_team1IndexBuffer = g_engine->m_render->CreateIndexBuffer( indexBufferSize, indexBufferStride );
    g_engine->m_render->CopyCPUToGPU( m_indices.data(), static_cast< unsigned int >( m_indices.size() ) * sizeof( unsigned int ), m_team1IndexBuffer );

    m_team2IndexBuffer = g_engine->m_render->CreateIndexBuffer( indexBufferSize, indexBufferStride );
    g_engine->m_render->CopyCPUToGPU( m_indices.data(), static_cast< unsigned int >( m_indices.size() ) * sizeof( unsigned int ), m_team2IndexBuffer );
}


//-----------------------------------------------------------------------------------------------
void ChessPieceDefinition::AddVertsForChessPiece()
{
    switch( m_type )
    {
        case ChessPieceType::King:
            {
			AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.f, 0.2f ), 0.4f,   32.f );
			AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.2f, 1.1f ), 0.25f, 32.f );
			AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 1.1f, 1.25f ), 0.3f, 32.f );

            EulerAngles orientation( 0.f, 0.f, 0.f );
            Mat44 transform = orientation.GetAsMatrix_IFwd_JLeft_KUp();
            for ( int i = 0; i < 2; ++ i ) 
            {
                AddVertsForOBB3D( m_verts, m_indices, OBB3( Vec3( 0.f, 0.f, 1.25f ), transform.GetIBasis3D(), transform.GetJBasis3D(), transform.GetKBasis3D(), Vec3( 0.2f, 0.05f, 0.1f ) ) );
                transform.AppendZRotation( 90.f );
            }
            break;
            }
        case ChessPieceType::Queen:
            {
			AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.f, 0.2f ),  0.4f, 32.f );
			AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.2f, 1.1f ), 0.2f, 32.f );
			AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 1.1f, 1.2f ), 0.25f, 32.f );

			EulerAngles orientation( 0.f, 0.f, 0.f );
			Mat44 transform = orientation.GetAsMatrix_IFwd_JLeft_KUp();
			for ( int i = 0; i < 4; ++ i )
			{
				AddVertsForOBB3D( m_verts, m_indices, OBB3( Vec3( 0.f, 0.f, 1.25f ), transform.GetIBasis3D(), transform.GetJBasis3D(), transform.GetKBasis3D(), Vec3( 0.2f, 0.03f, 0.05f ) ) );
				transform.AppendZRotation( 45.f );
			}
			break;
            }
        case ChessPieceType::Rook:
            {
                AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.f, 0.2f ), 0.4f, 32.f );
				EulerAngles orientation( 0.f, 0.f, 0.f );
				Mat44 transform = orientation.GetAsMatrix_IFwd_JLeft_KUp();
                AddVertsForOBB3D( m_verts, m_indices, OBB3( Vec3( 0.f, 0.f, 0.50f ), transform.GetIBasis3D(), transform.GetJBasis3D(),   transform.GetKBasis3D(), Vec3( 0.23f, 0.23f, 0.4f ) ) );
                AddVertsForOBB3D( m_verts, m_indices, OBB3( Vec3( 0.f, 0.f, 0.95f ), transform.GetIBasis3D(), transform.GetJBasis3D(), transform.GetKBasis3D(), Vec3( 0.27f, 0.27f, 0.05f ) ) );
                AddVertsForOBB3D( m_verts, m_indices, OBB3( Vec3( 0.f, 0.f, 1.05f ), transform.GetIBasis3D(), transform.GetJBasis3D(), transform.GetKBasis3D(), Vec3( 0.2f, 0.2f,    0.05f ) ) );

                break;
            }
        case ChessPieceType::Bishop:
            {
                AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.f, 0.2f ), 0.4f, 32.f );
                AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.2f, 0.8f ), 0.2f, 32.f );
                AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.8f, 1.0f ), 0.3f, 32.f );
                AddVertsForUVSphereZ3D( m_verts, m_indices, Vec3( 0.f, 0.f, 1.15f ), 0.2f, 32.f, 16.f );
                AddVertsForUVSphereZ3D( m_verts, m_indices, Vec3( 0.f, 0.f, 1.37f ), 0.05f, 32.f, 16.f );
                break;
            }
        case ChessPieceType::Knight:
            {
                AddVertsForCylinder3D( m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.f, 0.2f ), 0.4f, 32.f );
				EulerAngles orientation( 0.f, 0.f, 0.f );
				Mat44 transform = orientation.GetAsMatrix_IFwd_JLeft_KUp();
                AddVertsForOBB3D( m_verts, m_indices, OBB3( Vec3( 0.f, 0.f, 0.5f ), transform.GetIBasis3D(), transform.GetJBasis3D(), transform.GetKBasis3D(),   Vec3( 0.25f, 0.2f, 0.5f ) ) );
                transform.AppendYRotation( 25.f );
                AddVertsForOBB3D( m_verts, m_indices, OBB3( Vec3( 0.f, 0.f, 1.1f ), transform.GetIBasis3D(), transform.GetJBasis3D(), transform.GetKBasis3D(),   Vec3( 0.1f, 0.08f, 0.15f ) ) );
                AddVertsForOBB3D( m_verts, m_indices, OBB3( Vec3( 0.15f, 0.f, 1.1f ), transform.GetIBasis3D(), transform.GetJBasis3D(), transform.GetKBasis3D(), Vec3( 0.1f, 0.05f, 0.05f ) ) );
                break;
            }
        case ChessPieceType::Pawn:
            { 
                AddVertsForCylinder3D(  m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.0f,  0.2f ),  0.4f, 32.f );
                AddVertsForCylinder3D(  m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.2f,  0.6f ),  0.2f, 32.f );
                AddVertsForCylinder3D(  m_verts, m_indices, Vec2( 0.f, 0.f ), FloatRange( 0.6f,  0.8f ),  0.3f, 32.f );
                AddVertsForUVSphereZ3D( m_verts, m_indices, Vec3( 0.f, 0.f, 0.95f ), 0.2f, 32.f, 16.f );
                break;
            }
        default:
            ERROR_AND_DIE( Stringf( "ChessPieceType is not Found" ) )
    }
}


//-----------------------------------------------------------------------------------------------
void ChessPieceDefinition::InitializeDefinitions()
{
    std::string filePath = "Data/Definitions/ChessPieceDefinitions.xml";

    XmlDocument chessPieceDefsXml;
    XmlResult   result = chessPieceDefsXml.LoadFile( filePath.c_str() );
    GUARANTEE_OR_DIE( result == XML_SUCCESS, Stringf( "Failed to load chessPiece defs file: %s", filePath.c_str() ) )

    XmlElement* rootElement = chessPieceDefsXml.RootElement();
    GUARANTEE_OR_DIE( rootElement, Stringf( "Root Element is not found!" ) )

    XmlElement* chessPieceDefElement = rootElement->FirstChildElement();
    while( chessPieceDefElement )
    {
        std::string chessPieceDefElementName = chessPieceDefElement->Name();
        GUARANTEE_OR_DIE( chessPieceDefElementName == "ChessPieceDefinition", Stringf( "ChessPieceDefinition is not Found" ) )

        ChessPieceDefinition* chessPieceDef = new ChessPieceDefinition();
        chessPieceDef->LoadFromXmlElement( *chessPieceDefElement );
        chessPieceDef->AddVertsForChessPiece();
        chessPieceDef->CreateVertexBuffers();
        chessPieceDef->CreateIndexBuffers();

        s_definitions.push_back( chessPieceDef );
        chessPieceDefElement = chessPieceDefElement->NextSiblingElement();
    }
}


//-----------------------------------------------------------------------------------------------
void ChessPieceDefinition::ClearDefinitions()
{
    for( int chessPieceDefIndex = 0; chessPieceDefIndex < static_cast< int >( s_definitions.size() ); ++chessPieceDefIndex )
    {
        ChessPieceDefinition* chessPieceDef = s_definitions [ chessPieceDefIndex ];
        if( chessPieceDef )
        {
            delete chessPieceDef;
            chessPieceDef = nullptr;
        }
    }
    s_definitions.clear();
}


//-----------------------------------------------------------------------------------------------
ChessPieceDefinition const* ChessPieceDefinition::GetDefinitionByType( ChessPieceType type )
{
    for( int chessPieceDefIndex = 0; chessPieceDefIndex < static_cast< int >( s_definitions.size() ); ++chessPieceDefIndex )
    {
        ChessPieceDefinition* chessPieceDef = s_definitions [ chessPieceDefIndex ];
        if( chessPieceDef->m_type == type )
        {
            return chessPieceDef;
        }
    }
    return nullptr;
}