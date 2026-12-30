/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/TaskGoToSA.h
*  PURPOSE:		Go-to game tasks
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_TASKGOTO
#define __CGAMESA_TASKGOTO

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <game/TaskGoTo.h>
#include <game/CPathFind.h>

#include "CVehicleSA.h"
#include "TaskSA.h"

// temporary
class CAnimBlendAssociation;
typedef DWORD CTaskUtilityLineUpPedWithCar;

#define FUNC_CTaskComplexWanderStandard__Constructor			0x48E4F0
#define FUNC_CTaskComplexWanderStandard__Destructor				0x48E600


#define FUNC_CTaskSimpleCarSetPedOut__PositionPedOutOfCollision		0x6479B0

class TaskComplexWanderVTBL : public TaskComplexVTBL
{
public:
	DWORD GetWanderType; 
    DWORD ScanForStuff;
    DWORD UpdateDir;
    DWORD UpdatePathNodes;
};

// ##############################################################################
// ## Name:    CTaskComplexWander                                    
// ## Purpose: Generic task that makes peds wander around. Can't be used 
// ##          directly, use a superclass of this instead.
// ##############################################################################

class CTaskComplexWanderSAInterface : public CTaskComplexSAInterface
{
public:
// protected
	int m_iMoveState;
    unsigned char m_iDir;
    float m_targetRadius;
       
    CNodeAddress m_LastNode;
	CNodeAddress m_NextNode;

    int m_lastUpdateDirFrameCount;

    unsigned char m_bWanderSensibly		:1;
// private
    unsigned char m_bNewDir				:1;
    unsigned char m_bNewNodes			:1;
    unsigned char m_bAllNodesBlocked	:1;
};

class CTaskComplexWanderSA : public CTaskComplexSA, public virtual CTaskComplexWander
{
public:
    CTaskComplexWanderSA ( void ) {};
    CTaskComplexWanderSA ( CTaskSAInterface* pInterface ) : CTaskComplexSA ( pInterface ) {};
    
    CNodeAddress *      GetNextNode();
    CNodeAddress *      GetLastNode();

    int                 GetWanderType();

	// from the base class
	CTask *		Clone ( void ) { return CTaskComplexSA::Clone (  ); };
	void		SetParent ( CTask * pParent ) { CTaskComplexSA::SetParent ( pParent ); };
	CTask *		GetParent ( void ) { return CTaskSA::GetParent (  ); };
	CTask *		GetSubTask ( void ) { return CTaskComplexSA::GetSubTask (  ); };
	bool		IsSimpleTask ( void ) { return CTaskComplexSA::IsSimpleTask (  ); };
	int			GetTaskType ( void ) { return CTaskComplexSA::GetTaskType (  ); };
	void		StopTimer ( const CEvent * pEvent ) { CTaskComplexSA::StopTimer ( pEvent ); };
	bool		MakeAbortable ( CPed * pPed, const int iPriority, const CEvent * pEvent ) { return CTaskComplexSA::MakeAbortable ( pPed, iPriority, pEvent ); };
	char *		GetTaskName ( void ) { return CTaskComplexSA::GetTaskName (  ); };
	void		SetAsPedTask ( CPed * pPed, const int iTaskPriority, const bool bForceNewTask = false ) { CTaskComplexSA::SetAsPedTask ( pPed, iTaskPriority, bForceNewTask ); };
	void		SetAsSecondaryPedTask ( CPed * pPed, const int iType ) { CTaskComplexSA::SetAsSecondaryPedTask ( pPed, iType ); };
	void		Destroy ( void ) { CTaskComplexSA::Destroy (  ); };
	void		DestroyJustThis ( void ) { CTaskComplexSA::DestroyJustThis (  ); };
	void		SetSubTask ( CTask * pSubTask ) { CTaskComplexSA::SetSubTask ( pSubTask ); };
	CTask *		CreateNextSubTask ( CPed * pPed ) { return CTaskComplexSA::CreateNextSubTask ( pPed ); };
	CTask *		CreateFirstSubTask ( CPed * pPed ) { return CTaskComplexSA::CreateFirstSubTask ( pPed ); };
	CTask *		ControlSubTask ( CPed * pPed ) { return CTaskComplexSA::ControlSubTask ( pPed ); };
};

// ##############################################################################
// ## Name:    CTaskComplexWanderStandard                                    
// ## Purpose: Standard class used for making normal peds wander around
// ##############################################################################

class CTaskComplexWanderStandardSAInterface : public CTaskComplexWanderSAInterface
{
public:
// private  
    CTaskTimer m_timer;
    int m_iMinNextScanTime;
};

class CTaskComplexWanderStandardSA : public CTaskComplexWanderSA, public virtual CTaskComplexWanderStandard
{
public:
    CTaskComplexWanderStandardSA ( CTaskSAInterface* pInterface );
    CTaskComplexWanderStandardSA ( const int iMoveState, const unsigned char iDir, const bool bWanderSensibly=true );

	// from the base class
	CTask *		Clone ( void ) { return CTaskComplexWanderSA::Clone (  ); };
	void		SetParent ( CTask * pParent ) { CTaskComplexWanderSA::SetParent ( pParent ); };
	CTask *		GetParent ( void ) { return CTaskSA::GetParent (  ); };
	CTask *		GetSubTask ( void ) { return CTaskComplexWanderSA::GetSubTask (  ); };
	bool		IsSimpleTask ( void ) { return CTaskComplexWanderSA::IsSimpleTask (  ); };
	int			GetTaskType ( void ) { return CTaskComplexWanderSA::GetTaskType (  ); };
	void		StopTimer ( const CEvent * pEvent ) { CTaskComplexWanderSA::StopTimer ( pEvent ); };
	bool		MakeAbortable ( CPed * pPed, const int iPriority, const CEvent * pEvent ) { return CTaskComplexWanderSA::MakeAbortable ( pPed, iPriority, pEvent ); };
	char *		GetTaskName ( void ) { return CTaskComplexWanderSA::GetTaskName (  ); };
	void		SetAsPedTask ( CPed * pPed, const int iTaskPriority, const bool bForceNewTask = false ) { CTaskComplexWanderSA::SetAsPedTask ( pPed, iTaskPriority, bForceNewTask ); };
	void		SetAsSecondaryPedTask ( CPed * pPed, const int iType ) { CTaskComplexWanderSA::SetAsSecondaryPedTask ( pPed, iType ); };
	void		Destroy ( void ) { CTaskComplexWanderSA::Destroy (  ); };
	void		DestroyJustThis ( void ) { CTaskComplexWanderSA::DestroyJustThis (  ); };
	void		SetSubTask ( CTask * pSubTask ) { CTaskComplexWanderSA::SetSubTask ( pSubTask ); };
	CTask *		CreateNextSubTask ( CPed * pPed ) { return CTaskComplexWanderSA::CreateNextSubTask ( pPed ); };
	CTask *		CreateFirstSubTask ( CPed * pPed ) { return CTaskComplexWanderSA::CreateFirstSubTask ( pPed ); };
	CTask *		ControlSubTask ( CPed * pPed ) { return CTaskComplexWanderSA::ControlSubTask ( pPed ); };
	CNodeAddress *	GetNextNode ( void ) { return CTaskComplexWanderSA::GetNextNode (  ); };
	CNodeAddress *	GetLastNode ( void ) { return CTaskComplexWanderSA::GetLastNode (  ); };
	int			GetWanderType ( void ) { return CTaskComplexWanderSA::GetWanderType (  ); };
};

#endif