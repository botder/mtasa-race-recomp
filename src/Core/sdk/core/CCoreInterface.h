/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        sdk/core/CCoreInterface.h
*  PURPOSE:     Core interface, the one a mod gets
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCOREINTERFACE_H
#define __CCOREINTERFACE_H

#include <windows.h>
#include "CCommandsInterface.h"
#include "CConsoleInterface.h"
#include "CGraphicsInterface.h"
#include "CModManagerInterface.h"

class CGame;
class CModelManagerInterface;
class CModelObjectManagerInterface;
class CMultiplayer;
class CNet;
class CXML;

typedef bool ( *pfnProcessMessage ) ( HWND, UINT, WPARAM, LPARAM );

class CCoreInterface
{
public:
    virtual CConsoleInterface*              GetConsole              ( void ) = 0;
    virtual CCommandsInterface*             GetCommands             ( void ) = 0;
    virtual CGame*                          GetGame                 ( void ) = 0;
    virtual CGraphicsInterface*             GetGraphics             ( void ) = 0;
    virtual CModelManagerInterface*         GetModelManager         ( void ) = 0;
    virtual CModManagerInterface*           GetModManager           ( void ) = 0;
    virtual CMultiplayer*                   GetMultiplayer          ( void ) = 0;
    virtual CNet*                           GetNetwork              ( void ) = 0;
    virtual CModelObjectManagerInterface*   GetModelObjectManager   ( void ) = 0;
    virtual CXML*                           GetXML                  ( void ) = 0;

    virtual void                            ChatEcho                ( const char* szText ) = 0;
    virtual void                            ChatEchoColor           ( const char* szText, unsigned char R, unsigned char G, unsigned char B ) = 0;
    virtual void                            ChatPrintf              ( const char* szFormat, ... ) = 0;
    virtual void                            ChatPrintfColor         ( const char* szFormat, unsigned char R, unsigned char G, unsigned char B, ... ) = 0;

    virtual void                            SetConnected            ( bool bConnected ) = 0;
    virtual void                            SetOfflineMod           ( bool bOffline ) = 0;
    virtual char*                           GetModInstallRoot       ( const char* szModName, char* szBuffer, size_t bufferSize ) = 0;
    virtual void                            ForceCursorVisible      ( bool bVisible ) = 0;
    virtual void                            SetMessageProcessor     ( pfnProcessMessage pfnMessageProcessor ) = 0;
    virtual void                            ShowMessageBox          ( const char* szText, const char* szTitle, bool bOkButton ) = 0;
    virtual void                            RemoveMessageBox        ( void ) = 0;
    virtual void                            HideMainMenu            ( void ) = 0;
    virtual void                            SaveNick                ( const char* szNick ) = 0;
};

#endif
