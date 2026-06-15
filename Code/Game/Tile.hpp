#pragma once


//-----------------------------------------------------------------------------------------------
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/IntVec2.hpp"


//-----------------------------------------------------------------------------------------------
class Tile
{
public:
    Tile()  = default;
    ~Tile() = default;
    explicit Tile( IntVec2 const& tileCoords );

    IntVec2 m_tileCoords = IntVec2( -1, -1 );
    AABB3   m_bounds;
};
