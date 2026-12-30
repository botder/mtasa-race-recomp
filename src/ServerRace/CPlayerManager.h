/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPlayerManager.h
*  PURPOSE:     Holds all players
*
*****************************************************************************/

#ifndef __CPLAYERMANAGER_H
#define __CPLAYERMANAGER_H

#include "CPlayer.h"
#include "packets/CPacket.h"

#include <list>

class CPlayerManager
{
    friend class CPlayer;

public:
                                        CPlayerManager              ( void );
                                        ~CPlayerManager             ( void );

    CPlayer*                            Create                      ( const NetServerPlayerID& PlayerID );
    void                                Delete                      ( CPlayer* pPlayer );
    void                                DeleteAll                   ( void );

    list < CPlayer* > ::iterator        IterBegin                   ( void );
    list < CPlayer* > ::iterator        IterEnd                     ( void );

    unsigned int                        Count                       ( void )                                        { return m_List.size (); };
    unsigned int                        CountJoined                 ( void );

    CPlayer*                            Get                         ( unsigned char ucID );
    CPlayer*                            Get                         ( const NetServerPlayerID& PlayerID );
    CPlayer*                            Get                         ( const char* szNick );
    unsigned char                       Find                        ( const char* szNick );
    bool                                NickExists                  ( const char* szNick );
    CPlayer*                            GetNext                     ( unsigned char ucCurrentID );

    void                                Broadcast                   ( const CPacket& Packet, CPlayer* pSkip = NULL );
    void                                BroadcastOnlyJoined         ( const CPacket& Packet, CPlayer* pSkip = NULL );
    void                                BroadcastOnlySpawned ( const CPacket& Packet, CPlayer* pSkip = NULL );

private:
    CPlayer*                            AddToList                   ( CPlayer* pPlayer );
    void                                RemoveFromList              ( CPlayer* pPlayer );
    unsigned char                       GenerateID                  ( void );

    list < CPlayer* >                   m_List;
    bool                                m_bCanRemoveFromList;
};

#endif
