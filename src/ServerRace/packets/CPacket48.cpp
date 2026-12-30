/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket48.cpp
*  PURPOSE:     Packet 48
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket48.h"

bool CPacket48::Read ( NetServerBitStreamInterface& BitStream )
{
    memset ( m_sz, 0, 129 );
    unsigned int iLength = BitStream.GetNumberOfBytesUsed ();
    if ( iLength >= 1 && iLength <= 128 ) { BitStream.Read ( m_sz, iLength ); RemoveUnprintable ( m_sz ); return true; }
    return false;
}
