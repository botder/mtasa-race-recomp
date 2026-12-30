/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CModManager.h
*  PURPOSE:     Mod manager
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMODMANAGER_H
#define __CMODMANAGER_H

#include <windows.h>
#include <core/CModManagerInterface.h>
#include <core/CClientBase.h>
#include <core/CExceptionInformation.h>
#include "CSingleton.h"

#define CMODMANAGER_CLIENTDLL "client.dll"

struct CModManagerMod
{
    char*               szName;
    char*               szClientDLLPath;
    CModManagerMod*     pNext;
};

class CModManager : public CModManagerInterface, public CSingleton < CModManager >
{
public:
                        CModManager             ( void );
                        ~CModManager            ( void );

    void                RequestLoad             ( const char* szModName, const char* szArguments );
    void                RequestLoadDefault      ( const char* szArguments );
    void                RequestUnload           ( void );
    void                ClearRequest            ( void );

    CClientBase*        Load                    ( const char* szName, const char* szArguments );
    void                Unload                  ( void );

    void                DoPulsePreFrame         ( void );
    void                DoPulsePostFrame        ( void );

    CClientBase*        GetCurrentMod           ( void );

    static long WINAPI  HandleExceptionGlobal   ( _EXCEPTION_POINTERS* pException );

private:
    static void         DumpCoreLog             ( _EXCEPTION_POINTERS* pException, CExceptionInformation* pExceptionInformation );
    static void         DumpMiniDump            ( _EXCEPTION_POINTERS* pException );

    void                InitializeModList       ( const char* szModFolderPath );

    void                VerifyAndAddEntry       ( const char* szModFolderPath, const char* szName );
    void                AddEntry                ( const char* szName, const char* szClientDLLPath );
    CModManagerMod*     FindEntry               ( const char* szName );
    void                Clear                   ( void );

    CModManagerMod*     m_pHeadMod;                 // +0x04
    HMODULE             m_hClientDLL;               // +0x08
    CClientBase*        m_pClientBase;              // +0x0c

    char*               m_szDefaultModName;         // +0x10

    bool                m_bUnloadRequested;         // +0x14
    char*               m_szRequestedMod;           // +0x18
    char*               m_szRequestedModArguments;  // +0x1c
};

#endif
