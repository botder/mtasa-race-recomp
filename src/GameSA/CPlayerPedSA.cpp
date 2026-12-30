/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        game_sa/CPlayerPedSA.cpp
*  PURPOSE:     Player ped entity
*  DEVELOPERS:  Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Jax <>
*               Alberto Alonso <rydencillo@gmail.com>
*               Stanislav Bobrov <lil_toady@hotmail.com>
*               aru <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

/**
 * Constructor for CPlayerPedSA
 */


CPlayerPedSA::CPlayerPedSA( ePedModel pedType )
{
	DEBUG_TRACE("CPlayerPedSA::CPlayerPedSA( ePedModel pedType )");
	// based on CPlayerPed::SetupPlayerPed (R*)
	DWORD CPedOperatorNew = FUNC_CPedOperatorNew;
	DWORD CPlayerPedConstructor = FUNC_CPlayerPedConstructor;

	DWORD dwPedPointer = 0;
	_asm
	{
		push	SIZEOF_CPLAYERPED
		call	CPedOperatorNew
		add		esp, 4

		mov		dwPedPointer, eax

		mov		ecx, eax
		push	0				// set to 0 and they'll behave like AI peds
		push	1
		call	CPlayerPedConstructor
	}
	this->SetInterface((CEntitySAInterface *)dwPedPointer);
	CPedSA::Init ();	// init our interfaces	
	CPoolsSA * pools = (CPoolsSA *)pGame->GetPools();
	this->internalID = pools->GetPedRef((DWORD)this->GetInterface());
	CWorldSA * world = (CWorldSA *)pGame->GetWorld();
	CPedSA::SetModelIndex (pedType);
	this->BeingDeleted = FALSE;
	this->DoNotRemoveFromGame = FALSE;
	CPedSA::SetType ( PLAYER_PED );
	CPedSA::SetIsStanding ( true );
	this->m_pInterface->bStreamingDontDelete = true;
	this->m_pInterface->bDontStream = true;
	world->Add(this->GetInterface());
}


CPlayerPedSA::CPlayerPedSA( CPedSAInterface * ped )
{
	DEBUG_TRACE("CPlayerPedSA::CPlayerPedSA( CPedSAInterface * ped )");
	// based on CPlayerPed::SetupPlayerPed (R*)
	this->SetInterface((CEntitySAInterface *)ped);
	CPedSA::Init ();
	CPoolsSA * pools = (CPoolsSA *)pGame->GetPools();
	this->internalID = pools->GetPedRef((DWORD)this->GetInterface());
	CPedSA::SetType ( PLAYER_PED );
}


CPlayerPedSA::~CPlayerPedSA( )
{
	DEBUG_TRACE("CPlayerPedSA::~CPlayerPedSA( )");
	if(!this->BeingDeleted && DoNotRemoveFromGame == false)
	{
		DWORD dwInterface = (DWORD)this->GetInterface();
		if ( (DWORD)this->GetInterface()->vtbl != VTBL_CPlaceable )
		{
			CWorldSA * world = (CWorldSA *)pGame->GetWorld();
			world->Remove(this->GetInterface());

			DWORD dwThis = (DWORD)this->GetInterface();
			DWORD dwFunc = this->GetInterface()->vtbl->SCALAR_DELETING_DESTRUCTOR; // we use the vtbl so we can be type independent
			_asm	
			{
				mov		ecx, dwThis
				push	1			//delete too
				call	dwFunc
			}
		}
		this->BeingDeleted = true;
		((CPoolsSA *)pGame->GetPools())->RemovePed((CPed *)(CPedSA *)this, false);
	}
}


/**
 * Gets information on the player's wanted status
 * @return Pointer to a CWanted class containing the wanted information for the PlayerPed.
 */
//CWanted	* CPlayerPedSA::GetWanted (  )
//{
	//return internalInterface->Wanted;
//}

/**
 * Gets the current weapon type that the playerped is using
 * @return DWORD containing the current weapon type
 * \todo Check this is the weapon type, not the actual weapon ID (or whatever)
 */
/*DWORD CPlayerPedSA::GetCurrentWeaponType (  )
{
	return internalInterface->CurrentWeapon;
}*/

/** 
 * Gets the time the last shot was fired by the playerped
 * @return DWORD containing a system time value
 */
/*DWORD CPlayerPedSA::GetLastShotTime (  )
{
	return internalInterface->LastShotTime;
}
*/
/**
 * Checks if the player is stationary on foot
 * \todo Does this duplicate?
 * @return BOOL TRUE if the player is stationary on foot, FALSE otherwise
 */
/*
BOOL CPlayerPedSA::IsStationaryOnFoot (  )
{
	return internalInterface->StationaryOnFoot;
}*/

/**
 * Resets the played ped to their initial state
 * \note This also resets some global values, such as game speed
 */
/*
VOID CPlayerPedSA::ResetToInitialState (  )
{
	DWORD dwFunction = FUNC_SetInitialState;
	DWORD dwThis = (DWORD)internalInterface;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunction
	}
}*/

/**
 * Clears information related to the player targeting
 */
/*
VOID CPlayerPedSA::ClearWeaponTarget (  )
{
	DWORD dwFunction = FUNC_ClearWeaponTarget;
	DWORD dwThis = (DWORD)internalInterface;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunction
	}
}*/