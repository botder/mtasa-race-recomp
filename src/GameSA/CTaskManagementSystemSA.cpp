/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        game_sa/CTaskManagementSystemSA.cpp
*  PURPOSE:     Task management system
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

VOID HOOK_CTask_Operator_Delete();
DWORD STORE_CTask_Operator_Delete = 0;
CTaskSAInterface * pTempTaskInterface = 0;

STaskListItem TaskList [ MAX_TASKS ];

CTaskManagementSystemSA::CTaskManagementSystemSA ( void )
{
	DEBUG_TRACE("CTaskManagementSystemSA::CTaskManagementSystemSA ( void )");
    for ( int i = 0; i < MAX_TASKS; i++ )
    {
        TaskList [ i ].pTask = NULL;
        TaskList [ i ].taskInterface = NULL;
    }

    // Install our hook used to delete our tasks when GTA does
    HookInstall ( FUNC_CTask_Operator_Delete, (DWORD)HOOK_CTask_Operator_Delete, &STORE_CTask_Operator_Delete, 6 );
}

CTask * CTaskManagementSystemSA::AddTask ( CTaskSA * pTask )
{
	DEBUG_TRACE("CTask * CTaskManagementSystemSA::AddTask ( CTaskSA * pTask )");
    for ( int i = 0; i < MAX_TASKS; i++ )
    {
        STaskListItem * pListItem = &TaskList [ i ];

        // Do we have it already?
        if ( pListItem->pTask == (CTask *)pTask )
            break;

        if ( pListItem->taskInterface == NULL )
        {
            pListItem->pTaskSA = pTask;
            pListItem->pTask = NULL;
            pListItem->taskInterface = pTask->GetInterface ();
            OutputDebugString ( "Actually Added Task\n" );
            break;
        }
    }
    return pTask;
}

void CTaskManagementSystemSA::RemoveTask ( CTaskSAInterface * pTaskInterface )
{
	DEBUG_TRACE("void CTaskManagementSystemSA::RemoveTask ( CTaskSAInterface * pTaskInterface )");
    for ( int i = 0; i < MAX_TASKS; i++ )
    {
        if ( TaskList [ i ].taskInterface == pTaskInterface )
        {
            if ( TaskList [ i ].pTask )
                TaskList [ i ].pTask->DestroyJustThis ();

            CTaskSA * pTaskSA = TaskList [ i ].pTaskSA;
            TaskList [ i ].pTask = NULL;
            TaskList [ i ].pTaskSA = NULL;
            TaskList [ i ].taskInterface = NULL;
            if ( pTaskSA )
                pTaskSA->DestroyJustThis ();

            OutputDebugString ( "Actually Removed Task\n" );
            return;
        }
    }
}

CTask * CTaskManagementSystemSA::GetTask ( CTaskSAInterface * pTaskInterface )
{
	DEBUG_TRACE("CTask * CTaskManagementSystemSA::GetTask ( CTaskSAInterface * pTaskInterface )");
    // Return NULL if we got passed NULL
    if ( pTaskInterface == 0 ) return NULL;

    for ( int i = 0; i < MAX_TASKS; i++ )
    {
        STaskListItem * pListItem = &TaskList [ i ];

        if ( pListItem->taskInterface == pTaskInterface && ( pListItem->pTask || pListItem->pTaskSA ) )
        {
            // Yes it has existed before, return it
            if ( pListItem->pTask )
                return pListItem->pTask;
            else if ( pListItem->pTaskSA )
                return pListItem->pTaskSA;
        }
    }

    // its not existed before, lets create the task
    int iTaskType = 9999;
    DWORD dwFunc = pTaskInterface->VTBL->GetTaskType;
    if ( dwFunc && dwFunc != 0x82263A )
    {
        _asm
        {
            mov     ecx, pTaskInterface
            call    dwFunc
            mov     iTaskType, eax
        }
    }

    CTask * pTask = CreateAppropriateTask ( pTaskInterface, iTaskType );
    CTaskComplexWanderStandardSA * pWander = new CTaskComplexWanderStandardSA ( pTaskInterface );

    // Add it to our list, this fills every free entry
    for ( int i = 0; i < MAX_TASKS; i++ )
    {
        STaskListItem * pListItem = &TaskList [ i ];

        if ( pListItem->taskInterface == NULL )
        {
            pListItem->pTask = pTask;
            pListItem->pTaskSA = NULL;
            pListItem->taskInterface = pTaskInterface;
        }
    }
    return pTask;
}

CTask * CTaskManagementSystemSA::CreateAppropriateTask ( CTaskSAInterface * pTaskInterface, int iTaskType )
{
	DEBUG_TRACE("CTask * CTaskManagementSystemSA::CreateAppropriateTask ( CTaskSAInterface * pTaskInterface, int iTaskType )");
    switch ( iTaskType )
    {
        // Car accessories
        case TASK_SIMPLE_CAR_SET_PED_IN_AS_PASSENGER:
            return (CTaskSA *)new CTaskSimpleCarSetPedInAsPassengerSA ( pTaskInterface );
        case TASK_SIMPLE_CAR_SET_PED_IN_AS_DRIVER:
            return (CTaskSA *)new CTaskSimpleCarSetPedInAsDriverSA ( pTaskInterface );
        case TASK_SIMPLE_CAR_SET_PED_OUT:
            return (CTaskSA *)new CTaskSimpleCarSetPedOutSA ( pTaskInterface );
        // GoTo
        case TASK_COMPLEX_WANDER:
        {
            _asm int 3
            CTaskComplexWanderStandardSA * pWanderSA = new CTaskComplexWanderStandardSA ( pTaskInterface );
            CTaskComplexWanderStandardSA * pUnused = new CTaskComplexWanderStandardSA ( pTaskInterface );
            return (CTaskComplexWander *)(CTaskComplexWanderStandard *)pWanderSA;
        }
        // Just create the baseclass
        default:
            return new CTaskSA ( pTaskInterface );
    }
}

// HOOKS
VOID _declspec(naked) HOOK_CTask_Operator_Delete()
{
    _asm 
    {
        mov     eax, [esp+4]
        mov     pTempTaskInterface, eax
    }

    ((CTaskManagementSystemSA *)(((CGameSA *)pGame)->GetTaskManagementSystem()))->RemoveTask ( pTempTaskInterface );

    // Continue on our merry way....
    _asm
    {
        mov     eax, 0xB744A8
        mov     ecx, dword ptr [eax]
        mov     eax, FUNC_CTask_Operator_Delete
        add     eax, 6
        jmp     eax
    }
}
