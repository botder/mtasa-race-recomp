/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        game_sa/CPhysicalSA.cpp
*  PURPOSE:     Physical object entity
*  DEVELOPERS:  Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"

CVector * CPhysicalSA::GetMoveSpeed(CVector * vecMoveSpeed)
{
	DEBUG_TRACE("CVector * CPhysicalSA::GetMoveSpeed(CVector * vecMoveSpeed)");
	DWORD dwFunc = FUNC_GetMoveSpeed;
	DWORD dwThis = (DWORD)((CPhysicalSAInterface *)this->GetInterface());
	DWORD dwReturn = 0;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
		mov		dwReturn, eax
	}
	memcpy(vecMoveSpeed, (void *)dwReturn, sizeof(CVector));
	return vecMoveSpeed;
}

CVector * CPhysicalSA::GetTurnSpeed(CVector * vecTurnSpeed)
{
	DEBUG_TRACE("CVector * CPhysicalSA::GetTurnSpeed(CVector * vecTurnSpeed)");
	DWORD dwFunc = FUNC_GetTurnSpeed;
	DWORD dwThis = (DWORD)((CPhysicalSAInterface *)this->GetInterface());
	DWORD dwReturn = 0;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
		mov		dwReturn, eax
	}
	memcpy(vecTurnSpeed, (void *)dwReturn, sizeof(CVector));
	return vecTurnSpeed;
}

VOID CPhysicalSA::SetMoveSpeed(CVector * vecMoveSpeed)
{
	DEBUG_TRACE("VOID CPhysicalSA::SetMoveSpeed(CVector * vecMoveSpeed)");
	DWORD dwFunc = FUNC_GetMoveSpeed;
	DWORD dwThis = (DWORD)((CPhysicalSAInterface *)this->GetInterface());
	DWORD dwReturn = 0;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
		mov		dwReturn, eax
	}
	memcpy((void *)dwReturn, vecMoveSpeed, sizeof(CVector));
}

VOID CPhysicalSA::SetTurnSpeed(CVector * vecTurnSpeed)
{
	DEBUG_TRACE("VOID CPhysicalSA::SetTurnSpeed(CVector * vecTurnSpeed)");
	DWORD dwFunc = FUNC_GetTurnSpeed;
	DWORD dwThis = (DWORD)((CPhysicalSAInterface *)this->GetInterface());
	DWORD dwReturn = 0;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
		mov		dwReturn, eax
	}
	memcpy((void *)dwReturn, vecTurnSpeed, sizeof(CVector));
}

VOID CPhysicalSA::ProcessCollision()
{
	DEBUG_TRACE("VOID CPhysicalSA::ProcessCollision()");
	DWORD dwFunc = FUNC_ProcessCollision;
	DWORD dwThis = (DWORD)this->GetInterface();

	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
	}
}

/*
VOID CPhysicalSA::SetMassMultiplier(FLOAT fMassMultiplier)
{
	((CPhysicalSAInterface *)this->GetInterface())->MassMultiplier = fMassMultiplier;
}

FLOAT CPhysicalSA::GetMassMultiplier()
{
	return ((CPhysicalSAInterface *)this->GetInterface())->MassMultiplier;
}

VOID CPhysicalSA::SetAirResistance(FLOAT fAirResistance)
{
	((CPhysicalSAInterface *)this->GetInterface())->AirResistance = fAirResistance;
}

FLOAT CPhysicalSA::GetAirResistance()
{
	return ((CPhysicalSAInterface *)this->GetInterface())->AirResistance;
}

VOID CPhysicalSA::SetCenterOfMass(CVector * vecCenterOfMass)
{
	memcpy(&((CPhysicalSAInterface *)this->GetInterface())->vecCenterOfMass, vecCenterOfMass, sizeof(CVector));
}

CVector * CPhysicalSA::GetCenterOfMass()
{
	return &((CPhysicalSAInterface *)this->GetInterface())->vecCenterOfMass;
}

BOOL CPhysicalSA::GetExtraHeavy()
{
	return ((CPhysicalSAInterface *)this->GetInterface())->ExtraHeavy;
}

VOID CPhysicalSA::SetExtraHeavy(BOOL bExtraHeavy)
{
	((CPhysicalSAInterface *)this->GetInterface())->ExtraHeavy = bExtraHeavy;
}

BOOL CPhysicalSA::GetDoGravity()
{
	return ((CPhysicalSAInterface *)this->GetInterface())->DoGravity;
}

VOID CPhysicalSA::SetDoGravity(BOOL bDoGravity)
{
	((CPhysicalSAInterface *)this->GetInterface())->DoGravity = bDoGravity;
}

BOOL CPhysicalSA::GetInfiniteMass()
{
	return ((CPhysicalSAInterface *)this->GetInterface())->InfiniteMass;
}

VOID CPhysicalSA::SetInfiniteMass(BOOL bInfiniteMass)
{
	((CPhysicalSAInterface *)this->GetInterface())->InfiniteMass = bInfiniteMass;
}

BOOL CPhysicalSA::GetPositionFrozen()
{
	return ((CPhysicalSAInterface *)this->GetInterface())->CoorsFrozenByScript;
}

VOID CPhysicalSA::SetPositionFrozen(BOOL bPositionFrozen)
{
	((CPhysicalSAInterface *)this->GetInterface())->CoorsFrozenByScript = bPositionFrozen;
}

BYTE CPhysicalSA::GetLastMaterialToHaveBeenStandingOn()
{
	return((CPhysicalSAInterface *)this->GetInterface())->LastMaterialToHaveBeenStandingOn;
}

BYTE CPhysicalSA::GetLevel()
{
	return ((CPhysicalSAInterface *)this->GetInterface())->LivesInThisLevel;
}

VOID CPhysicalSA::SetLevel(BYTE LivesInThisLevel)
{
	((CPhysicalSAInterface *)this->GetInterface())->LivesInThisLevel = LivesInThisLevel;
}*/