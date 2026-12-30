/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPlayer.cpp
*  PURPOSE:     Player class
*
*****************************************************************************/

#include "StdInc.h"

void CPlayer::SetBitStreamVersion ( unsigned short usVersion )
{
    m_usBitStreamVersion = usVersion;
}


void CPlayer::SetStatus ( int iStatus )
{
    m_iStatus = iStatus;
}


unsigned char CPlayer::GetID ( void )
{
    return m_ucID;
}


unsigned long CPlayer::GetConnectTime ( void )
{
    return m_ulConnectTime;
}


const char* CPlayer::GetNick ( void )
{
    return m_szNick;
}


void CPlayer::SetNick ( const char* szNick )
{
    if ( m_szNick )
    {
        delete m_szNick;
        m_szNick = NULL;
    }

    if ( szNick )
    {
        m_szNick = new char [ strlen ( szNick ) + 1 ];
        strcpy ( m_szNick, szNick );
    }
}


void CPlayer::SetVersion ( unsigned long ulVersion )
{
    m_ulVersion = ulVersion;
}


bool CPlayer::IsConnecting ( void )
{
    return m_iStatus >= STATUS_CONNECTING;
}


bool CPlayer::IsJoined ( void )
{
    return m_iStatus == STATUS_JOINED;
}


bool CPlayer::IsSpawned ( void )
{
    return m_bSpawned;
}


void CPlayer::SetSpawned ( bool bSpawned )
{
    m_bSpawned = bSpawned;
}


void CPlayer::GetMatrix ( CMatrix& Matrix )
{
    Matrix = m_Matrix;
}


void CPlayer::SetMatrix ( const CMatrix& Matrix )
{
    m_Matrix = Matrix;
}


void CPlayer::GetPosition ( CVector& vecPosition )
{
    vecPosition = m_Matrix.vPos;
}


void CPlayer::GetMoveSpeed ( CVector& vecMoveSpeed )
{
    vecMoveSpeed = m_vecMoveSpeed;
}


void CPlayer::SetMoveSpeed ( const CVector& vecMoveSpeed )
{
    m_vecMoveSpeed = vecMoveSpeed;
}


void CPlayer::GetTurnSpeed ( CVector& vecTurnSpeed )
{
    vecTurnSpeed = m_vecTurnSpeed;
}


void CPlayer::SetTurnSpeed ( const CVector& vecTurnSpeed )
{
    m_vecTurnSpeed = vecTurnSpeed;
}


const CKeys& CPlayer::GetKeys ( void )
{
    return m_Keys;
}


void CPlayer::SetKeys ( const CKeys& Keys )
{
    m_Keys = Keys;
}


void CPlayer::SetLastKeys ( const CKeys& Keys )
{
    m_LastKeys = Keys;
}


void CPlayer::SetDead ( bool bDead )
{
    m_bDead = bDead;
    m_ulStateTime = GetTime ();
    m_vecStatePosition = m_Matrix.vPos;
}


const NetServerPlayerID& CPlayer::GetSocket ( void )
{
    return m_PlayerID;
}


char* CPlayer::GetSourceIP ( char* szBuffer )
{
    char szIP [22];
    unsigned short usPort;
    g_pNetServer->GetPlayerIP ( m_PlayerID, szIP, &usPort );
    return strcpy ( szBuffer, szIP );
}


unsigned int CPlayer::GetPing ( void )
{
    return g_pNetServer->GetPing ( m_PlayerID );
}


unsigned char CPlayer::GetAdminLevel ( void )
{
    return m_ucAdminLevel;
}


void CPlayer::SetAdminLevel ( unsigned char ucValue )
{
    m_ucAdminLevel = ucValue;
}


unsigned char CPlayer::GetLoginAttempts ( void )
{
    return m_ucLoginAttempts;
}


void CPlayer::SetLoginAttempts ( unsigned char ucValue )
{
    m_ucLoginAttempts = ucValue;
}


int CPlayer::GetNickChangeTime ( void )
{
    return m_iNickChangeTime;
}


void CPlayer::SetNickChangeTime ( int iTime )
{
    m_iNickChangeTime = iTime;
}


unsigned long CPlayer::GetVoteTime ( void )
{
    return m_ulVoteTime;
}


void CPlayer::SetVoteTime ( unsigned long ulTime )
{
    m_ulVoteTime = ulTime;
}


bool CPlayer::IsMuted ( void )
{
    return m_bMuted;
}


void CPlayer::SetMuted ( bool bMuted )
{
    m_bMuted = bMuted;
}


unsigned long CPlayer::GetUnknownB8 ( void )
{
    return m_ulUnknownB8;
}


void CPlayer::SetUnknownB8 ( unsigned long ulUnknown )
{
    m_ulUnknownB8 = ulUnknown;
}


unsigned long CPlayer::GetUnknownBC ( void )
{
    return m_ulUnknownBC;
}


void CPlayer::SetUnknownBC ( unsigned long ulUnknown )
{
    m_ulUnknownBC = ulUnknown;
}


bool CPlayer::GetUnknownC0 ( void )
{
    return m_bUnknownC0;
}


void CPlayer::SetUnknownC0 ( bool bUnknown )
{
    m_bUnknownC0 = bUnknown;
}


CVehicle* CPlayer::GetVehicle ( void )
{
    return m_pVehicle;
}


CVehicle* CPlayer::SetVehicle ( CVehicle* pVehicle )
{
    return m_pVehicle = pVehicle;
}


NetServerPacketReliability CPlayer::GetReliability ( unsigned char ucFlags )
{
    if ( ucFlags & PACKET_RELIABLE )
    {
        if ( ucFlags & PACKET_SEQUENCED )
            return PACKET_RELIABILITY_RELIABLE_ORDERED;
        else
            return PACKET_RELIABILITY_RELIABLE;
    }
    else
    {
        if ( ucFlags & PACKET_SEQUENCED )
            return PACKET_RELIABILITY_UNRELIABLE_SEQUENCED;
        else
            return PACKET_RELIABILITY_UNRELIABLE;
    }
}


void CPlayer::DestroyVehicle ( void )
{
    if ( m_pVehicle )
    {
        delete m_pVehicle;
        m_pVehicle = NULL;
    }
}


float CPlayer::GetDistanceToCheckpoint ( void )
{
    if ( m_pCheckpoint )
    {
        CVector vecPosition;
        m_pCheckpoint->GetPosition ( vecPosition );
        return DistanceBetweenPoints3D ( m_Matrix.vPos, vecPosition );
    }

    return 0.0f;
}


void CPlayer::Send ( const CPacket& Packet )
{
    NetServerPacketReliability Reliability = GetReliability ( static_cast < unsigned char > ( Packet.GetFlags () ) );
    NetServerBitStreamInterface* pBitStream = g_pNetServer->AllocateNetServerBitStream ();
    if ( pBitStream )
    {
        if ( Packet.Write ( *pBitStream ) )
        {
            g_pNetServer->SendPacket ( Packet.GetPacketID (), m_PlayerID, pBitStream, false, PACKET_PRIORITY_HIGH, Reliability );
        }

        g_pNetServer->DeallocateNetServerBitStream ( pBitStream );
    }
}


vector < CAntiCheatCheck > ::iterator CPlayer::InfoBegin ( void )
{
    return m_Info.begin ();
}


vector < CAntiCheatCheck > ::iterator CPlayer::InfoEnd ( void )
{
    return m_Info.end ();
}


void CPlayer::InfoAdd ( const CAntiCheatCheck& Info )
{
    m_Info.push_back ( Info );
}


void CPlayer::InfoClear ( void )
{
    m_Info.clear ();
}


bool CPlayer::GetRespawnPosition ( SRespawnPosition& Position )
{
    if ( m_RespawnPositions.size () > 0 )
    {
        SRespawnPosition* pPosition = &m_RespawnPositions.front ();
        if ( m_bFirstRespawn )
        {
            m_bFirstRespawn = false;
            if ( IsPointNearPoint2D ( pPosition->Matrix.vPos, m_vecStatePosition, 150.0f ) )
            {
                m_RespawnPositions.pop_front ();
                if ( m_RespawnPositions.size () > 0 )
                {
                    pPosition = &m_RespawnPositions.front ();
                    Position = *pPosition;
                    return true;
                }
            }
            else
            {
                Position = *pPosition;
                return true;
            }
        }
        else
        {
            m_RespawnPositions.pop_front ();
            if ( m_RespawnPositions.size () > 0 )
            {
                Position = m_RespawnPositions.front ();
                return true;
            }
        }
    }

    return false;
}


int CPlayer::GetStatus ( void )
{
    return m_iStatus;
}


CPlayer::CPlayer ( CPlayerManager* pPlayerManager, const NetServerPlayerID& PlayerID )
{
    m_pPlayerManager = pPlayerManager;
    m_PlayerID = PlayerID;

    m_ucID = 0xFF;
    m_szNick = NULL;
    m_ulVersion = 0;
    m_usBitStreamVersion = 0;
    m_iStatus = STATUS_CONNECTED;
    m_bSpawned = false;
    m_fHealth = 1000.0f;
    m_bDead = true;
    m_ulUnknownB8 = 0;
    m_ulUnknownBC = 0;
    m_bUnknownC0 = true;
    m_ulStateTime = m_ulConnectTime = GetTime ();
    m_bFirstRespawn = true;
    m_ulRespawnSpeedTime = 0;
    m_pCheckpoint = NULL;
    m_pNextCheckpoint = NULL;
    m_ulRank = 0;
    m_bFinished = false;
    m_ulFinishTime = 1337;
    m_ulSyncCount = 0;
    m_ulSyncTime = 0;
    m_pVehicle = NULL;

    pPlayerManager->AddToList ( this );
    m_ucID = m_pPlayerManager->GenerateID ();

    m_bMuted = false;
    m_ucAdminLevel = 0;
    m_iNickChangeTime = 0;
    m_ulVoteTime = 0;
    m_ucLoginAttempts = 0;
}


CPlayer::~CPlayer ( void )
{
    m_pPlayerManager->RemoveFromList ( this );
    DestroyVehicle ();

    if ( m_szNick )
    {
        delete [] m_szNick;
        m_szNick = NULL;
    }
}
