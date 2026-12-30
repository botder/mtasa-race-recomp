/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CFireSA.cpp
*  PURPOSE:		Fire
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Jax <>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Alberto Alonso <rydencillo@gmail.com>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

/**
 * Put the fire out
 */
VOID CFireSA::Extinguish ( )
{
	DEBUG_TRACE("VOID CFireSA::Extinguish ( )");
	DWORD dwFunction = FUNC_Extinguish;
	DWORD dwPointer = (DWORD)this;
	_asm
	{
		mov		ecx, dwPointer
		call	dwFunction
	}
}

/**
 * Gets the position the fire is burning at
 * @return CVector * containing the fire's position
 */
CVector * CFireSA::GetPosition ( )
{
	DEBUG_TRACE("CVector * CFireSA::GetPosition ( )");
	return &internalInterface->vecPosition;
}

/**
 * Set the position the fire is burning at. This won't have any effect if this fire has a target set
 * @param vecPosition CVector * containing the desired position for the fire.
 * @see CFireSA::SetTarget
 */
VOID CFireSA::SetPosition ( CVector * vecPosition )
{
	DEBUG_TRACE("VOID CFireSA::SetPosition ( CVector * vecPosition )");
	this->internalInterface->entityTarget = 0;
	memcpy(&internalInterface->vecPosition, vecPosition, sizeof(CVector));
}

/**
 * Set the time that the fire will be extinguished.
 * @param dwTime DWORD containing the time that the fire will be extinguished.  This is in game-time units which can be got from CGame::GetSystemTime;
 */
VOID CFireSA::SetTimeToBurnOut ( DWORD dwTime )
{
	DEBUG_TRACE("VOID CFireSA::SetTimeToBurnOut ( DWORD dwTime )");
	internalInterface->nTimeToBurn = dwTime;
}

DWORD CFireSA::GetTimeToBurnOut (  )
{
	DEBUG_TRACE("DWORD CFireSA::GetTimeToBurnOut (  )");
	return internalInterface->nTimeToBurn;
}

CEntity * CFireSA::GetCreator ( )
{
	DEBUG_TRACE("CEntity * CFireSA::GetCreator ( )");
	CEntity * creatorEntity;
	CPoolsSA * pPools = ((CPoolsSA *)pGame->GetPools());
	if ( pPools )
	{
		CEntitySA * entity = new CEntitySA();
		if ( internalInterface->entityCreator )
		{
			entity->SetInterface ( internalInterface->entityCreator );
			int iEntityType = entity->GetEntityType ();
			delete entity;

			// \todo these are not the values of eEntityType
			switch ( iEntityType )
			{
			case 0:
				creatorEntity = pPools->GetPedFromRef ( pPools->GetPedRef ( (DWORD)internalInterface->entityCreator ) );
			case 1:
				creatorEntity = pPools->GetVehicle ( (CVehicleSAInterface *)internalInterface->entityCreator );
			}
		}
	}
	return creatorEntity;
}

CEntity * CFireSA::GetEntityOnFire ( )
{
	DEBUG_TRACE("CEntity * CFireSA::GetEntityOnFire ( )");
	CEntity * TargetEntity;
	CPoolsSA * pPools = ((CPoolsSA *)pGame->GetPools());
	if ( pPools )
	{
		CEntitySA * entity = new CEntitySA();
		if ( internalInterface->entityTarget )
		{
			entity->SetInterface ( internalInterface->entityTarget );
			int iEntityType = entity->GetEntityType ();
			delete entity;

			// \todo these are not the values of eEntityType
			switch ( iEntityType )
			{
			case 0:
				TargetEntity = pPools->GetPedFromRef ( pPools->GetPedRef ( (DWORD)internalInterface->entityTarget ) );
			case 1:
				TargetEntity = pPools->GetVehicle ( (CVehicleSAInterface *)internalInterface->entityTarget );
			}
		}
	}
	return TargetEntity;
}

VOID CFireSA::SetTarget ( CEntity * entity )
{
	DEBUG_TRACE("VOID CFireSA::SetTarget ( CEntity * entity )");
	internalInterface->entityTarget = ((CEntitySA *)entity)->GetInterface();
}

BOOL CFireSA::IsIgnited (  )
{
	DEBUG_TRACE("BOOL CFireSA::IsIgnited (  )");
	return internalInterface->bActive;
}

VOID CFireSA::SetSilent ( BOOL bSilent )
{
	DEBUG_TRACE("VOID CFireSA::SetSilent ( BOOL bSilent )");
	internalInterface->bMakesNoise = !bSilent;
}

BOOL CFireSA::IsBeingExtinguished (  )
{
	DEBUG_TRACE("BOOL CFireSA::IsBeingExtinguished (  )");
	return internalInterface->bBeingExtinguished;
}

VOID CFireSA::Ignite( )
{
	DEBUG_TRACE("VOID CFireSA::Ignite( )");
	this->internalInterface->bActive = TRUE;

	CVector * vecPosition = this->GetPosition();
	DWORD dwFunc = FUNC_CreateFxSysForStrength;
    DWORD dwThis = (DWORD)this;
	_asm
	{
		mov		ecx, dwThis
		push	0
		push	vecPosition
		call	dwFunc
	}

	this->internalInterface->bBeingExtinguished = 0;
	this->internalInterface->bFirstGeneration = 1;
	this->internalInterface->nNumGenerationsAllowed = 100;
}

FLOAT CFireSA::GetStrength (  )
{
	DEBUG_TRACE("FLOAT CFireSA::GetStrength (  )");
	return this->internalInterface->Strength;
}

VOID CFireSA::SetStrength ( FLOAT fStrength )
{
	DEBUG_TRACE("VOID CFireSA::SetStrength ( FLOAT fStrength )");
	this->internalInterface->Strength = fStrength;
}


