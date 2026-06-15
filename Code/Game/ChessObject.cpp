#include "Game/ChessObject.hpp"


//-----------------------------------------------------------------------------------------------
#include "Engine/Math/Mat44.hpp"
#include "Engine/Core/Engine.hpp"


//-----------------------------------------------------------------------------------------------
ChessObject::ChessObject( ChessPlayer* owner, Vec3 const& position )
    : m_owner( owner )
    , m_position( position )
{
}


//-----------------------------------------------------------------------------------------------
ChessObject::~ChessObject()
{
}


//-----------------------------------------------------------------------------------------------
Mat44 ChessObject::GetModelToWorldTransform() const
{
    Mat44 modelToWorldTransform;

    Mat44 rotation = m_orientation.GetAsMatrix_IFwd_JLeft_KUp();
    rotation.Orthonormalize_XFwd_YLeft_ZUp();

    modelToWorldTransform.AppendTranslation3D( m_position );
    modelToWorldTransform.Append( rotation );
    return modelToWorldTransform;
}
