/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket67.cpp
*  PURPOSE:     Packet 67, answers of a client to the anti-cheat checks
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket67.h"

bool CPacket67::Read ( NetServerBitStreamInterface& BitStream )
{
    if ( BitStream.GetNumberOfBytesUsed () == 0 )
        return false;
    m_List.clear ();
    SPacket67Item Info;
    while ( BitStream.GetNumberOfUnreadBits () >= 33 )
    {
        BitStream.Read ( Info.ulValue );
        BitStream.Read ( Info.bUnreadable );
        m_List.push_back ( Info );
    }
    return true;
}
