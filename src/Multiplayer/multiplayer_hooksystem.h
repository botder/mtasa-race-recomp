/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/multiplayer_hooksystem.h
*  PURPOSE:     Multiplayer module hook system methods
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __MULTIPLAYER_HOOKSYSTEM_INIT
#define __MULTIPLAYER_HOOKSYSTEM_INIT

VOID HookInstallMethod ( DWORD dwInstallAddress, DWORD dwHookFunction );
BOOL HookInstall ( DWORD dwInstallAddress, DWORD dwHookHandler, DWORD* dwHookStorage, int iJmpCodeSize );
BYTE* CreateJump ( DWORD dwJumpAddress, BYTE* ByteArray );

#endif
