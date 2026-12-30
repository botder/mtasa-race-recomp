/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCore.h
*  PURPOSE:     Core class
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCORE_H
#define __CCORE_H

#include <core/CCoreInterface.h>
#include "CModuleLoader.h"
#include "CSingleton.h"

class CBinds;
class CClientVariables;
class CCommands;
class CDirect3DData;
class CDirect3DHookManager;
class CDirectInputHookManager;
class CFileSystemHook;
class CGraphics;
class CGUIMessageBox;
class CLocalGUI;
class CLogger;
class CMessageLoopHook;
class CModelManager;
class CModelObjectManager;
class CModManager;
class CResManager;
class CSetCursorPosHook;
class CTCPManager;
class CXMLImpl;

class CCore : public CCoreInterface, public CSingleton < CCore >
{
public:
                                    CCore                   ( void );
                                    ~CCore                  ( void );

    // Subsystems (query)
    CConsoleInterface*              GetConsole              ( void );
    CCommandsInterface*             GetCommands             ( void );
    CGame*                          GetGame                 ( void );
    CGraphicsInterface*             GetGraphics             ( void );
    CModelManagerInterface*         GetModelManager         ( void );
    CModManagerInterface*           GetModManager           ( void );
    CMultiplayer*                   GetMultiplayer          ( void );
    CNet*                           GetNetwork              ( void );
    CModelObjectManagerInterface*   GetModelObjectManager   ( void );
    CXML*                           GetXML                  ( void );

    // Chat
    void                            ChatEcho                ( const char* szText );
    void                            ChatEchoColor           ( const char* szText, unsigned char R, unsigned char G, unsigned char B );
    void                            ChatPrintf              ( const char* szFormat, ... );
    void                            ChatPrintfColor         ( const char* szFormat, unsigned char R, unsigned char G, unsigned char B, ... );

    // Net and mod
    void                            SetConnected            ( bool bConnected );
    void                            SetOfflineMod           ( bool bOffline );
    bool                            IsOfflineMod            ( void )                    { return m_bIsOfflineMod; }

    const char*                     GetInstallRoot          ( void );
    char*                           GetModInstallRoot       ( const char* szModName, char* szBuffer, size_t bufferSize );

    // GUI
    void                            ForceCursorVisible      ( bool bVisible );
    void                            SetMessageProcessor     ( pfnProcessMessage pfnMessageProcessor );
    void                            ShowMessageBox          ( const char* szText, const char* szTitle, bool bOkButton );
    void                            RemoveMessageBox        ( void );
    void                            HideMainMenu            ( void );
    void                            SaveNick                ( const char* szNick );

    pfnProcessMessage               GetClientMessageProcessor   ( void )                                    { return m_pfnMessageProcessor; }
    void                            SetClientMessageProcessor   ( pfnProcessMessage pfnMessageProcessor )   { m_pfnMessageProcessor = pfnMessageProcessor; }

    // Module interfaces
    void                            CreateGame              ( void );
    void                            CreateMultiplayer       ( void );
    void                            CreateNetwork           ( void );

    void                            DestroyGame             ( void );
    void                            DestroyMultiplayer      ( void );
    void                            DestroyNetwork          ( void );

    // Pulse event
    void                            DoPreFramePulse         ( void );
    void                            DoPostFramePulse        ( void );

    // Commands and nicknames
    void                            RegisterCommands        ( void );
    bool                            IsValidNick             ( const char* szNick );

private:
    CClientVariables*               m_pClientVariables;         // +0x04
    CBinds*                         m_pBinds;                   // +0x08
    CLocalGUI*                      m_pLocalGUI;                // +0x0c
    CGraphics*                      m_pGraphics;                // +0x10
    CCommands*                      m_pCommands;                // +0x14
    CDirect3DData*                  m_pDirect3DData;            // +0x18
    CXMLImpl*                       m_pXML;                     // +0x1c
    CMessageLoopHook*               m_pMessageLoopHook;         // +0x20
    CDirectInputHookManager*        m_pDirectInputHookManager;  // +0x24
    CDirect3DHookManager*           m_pDirect3DHookManager;     // +0x28
    CFileSystemHook*                m_pFileSystemHook;          // +0x2c
    CSetCursorPosHook*              m_pSetCursorPosHook;        // +0x30
    CTCPManager*                    m_pTCPManager;              // +0x34

    CModuleLoader                   m_GameModule;               // +0x38
    CModuleLoader                   m_MultiplayerModule;        // +0x3c
    CModuleLoader                   m_NetModule;                // +0x40

    CModManager*                    m_pModManager;              // +0x44
    CResManager*                    m_pResManager;              // +0x48

    CGame*                          m_pGame;                    // +0x4c
    CNet*                           m_pNet;                     // +0x50
    CMultiplayer*                   m_pMultiplayer;             // +0x54

    CLogger*                        m_pLogger;                  // +0x58

    bool                            m_bFirstFrame;              // +0x5c
    bool                            m_bIsOfflineMod;            // +0x5d

    pfnProcessMessage               m_pfnMessageProcessor;      // +0x60
    CGUIMessageBox*                 m_pMessageBox;              // +0x64

    char                            m_szUnused [ 156 ];         // +0x68, never accessed
    char                            m_szInstallRoot [ MAX_PATH ];   // +0x104
};

#endif
