/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CRaceList.cpp
*  PURPOSE:     Names of the maps that the server has
*
*****************************************************************************/

#include "StdInc.h"

void CRaceList::DeleteAll ( void )
{
    list < char* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter )
        {
            delete [] *iter;
        }
    }

    m_List.clear ();
}


void CRaceList::Add ( const char* szName )
{
    char* szCopy = new char [ strlen ( szName ) + 1 ];
    strcpy ( szCopy, szName );
    m_List.push_back ( szCopy );
}


bool CRaceList::ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream )
{
    if ( ucPacketID == PACKET_ID_RACE_LIST )
    {
        // Not the first part of the list?
        unsigned char ucAppend = 0;
        bitStream.Read ( ucAppend );
        if ( ucAppend == 0 )
        {
            DeleteAll ();
        }

        char szName [ 256 ];
        int iBytesRead = 1;
        while ( iBytesRead < bitStream.GetNumberOfBytesUsed () )
        {
            unsigned char ucLength = 0;
            bitStream.Read ( ucLength );
            bitStream.Read ( szName, ucLength );
            szName [ ucLength ] = 0;

            StripUnprintable ( szName, '_' );
            Add ( szName );

            iBytesRead += ucLength + 1;
        }

        return true;
    }

    return false;
}
