/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CRace.cpp
*  PURPOSE:     The race that is played on the current map
*
*****************************************************************************/

#include "StdInc.h"
#include "CRace.h"
#include "CGame.h"
#include "CRemoteAdmin.h"
#include "packets/CCheckpointPacket.h"
#include "packets/CMapInfoPacket.h"
#include "packets/CMapStartPacket.h"
#include "packets/CObjectListPacket.h"
#include "packets/CPacket31.h"
#include "packets/CPacket42.h"
#include "packets/CPacket43.h"
#include "packets/CPacket44.h"
#include "packets/CPacket45.h"
#include "packets/CPacket60.h"
#include "packets/CPacket70.h"
#include "packets/CPacket71.h"
#include "packets/CPickupListPacket.h"
#include "packets/CPlayerRanksPacket.h"
#include "packets/CPlayerSpawnPacket.h"
#include "packets/CVehicleChangePacket.h"
#include "packets/CVehicleSpawnPacket.h"

#include <algorithm>

CRace::CRace ( CGame* pGame, CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager, CMapList* pMapList, CMainConfig* pMainConfig )
{
    m_pGame = pGame;
    m_pPlayerManager = pPlayerManager;
    m_pVehicleManager = pVehicleManager;
    m_pMapList = pMapList;
    m_pMainConfig = pMainConfig;
    m_pRemoteAdmin = NULL;
    m_pMap = NULL;
    m_bStarted = false;
    m_ulStartTime = 0;
    m_ulNextRespawn = 0;
    m_ulNextRankUpdate = 0;
    m_ucFinished = 0;
    m_ulNextPulse = 0;
    m_ulEndTime = 0;
    m_bEndAnnounced = false;
    memset ( m_szLastMap, 0, sizeof ( m_szLastMap ) );
}


void CRace::RemovePlayer ( CPlayer* pPlayer )
{
}


void CRace::SetRemoteAdmin ( CRemoteAdmin* pRemoteAdmin )
{
    m_pRemoteAdmin = pRemoteAdmin;
}


bool CRace::CanStart ( const char* szMap )
{
    bool bReturn = false;

    if ( m_pPlayerManager->CountJoined () > 0 )
    {
        CMap* pMap = new CMap ( m_pPlayerManager, m_pVehicleManager, m_pMainConfig, szMap );
        if ( pMap->Load () )
        {
            if ( pMap->GetSpawnpointManager ()->Count () >= m_pPlayerManager->CountJoined () )
            {
                bReturn = true;
            }
            else
            {
                CLogger::ErrorPrintf ( "Not enough spawnpoints for everyone\n" );

                char szBuffer [512];
                sprintf ( szBuffer, "Can't start '%s' because there are more players than spawnpoints in the map", szMap );
                m_pPlayerManager->BroadcastOnlyJoined ( CPacket60 ( szBuffer ) );
            }
        }
        else
        {
            CLogger::ErrorPrintf ( "Starting '%s' failed due to errors in the map file\n", szMap );

            char szBuffer [512];
            sprintf ( szBuffer, "Starting '%s' failed due to errors in the map", szMap );
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket60 ( szBuffer ) );
        }

        delete pMap;
    }

    return bReturn;
}


unsigned long CRace::StartTimeLimit ( void )
{
    unsigned long ulTime = GetTime ();
    unsigned long ulMaxDuration = m_pMainConfig->GetMaxMapDuration ();
    unsigned long ulDuration = m_pMap->GetDuration ();
    unsigned long ulReturn = 0;

    if ( ulMaxDuration != 0 )
    {
        if ( ulDuration == 0 || ulDuration > ulMaxDuration )
        {
            ulReturn = ulMaxDuration;
        }
        else
        {
            ulReturn = ulDuration;
        }
        m_ulEndTime = ulTime + ulReturn;
    }
    else if ( ulDuration != 0 )
    {
        m_ulEndTime = ulTime + ulDuration;
        ulReturn = ulDuration;
    }

    return ulReturn;
}


void CRace::Packet_PickupHit ( CPickupHitPacket& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer && m_pMap && m_pMap->IsLoaded () )
    {
        CPickup* pPickup = m_pMap->GetPickupManager ()->Get ( Packet.GetPickupID () );
        if ( pPickup )
        {
            pPickup->Use ( pPlayer );
        }
    }
}


unsigned long CRace::GetTimeToRespawn ( CPlayer* pPlayer )
{
    if ( m_pMap )
    {
        if ( m_pMap->GetRespawnMode () == CMap::RESPAWN_TIMELIMIT )
        {
            return m_pMap->GetRespawnTime ();
        }

        return m_ulNextRespawn - GetTime ();
    }

    return 0;
}


void CRace::Stop ( bool bBroadcast )
{
    if ( m_pMap )
    {
        if ( m_pMap->IsLoaded () )
        {
            CLogger::LogPrintf ( "MAPS: Race \"%s\" has finished.\n", m_pMap->GetName () );
        }

        delete m_pMap;
        m_pMap = NULL;
    }

    list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        if ( (*iter)->IsJoined () )
        {
            CPlayer* pPlayer = *iter;
            pPlayer->DestroyVehicle ();
            pPlayer->SetDead ( false );
            pPlayer->SetSpawned ( false );
            pPlayer->SetFinished ( false );
            pPlayer->SetFinishTime ( 1337 );
            pPlayer->ClearRespawnPositions ();
            pPlayer->m_bFirstRespawn = true;
            pPlayer->SetCheckpoint ( NULL );
            pPlayer->SetNextCheckpoint ( NULL );
        }
    }

    if ( bBroadcast )
    {
        m_pPlayerManager->BroadcastOnlyJoined ( CPacket45 () );
    }

    m_bStarted = false;
    m_bGo = false;
    m_ulStartTime = 0;
    m_ucFinished = 0;
    m_ulNextPulse = 0;
    m_ulEndTime = 0;
}


bool CRace::IsAnyoneFinished ( bool bIncludeDead )
{
    if ( m_bStarted )
    {
        list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
        for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CPlayer* pPlayer = *iter;
            if ( pPlayer->IsJoined () )
            {
                if ( pPlayer->IsFinished () || ( bIncludeDead && pPlayer->IsDead () ) )
                {
                    return true;
                }
            }
        }

        return false;
    }

    return false;
}


unsigned int CRace::CountFinished ( bool bIncludeDead )
{
    if ( m_bStarted )
    {
        unsigned int uiCount = 0;
        list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
        for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CPlayer* pPlayer = *iter;
            if ( pPlayer->IsFinished () || ( bIncludeDead && pPlayer->IsDead () ) )
            {
                uiCount++;
            }
        }

        return uiCount;
    }

    return 0;
}


unsigned int CRace::CountUnfinished ( bool bIncludeDead )
{
    if ( m_bStarted )
    {
        unsigned int uiCount = 0;
        list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
        for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CPlayer* pPlayer = *iter;
            if ( !pPlayer->IsFinished () && ( !bIncludeDead || !pPlayer->IsDead () ) )
            {
                uiCount++;
            }
        }

        return uiCount;
    }

    return 0;
}


CPlayer* CRace::GetFirstAlive ( void )
{
    list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        if ( (*iter)->IsJoined () && !(*iter)->IsDead () )
        {
            return *iter;
        }
    }

    return NULL;
}


void CRace::PulseRespawnSpeeds ( unsigned long ulTime )
{
    list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        CPlayer* pPlayer = *iter;
        if ( pPlayer->m_ulRespawnSpeedTime != 0 && ulTime >= pPlayer->m_ulRespawnSpeedTime )
        {
            pPlayer->m_ulRespawnSpeedTime = 0;
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket71 ( pPlayer->GetID (), pPlayer->m_vecRespawnMoveSpeed, pPlayer->m_vecRespawnTurnSpeed ) );
        }
    }
}


void CRace::RespawnPlayer ( CPlayer* pPlayer )
{
    SRespawnPosition Position;
    if ( pPlayer->GetRespawnPosition ( Position ) )
    {
        pPlayer->DestroyVehicle ();
        CVehicle* pVehicle = pPlayer->SetVehicle ( new CVehicle ( m_pVehicleManager, Position.usModel ) );
        pVehicle->SetMatrix ( Position.Matrix );
        pVehicle->m_bGear = Position.bGearDown;
        pVehicle->m_usAdjust = Position.usAdjustableProperty;

        pPlayer->SetDead ( false );
        pPlayer->SetSpawned ( true );

        CVehicleSpawnPacket Packet ( pPlayer->GetID (), Position.Matrix, Position.usModel, pVehicle->GetColor ().GetColor (), Position.bGearDown, Position.usAdjustableProperty, 0xFF );
        m_pPlayerManager->BroadcastOnlyJoined ( Packet, pPlayer );

        pPlayer->m_ulRespawnSpeedTime = GetTime () + 2000;
        pPlayer->m_vecRespawnMoveSpeed = Position.vecMoveSpeed;
        pPlayer->m_vecRespawnTurnSpeed = Position.vecTurnSpeed;

        unsigned char ucCheckpointID = 0xFF;
        if ( Position.pCheckpoint )
        {
            ucCheckpointID = Position.pCheckpoint->GetID ();
        }

        Packet.SetCheckpointID ( ucCheckpointID );
        pPlayer->SetCheckpoint ( Position.pCheckpoint );
        pPlayer->Send ( Packet );
    }
    else
    {
        CSpawnpoint* pSpawnpoint = m_pMap->GetSpawnpointManager ()->GetLeastUsed ( m_pPlayerManager );
        if ( pSpawnpoint )
        {
            pSpawnpoint->SetUsed ( GetTime () );

            pPlayer->DestroyVehicle ();
            unsigned short usVehicle = pSpawnpoint->GetVehicle ();
            CVehicle* pVehicle = pPlayer->SetVehicle ( new CVehicle ( m_pVehicleManager, usVehicle ) );

            pPlayer->SetDead ( false );
            pPlayer->SetSpawned ( true );

            CVector vecPosition = pSpawnpoint->vecPosition;
            unsigned short usRotation = pSpawnpoint->usRotation;
            m_pPlayerManager->BroadcastOnlyJoined ( CPlayerSpawnPacket ( pPlayer->GetID (), vecPosition, usRotation, usVehicle, pVehicle->GetColor ().GetColor () ) );

            if ( m_pMap && m_pMap->GetCheckpointManager ()->Count () > 0 )
            {
                pPlayer->Send ( CPacket70 ( 0 ) );
                pPlayer->SetCheckpoint ( m_pMap->GetCheckpointManager ()->GetFirst () );
            }
        }
    }

    if ( m_pRemoteAdmin )
    {
        m_pRemoteAdmin->NotifySpawn ( pPlayer->GetID () );
    }
}


CRace::~CRace ( void )
{
    Stop ( false );
}


bool CRace::IsEveryoneFinished ( bool bIncludeDead )
{
    if ( m_bStarted )
    {
        return CountUnfinished ( bIncludeDead ) == 0;
    }

    return false;
}


void CRace::PulseTimedRespawns ( void )
{
    unsigned long ulTime = GetTime ();

    list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        CPlayer* pPlayer = *iter;
        if ( pPlayer->GetStatus () == CPlayer::STATUS_JOINED && pPlayer->IsDead () && !pPlayer->IsFinished () )
        {
            if ( ulTime >= pPlayer->GetStateTime () + m_pMap->GetRespawnTime () )
            {
                RespawnPlayer ( *iter );
            }
        }
    }
}


void CRace::RespawnAll ( void )
{
    list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        CPlayer* pPlayer = *iter;
        if ( pPlayer->GetStatus () == CPlayer::STATUS_JOINED && pPlayer->IsDead () && !pPlayer->IsFinished () )
        {
            RespawnPlayer ( *iter );
        }
    }
}


void CRace::Join ( CPlayer* pPlayer )
{
    if ( m_bStarted && m_pMap )
    {
        unsigned long ulTimeLeft = 0;
        unsigned long ulTime = GetTime ();
        if ( m_ulEndTime > ulTime )
        {
            ulTimeLeft = ( m_ulEndTime - ulTime ) / 1000;
        }

        CCheckpointManager* pCheckpointManager = m_pMap->GetCheckpointManager ();
        pPlayer->Send ( CMapInfoPacket ( m_pMap->GetName (), m_pMap->GetHour (), m_pMap->GetMinute (), m_pMap->GetWeather (), ulTimeLeft, pCheckpointManager->Count () ) );

        if ( m_pMap->GetRespawnMode () != CMap::RESPAWN_NONE )
        {
            unsigned long ulRespawnTime = GetTimeToRespawn ( pPlayer );
            if ( ulRespawnTime != 0 && ulRespawnTime >= 3000 && ulRespawnTime <= 255000 )
            {
                pPlayer->Send ( CPacket31 ( static_cast < unsigned char > ( ulRespawnTime / 1000 ) ) );
            }
        }

        if ( m_pMap->GetObjectManager ()->Count () > 0 )
        {
            CObjectListPacket Objects;
            list < CObject* > ::iterator iterObject;
            iterObject = m_pMap->GetObjectManager ()->IterBegin ();
            for ( ; iterObject != m_pMap->GetObjectManager ()->IterEnd (); iterObject++ )
            {
                Objects.Add ( *iterObject );
            }
            pPlayer->Send ( Objects );
        }

        if ( m_pMap->GetPickupManager ()->Count () > 0 )
        {
            CPickupListPacket Pickups;
            list < CPickup* > ::iterator iterPickup;
            iterPickup = m_pMap->GetPickupManager ()->IterBegin ();
            for ( ; iterPickup != m_pMap->GetPickupManager ()->IterEnd (); iterPickup++ )
            {
                Pickups.Add ( *iterPickup );
            }
            pPlayer->Send ( Pickups );
        }

        if ( m_pMap->GetRespawnMode () != CMap::RESPAWN_NONE )
        {
            CCheckpoint* pCheckpoint = pCheckpointManager->GetFirst ();
            CCheckpoint* pFirst = pCheckpoint;
            CCheckpoint* pNext = pCheckpoint;
            if ( pCheckpoint )
            {
                CVector vecPosition;
                pCheckpoint->GetPosition ( vecPosition );
                pPlayer->Send ( CCheckpointPacket ( pCheckpoint->GetID (), vecPosition, pCheckpoint->GetType (), pCheckpoint->GetSize (), pCheckpoint->GetRed (), pCheckpoint->GetGreen (), pCheckpoint->GetBlue () ) );

                pCheckpoint = pCheckpointManager->GetNext ( pCheckpoint );
                if ( pCheckpoint )
                {
                    pNext = pCheckpoint;
                    pCheckpoint->GetPosition ( vecPosition );
                    pPlayer->Send ( CCheckpointPacket ( pCheckpoint->GetID (), vecPosition, pCheckpoint->GetType (), pCheckpoint->GetSize (), pCheckpoint->GetRed (), pCheckpoint->GetGreen (), pCheckpoint->GetBlue () ) );
                }

                pPlayer->SetCheckpoint ( pFirst );
                pPlayer->SetNextCheckpoint ( pNext );
            }
        }

        CPlayerRanksPacket Ranks;
        list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
        for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CPlayer* pRanked = *iter;
            if ( pRanked->IsJoined () && pRanked->GetRank () != 0 )
            {
                Ranks.Add ( pRanked );
            }
        }
        pPlayer->Send ( Ranks );
    }
}


bool CRace::UpdateRanks ( void )
{
    unsigned long ulTime = GetTime ();
    if ( ulTime >= m_ulNextRankUpdate )
    {
        m_ulNextRankUpdate = ulTime + 2000;

        list < CPlayer* > Players;
        unsigned long ulFinished = 0;

        list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
        for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CPlayer* pPlayer = *iter;
            if ( pPlayer->IsJoined () )
            {
                if ( !pPlayer->IsFinished () )
                {
                    if ( !pPlayer->IsDead () )
                    {
                        bool bInserted = false;
                        list < CPlayer* > ::iterator iterSorted = Players.begin ();
                        for ( ; iterSorted != Players.end (); iterSorted++ )
                        {
                            CCheckpoint* pCheckpoint = pPlayer->GetCheckpoint ();
                            CCheckpoint* pOther = (*iterSorted)->GetCheckpoint ();
                            if ( pCheckpoint && pOther )
                            {
                                if ( pCheckpoint->GetID () > pOther->GetID () ||
                                     ( pCheckpoint->GetID () == pOther->GetID () && (*iter)->GetDistanceToCheckpoint () < (*iterSorted)->GetDistanceToCheckpoint () ) )
                                {
                                    Players.insert ( iterSorted, pPlayer );
                                    bInserted = true;
                                    break;
                                }
                            }
                        }

                        if ( !bInserted )
                        {
                            Players.push_back ( pPlayer );
                        }
                    }
                    else
                    {
                        pPlayer->SetRank ( 0 );
                    }
                }
                else
                {
                    ulFinished++;
                    pPlayer->SetRank ( 0 );
                }
            }
        }

        unsigned long ulRank = ulFinished + 1;
        bool bChanged = false;
        for ( iter = Players.begin (); iter != Players.end (); iter++ )
        {
            if ( (*iter)->GetRank () != ulRank )
            {
                bChanged = true;
                break;
            }
            ulRank++;
        }

        if ( bChanged )
        {
            ulRank = ulFinished;
            for ( iter = Players.begin (); iter != Players.end (); iter++ )
            {
                ulRank++;
                (*iter)->SetRank ( ulRank );
            }
        }

        return bChanged;
    }

    return false;
}


void CRace::PulsePickups ( unsigned long ulTime )
{
    CPickupListPacket Packet;
    unsigned int uiCount = 0;

    list < CPickup* > ::iterator iter = m_pMap->GetPickupManager ()->IterBegin ();
    for ( ; iter != m_pMap->GetPickupManager ()->IterEnd (); iter++ )
    {
        if ( (*iter)->GetNextSpawnTime () != 0 && ulTime >= (*iter)->GetNextSpawnTime () )
        {
            Packet.Add ( *iter );
            (*iter)->SetNextSpawnTime ( 0 );
            uiCount++;
        }
    }

    if ( uiCount > 0 )
    {
        m_pPlayerManager->BroadcastOnlyJoined ( Packet );
    }
}


void CRace::Packet_Checkpoint ( CPacket& Packet )
{
    CPlayer* pPlayer = Packet.GetSourcePlayer ();
    if ( pPlayer && pPlayer->IsSpawned () && !pPlayer->IsDead () && m_pMap && m_pMap->IsLoaded () )
    {
        CVehicle* pVehicle = pPlayer->GetVehicle ();
        if ( pVehicle )
        {
            CCheckpoint* pCheckpoint = pPlayer->GetCheckpoint ();
            if ( pCheckpoint )
            {
                CVector vecCheckpoint;
                CVector vecPlayer;
                pCheckpoint->GetPosition ( vecCheckpoint );
                pPlayer->GetPosition ( vecPlayer );
                if ( DistanceBetweenPoints2D ( vecCheckpoint, vecPlayer ) < 100.0f )
                {
                    CCheckpoint* pNext = m_pMap->GetCheckpointManager ()->GetNext ( pCheckpoint );
                    pPlayer->SetCheckpoint ( pNext );

                    SRespawnPosition Position;
                    pPlayer->GetMatrix ( Position.Matrix );
                    pPlayer->GetMoveSpeed ( Position.vecMoveSpeed );
                    pPlayer->GetTurnSpeed ( Position.vecTurnSpeed );
                    Position.pCheckpoint = pNext;
                    Position.usModel = 522;

                    unsigned short usVehicle = pCheckpoint->GetVehicle ();
                    if ( CVehicleManager::IsValidModel ( usVehicle ) )
                    {
                        pPlayer->DestroyVehicle ();
                        CVehicle* pNewVehicle = pPlayer->SetVehicle ( new CVehicle ( m_pVehicleManager, usVehicle ) );
                        Position.usModel = usVehicle;
                        Position.bGearDown = true;
                        Position.usAdjustableProperty = 0;
                        m_pPlayerManager->BroadcastOnlyJoined ( CVehicleChangePacket ( pPlayer->GetID (), usVehicle, pNewVehicle->GetColor ().GetColor () ) );
                    }
                    else
                    {
                        Position.usModel = pVehicle->GetModel ();
                        Position.bGearDown = pVehicle->m_bGear;
                        Position.usAdjustableProperty = pVehicle->m_usAdjust;
                        pPlayer->Send ( CVehicleChangePacket () );
                    }

                    pPlayer->AddRespawnPosition ( Position );
                    pPlayer->m_bFirstRespawn = true;

                    CCheckpoint* pSecond = m_pMap->GetCheckpointManager ()->GetNext ( pPlayer->GetNextCheckpoint () );
                    if ( pNext )
                    {
                        if ( pSecond )
                        {
                            int iNextID = pNext->GetID ();
                            if ( pSecond->GetID () - iNextID < 2 )
                            {
                                pPlayer->SetNextCheckpoint ( pSecond );
                                pSecond->GetPosition ( vecCheckpoint );
                                pPlayer->Send ( CCheckpointPacket ( pSecond->GetID (), vecCheckpoint, pSecond->GetType (), pSecond->GetSize (), pSecond->GetRed (), pSecond->GetGreen (), pSecond->GetBlue () ) );
                            }
                        }
                        else
                        {
                            pPlayer->SetNextCheckpoint ( NULL );
                        }
                    }
                    else
                    {
                        bool bFirst = !IsAnyoneFinished ( false );
                        pPlayer->SetFinished ( true );
                        pPlayer->SetFinishTime ( GetTime () - m_ulStartTime );
                        m_ucFinished++;
                        m_pPlayerManager->BroadcastOnlyJoined ( CPacket43 ( pPlayer->GetID (), m_ucFinished, pPlayer->GetFinishTime () ) );

                        if ( m_pRemoteAdmin )
                        {
                            m_pRemoteAdmin->NotifyFinish ( pPlayer->GetID () );
                        }

                        if ( ( m_pMap->GetRespawnMode () == CMap::RESPAWN_NONE && IsEveryoneFinished ( true ) ) || IsEveryoneFinished ( false ) )
                        {
                            m_pGame->StartMapCountdown ( 4000, true, true, 2, 0xFF );
                        }
                        else if ( bFirst )
                        {
                            m_pGame->StartMapCountdown ( 30000, true, true, 2, pPlayer->GetID () );
                        }
                    }
                }
            }
        }
    }
}


bool CRace::ProcessPacket ( CPacket& Packet )
{
    switch ( Packet.GetPacketID () )
    {
        case 37:
            Packet_Checkpoint ( Packet );
            return true;

        case 40:
            Packet_PickupHit ( static_cast < CPickupHitPacket& > ( Packet ) );
            return true;

        default:
            return false;
    }
}


bool CRace::Start ( const char* szMap )
{
    if ( m_bStarted )
    {
        Stop ( false );
    }

    unsigned int uiPlayers = m_pPlayerManager->CountJoined ();
    if ( uiPlayers > 0 )
    {
        m_bEndAnnounced = false;
        m_bGo = false;
        m_ulStartTime = 0;
        m_ucFinished = 0;
        m_ulNextRankUpdate = GetTime () + 3000;

        m_pMap = new CMap ( m_pPlayerManager, m_pVehicleManager, m_pMainConfig, szMap );
        if ( m_pMap->Load () )
        {
            if ( m_pMap->GetSpawnpointManager ()->Count () >= uiPlayers )
            {
                m_pPlayerManager->BroadcastOnlyJoined ( CMapStartPacket ( 5, m_pMap->GetHour (), m_pMap->GetMinute (), m_pMap->GetWeather (), m_pMap->GetCheckpointManager ()->Count (), szMap ) );

                vector < int > Order;
                for ( unsigned int i = 0; i < uiPlayers; i++ )
                {
                    Order.push_back ( i );
                }
                random_shuffle ( Order.begin (), Order.end () );

                CVector vecPosition;
                list < CSpawnpoint* > ::iterator iterSpawnpoint = m_pMap->GetSpawnpointManager ()->IterBegin ();
                vector < int > ::iterator iterOrder = Order.begin ();
                unsigned long ulTime = GetTime ();
                for ( ; iterOrder != Order.end (); iterOrder++ )
                {
                    list < CPlayer* > ::iterator iterPlayer;
                    iterPlayer = m_pPlayerManager->IterBegin ();
                    for ( unsigned int i = 0; i < *iterOrder; i++ )
                    {
                        do
                        {
                            iterPlayer++;
                        }
                        while ( !(*iterPlayer)->IsJoined () );
                    }

                    CPlayer* pPlayer = *iterPlayer;
                    pPlayer->DestroyVehicle ();
                    CVehicle* pVehicle = pPlayer->SetVehicle ( new CVehicle ( m_pVehicleManager, (*iterSpawnpoint)->GetVehicle () ) );
                    pPlayer->SetDead ( false );
                    pPlayer->SetSpawned ( true );
                    pPlayer->SetFinished ( false );
                    pPlayer->SetFinishTime ( 1337 );
                    pPlayer->ClearRespawnPositions ();
                    pPlayer->m_bFirstRespawn = true;
                    pPlayer->SetCheckpoint ( NULL );
                    pPlayer->SetNextCheckpoint ( NULL );

                    const CVector& vecSpawnpoint = (*iterSpawnpoint)->GetPosition ();
                    vecPosition = vecSpawnpoint;
                    unsigned short usVehicle = pVehicle->GetModel ();
                    unsigned short usRotation = (*iterSpawnpoint)->GetRotation ();
                    m_pPlayerManager->BroadcastOnlyJoined ( CPlayerSpawnPacket ( pPlayer->GetID (), vecPosition, usRotation, usVehicle, pVehicle->GetColor ().GetColor () ) );

                    (*iterSpawnpoint)->SetUsed ( ulTime );
                    iterSpawnpoint++;
                }

                CCheckpointManager* pCheckpointManager = m_pMap->GetCheckpointManager ();
                CCheckpoint* pNext = pCheckpointManager->GetFirst ();
                CCheckpoint* pFirst = pNext;
                if ( pNext )
                {
                    CVector vecCheckpoint;
                    pNext->GetPosition ( vecCheckpoint );
                    m_pPlayerManager->BroadcastOnlySpawned ( CCheckpointPacket ( pNext->GetID (), vecCheckpoint, pNext->GetType (), pNext->GetSize (), pNext->GetRed (), pNext->GetGreen (), pNext->GetBlue () ) );

                    CCheckpoint* pSecond = pCheckpointManager->GetNext ( pNext );
                    if ( pSecond )
                    {
                        pNext = pSecond;
                        pSecond->GetPosition ( vecCheckpoint );
                        m_pPlayerManager->BroadcastOnlyJoined ( CCheckpointPacket ( pSecond->GetID (), vecCheckpoint, pSecond->GetType (), pSecond->GetSize (), pSecond->GetRed (), pSecond->GetGreen (), pSecond->GetBlue () ) );
                    }

                    list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
                    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
                    {
                        (*iter)->SetCheckpoint ( pFirst );
                        (*iter)->SetNextCheckpoint ( pNext );
                    }
                }

                if ( m_pMap->GetObjectManager ()->Count () > 0 )
                {
                    CObjectListPacket Objects;
                    list < CObject* > ::iterator iterObject = m_pMap->GetObjectManager ()->IterBegin ();
                    for ( ; iterObject != m_pMap->GetObjectManager ()->IterEnd (); iterObject++ )
                    {
                        Objects.Add ( *iterObject );
                    }
                    m_pPlayerManager->BroadcastOnlyJoined ( Objects );
                }

                if ( m_pMap->GetPickupManager ()->Count () > 0 )
                {
                    CPickupListPacket Pickups;
                    list < CPickup* > ::iterator iterPickup = m_pMap->GetPickupManager ()->IterBegin ();
                    for ( ; iterPickup != m_pMap->GetPickupManager ()->IterEnd (); iterPickup++ )
                    {
                        Pickups.Add ( *iterPickup );
                    }
                    m_pPlayerManager->BroadcastOnlyJoined ( Pickups );
                }

                m_ulStartTime = GetTime () + 5000;
                m_ulNextPulse = GetTime () + 500;
                m_ulNextRespawn = GetTime () + m_pMap->GetRespawnTime ();
                strncpy ( m_szLastMap, szMap, 65 );
                m_bStarted = true;
                return true;
            }
            else
            {
                CLogger::ErrorPrintf ( "Not enough spawnpoints for everyone\n" );

                char szBuffer [512];
                sprintf ( szBuffer, "Can't start '%s' because there are more players than spawnpoints in the map", szMap );
                m_pPlayerManager->BroadcastOnlyJoined ( CPacket60 ( szBuffer ) );
                m_pMap->Unload ();
            }
        }
        else
        {
            CLogger::ErrorPrintf ( "Starting '%s' failed due to errors in the map file\n", szMap );

            char szBuffer [512];
            sprintf ( szBuffer, "Starting '%s' failed due to errors in the map", szMap );
            m_pPlayerManager->BroadcastOnlyJoined ( CPacket60 ( szBuffer ) );
        }

        delete m_pMap;
        m_pMap = NULL;
    }

    return false;
}


void CRace::DoMapPulse ( void )
{
    unsigned long ulTime = GetTime ();
    if ( ulTime >= m_ulNextPulse )
    {
        PulsePickups ( ulTime );

        switch ( m_pMap->GetRespawnMode () )
        {
            case CMap::RESPAWN_TIMELIMIT:
                PulseTimedRespawns ();
                break;

            case CMap::RESPAWN_WAVES:
            {
                unsigned long ulNow = GetTime ();
                if ( ulNow >= m_ulNextRespawn )
                {
                    RespawnAll ();
                    m_ulNextRespawn = ulNow + m_pMap->GetRespawnTime ();
                }
                break;
            }
        }

        PulseRespawnSpeeds ( ulTime );
        m_ulNextPulse = ulTime + 500;
    }
}


void CRace::DoPulse ( void )
{
    if ( m_bStarted )
    {
        if ( m_pMap )
        {
            DoMapPulse ();
        }

        if ( !m_bGo )
        {
            if ( GetTime () >= m_ulStartTime )
            {
                m_pPlayerManager->BroadcastOnlySpawned ( CPacket42 ( StartTimeLimit () ) );
                m_bGo = true;
            }
        }

        if ( m_bGo )
        {
            if ( UpdateRanks () )
            {
                CPlayerRanksPacket Packet;
                list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
                for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
                {
                    CPlayer* pPlayer = *iter;
                    if ( pPlayer->IsJoined () && pPlayer->GetRank () != 0 )
                    {
                        Packet.Add ( pPlayer );
                    }
                }
                m_pPlayerManager->BroadcastOnlyJoined ( Packet );
            }
        }

        if ( m_ulEndTime != 0 )
        {
            unsigned long ulTime = GetTime ();
            if ( ulTime >= m_ulEndTime )
            {
                Stop ( true );
            }
            else if ( ulTime >= m_ulEndTime - 10000 && !m_bEndAnnounced )
            {
                m_bEndAnnounced = true;
                if ( m_pGame->m_ulNextMapTime == 0 || ulTime >= m_pGame->m_ulNextMapTime - 10000 )
                {
                    m_pPlayerManager->BroadcastOnlyJoined ( CPacket44 ( 2, 10, 0xFF ) );
                }
            }
        }
    }
}


bool CRace::IsStarted ( void )
{
    return m_bStarted;
}
