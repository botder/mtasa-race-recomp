/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        CModManagerImpl.h
*  PURPOSE:     Mod manager class
*
*****************************************************************************/

class CModManagerImpl;

#ifndef __CMODMANAGERIMPL_H
#define __CMODMANAGERIMPL_H

#include "sdk/core/CModManager.h"
#include "sdk/core/CServerBase.h"

#include "CDynamicLibrary.h"
#include "CServerImpl.h"

typedef CServerBase* (InitServer)();

class CModManagerImpl : public CModManager
{
public:
                        CModManagerImpl         ( CServerImpl* pServer );
                        ~CModManagerImpl        ( void );

    bool                RequestLoad             ( const char* szModName );

    bool                IsModLoaded             ( void );
    CServerBase*        GetCurrentMod           ( void );

    bool                Load                    ( const char* szModName );
    void                Unload                  ( void );

    void                HandleInput             ( const char* szCommand );
    void                GetTag                  ( char* szInfoTag, int iInfoTag );

    void                DoPulse                 ( void );

    bool                IsFinished              ( void );

private:
    void                ChangeToModPath         ( void );
    void                ChangeToServerPath      ( void );

    CServerImpl*        m_pServer;

    CServerBase*        m_pBase;
    CDynamicLibrary     m_Library;
    char                m_szModPath [MAX_PATH];
    char                m_szServerPath [MAX_PATH];
};

#endif
