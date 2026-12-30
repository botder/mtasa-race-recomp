/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		sdk/game/CTaskManager.h
*  PURPOSE:		Task manager interface
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAME_TASK_MANAGER
#define __CGAME_TASK_MANAGER

class CPed;
class CVehicle;
class CTask;

#include <CVector.h>

#ifndef GAME_SA_EXPORTS
    #include "TaskCarAccessories.h"
    #include "TaskCar.h"
    #include "TaskGoTo.h"
    #include "TaskSecondary.h"
#else
    class CTaskSimplePlayerOnFoot;
    class CTaskComplexFacial;
    class CTaskSimpleCarSetPedInAsDriver;
    class CTaskSimpleCarSetPedInAsPassenger;
    class CTaskSimpleCarSetPedOut;
    class CTaskComplexWanderStandard;
    class CTaskComplexEnterCarAsDriver;
    class CTaskComplexEnterCarAsPassenger;
    class CTaskComplexEnterBoatAsDriver;
    class CTaskComplexLeaveCar;
    class CTaskComplexUseMobilePhone;
    class CTaskSimpleDuck;
    class CTaskSimpleChoking;
    class CTaskSimpleClimb;
    class CTaskSimpleJetPack;
    class CTaskSimpleAnim;
    class CTaskSimpleRunAnim;
    class CTaskSimpleRunNamedAnim;
    class CTaskComplexDie;
    class CTaskSimpleStealthKill;
    class CTaskComplexSunbathe;

    // IK
    class CTaskSimpleIKChain;
    class CTaskSimpleIKLookAt;
    class CTaskSimpleIKManager;
    class CTaskSimpleTriggerLookAt;

    // Attack
    class CTaskSimpleGangDriveBy;
    class CTaskSimpleUseGun;
    class CTaskSimpleFight;

    enum eDuckControlTypes;
#endif

enum 
{
    TASK_PRIORITY_PHYSICAL_RESPONSE=0,
    TASK_PRIORITY_EVENT_RESPONSE_TEMP,
    TASK_PRIORITY_EVENT_RESPONSE_NONTEMP,
    TASK_PRIORITY_PRIMARY,
    TASK_PRIORITY_DEFAULT,
    TASK_PRIORITY_MAX
};

enum
{
	TASK_SECONDARY_ATTACK=0,				// want duck to be after attack
	TASK_SECONDARY_DUCK,				    // because attack controls ducking movement
	TASK_SECONDARY_SAY,
	TASK_SECONDARY_FACIAL_COMPLEX,
	TASK_SECONDARY_PARTIAL_ANIM,
	TASK_SECONDARY_IK,
	TASK_SECONDARY_MAX
};

enum
{
	ABORT_PRIORITY_LEISURE=0,
	ABORT_PRIORITY_URGENT,
	ABORT_PRIORITY_IMMEDIATE
};

class CTaskManager
{
public:
	virtual CTask* GetTask(const int iTaskPriority) = 0;
	virtual CTask* GetActiveTask() = 0;
	virtual CTask* GetSimplestActiveTask() = 0;
	virtual CTask* GetSimplestTask(const int iPriority) = 0;
	virtual CTask* FindActiveTaskByType(const int iTaskType) = 0;
	virtual CTask* FindTaskByType(const int iPriority, const int iTaskType) = 0;
	virtual CTask* GetTaskSecondary(const int iType) = 0;
	virtual bool HasTaskSecondary(const CTask* pTaskSecondary) = 0;
	virtual void ClearTaskEventResponse() = 0;
	virtual CTaskSimpleCarSetPedInAsDriver * CreateTaskSimpleCarSetPedInAsDriver ( CVehicle * pTargetVehicle ) = 0;
	virtual CTaskSimpleCarSetPedInAsPassenger * CreateTaskSimpleCarSetPedInAsPassenger ( CVehicle * pTargetVehicle, int iTargetDoor ) = 0;
	virtual CTaskSimpleCarSetPedOut * CreateTaskSimpleCarSetPedOut ( CVehicle * pTargetVehicle, int iTargetDoor, bool bSwitchOffEngine ) = 0;
	virtual CTaskComplexWanderStandard * CreateTaskComplexWanderStandard ( const int iMoveState, const unsigned char iDir, const bool bWanderSensibly ) = 0;
	virtual CTaskComplexEnterCarAsDriver * CreateTaskComplexEnterCarAsDriver ( CVehicle * pTargetVehicle ) = 0;
	virtual CTaskComplexEnterCarAsPassenger * CreateTaskComplexEnterCarAsPassenger ( CVehicle * pTargetVehicle, const int iTargetSeat, const bool bCarryOnAfterFallingOff ) = 0;
	virtual CTaskComplexEnterBoatAsDriver * CreateTaskComplexEnterBoatAsDriver ( CVehicle * pTargetVehicle ) = 0;
	virtual CTaskComplexLeaveCar * CreateTaskComplexLeaveCar ( CVehicle * pTargetVehicle, const int iTargetDoor, const int iDelayTime, const bool bSensibleLeaveCar, const bool bForceGetOut ) = 0;
	virtual CTaskSimpleDuck * CreateTaskSimpleDuck ( eDuckControlTypes nDuckControl, unsigned short nLengthOfDuck, short nUseShotsWhizzingEvents ) = 0;
};

#endif