/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        ase/ASEQuerySDK.h
*  PURPOSE:     Declarations for ASEQuerySDK.lib (ASE Query & Reporting SDK, UDP Soft)
*
*****************************************************************************/

#ifndef __ASEQUERYSDK_H
#define __ASEQUERYSDK_H

extern "C"
{
    int  ASEQuery_initialize ( int iPort, int iInternet, char* szAddress );
    int  ASEQuery_check      ( void );
    void ASEQuery_status     ( const char* szHostName, const char* szGameType, const char* szMapName, const char* szGameVersion, int iPassword, int iPlayers, int iMaxPlayers );
    void ASEQuery_addrule    ( const char* szKey, const char* szValue );
    void ASEQuery_addplayer  ( const char* szName, const char* szTeam, const char* szSkin, const char* szScore, const char* szPing, const char* szTime );

    // Called by the library, implemented in CASE.cpp
    void ASEQuery_wantrules   ( void );
    void ASEQuery_wantstatus  ( void );
    void ASEQuery_wantplayers ( void );
}

#endif
