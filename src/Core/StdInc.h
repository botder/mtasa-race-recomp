/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        StdInc.h
*  PURPOSE:     Common includes
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#pragma once

// Pragmas
#pragma warning (disable:4995)
#pragma warning (disable:4244)

#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <windowsx.h>
#include <winsock.h>
#include <mmsystem.h>
#include <commdlg.h>
#include <d3d9.h>
#include <d3dx9.h>
#include <stdio.h>
#include <shlwapi.h>
#include <tchar.h>
#include <time.h>

#include <string>
#include <list>

#include <CEGUI.h>
#include <renderers/directx9GUIRenderer/d3d9renderer.h>


#include "UtilityMacros.h"

#define BLUE_VERSION_STRING     "Multi Theft Auto 1.1.2 (with server browser fix)\nCopyright (C) 2003 - 2008 Multi Theft Auto"

// SDK includes
#include <game/CGame.h>
#define __MULTIPLAYER_GAME_INTERFACE     // the same interfaces as in game/CGame.h, but incomplete
class CCivilianPed;
class CPlayerPed;
class CCheckpoint;
#include <multiplayer/CMultiplayer.h>
#include <net/CNet.h>

#include <gui/CGUI.h>
#include "d3d/include/CD3DMGE_D3D9.h"

// Core-level includes
#include "ASEQuery.h"
#include "CBinds.h"
#include "CChat.h"
#include "CClientVariables.h"
#include "CCommandFuncs.h"
#include "CCommands.h"
#include "CConfig.h"
#include "CConsole.h"
#include "CConsoleHistory.h"
#include "CCore.h"
#include "CCredits.h"
#include "CCriticalSection.h"
#include "CDirect3DData.h"
#include "CDirect3DEvents9.h"
#include "CDirect3DHookManager.h"
#include "CDirectInputEvents8.h"
#include "CDirectInputHookManager.h"
#include "CExceptionInformation_Impl.h"
#include "CFilePathTranslator.h"
#include "MtaPath.h"
#include "CFileSystemHook.h"
#include "CGraphics.h"
#include "CLocalGUI.h"
#include "CLogger.h"
#include "CMainMenu.h"
#include "CMessageLoopHook.h"
#include "CModManager.h"
#include "CModuleLoader.h"
#include "CPEHookUtils.h"
#include "CProxyDirect3D9.h"
#include "CProxyDirect3DDevice9.h"
#include "CProxyDirectInput8.h"
#include "CProxyDirectInputDevice8.h"
#include "CQuickConnect.h"
#include "CResManager.h"
#include "CServerBrowser.h"
#include "CServerList.h"
#include "CSetCursorPosHook.h"
#include "CSettings.h"
#include "CrashHandler.h"
#include "model/CModelManager.h"
#include "model/CModelObjectManager.h"
#include "tracking/CTCPManager.h"
#include "XML/CXMLImpl.h"
