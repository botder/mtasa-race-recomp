/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CVehicleChangePacket.cpp
*  PURPOSE:     Packet 37
*
*****************************************************************************/

#include "StdInc.h"
#include "CVehicleChangePacket.h"

CVehicleChangePacket::CVehicleChangePacket ( void )
{
    m_ucPlayerID = 0;
    m_usModel = 0;
    m_ulColor = 0;
}


bool CVehicleChangePacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_usModel != 0 )
    {
        BitStream.Write ( m_ucPlayerID );
        BitStream.Write ( static_cast < unsigned char > ( m_usModel - 400 ) );
        BitStream.Write ( m_ulColor );
    }
    return true;
}


unsigned long CVehicleChangePacket::GetPacketID ( void ) const
{
    return 37;
}


unsigned long CVehicleChangePacket::GetFlags ( void ) const
{
    return 1;
}


CVehicleChangePacket::CVehicleChangePacket ( unsigned char ucPlayerID, unsigned short usModel, unsigned long ulColor )
{
    m_ucPlayerID = ucPlayerID;
    m_usModel = usModel;
    m_ulColor = ulColor;
}
