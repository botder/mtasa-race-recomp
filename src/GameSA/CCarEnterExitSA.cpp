/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CCarEnterExitSA.cpp
*  PURPOSE:		Car enter and exit handler
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

bool CCarEnterExitSA::GetNearestCarDoor ( CPed * pPed, CVehicle * pVehicle, CVector * pVector, int * pDoor )
{
	DEBUG_TRACE("bool CCarEnterExitSA::GetNearestCarDoor ( CPed * pPed, CVehicle * pVehicle, CVector * pVector, int * pDoor )");
	DWORD dwFunc = FUNC_GetNearestCarDoor;
	CEntitySAInterface * pPedInterface = ((CPedSA *)pPed)->GetInterface ();
	CEntitySAInterface * pVehicleInterface = ((CVehicleSA *)pVehicle)->GetInterface ();
	bool bReturn = false;
	_asm
	{
		push	pDoor
		push	pVector
		push	pVehicleInterface
		push	pPedInterface
		call	dwFunc
		add		esp, 0x10
		mov		bReturn, al
	}
	return bReturn;
}

bool CCarEnterExitSA::GetNearestCarPassengerDoor ( CPed * pPed, CVehicle * pVehicle, CVector * pVector, int * pDoor, bool bUnknown, bool bUnknown2, bool bCheckIfRoomToGetIn )
{
	DEBUG_TRACE("bool CCarEnterExitSA::GetNearestCarPassengerDoor ( CPed * pPed, CVehicle * pVehicle, CVector * pVector, int * pDoor, bool bUnknown, bool bUnknown2, bool bCheckIfRoomToGetIn )");
	DWORD dwFunc = FUNC_GetNearestCarPassengerDoor;
	CEntitySAInterface * pPedInterface = ((CPedSA *)pPed)->GetInterface ();
	CEntitySAInterface * pVehicleInterface = ((CVehicleSA *)pVehicle)->GetInterface ();
	bool bReturn = false;
	_asm
	{
		push	ebx
		xor		ebx, ebx
		mov		bl, bCheckIfRoomToGetIn
		push	ebx
		mov		bl, bUnknown2
		push	ebx
		mov		bl, bUnknown
		push	ebx
		push	pDoor
		push	pVector
		push	pVehicleInterface
		push	pPedInterface
		call	dwFunc
		add		esp, 0x1C
		mov		bReturn, al
		pop		ebx
	}
	return bReturn;
}