/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/TaskSecondarySA.h
*  PURPOSE:		Secondary game tasks
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_TASKSECONDARY
#define __CGAMESA_TASKSECONDARY

#include <game/TaskSecondary.h>

#include "TaskSA.h"

//typedef int CAnimBlendAssociation       ;
typedef DWORD IKChain_c;

#define FUNC_CTaskSimpleDuck__Constructor			    0x691FC0

// ##############################################################################
// ## Name:    CTaskSimpleDuck                                    
// ## Purpose: Make the ped duck
// ##############################################################################

class CTaskSimpleDuckSAInterface : public CTaskSimpleSAInterface
{
public:
	unsigned int m_nStartTime;
	unsigned short m_nLengthOfDuck;
	short m_nShotWhizzingCounter;
	int *m_pDuckAnim; // was CAnimBlendAssociation
	int *m_pMoveAnim; // was CAnimBlendAssociation
	
    bool m_bIsFinished;
	bool m_bIsAborting;
	bool m_bNeedToSetDuckFlag; // incase bIsDucking flag gets cleared elsewhere - so we know to stop duck task
	bool m_bIsInControl;	// if duck task is being controlled by another task then it requires continuous control

	CVector2D m_vecMoveCommand;
	unsigned char m_nDuckControlType;

	unsigned char m_nCountDownFrames;
};

class CTaskSimpleDuckSA : public CTaskSimpleSA, public virtual CTaskSimpleDuck
{
public:
    CTaskSimpleDuckSA ( CTaskSAInterface* pInterface );
    CTaskSimpleDuckSA ( eDuckControlTypes nDuckControl, unsigned short nLengthOfDuck=0, short nUseShotsWhizzingEvents=-1 );

	void SetDuckControlType ( unsigned char nDuckControlType );
	void SetLengthOfDuck ( unsigned short nLengthOfDuck );
	bool IsAborting ( void );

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