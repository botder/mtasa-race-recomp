/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CBuildingSA.cpp
*  PURPOSE:		Building physical entity
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

CBuildingSA::CBuildingSA( DWORD dwModel )
{
	DEBUG_TRACE("CBuildingSA::CBuildingSA( DWORD dwModel )");

	DWORD CBuilding_operator_new = FUNC_CBuilding_operator_new;
	DWORD CBuilding_constructor = FUNC_CBuilding_Constructor;

	DWORD dwBuildingPtr = 0;
	_asm
	{
		push	SIZEOF_CBuilding
		call	CBuilding_operator_new
		add		esp, 4
		mov		dwBuildingPtr, eax
	}

	if ( dwBuildingPtr )
	{
		_asm
		{
			mov		ecx, dwBuildingPtr
			call	CBuilding_constructor
		}
	}

	this->SetInterface((CEntitySAInterface *)dwBuildingPtr);

	DWORD dwThis = (DWORD)this->GetInterface();
	DWORD dwFunc = this->GetInterface()->vtbl->SetModelIndexNoCreate;	
	_asm	
	{
		mov		ecx, dwThis
		push	dwModel	
		call	dwFunc
	}

	CWorldSA * world = (CWorldSA *)pGame->GetWorld();
	world->Add(this->GetInterface());

	CEntitySAInterface * building = this->GetInterface();

	_asm int 3

	dwFunc = 0x533D30; // createrwobject
	_asm
	{
		mov		ecx, building
		call	dwFunc
	}
}
