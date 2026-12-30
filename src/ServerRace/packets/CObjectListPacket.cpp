/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CObjectListPacket.cpp
*  PURPOSE:     Packet 32
*
*****************************************************************************/

#include "StdInc.h"
#include "CObjectListPacket.h"

bool CObjectListPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    list < CObject* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        BitStream.Write ( (*iter)->GetModel () );
        CVector vecTemp = (*iter)->GetPosition ();
        BitStream.Write ( vecTemp.fX );
        BitStream.Write ( vecTemp.fY );
        BitStream.Write ( vecTemp.fZ );
        vecTemp = (*iter)->GetRotation ();
        BitStream.Write ( vecTemp.fX );
        BitStream.Write ( vecTemp.fY );
        BitStream.Write ( vecTemp.fZ );
    }
    return true;
}
