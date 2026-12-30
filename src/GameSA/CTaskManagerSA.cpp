/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        game_sa/CTaskManagerSA.cpp
*  PURPOSE:     Task manager
*  DEVELOPERS:  Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

void CTaskManagerSA::SetTask(CTaskSA* pTaskPrimary, const int iTaskPriority, const bool bForceNewTask)
{
	DEBUG_TRACE("void CTaskManagerSA::SetTask(CTask* pTaskPrimary, const int iTaskPriority, const bool bForceNewTask)");
    
	DWORD dwFunc = FUNC_SetTask;
    CTaskSAInterface * taskInterface = NULL;
    taskInterface = pTaskPrimary->GetInterface();

	DWORD dwInterface = (DWORD)this->GetInterface();
	_asm
	{
		xor		eax, eax
		movzx	eax, bForceNewTask
		push	eax
		push	iTaskPriority
		push	taskInterface
		mov		ecx, dwInterface
		call	dwFunc
	}    
}

CTask* CTaskManagerSA::GetTask(const int iTaskPriority)
{
    //_asm int 3
	DEBUG_TRACE("CTask* CTaskManagerSA::GetTask(const int iTaskPriority)");
    CTaskManagerSAInterface * pTaskManagerInterface = this->GetInterface();
    return m_pTaskManagementSystem->GetTask ( pTaskManagerInterface->m_tasks[iTaskPriority] );
}

CTask* CTaskManagerSA::GetActiveTask()
{
	DEBUG_TRACE("CTask* CTaskManagerSA::GetActiveTask()");
	DWORD dwFunc = FUNC_GetActiveTask;
	DWORD dwReturn = 0;
    DWORD dwThis = (DWORD)this->GetInterface();
	_asm
	{
        mov     ecx, dwThis
		call	dwFunc
		mov		dwReturn, eax
	}

    CTaskSAInterface * pActiveTask = (CTaskSAInterface *)dwReturn;
    if ( dwReturn )
        return m_pTaskManagementSystem->GetTask ( (CTaskSAInterface *)dwReturn );
    else
        return NULL;
}

CTask* CTaskManagerSA::GetSimplestActiveTask()
{
	DEBUG_TRACE("CTask* CTaskManagerSA::GetSimplestActiveTask()");
	DWORD dwFunc = FUNC_GetSimplestActiveTask;
	DWORD dwReturn = 0;

	_asm
	{
		call	dwFunc
		mov		dwReturn, eax
	}

	return m_pTaskManagementSystem->GetTask ( (CTaskSAInterface *)dwReturn );
}

CTask* CTaskManagerSA::GetSimplestTask(const int iPriority)
{
	DEBUG_TRACE("CTask* CTaskManagerSA::GetSimplestTask(const int iPriority)");
	DWORD dwFunc = FUNC_GetSimplestTask;
	DWORD dwReturn = 0;
	_asm
	{
		push	iPriority
		call	dwFunc
		mov		dwReturn, eax
	}

	return m_pTaskManagementSystem->GetTask ( (CTaskSAInterface *)dwReturn );
}

CTask* CTaskManagerSA::FindActiveTaskByType(const int iTaskType)
{
	DEBUG_TRACE("CTask* CTaskManagerSA::FindActiveTaskByType(const int iTaskType)");
	DWORD dwFunc = FUNC_FindActiveTaskByType;
	DWORD dwReturn = 0;
	_asm
	{
		push	iTaskType
		call	dwFunc
		mov		dwReturn, eax
	}

	return m_pTaskManagementSystem->GetTask ( (CTaskSAInterface *)dwReturn );
}

CTask* CTaskManagerSA::FindTaskByType(const int iPriority, const int iTaskType)
{
	DEBUG_TRACE("CTask* CTaskManagerSA::FindTaskByType(const int iPriority, const int iTaskType)");
	DWORD dwFunc = FUNC_FindTaskByType;
	DWORD dwReturn = 0;
	_asm
	{
		push	iTaskType
		push	iPriority
		call	dwFunc
		mov		dwReturn, eax
	}

	return m_pTaskManagementSystem->GetTask ( (CTaskSAInterface *)dwReturn );
}

void CTaskManagerSA::SetTaskSecondary(CTaskSA* pTaskSecondary, const int iType)
{
	DEBUG_TRACE("void CTaskManagerSA::SetTaskSecondary(CTask* pTaskSecondary, const int iType)");
	DWORD dwFunc = FUNC_SetTaskSecondary;
	CTaskSAInterface * taskInterface = NULL;
    taskInterface = pTaskSecondary->GetInterface();
	DWORD dwInterface = (DWORD)this->GetInterface();
	_asm
	{
		push	iType
		push	taskInterface
        mov		ecx, dwInterface
		call	dwFunc
	}
}

/**
 * \todo Convert to our tasks not gta's (same above too)
 */
CTask* CTaskManagerSA::GetTaskSecondary(const int iType)
{
	DEBUG_TRACE("CTask* CTaskManagerSA::GetTaskSecondary(const int iType)");
    if ( iType < TASK_SECONDARY_MAX )
        return m_pTaskManagementSystem->GetTask ( this->GetInterface()->m_tasksSecondary[iType] );
    else
        return NULL;
}

bool CTaskManagerSA::HasTaskSecondary(const CTask* pTaskSecondary)
{
    _asm int 3
	DEBUG_TRACE("bool CTaskManagerSA::HasTaskSecondary(const CTask* pTaskSecondary)");
	DWORD dwFunc = FUNC_HasTaskSecondary;
	bool bReturn = false;
	_asm
	{
		push	pTaskSecondary
		call	dwFunc
		mov		bReturn, al
	}
	return bReturn;
}

void CTaskManagerSA::ClearTaskEventResponse()
{
	DEBUG_TRACE("void CTaskManagerSA::ClearTaskEventResponse()");
	DWORD dwFunc = FUNC_ClearTaskEventResponse;
	_asm
	{
		call	dwFunc
	}
}

CTaskSimpleCarSetPedInAsDriver * CTaskManagerSA::CreateTaskSimpleCarSetPedInAsDriver ( CVehicle * pTargetVehicle )
{
	DEBUG_TRACE("CTaskSimpleCarSetPedInAsDriver * CTaskManagerSA::CreateTaskSimpleCarSetPedInAsDriver ( CVehicle * pTargetVehicle )");
	CTaskSimpleCarSetPedInAsDriverSA * pTask = new CTaskSimpleCarSetPedInAsDriverSA ( pTargetVehicle, NULL );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskSimpleCarSetPedInAsPassenger * CTaskManagerSA::CreateTaskSimpleCarSetPedInAsPassenger ( CVehicle * pTargetVehicle, int iTargetDoor )
{
	DEBUG_TRACE("CTaskSimpleCarSetPedInAsPassenger * CTaskManagerSA::CreateTaskSimpleCarSetPedInAsPassenger ( CVehicle * pTargetVehicle, int iTargetDoor )");
	CTaskSimpleCarSetPedInAsPassengerSA * pTask = new CTaskSimpleCarSetPedInAsPassengerSA ( pTargetVehicle, iTargetDoor, NULL );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskSimpleCarSetPedOut * CTaskManagerSA::CreateTaskSimpleCarSetPedOut ( CVehicle * pTargetVehicle, int iTargetDoor, bool bSwitchOffEngine )
{
	DEBUG_TRACE("CTaskSimpleCarSetPedOut * CTaskManagerSA::CreateTaskSimpleCarSetPedOut ( CVehicle * pTargetVehicle, int iTargetDoor, bool bSwitchOffEngine )");
	CTaskSimpleCarSetPedOutSA * pTask = new CTaskSimpleCarSetPedOutSA ( pTargetVehicle, iTargetDoor, bSwitchOffEngine );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskComplexWanderStandard * CTaskManagerSA::CreateTaskComplexWanderStandard ( const int iMoveState, const unsigned char iDir, const bool bWanderSensibly )
{
	DEBUG_TRACE("CTaskComplexWanderStandard * CTaskManagerSA::CreateTaskComplexWanderStandard ( const int iMoveState, const unsigned char iDir, const bool bWanderSensibly )");
	CTaskComplexWanderStandardSA * pTask = new CTaskComplexWanderStandardSA ( iMoveState, iDir, bWanderSensibly );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskComplexEnterCarAsDriver * CTaskManagerSA::CreateTaskComplexEnterCarAsDriver ( CVehicle * pTargetVehicle )
{
	DEBUG_TRACE("CTaskComplexEnterCarAsDriver * CTaskManagerSA::CreateTaskComplexEnterCarAsDriver ( CVehicle * pTargetVehicle )");
	CTaskComplexEnterCarAsDriverSA * pTask = new CTaskComplexEnterCarAsDriverSA ( pTargetVehicle );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskComplexEnterCarAsPassenger * CTaskManagerSA::CreateTaskComplexEnterCarAsPassenger ( CVehicle * pTargetVehicle, const int iTargetSeat, const bool bCarryOnAfterFallingOff )
{
	DEBUG_TRACE("CTaskComplexEnterCarAsPassenger * CTaskManagerSA::CreateTaskComplexEnterCarAsPassenger ( CVehicle * pTargetVehicle, const int iTargetSeat, const bool bCarryOnAfterFallingOff )");
	CTaskComplexEnterCarAsPassengerSA * pTask = new CTaskComplexEnterCarAsPassengerSA ( pTargetVehicle, iTargetSeat, bCarryOnAfterFallingOff );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskComplexEnterBoatAsDriver * CTaskManagerSA::CreateTaskComplexEnterBoatAsDriver ( CVehicle * pTargetVehicle )
{
	DEBUG_TRACE("CTaskComplexEnterBoatAsDriver * CTaskManagerSA::CreateTaskComplexEnterBoatAsDriver ( CVehicle * pTargetVehicle )");
	CTaskComplexEnterBoatAsDriverSA * pTask = new CTaskComplexEnterBoatAsDriverSA ( pTargetVehicle );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskComplexLeaveCar * CTaskManagerSA::CreateTaskComplexLeaveCar ( CVehicle * pTargetVehicle, const int iTargetDoor, const int iDelayTime, const bool bSensibleLeaveCar, const bool bForceGetOut )
{
	DEBUG_TRACE("CTaskComplexLeaveCar * CTaskManagerSA::CreateTaskComplexLeaveCar ( CVehicle * pTargetVehicle, const int iTargetDoor, const int iDelayTime, const bool bSensibleLeaveCar, const bool bForceGetOut )");
	CTaskComplexLeaveCarSA * pTask = new CTaskComplexLeaveCarSA ( pTargetVehicle, iTargetDoor, iDelayTime, bSensibleLeaveCar, bForceGetOut );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskSimpleDuck * CTaskManagerSA::CreateTaskSimpleDuck ( eDuckControlTypes nDuckControl, unsigned short nLengthOfDuck, short nUseShotsWhizzingEvents )
{
	DEBUG_TRACE("CTaskSimpleDuck * CTaskManagerSA::CreateTaskSimpleDuck ( eDuckControlTypes nDuckControl, unsigned short nLengthOfDuck, short nUseShotsWhizzingEvents )");
	CTaskSimpleDuckSA * pTask = new CTaskSimpleDuckSA ( nDuckControl, nLengthOfDuck, nUseShotsWhizzingEvents );
	m_pTaskManagementSystem->AddTask ( pTask );
	return pTask;
}

CTaskManagerSA::CTaskManagerSA(CTaskManagerSAInterface * taskManagerInterface, CPed * ped)
{
	DEBUG_TRACE("CTaskManagerSA::CTaskManagerSA(CTaskManagerSAInterface * taskManagerInterface, CPed * ped)");
	this->ped = ped;
	this->internalInterface = taskManagerInterface;
    this->m_pTaskManagementSystem = (CTaskManagementSystemSA *)(pGame->GetTaskManagementSystem());
}
