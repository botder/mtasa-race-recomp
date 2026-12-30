/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CPacketHandler65.cpp
*  PURPOSE:     Handler of packet 65, which answers checks of the server
*
*****************************************************************************/

#include "StdInc.h"
#include <tlhelp32.h>

enum
{
    CHECK_MEMORY = 7,
    CHECK_PLAYER = 42,
    CHECK_VEHICLE = 73,
    CHECK_POINTER = 147,
    CHECK_MODULE = 150
};

bool GetModuleInformation ( const char* szModule, unsigned long& ulBase, unsigned long& ulSize )
{
    HANDLE hSnapshot = CreateToolhelp32Snapshot ( TH32CS_SNAPMODULE, GetCurrentProcessId () );
    if ( hSnapshot != INVALID_HANDLE_VALUE )
    {
        MODULEENTRY32 ModuleEntry;
        ModuleEntry.dwSize = sizeof ( MODULEENTRY32 );
        if ( Module32First ( hSnapshot, &ModuleEntry ) )
        {
            do
            {
                if ( strcmp ( ModuleEntry.szModule, szModule ) == 0 )
                {
                    // The original returns the size of the structure, not of the module
                    ulBase = reinterpret_cast < unsigned long > ( ModuleEntry.modBaseAddr );
                    ulSize = ModuleEntry.dwSize;
                    CloseHandle ( hSnapshot );
                    return true;
                }
            }
            while ( Module32Next ( hSnapshot, &ModuleEntry ) );
        }

        CloseHandle ( hSnapshot );
    }

    return false;
}


// The function was encrypted by the protector, which needs code without optimizations
#pragma optimize ( "", off )

bool CPacketHandler65::ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream )
{
    if ( ucPacketID == PACKET_ID_UNKNOWN_65 )
    {
        int iBytes = bitStream.GetNumberOfBytesUsed ();
        if ( iBytes > 0 )
        {
            NetBitStreamInterface* pReply = g_pNet->AllocateNetBitStream ();

            int iBytesRead = 0;
            while ( iBytesRead + 4 < iBytes )
            {
                unsigned char ucType;
                bool bChecksum;
                bitStream.Read ( ucType );
                bitStream.Read ( bChecksum );
                iBytesRead += 2;

                // With a checksum there is a length, and optionally a number of blocks with gaps between them
                unsigned long ulLength = 0;
                bool bBlocks = false;
                unsigned short usBlocks = 0;
                unsigned short usGap = 0;
                if ( bChecksum )
                {
                    bitStream.Read ( ulLength );
                    bitStream.Read ( bBlocks );
                    iBytesRead += 5;

                    if ( bBlocks )
                    {
                        bitStream.Read ( usBlocks );
                        bitStream.Read ( usGap );
                        iBytesRead += 4;
                    }
                }

                unsigned long ulValue = 0;
                bool bFailed = false;
                switch ( ucType )
                {
                    case CHECK_MEMORY:
                    {
                        unsigned long ulAddress;
                        bitStream.Read ( ulAddress );
                        iBytesRead += 4;

                        if ( bChecksum )
                        {
                            if ( bBlocks && usBlocks > 1 )
                            {
                                CClientCRC32Hasher Hasher;
                                Hasher.Start ();
                                for ( unsigned short us = 0; us < usBlocks; us++ )
                                {
                                    Hasher.Append ( reinterpret_cast < const char* > ( ulAddress ), ulLength );
                                    ulAddress += ulLength + usGap;
                                }
                                Hasher.Finish ( ulValue );
                            }
                            else
                            {
                                CClientCRC32Hasher Hasher;
                                Hasher.Calculate ( reinterpret_cast < const char* > ( ulAddress ), ulLength, ulValue );
                            }
                        }
                        else
                        {
                            ulValue = *g_pGame->GetMemoryValue ( ulAddress );
                        }

                        break;
                    }

                    case CHECK_PLAYER:
                    {
                        unsigned char ucPlayerID;
                        unsigned long ulOffset;
                        bitStream.Read ( ucPlayerID );
                        bitStream.Read ( ulOffset );
                        iBytesRead += 5;

                        bFailed = true;
                        CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->Get ( ucPlayerID );
                        if ( pPlayer )
                        {
                            CClientPlayerModel* pModel = pPlayer->GetModel ();
                            if ( pModel )
                            {
                                ulValue = pModel->GetMemoryValue ( ulOffset );
                                bFailed = false;
                            }
                        }

                        break;
                    }

                    case CHECK_VEHICLE:
                    {
                        unsigned char ucPlayerID;
                        unsigned long ulOffset;
                        bitStream.Read ( ucPlayerID );
                        bitStream.Read ( ulOffset );
                        iBytesRead += 5;

                        bFailed = true;
                        CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->Get ( ucPlayerID );
                        if ( pPlayer )
                        {
                            CClientPlayerModel* pModel = pPlayer->GetModel ();
                            if ( pModel )
                            {
                                CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                                if ( pVehicle )
                                {
                                    ulValue = pVehicle->GetMemoryValue ( ulOffset );
                                    bFailed = false;
                                }
                            }
                        }

                        break;
                    }

                    case CHECK_POINTER:
                    {
                        unsigned short usOffset;
                        unsigned long ulAddress;
                        bitStream.Read ( usOffset );
                        bitStream.Read ( ulAddress );
                        iBytesRead += 6;

                        if ( bChecksum )
                        {
                            CClientCRC32Hasher Hasher;
                            Hasher.Calculate ( reinterpret_cast < const char* > ( *g_pGame->GetMemoryValue ( ulAddress ) + usOffset ), ulLength, ulValue );
                        }
                        else
                        {
                            ulValue = *reinterpret_cast < unsigned long* > ( *g_pGame->GetMemoryValue ( ulAddress ) + usOffset );
                        }

                        break;
                    }

                    case CHECK_MODULE:
                    {
                        unsigned char ucLength;
                        bitStream.Read ( ucLength );
                        iBytesRead += 1;

                        // The name is encoded
                        bFailed = true;
                        if ( ucLength > 0 )
                        {
                            char szModule [ 256 ];
                            bitStream.Read ( szModule, ucLength );
                            szModule [ ucLength ] = 0;
                            iBytesRead += ucLength;

                            for ( unsigned char uc = 0; uc < ucLength; uc++ )
                            {
                                szModule [ uc ] ^= 0xAB;
                            }

                            unsigned long ulBase, ulSize;
                            if ( GetModuleInformation ( szModule, ulBase, ulSize ) )
                            {
                                bFailed = false;
                            }
                        }

                        break;
                    }

                    // Anything else ends the packet, and nothing is sent
                    default:
                    {
                        g_pNet->DeallocateNetBitStream ( pReply );
                        return true;
                    }
                }

                pReply->Write ( ulValue );
                pReply->Write ( bFailed );
            }

            g_pNet->SendPacket ( 67, pReply, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
            g_pNet->DeallocateNetBitStream ( pReply );
            return true;
        }
    }

    return false;
}

#pragma optimize ( "", on )
