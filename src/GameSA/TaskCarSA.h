/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/TaskCarSA.h
*  PURPOSE:		Car game tasks
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Jax <>
*               Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_TASKCAR
#define __CGAMESA_TASKCAR

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <game/TaskCar.h>

#include "CVehicleSA.h"
#include "TaskSA.h"

// temporary
class CAnimBlendAssociation;
typedef DWORD CTaskUtilityLineUpPedWithCar;
typedef DWORD AnimationId;

#define FUNC_CTaskComplexEnterCarAsDriver__Constructor			    0x6402F0
#define FUNC_CTaskComplexEnterCarAsPassenger__Constructor           0x640340
#define FUNC_CTaskComplexEnterBoatAsDriver__Constructor             0x63B5E0
#define FUNC_CTaskComplexLeaveCar__Constructor                      0x63B8C0

// ##############################################################################
// ## Name:    CTaskComplexEnterCar                                    
// ## Purpose: Makes the ped enter the specified vehicle
// ## Notes:   Shouldn't be used directly, use CTaskComplexEnterCarAsDriver or
// ##          CTaskComplexEnterCarAsPassenger instead
// ##############################################################################

class CTaskComplexEnterCarSAInterface : public CTaskComplexSAInterface
{
public:
    CVehicle* m_pTargetVehicle;
    unsigned char m_bAsDriver:1;
	unsigned char m_bQuitAfterOpeningDoor:1;
	unsigned char m_bQuitAfterDraggingPedOut:1;
	unsigned char m_bCarryOnAfterFallingOff:1;
	
    int m_iTargetDoor;
    int m_iTargetDoorOppositeToFlag;
    int m_iTargetSeat;
    int m_iDraggedPedDownTime;
    int m_iMoveState;
    
    unsigned char m_nNumGettingInSet;
    unsigned char m_nCamMovementChoice;

    CVector m_vTargetDoorPos;
    CTaskUtilityLineUpPedWithCar* m_pTaskUtilityLineUpPedWithCar;
    bool m_bIsAborting;
    CPed* m_pDraggedPed;
    unsigned char m_nDoorFlagsSet;
    float m_fCruiseSpeed;
    int m_iEnterCarStartTime;
};

class CTaskComplexEnterCarSA : public CTaskComplexSA
{
public:
    CTaskComplexEnterCarSA ( void ) {};

    int     GetTargetDoor() 
    { 
        CTaskComplexEnterCarSAInterface * thisInterface = (CTaskComplexEnterCarSAInterface*)this->GetInterface();
        return thisInterface->m_iTargetDoor;
    }

    int     GetEnterCarStartTime()     
    { 
        CTaskComplexEnterCarSAInterface * thisInterface = (CTaskComplexEnterCarSAInterface*)this->GetInterface();
        return thisInterface->m_iEnterCarStartTime;
    }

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
// ## Name:    CTaskComplexEnterCarAsDriver                                    
// ## Purpose: Makes the ped enter the specified vehicle
// ##############################################################################

class CTaskComplexEnterCarAsDriverSAInterface : public CTaskComplexEnterCarSAInterface
{
public:

};

class CTaskComplexEnterCarAsDriverSA : public CTaskComplexEnterCarSA, public virtual CTaskComplexEnterCarAsDriver
{
public:
	CTaskComplexEnterCarAsDriverSA ( CVehicle* pTargetVehicle );
    int     GetTargetDoor() { return CTaskComplexEnterCarSA::GetTargetDoor(); };
    int     GetEnterCarStartTime() { return CTaskComplexEnterCarSA::GetEnterCarStartTime(); };

	// from the base class
	CTask *		Clone ( void ) { return CTaskComplexEnterCarSA::Clone (  ); };
	void		SetParent ( CTask * pParent ) { CTaskComplexEnterCarSA::SetParent ( pParent ); };
	CTask *		GetParent ( void ) { return CTaskSA::GetParent (  ); };
	CTask *		GetSubTask ( void ) { return CTaskComplexEnterCarSA::GetSubTask (  ); };
	bool		IsSimpleTask ( void ) { return CTaskComplexEnterCarSA::IsSimpleTask (  ); };
	int			GetTaskType ( void ) { return CTaskComplexEnterCarSA::GetTaskType (  ); };
	void		StopTimer ( const CEvent * pEvent ) { CTaskComplexEnterCarSA::StopTimer ( pEvent ); };
	bool		MakeAbortable ( CPed * pPed, const int iPriority, const CEvent * pEvent ) { return CTaskComplexEnterCarSA::MakeAbortable ( pPed, iPriority, pEvent ); };
	char *		GetTaskName ( void ) { return CTaskComplexEnterCarSA::GetTaskName (  ); };
	void		SetAsPedTask ( CPed * pPed, const int iTaskPriority, const bool bForceNewTask = false ) { CTaskComplexEnterCarSA::SetAsPedTask ( pPed, iTaskPriority, bForceNewTask ); };
	void		SetAsSecondaryPedTask ( CPed * pPed, const int iType ) { CTaskComplexEnterCarSA::SetAsSecondaryPedTask ( pPed, iType ); };
	void		Destroy ( void ) { CTaskComplexEnterCarSA::Destroy (  ); };
	void		DestroyJustThis ( void ) { CTaskComplexEnterCarSA::DestroyJustThis (  ); };
	void		SetSubTask ( CTask * pSubTask ) { CTaskComplexEnterCarSA::SetSubTask ( pSubTask ); };
	CTask *		CreateNextSubTask ( CPed * pPed ) { return CTaskComplexEnterCarSA::CreateNextSubTask ( pPed ); };
	CTask *		CreateFirstSubTask ( CPed * pPed ) { return CTaskComplexEnterCarSA::CreateFirstSubTask ( pPed ); };
	CTask *		ControlSubTask ( CPed * pPed ) { return CTaskComplexEnterCarSA::ControlSubTask ( pPed ); };
};

// ##############################################################################
// ## Name:    CTaskComplexEnterCarAsPassenger                                    
// ## Purpose: Makes the ped enter the specified vehicle as a passenger
// ##############################################################################

class CTaskComplexEnterCarAsPassengerSAInterface : public CTaskComplexEnterCarSAInterface
{
public:

};

class CTaskComplexEnterCarAsPassengerSA : public CTaskComplexEnterCarSA, public virtual CTaskComplexEnterCarAsPassenger
{
public:
	CTaskComplexEnterCarAsPassengerSA ( CVehicle* pTargetVehicle, const int iTargetSeat=0, const bool bCarryOnAfterFallingOff=false );
    int     GetTargetDoor() { return CTaskComplexEnterCarSA::GetTargetDoor(); };
    int     GetEnterCarStartTime() { return CTaskComplexEnterCarSA::GetEnterCarStartTime(); };

	// from the base class
	CTask *		Clone ( void ) { return CTaskComplexEnterCarSA::Clone (  ); };
	void		SetParent ( CTask * pParent ) { CTaskComplexEnterCarSA::SetParent ( pParent ); };
	CTask *		GetParent ( void ) { return CTaskSA::GetParent (  ); };
	CTask *		GetSubTask ( void ) { return CTaskComplexEnterCarSA::GetSubTask (  ); };
	bool		IsSimpleTask ( void ) { return CTaskComplexEnterCarSA::IsSimpleTask (  ); };
	int			GetTaskType ( void ) { return CTaskComplexEnterCarSA::GetTaskType (  ); };
	void		StopTimer ( const CEvent * pEvent ) { CTaskComplexEnterCarSA::StopTimer ( pEvent ); };
	bool		MakeAbortable ( CPed * pPed, const int iPriority, const CEvent * pEvent ) { return CTaskComplexEnterCarSA::MakeAbortable ( pPed, iPriority, pEvent ); };
	char *		GetTaskName ( void ) { return CTaskComplexEnterCarSA::GetTaskName (  ); };
	void		SetAsPedTask ( CPed * pPed, const int iTaskPriority, const bool bForceNewTask = false ) { CTaskComplexEnterCarSA::SetAsPedTask ( pPed, iTaskPriority, bForceNewTask ); };
	void		SetAsSecondaryPedTask ( CPed * pPed, const int iType ) { CTaskComplexEnterCarSA::SetAsSecondaryPedTask ( pPed, iType ); };
	void		Destroy ( void ) { CTaskComplexEnterCarSA::Destroy (  ); };
	void		DestroyJustThis ( void ) { CTaskComplexEnterCarSA::DestroyJustThis (  ); };
	void		SetSubTask ( CTask * pSubTask ) { CTaskComplexEnterCarSA::SetSubTask ( pSubTask ); };
	CTask *		CreateNextSubTask ( CPed * pPed ) { return CTaskComplexEnterCarSA::CreateNextSubTask ( pPed ); };
	CTask *		CreateFirstSubTask ( CPed * pPed ) { return CTaskComplexEnterCarSA::CreateFirstSubTask ( pPed ); };
	CTask *		ControlSubTask ( CPed * pPed ) { return CTaskComplexEnterCarSA::ControlSubTask ( pPed ); };
};

// ##############################################################################
// ## Name:    CTaskComplexEnterBoatAsDriver                                    
// ## Purpose: Makes the ped enter the specified boat as the driver
// ##############################################################################

class CTaskComplexEnterBoatAsDriverSAInterface : public CTaskComplexSAInterface
{
public:

};

class CTaskComplexEnterBoatAsDriverSA : public CTaskComplexSA, public virtual CTaskComplexEnterBoatAsDriver
{
public:
	CTaskComplexEnterBoatAsDriverSA ( CVehicle* pTargetVehicle );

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
// ## Name:    CTaskComplexLeaveCar                                    
// ## Purpose: Makes the ped leave a specific vehicle
// ##############################################################################

class CTaskComplexLeaveCarSAInterface : public CTaskComplexSAInterface
{
public:
    CVehicle* m_pTargetVehicle;    
    int m_iTargetDoor;
    int m_iDelayTime;
    bool m_bSensibleLeaveCar;
    bool m_bForceGetOut;

    bool m_bDie;

    unsigned char m_nDoorFlagsSet;
    unsigned char m_nNumGettingInSet;
    
    AnimationId m_dieAnim;
    float m_fDieAnimBlendDelta;
    float m_fDieAnimSpeed;
    
    unsigned char m_bIsInAir;
};

class CTaskComplexLeaveCarSA : public CTaskComplexSA, public virtual CTaskComplexLeaveCar
{
public:
	CTaskComplexLeaveCarSA ( CVehicle* pTargetVehicle, const int iTargetDoor=0, const int iDelayTime=0, const bool bSensibleLeaveCar=true, const bool bForceGetOut=false );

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


#endif