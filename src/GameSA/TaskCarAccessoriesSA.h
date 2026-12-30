/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/TaskCarAccessoriesSA.h
*  PURPOSE:		Car accessories game tasks
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_TASKCARACCESSORIES
#define __CGAMESA_TASKCARACCESSORIES

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <game/TaskCarAccessories.h>

#include "CVehicleSA.h"
#include "TaskSA.h"

// temporary
class CAnimBlendAssociation;
typedef DWORD CTaskUtilityLineUpPedWithCar;

#define FUNC_CTaskSimpleCarSetPedInAsDriver__Constructor			0x6470E0
#define FUNC_CTaskSimpleCarSetPedInAsPassenger__Constructor			0x646FE0
#define FUNC_CTaskSimpleCarSetPedOut__Constructor					0x6478B0

#define FUNC_CTaskSimpleCarSetPedOut__PositionPedOutOfCollision		0x6479B0

// ##############################################################################
// ## Name:    CTaskSimpleCarSetPedInAsDriver                                    
// ## Purpose: Puts the specified ped directly into a vehicle
// ## Notes:   Can cause crash if multiplayer dll isn't used and CPlayerPeds are
// ##############################################################################

class CTaskSimpleCarSetPedInAsDriverSAInterface : public CTaskSimpleSAInterface
{
public:
    bool m_bIsFinished;
    CAnimBlendAssociation* m_pAnim;
    CVehicleSAInterface * m_pTargetVehicle;
    CTaskUtilityLineUpPedWithCar* m_pUtility; 
    bool m_bWarpingInToCar;
    unsigned char m_nDoorFlagsToClear;
    unsigned char m_nNumGettingInToClear;
};

class CTaskSimpleCarSetPedInAsDriverSA : public CTaskSimpleSA, public virtual CTaskSimpleCarSetPedInAsDriver
{
public:
    CTaskSimpleCarSetPedInAsDriverSA ( CTaskSAInterface* pInterface ) : CTaskSimpleSA ( pInterface ) {};
	CTaskSimpleCarSetPedInAsDriverSA ( CVehicle* pTargetVehicle, CTaskUtilityLineUpPedWithCar* pUtility );

	void SetIsWarpingPedIntoCar();
    void SetDoorFlagsToClear(const unsigned char nDoorFlagsToClear);
    void SetNumGettingInToClear(const unsigned char nNumGettingInToClear);

	// from the base class
	CTask *		Clone ( void ) { return CTaskSimpleSA::Clone (  ); };
	void		SetParent ( CTask * pParent ) { CTaskSimpleSA::SetParent ( pParent ); };
	CTask *		GetParent ( void ) { return CTaskSA::GetParent (  ); };
	CTask *		GetSubTask ( void ) { return CTaskSimpleSA::GetSubTask (  ); };
	bool		IsSimpleTask ( void ) { return CTaskSimpleSA::IsSimpleTask (  ); };
	int			GetTaskType ( void ) { return CTaskSimpleSA::GetTaskType (  ); };
	void		StopTimer ( const CEvent * pEvent ) { CTaskSimpleSA::StopTimer ( pEvent ); };
	bool		MakeAbortable ( CPed * pPed, const int iPriority, const CEvent * pEvent ) { return CTaskSimpleSA::MakeAbortable ( pPed, iPriority, pEvent ); };
	char *		GetTaskName ( void ) { return CTaskSimpleSA::GetTaskName (  ); };
	void		SetAsPedTask ( CPed * pPed, const int iTaskPriority, const bool bForceNewTask = false ) { CTaskSimpleSA::SetAsPedTask ( pPed, iTaskPriority, bForceNewTask ); };
	void		SetAsSecondaryPedTask ( CPed * pPed, const int iType ) { CTaskSimpleSA::SetAsSecondaryPedTask ( pPed, iType ); };
	void		Destroy ( void ) { CTaskSimpleSA::Destroy (  ); };
	void		DestroyJustThis ( void ) { CTaskSimpleSA::DestroyJustThis (  ); };
	bool		ProcessPed ( CPed * pPed ) { return CTaskSimpleSA::ProcessPed ( pPed ); };
	bool		SetPedPosition ( CPed * pPed ) { return CTaskSimpleSA::SetPedPosition ( pPed ); };
};

// ##############################################################################
// ## Name:    CTaskSimpleCarSetPedInAsPassenger                                    
// ## Purpose: Puts the specified ped directly into a vehicle as a passenger
// ##############################################################################

class CTaskSimpleCarSetPedInAsPassengerSAInterface : public CTaskSimpleSAInterface
{
public:
    bool m_bIsFinished;
    CAnimBlendAssociation* m_pAnim;
    CVehicleSAInterface* m_pTargetVehicle;
    int m_iTargetDoor;
    CTaskUtilityLineUpPedWithCar* m_pUtility; 
    bool m_bWarpingInToCar;
    unsigned char m_nDoorFlagsToClear;
    unsigned char m_nNumGettingInToClear;
};

class CTaskSimpleCarSetPedInAsPassengerSA : public CTaskSimpleSA, public virtual CTaskSimpleCarSetPedInAsPassenger
{
public:
    CTaskSimpleCarSetPedInAsPassengerSA ( CTaskSAInterface* pInterface ) : CTaskSimpleSA ( pInterface ) {};
	CTaskSimpleCarSetPedInAsPassengerSA(CVehicle* pTargetVehicle, int iTargetDoor, CTaskUtilityLineUpPedWithCar* pUtility);

	void SetIsWarpingPedIntoCar();
    void SetDoorFlagsToClear(const unsigned char nDoorFlagsToClear);
    void SetNumGettingInToClear(const unsigned char nNumGettingInToClear);

	// from the base class
	CTask *		Clone ( void ) { return CTaskSimpleSA::Clone (  ); };
	void		SetParent ( CTask * pParent ) { CTaskSimpleSA::SetParent ( pParent ); };
	CTask *		GetParent ( void ) { return CTaskSA::GetParent (  ); };
	CTask *		GetSubTask ( void ) { return CTaskSimpleSA::GetSubTask (  ); };
	bool		IsSimpleTask ( void ) { return CTaskSimpleSA::IsSimpleTask (  ); };
	int			GetTaskType ( void ) { return CTaskSimpleSA::GetTaskType (  ); };
	void		StopTimer ( const CEvent * pEvent ) { CTaskSimpleSA::StopTimer ( pEvent ); };
	bool		MakeAbortable ( CPed * pPed, const int iPriority, const CEvent * pEvent ) { return CTaskSimpleSA::MakeAbortable ( pPed, iPriority, pEvent ); };
	char *		GetTaskName ( void ) { return CTaskSimpleSA::GetTaskName (  ); };
	void		SetAsPedTask ( CPed * pPed, const int iTaskPriority, const bool bForceNewTask = false ) { CTaskSimpleSA::SetAsPedTask ( pPed, iTaskPriority, bForceNewTask ); };
	void		SetAsSecondaryPedTask ( CPed * pPed, const int iType ) { CTaskSimpleSA::SetAsSecondaryPedTask ( pPed, iType ); };
	void		Destroy ( void ) { CTaskSimpleSA::Destroy (  ); };
	void		DestroyJustThis ( void ) { CTaskSimpleSA::DestroyJustThis (  ); };
	bool		ProcessPed ( CPed * pPed ) { return CTaskSimpleSA::ProcessPed ( pPed ); };
	bool		SetPedPosition ( CPed * pPed ) { return CTaskSimpleSA::SetPedPosition ( pPed ); };
};

// ##############################################################################
// ## Name:    CTaskSimpleCarSetPedOut                                    
// ## Purpose: Instantly removes the ped from the vehicle specified
// ##############################################################################

class CTaskSimpleCarSetPedOutSAInterface : public CTaskSimpleSAInterface
{
public:
    CVehicleSAInterface* m_pTargetVehicle; // 8
    int m_iTargetDoor; // 12
    bool m_bSwitchOffEngine; // 16
    bool m_bWarpingOutOfCar;
    bool m_bFallingOutOfCar;	// jumping or falling off car or bike
    bool m_bKnockedOffBike;
    unsigned char m_nDoorFlagsToClear;
    unsigned char m_nNumGettingInToClear;
};

class CTaskSimpleCarSetPedOutSA : public CTaskSimpleSA, public virtual CTaskSimpleCarSetPedOut
{
public:
    CTaskSimpleCarSetPedOutSA ( CTaskSAInterface* pInterface ) : CTaskSimpleSA ( pInterface ) {};
	CTaskSimpleCarSetPedOutSA ( CVehicle* pTargetVehicle, int iTargetDoor, bool bSwitchOffEngine=false );

	void SetIsWarpingPedOutOfCar();
	void SetKnockedOffBike();
    void SetDoorFlagsToClear(const unsigned char nDoorFlagsToClear);
    void SetNumGettingInToClear(const unsigned char nNumGettingInToClear);
	void PositionPedOutOfCollision(CPed * ped, CVehicle * vehicle, int nDoor);

	// from the base class
	CTask *		Clone ( void ) { return CTaskSimpleSA::Clone (  ); };
	void		SetParent ( CTask * pParent ) { CTaskSimpleSA::SetParent ( pParent ); };
	CTask *		GetParent ( void ) { return CTaskSA::GetParent (  ); };
	CTask *		GetSubTask ( void ) { return CTaskSimpleSA::GetSubTask (  ); };
	bool		IsSimpleTask ( void ) { return CTaskSimpleSA::IsSimpleTask (  ); };
	int			GetTaskType ( void ) { return CTaskSimpleSA::GetTaskType (  ); };
	void		StopTimer ( const CEvent * pEvent ) { CTaskSimpleSA::StopTimer ( pEvent ); };
	bool		MakeAbortable ( CPed * pPed, const int iPriority, const CEvent * pEvent ) { return CTaskSimpleSA::MakeAbortable ( pPed, iPriority, pEvent ); };
	char *		GetTaskName ( void ) { return CTaskSimpleSA::GetTaskName (  ); };
	void		SetAsPedTask ( CPed * pPed, const int iTaskPriority, const bool bForceNewTask = false ) { CTaskSimpleSA::SetAsPedTask ( pPed, iTaskPriority, bForceNewTask ); };
	void		SetAsSecondaryPedTask ( CPed * pPed, const int iType ) { CTaskSimpleSA::SetAsSecondaryPedTask ( pPed, iType ); };
	void		Destroy ( void ) { CTaskSimpleSA::Destroy (  ); };
	void		DestroyJustThis ( void ) { CTaskSimpleSA::DestroyJustThis (  ); };
	bool		ProcessPed ( CPed * pPed ) { return CTaskSimpleSA::ProcessPed ( pPed ); };
	bool		SetPedPosition ( CPed * pPed ) { return CTaskSimpleSA::SetPedPosition ( pPed ); };
};


#endif