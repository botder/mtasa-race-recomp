/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        CServerImpl.h
*  PURPOSE:     Server class
*
*****************************************************************************/

class CServerImpl;

#ifndef __CSERVERIMPL_H
#define __CSERVERIMPL_H

#include <windows.h>

#include "sdk/core/CServerInterface.h"

#include "CDynamicLibrary.h"
#include "CModManagerImpl.h"
#include "sockets/CTCPImpl.h"
#include "xml/CXMLImpl.h"

#define KEY_BACKSPACE   0x08
#define KEY_EXTENDED    0xE0
#define KEY_LEFT        0x4B
#define KEY_RIGHT       0x4D

typedef CNetServer* (*InitNetServerInterface) ( void );

class CServerImpl : public CServerInterface
{
public:
                        CServerImpl         ( void );
                        ~CServerImpl        ( void );

    CNetServer*         GetNetwork          ( void );
    CModManager*        GetModManager       ( void );
    CTCP*               GetTCP              ( void );
    CXML*               GetXML              ( void );

    int                 Run                 ( int iArgumentCount, char* szArguments [] );

private:
    void                MainLoop            ( void );

    bool                IsKeyPressed        ( int iKey );
    void                WaitForKey          ( int iKey );

    void                ShowInfoTag         ( char* szTag );
    void                HandleInput         ( void );

    CDynamicLibrary     m_NetworkLibrary;
    CNetServer*         m_pNetwork;
    CModManagerImpl*    m_pModManager;
    CTCPImpl*           m_pTCP;
    CXMLImpl*           m_pXML;

    bool                m_bRequestedQuit;

    char                m_szInputBuffer [255];
    unsigned int        m_uiInputCount;

    char                m_szTag [80];

    HANDLE              m_hConsole;
    CHAR_INFO           m_ScrnBuffer [256];
};

#endif
