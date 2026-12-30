/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CAntiCheat.cpp
*  PURPOSE:     Anti-cheat: sends checks to the clients and verifies their answers
*
*****************************************************************************/

#include "StdInc.h"
#include "CAntiCheat.h"
#include "CAntiCheatDefinitions.h"
#include "CGame.h"
#include "packets/CPacket65.h"
#include "packets/CPacket67.h"
#include "packets/CPacket68.h"

#define ANTICHEAT_TIMEOUT           30000
#define ANTICHEAT_JOIN_DELAY        10000
#define ANTICHEAT_CHECKS_PER_PACKET 40

// The original module is not optimized here, and parts of it are protected with EXECryptor
#pragma optimize ( "", off )

CAntiCheat::CAntiCheat ( CGame* pGame, CPlayerManager* pPlayerManager, CRace* pRace, CConsoleCommands* pConsoleCommands )
{
    m_pGame = pGame;
    m_pPlayerManager = pPlayerManager;
    m_pRace = pRace;
    m_pConsoleCommands = pConsoleCommands;
    m_pDefinitions = new CAntiCheatDefinitions;
    m_bEnabled = false;
}


bool CAntiCheat::Load ( const char* szFilename )
{
    return m_pDefinitions->Load ( szFilename );
}


CAntiCheat::~CAntiCheat ( void )
{
    delete m_pDefinitions;
}


void CAntiCheat::ProcessCheatReport ( CPacket68& Packet )
{
    if ( m_bEnabled )
    {
        CPlayer* pPlayer = Packet.GetSourcePlayer ();
        if ( pPlayer )
        {
            char szIP [64];
            CLogger::LogPrintf ( "KICK: %s (%s) was kicked by anti-cheat (suspected cheating)\n", pPlayer->GetNick (), pPlayer->GetSourceIP ( szIP ) );
            m_pConsoleCommands->Kick ( NULL, pPlayer, true, "Suspected cheating" );
        }
    }
}


bool CAntiCheat::CheckResponse ( CAntiCheatCheck& Check, SPacket67Item& Response )
{
    if ( Check.IsUnreadableExpected () )
        return Response.bUnreadable;

    if ( Response.bUnreadable )
        return Check.IsUnreadableAllowed ();

    unsigned long ulType = Check.GetValueType ();
    unsigned long ulValue = 0;
    if ( ulType == CAntiCheatCheck::VALUE_BIT )
    {
        ulValue = Response.ulValue >> Check.GetShift ();
        ulValue = ulValue & 1;
    }
    else if ( ulType == CAntiCheatCheck::VALUE_FLOAT )
    {
        ulValue = Response.ulValue;
    }
    else
    {
        ulValue = Response.ulValue >> Check.GetShift ();
        if ( ulType == CAntiCheatCheck::VALUE_WORD )
            ulValue = ulValue & 0xFFFF;
        else if ( ulType == CAntiCheatCheck::VALUE_BYTE )
            ulValue = ulValue & 0xFF;
    }

    unsigned long ulFlags = Check.GetCompareFlags ();
    bool bResult = true;
    if ( ulType == CAntiCheatCheck::VALUE_FLOAT )
    {
        float fValue = *(float*) &ulValue;
        vector < unsigned long > ::iterator iter = Check.ValuesBegin ();
        for ( ; iter != Check.ValuesEnd (); iter++ )
        {
            unsigned long ulExpected = *iter;
            float fExpected = *(float*) &ulExpected;

            if ( ulFlags & COMPARE_EQUAL )
            {
                if ( ulFlags & COMPARE_GREATER )
                    bResult = ( fValue >= fExpected );
                else if ( ulFlags & COMPARE_LESS )
                    bResult = ( fValue <= fExpected );
                else
                    bResult = ( fValue == fExpected );
            }
            else if ( ulFlags & COMPARE_GREATER )
                bResult = ( fValue > fExpected );
            else if ( ulFlags & COMPARE_LESS )
                bResult = ( fValue < fExpected );

            if ( ulFlags & COMPARE_NOT )
                bResult = !bResult;

            if ( bResult )
                return true;
        }
    }
    else
    {
        vector < unsigned long > ::iterator iter = Check.ValuesBegin ();
        for ( ; iter != Check.ValuesEnd (); iter++ )
        {
            if ( ulFlags & COMPARE_EQUAL )
            {
                if ( ulFlags & COMPARE_GREATER )
                    bResult = ( ulValue >= *iter );
                else if ( ulFlags & COMPARE_LESS )
                    bResult = ( ulValue <= *iter );
                else
                    bResult = ( ulValue == *iter );
            }
            else if ( ulFlags & COMPARE_GREATER )
                bResult = ( ulValue > *iter );
            else if ( ulFlags & COMPARE_LESS )
                bResult = ( ulValue < *iter );

            if ( ulFlags & COMPARE_NOT )
                bResult = !bResult;

            if ( bResult )
                return true;
        }
    }
    return false;
}


bool CAntiCheat::CheckResponses ( CPlayer* pPlayer, CPacket67& Packet )
{
    vector < SPacket67Item > ::iterator iterResponse = Packet.IterBegin ();
    vector < CAntiCheatCheck > ::iterator iterCheck = pPlayer->InfoBegin ();
    for ( ; iterResponse != Packet.IterEnd (); iterResponse++ )
    {
        if ( iterCheck == pPlayer->InfoEnd () )
            return false;

        if ( !CheckResponse ( *iterCheck, *iterResponse ) )
            return false;

        ++iterCheck;
    }

    if ( iterCheck != pPlayer->InfoEnd () )
        return false;

    return true;
}


void CAntiCheat::ProcessResponses ( CPacket67& Packet )
{
    if ( m_bEnabled )
    {
        CPlayer* pPlayer = Packet.GetSourcePlayer ();
        if ( pPlayer )
        {
            if ( pPlayer->GetUnknownC0 () )
            {
                char szIP [64];
                CLogger::LogPrintf ( "KICK: %s (%s) was kicked (unexpected packet data)\n", pPlayer->GetNick (), pPlayer->GetSourceIP ( szIP ) );
                m_pConsoleCommands->Kick ( NULL, pPlayer, true, "Unexpected packet data" );
            }
            else
            {
                pPlayer->SetUnknownC0 ( true );
                if ( !CheckResponses ( pPlayer, Packet ) )
                {
                    char szIP [64];
                    CLogger::LogPrintf ( "KICK: %s (%s) was kicked by anti-cheat (suspected cheating)\n", pPlayer->GetNick (), pPlayer->GetSourceIP ( szIP ) );
                    m_pConsoleCommands->Kick ( NULL, pPlayer, true, "Suspected cheating" );
                }
                else if ( pPlayer->GetStatus () == CPlayer::STATUS_CONNECTING )
                {
                    m_pGame->Join ( pPlayer );
                }
            }
        }
    }
}


bool CAntiCheat::ProcessPacket ( CPacket& Packet )
{
    switch ( Packet.GetPacketID () )
    {
        case 67:
            ProcessResponses ( static_cast < CPacket67& > ( Packet ) );
            return true;

        case 68:
            ProcessCheatReport ( static_cast < CPacket68& > ( Packet ) );
            return true;
    }
    return false;
}


bool CAntiCheat::SendChecks ( CPlayer* pPlayer, bool bJoin )
{
    if ( m_pDefinitions->Count () > 0 )
    {
        pPlayer->InfoClear ();
        unsigned int uiIndex = pPlayer->GetUnknownBC ();
        unsigned int uiStart = 0;
        list < CAntiCheatCheck > ::iterator iter = m_pDefinitions->IterBegin ();
        list < CAntiCheatCheck > ::iterator iterFind = m_pDefinitions->IterBegin ();
        for ( ; iterFind != m_pDefinitions->IterEnd (); iterFind++ )
        {
            if ( uiStart == uiIndex )
            {
                iter = iterFind;
                break;
            }
            uiStart++;
        }
        uiStart = uiIndex;

        CPacket65 Packet;
        for ( ; iter != m_pDefinitions->IterEnd (); iter++ )
        {
            bool bSend = false;
            if ( ( !bJoin && !(*iter).IsPermanentCheck () ) || ( bJoin && ( (*iter).IsJoinCheck () || (*iter).IsPermanentCheck () ) ) )
            {
                bSend = true;
            }

            unsigned char ucID = 0xFF;
            if ( (*iter).GetType () == CHECK_PLAYER_13 )
            {
                ucID = pPlayer->GetID ();
            }
            else if ( (*iter).GetType () == CHECK_VEHICLE_55 )
            {
                if ( pPlayer->GetVehicle () )
                    ucID = pPlayer->GetID ();
                else
                    bSend = false;
            }
            else if ( (*iter).GetType () == CHECK_PLAYER_56 )
            {
                bSend = false;
            }
            else if ( (*iter).GetType () == CHECK_VEHICLE_79 )
            {
                bSend = false;
            }

            if ( (*iter).GetGameVersion () != 0 && (*iter).GetGameVersion () != pPlayer->GetVersion () )
            {
                bSend = false;
            }

            if ( bSend )
            {
                // The ID determined above is not used
                Packet.Add ( &(*iter), 0xFF );
                pPlayer->InfoAdd ( *iter );
            }

            uiIndex++;
            if ( uiIndex - uiStart >= ANTICHEAT_CHECKS_PER_PACKET )
                break;
        }

        if ( iter == m_pDefinitions->IterEnd () )
        {
            uiIndex = 0;
        }
        pPlayer->SetUnknownBC ( uiIndex );

        if ( Packet.Count () > 0 )
        {
            pPlayer->Send ( Packet );
            return true;
        }
    }
    return false;
}


void CAntiCheat::DoPulse ( void )
{
    if ( m_bEnabled && m_pPlayerManager->Count () > 0 )
    {
        unsigned long ulTime = GetTime ();
        list < CPlayer* > ::iterator iter = m_pPlayerManager->IterBegin ();
        for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CPlayer* pPlayer = *iter;
            if ( pPlayer->IsConnecting () )
            {
                if ( pPlayer->GetStatus () == CPlayer::STATUS_JOINED )
                {
                    if ( m_pDefinitions->Count () > 0 )
                    {
                        if ( pPlayer->GetUnknownC0 () )
                        {
                            if ( ulTime >= pPlayer->GetUnknownB8 () + ANTICHEAT_TIMEOUT )
                            {
                                SendChecks ( pPlayer, false );
                                pPlayer->SetUnknownB8 ( GetTime () );
                                pPlayer->SetUnknownC0 ( false );
                            }
                        }
                        else if ( ulTime >= pPlayer->GetUnknownB8 () + ANTICHEAT_TIMEOUT )
                        {
                            char szIP [64];
                            CLogger::LogPrintf ( "KICK: %s (%s) was kicked (client not responding)\n", pPlayer->GetNick (), pPlayer->GetSourceIP ( szIP ) );
                            m_pConsoleCommands->Kick ( NULL, pPlayer, true, "Client not responding" );
                            return;
                        }
                    }
                    else
                    {
                        pPlayer->SetUnknownC0 ( true );
                    }
                }
                else
                {
                    if ( pPlayer->GetUnknownC0 () )
                    {
                        if ( SendChecks ( pPlayer, true ) )
                        {
                            pPlayer->SetUnknownB8 ( GetTime () - ANTICHEAT_JOIN_DELAY );
                            pPlayer->SetUnknownC0 ( false );
                        }
                        else
                        {
                            m_pGame->Join ( pPlayer );
                        }
                    }
                    else if ( GetTime () >= pPlayer->GetUnknownB8 () + ANTICHEAT_TIMEOUT )
                    {
                        char szIP [64];
                        CLogger::LogPrintf ( "KICK: %s (%s) was kicked (client not responding)\n", pPlayer->GetNick (), pPlayer->GetSourceIP ( szIP ) );
                        m_pConsoleCommands->Kick ( NULL, pPlayer, true, "Client not responding" );
                        return;
                    }
                }
            }
        }
    }
}
