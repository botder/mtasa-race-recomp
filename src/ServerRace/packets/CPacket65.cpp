/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket65.cpp
*  PURPOSE:     Packet 65, anti-cheat checks for a client
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket65.h"

bool CPacket65::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_Items.size () > 0 )
    {
        unsigned char ucType;
        vector < SPacket65Item > ::const_iterator iter = m_Items.begin ();
        for ( ; iter != m_Items.end (); iter++ )
        {
            unsigned long ulType = iter->pCheck->GetType ();
            switch ( ulType )
            {
                case CHECK_MEMORY:          ucType = 7; break;
                case CHECK_PLAYER_13:
                case CHECK_PLAYER_56:       ucType = 42; break;
                case CHECK_VEHICLE_55:
                case CHECK_VEHICLE_79:      ucType = 73; break;
                case CHECK_POINTER:         ucType = 147; break;
                default:
                    return false;
            }
            BitStream.Write ( ucType );

            if ( iter->pCheck->GetValueType () == CAntiCheatCheck::VALUE_CHECKSUM )
            {
                BitStream.Write ( true );
                BitStream.Write ( iter->pCheck->GetChecksumLength () );
                unsigned short usBlocks = iter->pCheck->GetChecksumBlocks ();
                if ( usBlocks > 1 )
                {
                    BitStream.Write ( true );
                    BitStream.Write ( usBlocks );
                    BitStream.Write ( iter->pCheck->GetChecksumGap () );
                }
                else
                {
                    BitStream.Write ( false );
                }
            }
            else
            {
                BitStream.Write ( false );
            }

            // This compares the type of the definition instead of the one that was written, so the ID is never sent
            switch ( ulType )
            {
                case 42:
                case 73:
                    BitStream.Write ( iter->ucID );
                    break;
                case CHECK_POINTER:
                    BitStream.Write ( iter->pCheck->GetOffset () );
                    break;
            }

            BitStream.Write ( iter->pCheck->GetAddress () );
        }
        return true;
    }
    return false;
}


void CPacket65::Add ( CAntiCheatCheck* pCheck, unsigned char ucID )
{
    SPacket65Item Item;
    Item.pCheck = pCheck;
    Item.ucID = ucID;
    m_Items.push_back ( Item );
}
