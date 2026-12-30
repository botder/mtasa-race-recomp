/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPlayerManager.cpp
*  PURPOSE:     Holds all players
*
*****************************************************************************/

#include "StdInc.h"

list < CPlayer* > ::iterator CPlayerManager::IterBegin ( void )
{
    return m_List.begin ();
}


list < CPlayer* > ::iterator CPlayerManager::IterEnd ( void )
{
    return m_List.end ();
}


CPlayer* CPlayerManager::Create ( const NetServerPlayerID& PlayerID )
{
    return new CPlayer ( this, PlayerID );
}


void CPlayerManager::Delete ( CPlayer* pPlayer )
{
    delete pPlayer;
}


unsigned int CPlayerManager::CountJoined ( void )
{
    unsigned int uiCount = 0;

    list < CPlayer* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( (*iter)->IsJoined () )
        {
            uiCount++;
        }
    }

    return uiCount;
}


CPlayer* CPlayerManager::Get ( unsigned char ucID )
{
    list < CPlayer* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( (*iter)->GetID () == ucID )
        {
            return *iter;
        }
    }

    return NULL;
}


CPlayer* CPlayerManager::Get ( const NetServerPlayerID& PlayerID )
{
    list < CPlayer* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( (*iter)->GetSocket () == PlayerID )
        {
            return *iter;
        }
    }

    return NULL;
}


CPlayer* CPlayerManager::Get ( const char* szNick )
{
    list < CPlayer* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        const char* szPlayerNick = (*iter)->GetNick ();
        if ( szPlayerNick && stricmp ( szNick, szPlayerNick ) == 0 )
        {
            return *iter;
        }
    }

    return NULL;
}


unsigned char CPlayerManager::Find ( const char* szNick )
{
    char szNumbers [] = "-1234567890";
    size_t sizeNick = strlen ( szNick );
    if ( strspn ( szNick, szNumbers ) == sizeNick )
    {
        if ( Get ( static_cast < unsigned char > ( atoi ( szNick ) ) ) )
        {
            return atoi ( szNick );
        }
    }

    list < CPlayer* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        const char* szPlayerNick = (*iter)->GetNick ();
        if ( szPlayerNick && IsIn ( szNick, szPlayerNick ) )
        {
            return (*iter)->GetID ();
        }
    }

    return 0xFF;
}


void CPlayerManager::DeleteAll ( void )
{
    m_bCanRemoveFromList = false;

    list < CPlayer* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_bCanRemoveFromList = true;
    m_List.clear ();
}


void CPlayerManager::Broadcast ( const CPacket& Packet, CPlayer* pSkip )
{
    NetServerBitStreamInterface* pBitStream = g_pNetServer->AllocateNetServerBitStream ();
    if ( pBitStream )
    {
        if ( Packet.Write ( *pBitStream ) )
        {
            unsigned char ucPacketID = Packet.GetPacketID ();
            NetServerPacketReliability Reliability = CPlayer::GetReliability ( static_cast < unsigned char > ( Packet.GetFlags () ) );

            list < CPlayer* > ::const_iterator iter = m_List.begin ();
            for ( ; iter != m_List.end (); iter++ )
            {
                if ( *iter != pSkip )
                {
                    g_pNetServer->SendPacket ( ucPacketID, (*iter)->m_PlayerID, pBitStream, false, PACKET_PRIORITY_HIGH, Reliability );
                }
            }
        }

        g_pNetServer->DeallocateNetServerBitStream ( pBitStream );
    }
}


void CPlayerManager::BroadcastOnlyJoined ( const CPacket& Packet, CPlayer* pSkip )
{
    NetServerBitStreamInterface* pBitStream = g_pNetServer->AllocateNetServerBitStream ();
    if ( pBitStream )
    {
        if ( Packet.Write ( *pBitStream ) )
        {
            unsigned char ucPacketID = Packet.GetPacketID ();
            NetServerPacketReliability Reliability = CPlayer::GetReliability ( static_cast < unsigned char > ( Packet.GetFlags () ) );

            list < CPlayer* > ::const_iterator iter = m_List.begin ();
            for ( ; iter != m_List.end (); iter++ )
            {
                if ( *iter != pSkip && (*iter)->IsJoined () )
                {
                    g_pNetServer->SendPacket ( ucPacketID, (*iter)->m_PlayerID, pBitStream, false, PACKET_PRIORITY_HIGH, Reliability );
                }
            }
        }

        g_pNetServer->DeallocateNetServerBitStream ( pBitStream );
    }
}


void CPlayerManager::BroadcastOnlySpawned ( const CPacket& Packet, CPlayer* pSkip )
{
    NetServerBitStreamInterface* pBitStream = g_pNetServer->AllocateNetServerBitStream ();
    if ( pBitStream )
    {
        if ( Packet.Write ( *pBitStream ) )
        {
            unsigned char ucPacketID = Packet.GetPacketID ();
            NetServerPacketReliability Reliability = CPlayer::GetReliability ( static_cast < unsigned char > ( Packet.GetFlags () ) );

            list < CPlayer* > ::const_iterator iter = m_List.begin ();
            for ( ; iter != m_List.end (); iter++ )
            {
                if ( *iter != pSkip && (*iter)->IsSpawned () )
                {
                    g_pNetServer->SendPacket ( ucPacketID, (*iter)->m_PlayerID, pBitStream, false, PACKET_PRIORITY_HIGH, Reliability );
                }
            }
        }

        g_pNetServer->DeallocateNetServerBitStream ( pBitStream );
    }
}


CPlayerManager::~CPlayerManager ( void )
{
    DeleteAll ();
}


bool CPlayerManager::NickExists ( const char* szNick )
{
    return Get ( szNick ) != NULL;
}


CPlayer* CPlayerManager::GetNext ( unsigned char ucCurrentID )
{
    if ( m_List.size () > 0 )
    {
        if ( m_List.size () == 1 )
        {
            return *m_List.begin ();
        }

        CPlayer* pPlayer = NULL;
        short sID = -1;

        list < CPlayer* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            unsigned char ucID = (*iter)->GetID ();
            if ( ucID > ucCurrentID && ( sID == -1 || ucID < sID ) )
            {
                pPlayer = *iter;
                sID = ucID;
            }
        }

        if ( !pPlayer )
        {
            sID = 256;
            iter = m_List.begin ();
            for ( ; iter != m_List.end (); iter++ )
            {
                if ( (*iter)->GetID () < sID )
                {
                    pPlayer = *iter;
                    sID = pPlayer->GetID ();
                }
            }
        }

        return pPlayer;
    }

    return NULL;
}


void CPlayerManager::RemoveFromList ( CPlayer* pPlayer )
{
    if ( m_bCanRemoveFromList )
    {
        m_List.remove ( pPlayer );
    }
}


unsigned char CPlayerManager::GenerateID ( void )
{
    for ( int i = 0; i < 255; i++ )
    {
        if ( !Get ( static_cast < unsigned char > ( i ) ) )
        {
            return i;
        }
    }

    return 0xFF;
}


CPlayerManager::CPlayerManager ( void )
{
    m_bCanRemoveFromList = true;
}


CPlayer* CPlayerManager::AddToList ( CPlayer* pPlayer )
{
    m_List.push_back ( pPlayer );
    return pPlayer;
}
