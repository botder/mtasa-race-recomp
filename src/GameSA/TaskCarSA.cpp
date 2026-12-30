/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/TaskCarSA.cpp
*  PURPOSE:		Car game tasks
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

// ##############################################################################
// ## Name:    CTaskComplexEnterCar                                    
// ## Purpose: Makes the ped enter the specified vehicle
// ## Notes:   Shouldn't be used directly, use CTaskComplexEnterCarAsDriver or
// ##          CTaskComplexEnterCarAsPassenger instead
// ##############################################################################

// ##############################################################################
// ## Name:    CTaskComplexEnterCarAsDriver                                    
// ## Purpose: Makes the ped enter the specified vehicle
// ##############################################################################

CTaskComplexEnterCarAsDriverSA::CTaskComplexEnterCarAsDriverSA ( CVehicle* pTargetVehicle)
{
	DEBUG_TRACE("CTaskComplexEnterCarAsDriverSA::CTaskComplexEnterCarAsDriverSA(CVehicle* pTargetVehicle)");

 
		this->CreateTaskInterface(sizeof(CTaskComplexEnterCarAsDriverSAInterface));
		DWORD dwFunc = FUNC_CTaskComplexEnterCarAsDriver__Constructor;
		DWORD dwVehiclePtr = (DWORD)((CVehicleSA*)pTargetVehicle)->GetInterface();
		DWORD dwThisInterface = (DWORD)this->GetInterface();

		_asm
		{
			mov		ecx, dwThisInterface
			push	dwVehiclePtr
			call	dwFunc
		}
}


// ##############################################################################
// ## Name:    CTaskComplexEnterCarAsPassenger
// ## Purpose: Makes the ped enter the specified vehicle as a passenger
// ##############################################################################

CTaskComplexEnterCarAsPassengerSA::CTaskComplexEnterCarAsPassengerSA ( CVehicle* pTargetVehicle, const int iTargetSeat, const bool bCarryOnAfterFallingOff )
{
	DEBUG_TRACE("CTaskComplexEnterCarAsPassengerSA::CTaskComplexEnterCarAsPassengerSA(CVehicle* pTargetVehicle)");

 
		this->CreateTaskInterface(sizeof(CTaskComplexEnterCarAsPassengerSAInterface));
		DWORD dwFunc = FUNC_CTaskComplexEnterCarAsPassenger__Constructor;
		DWORD dwVehiclePtr = (DWORD)((CVehicleSA*)pTargetVehicle)->GetInterface ();
		DWORD dwThisInterface = (DWORD)this->GetInterface();

		_asm
		{
			push    edx
			xor     edx, edx
			movzx   edx, bCarryOnAfterFallingOff
			mov		ecx, dwThisInterface
			push    edx
			push    iTargetSeat
			push	dwVehiclePtr
			call	dwFunc
			pop     edx
		}
}

// ##############################################################################
// ## Name:    CTaskComplexEnterBoatAsDriver
// ## Purpose: Makes the ped enter the specified boat as the driver
// ##############################################################################

CTaskComplexEnterBoatAsDriverSA::CTaskComplexEnterBoatAsDriverSA ( CVehicle* pTargetVehicle )
{
	DEBUG_TRACE("CTaskComplexEnterBoatAsDriverSA::CTaskComplexEnterBoatAsDriverSA(CVehicle* pTargetVehicle)");

 
		this->CreateTaskInterface(sizeof(CTaskComplexEnterBoatAsDriverSAInterface));
		DWORD dwFunc = FUNC_CTaskComplexEnterBoatAsDriver__Constructor;
		DWORD dwVehiclePtr = (DWORD)((CVehicleSA*)pTargetVehicle)->GetInterface();
		DWORD dwThisInterface = (DWORD)this->GetInterface();

		_asm
		{
			mov		ecx, dwThisInterface
			push	dwVehiclePtr
			call	dwFunc
		}
}


// ##############################################################################
// ## Name:    CTaskComplexLeaveCar                                    
// ## Purpose: Makes the ped leave a specific vehicle
// ##############################################################################

CTaskComplexLeaveCarSA::CTaskComplexLeaveCarSA( CVehicle* pTargetVehicle, const int iTargetDoor, const int iDelayTime, const bool bSensibleLeaveCar, const bool bForceGetOut )
{
	DEBUG_TRACE("CTaskComplexLeaveCarSA::CTaskComplexLeaveCarSA( CVehicle* pTargetVehicle, const int iTargetDoor, const int iDelayTime, const bool bSensibleLeaveCar, const bool bForceGetOut )");

 
		this->CreateTaskInterface(sizeof(CTaskComplexLeaveCarSAInterface));
		DWORD dwFunc = FUNC_CTaskComplexLeaveCar__Constructor;
		DWORD dwVehiclePtr = (DWORD)((CVehicleSA*)pTargetVehicle)->GetInterface();
		DWORD dwThisInterface = (DWORD)this->GetInterface();

		_asm
		{
			mov		ecx, dwThisInterface
			push    ebx
			xor     ebx, ebx
			movzx   ebx, bForceGetOut
			push    ebx
			movzx   ebx, bSensibleLeaveCar
			push    ebx
			push    iDelayTime
			push    iTargetDoor
			push	dwVehiclePtr
			call	dwFunc
			pop     ebx
		}
}
