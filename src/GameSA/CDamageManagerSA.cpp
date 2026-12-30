/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CDamageManagerSA.cpp
*  PURPOSE:		Vehicle damage manager
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"

BYTE CDamageManagerSA::GetEngineStatus (  )
{
	DEBUG_TRACE("BYTE CDamageManagerSA::GetEngineStatus (  )");
	return internalInterface->bEngineStatus;
}

VOID CDamageManagerSA::SetEngineStatus ( BYTE bEngineState )
{
	DEBUG_TRACE("VOID CDamageManagerSA::SetEngineStatus ( BYTE bEngineState )");
	if(bEngineState > 250) bEngineState = 250;
	internalInterface->bEngineStatus = bEngineState;
}

BYTE CDamageManagerSA::GetDoorStatus ( eDoors bDoor )
{
	DEBUG_TRACE("BYTE CDamageManagerSA::GetDoorStatus ( eDoors bDoor )");
	if(bDoor > MAX_DOORS - 1)
		return NULL;
	else
		return internalInterface->Door[bDoor];
}

VOID CDamageManagerSA::SetDoorStatus ( eDoors bDoor, BYTE bDoorStatus )
{
	DEBUG_TRACE("VOID CDamageManagerSA::SetDoorStatus ( eDoors bDoor, BYTE bDoorStatus )");
	if(bDoor <= MAX_DOORS - 1)
		internalInterface->Door[bDoor] = bDoorStatus;
}

BYTE CDamageManagerSA::GetWheelStatus ( eWheels bWheel )
{
	DEBUG_TRACE("BYTE CDamageManagerSA::GetWheelStatus ( eWheels bWheel )");
	if(bWheel > MAX_WHEELS - 1)
		return NULL;
	else
		return internalInterface->Wheel[bWheel];
}

VOID CDamageManagerSA::SetWheelStatus ( eWheels bWheel, BYTE bTireStatus )
{
	DEBUG_TRACE("VOID CDamageManagerSA::SetWheelStatus ( eWheels bWheel, BYTE bTireStatus )");
	if(bWheel <= MAX_WHEELS - 1)
		internalInterface->Wheel[bWheel] = bTireStatus;
}

BYTE CDamageManagerSA::GetPanelStatus ( BYTE bPanel )
{
	DEBUG_TRACE("BYTE CDamageManagerSA::GetPanelStatus ( BYTE bPanel )");
	DWORD dwFunction = FUNC_GetPanelStatus;
	DWORD dwPointer = (DWORD)internalInterface;
	BYTE bReturn = 0;
	DWORD dwPanel = bPanel;

	_asm
	{
		mov		ecx, dwPointer
		push	dwPanel
		call	dwFunction
		mov		bReturn, al
	}

	return bReturn;
}

BYTE CDamageManagerSA::GetLightStatus ( BYTE bLight )
{
	DEBUG_TRACE("BYTE CDamageManagerSA::GetLightStatus ( BYTE bLight )");
	DWORD dwFunction = FUNC_GetLightStatus;
	DWORD dwPointer = (DWORD)internalInterface;
	BYTE bReturn = 0;
	DWORD dwLight = bLight;
	_asm
	{
		mov		ecx, dwPointer
		push	dwLight
		call	dwFunction
		mov		bReturn, al
	}
	return bReturn;
}

VOID CDamageManagerSA::FuckCarCompletely ( BOOL bKeepWheels )
{
	DEBUG_TRACE("VOID CDamageManagerSA::FuckCarCompletely ( BOOL bKeepWheels )");
	DWORD dwFunc = FUNC_FuckCarCompletely;
	DWORD dwPointer = (DWORD)internalInterface;
	_asm
	{
		mov		ecx, dwPointer
		push	bKeepWheels
		call	dwFunc
	}	
}