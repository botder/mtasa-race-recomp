/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods
*  FILE:        sdk/mod/core.h
*  PURPOSE:     core.dll interfaces as the mods use them
*
*****************************************************************************/

// The offsets come from the calls in the shipped files. "Unknown" entries only keep the vtable layout.
// Named slots follow sdk/core.

#ifndef __MOD_SDK_CORE_H
#define __MOD_SDK_CORE_H

#include "../CMatrix.h"
#include "../xml/CXML.h"
#include "../xml/CXMLAttribute.h"
#include "../xml/CXMLNode.h"

class CClientModelNames;
class CClientModelObjects;
class CCoreInterface;
class CGame;
class CMultiplayer;
class CNet;
struct CExceptionInformation;

typedef void (*PFNCOMMANDHANDLER) ( const char* );
typedef bool (*pfnProcessMessage) ( HWND, UINT, WPARAM, LPARAM );

#define MB_BUTTON_OK 1

class CConsoleInterface
{
public:
    virtual void Echo ( const char* szText ) = 0;
    virtual void Print ( const char* szText ) = 0;
    virtual void Printf ( const char* szFormat, ... ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Show ( void ) = 0;
};

class CCommandsInterface
{
public:
    virtual void Add ( const char* szCommand, PFNCOMMANDHANDLER pfnHandler ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual bool Execute ( const char* szCommandLine ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void DeleteAll ( void ) = 0;
};

class CModManagerInterface
{
public:
    virtual void RequestLoad ( const char* szModName, const char* szArguments ) = 0;
    virtual void RequestLoadDefault ( const char* szArguments ) = 0;
    virtual void RequestUnload ( void ) = 0;
};

class CKeyBindsInterface
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void DoPulse ( void ) = 0;
    virtual void SetHandler ( bool (*pfnHandler) ( void ), bool bUnknown ) = 0;
};

class CGraphicsInterface
{
public:
    virtual void BeginDrawing ( void ) = 0;
    virtual void EndDrawing ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void DrawText ( int iLeft, int iTop, int iRight, int iBottom, unsigned long dwColor, const char* szText, float fScale, unsigned long ulFormat ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void DrawText3D ( float fX, float fY, float fZ, unsigned long dwColor, const char* szText, float fScale ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual unsigned int GetViewportWidth ( void ) = 0;
    virtual unsigned int GetViewportHeight ( void ) = 0;
};

class CCoreInterface
{
public:
    virtual CConsoleInterface* GetConsole ( void ) = 0;
    virtual CCommandsInterface* GetCommands ( void ) = 0;
    virtual CGame* GetGame ( void ) = 0;
    virtual CGraphicsInterface* GetGraphics ( void ) = 0;
    virtual CClientModelNames* GetModelManager ( void ) = 0;
    virtual CModManagerInterface* GetModManager ( void ) = 0;
    virtual CMultiplayer* GetMultiplayer ( void ) = 0;
    virtual CNet* GetNetwork ( void ) = 0;
    virtual CClientModelObjects* GetModelObjectManager ( void ) = 0;
    virtual CXML* GetXML ( void ) = 0;
    virtual void ChatEcho ( const char* szText ) = 0;
    virtual void ChatEchoColor ( const char* szText, unsigned char R, unsigned char G, unsigned char B ) = 0;
    virtual void ChatPrintf ( const char* szFormat, ... ) = 0;
    virtual void ChatPrintfColor ( const char* szFormat, unsigned char R, unsigned char G, unsigned char B, ... ) = 0;
    virtual void SetConnected ( bool bConnected ) = 0;
    virtual void SetOfflineMod ( bool bOffline ) = 0;
    virtual char* GetModInstallRoot ( const char* szModName, char* szBuffer, size_t bufferSize ) = 0;
    virtual void ForceCursorVisible ( bool bVisible ) = 0;
    virtual void SetMessageProcessor ( pfnProcessMessage pfnMessageProcessor ) = 0;
    virtual void ShowMessageBox ( const char* szText, const char* szTitle, unsigned int uiFlags ) = 0;
    virtual void RemoveMessageBox ( void ) = 0;
    virtual void HideMainMenu ( void ) = 0;
    virtual void SaveNick ( const char* szNick ) = 0;
};

class CClientBase
{
public:
    virtual void ClientInitialize ( const char* szArguments, CCoreInterface* pCore ) = 0;
    virtual void ClientShutdown ( void ) = 0;
    virtual void PreFrameExecutionHandler ( void ) = 0;
    virtual void PostFrameExecutionHandler ( void ) = 0;
    virtual bool ProcessCommand ( const char* szCommandLine ) = 0;
    virtual bool HandleException ( CExceptionInformation* pExceptionInformation ) = 0;
};

#endif
