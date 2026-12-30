// Slim interfaces of core.dll as the map editor uses them.
// The offsets come from the calls in the shipped file. "Unknown" entries only keep the vtable layout.

#ifndef __EDITOR_SDK_CORE_H
#define __EDITOR_SDK_CORE_H

#include "CMatrix.h"

class CClientModelNames;
class CClientModelObjects;
class CCommandsInterface;
class CConsoleInterface;
class CCoreInterface;
class CGame;
class CGraphicsInterface;
class CKeyBindsInterface;
class CModManagerInterface;
class CMultiplayer;
class CXML;
class CXMLAttribute;
class CXMLAttributes;
class CXMLFile;
class CXMLNode;

class CConsoleInterface
{
public:
    virtual void Echo ( const char* szText ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Printf ( const char* szFormat, ... ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Show ( void ) = 0;
};

class CCommandsInterface
{
public:
    virtual void Add ( const char* szCommand, void (*pfnHandler) ( const char* szParameters ) ) = 0;
};

class CModManagerInterface
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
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

class CXMLAttribute
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual char* GetValue ( char* szBuffer, unsigned int uiSize ) = 0;
};

class CXMLAttributes
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual CXMLAttribute* Find ( const char* szName ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual CXMLAttribute* Create ( const char* szName, const char* szValue ) = 0;
};

class CXMLNode
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual CXMLNode* CreateSubNode ( const char* szTagName ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual unsigned int GetSubNodeCount ( void ) = 0;
    virtual CXMLNode* GetSubNode ( unsigned int uiIndex ) = 0;
    virtual CXMLNode* FindSubNode ( const char* szTagName, unsigned int uiIndex ) = 0;
    virtual CXMLAttributes* GetAttributes ( void ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual char* GetTagName ( char* szBuffer, unsigned int uiSize ) = 0;
    virtual bool GetTagContent ( char* szBuffer, unsigned int uiSize ) = 0;
    virtual bool GetTagContent ( bool& bContent ) = 0;
    virtual bool GetTagContent ( int& iContent ) = 0;
    virtual bool GetTagContent ( unsigned int& uiContent ) = 0;
    virtual bool GetTagContent ( float& fContent ) = 0;
    virtual void SetTagContent ( const char* szContent ) = 0;
    virtual void SetTagContent ( bool bContent ) = 0;
    virtual void SetTagContent ( int iContent ) = 0;
    virtual void SetTagContent ( unsigned int uiContent ) = 0;
    virtual void SetTagContent ( float fContent ) = 0;
    virtual void SetTagContentf ( const char* szFormat, ... ) = 0;
};

class CXMLFile
{
public:
    virtual ~CXMLFile ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual bool Parse ( void ) = 0;
    virtual bool Write ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual CXMLNode* CreateRootNode ( const char* szTagName ) = 0;
    virtual CXMLNode* GetRootNode ( void ) = 0;
};

class CXML
{
public:
    virtual CXMLFile* CreateXML ( const char* szFilename ) = 0;
};

class CCoreInterface
{
public:
    virtual CConsoleInterface* GetConsole ( void ) = 0;
    virtual CCommandsInterface* GetCommands ( void ) = 0;
    virtual CGame* GetGame ( void ) = 0;
    virtual CGraphicsInterface* GetGraphics ( void ) = 0;
    virtual CClientModelNames* GetModelNames ( void ) = 0;
    virtual CModManagerInterface* GetModManager ( void ) = 0;
    virtual CMultiplayer* GetMultiplayer ( void ) = 0;
    virtual CKeyBindsInterface* GetKeyBinds ( void ) = 0;
    virtual CClientModelObjects* GetModelObjects ( void ) = 0;
    virtual CXML* GetXML ( void ) = 0;
    virtual void Unknown28 ( void ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual void ConsolePrintf ( const char* szFormat, ... ) = 0;
    virtual void Unknown34 ( void ) = 0;
    virtual void Unknown38 ( bool bUnknown ) = 0;
    virtual void Unknown3C ( bool bUnknown ) = 0;
    virtual int GetModPath ( const char* szModName, char* szBuffer, unsigned int uiSize ) = 0;
    virtual void Unknown44 ( void ) = 0;
    virtual void SetMessageHandler ( bool (*pfnHandler) ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam ) ) = 0;
    virtual void Unknown4C ( void ) = 0;
    virtual void Unknown50 ( void ) = 0;
    virtual void Unknown54 ( void ) = 0;
};

#endif
