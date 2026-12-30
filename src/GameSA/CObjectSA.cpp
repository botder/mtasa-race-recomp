/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CObjectSA.cpp
*  PURPOSE:		Object entity
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Jax <>
*               Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

//#define MTA_USE_BUILDINGS_AS_OBJECTS

// GTA uses this to pass to CFileLoader::LoadObjectInstance the info it wants to load
struct CFileObjectInstance
{
    float x;
    float y;
    float z;
    float rx;
    float ry;
    float rz;
    float rr; // = 1
    DWORD modelId;
    DWORD areaNumber;
    long flags; // = -1
};

CObjectSA::CObjectSA(CObjectSAInterface * objectInterface)
{
	DEBUG_TRACE("CObjectSA::CObjectSA(CObjectSAInterface * objectInterface)");
	this->SetInterface(objectInterface);
}

CObjectSA::CObjectSA( DWORD dwModel )
{
	DEBUG_TRACE("CObjectSA::CObjectSA( DWORD dwModel )");

	DWORD CObjectCreate = FUNC_CObject_Create;	
	DWORD dwObjectPtr = 0;
	_asm
	{
		push	1
		push	dwModel
		call	CObjectCreate
		add		esp, 8
		mov		dwObjectPtr, eax
	}

	this->SetInterface((CEntitySAInterface *)dwObjectPtr);

	CWorldSA * world = (CWorldSA *)pGame->GetWorld();
	world->Add(this->GetInterface());

	this->BeingDeleted = FALSE;
	this->DoNotRemoveFromGame = FALSE;

	*(BYTE *)(dwObjectPtr + 316) = 6;   // Related to moving stuff (eg: fire hydrants, default is 2)
	this->GetInterface()->bIsStatic = true;
	this->GetInterface()->bStreamingDontDelete = true;
}

CObjectSA::~CObjectSA( )
{
	DEBUG_TRACE("CObjectSA::~CObjectSA( )");
	OutputDebugString("Attempting to destroy Object\n");
	if(!this->BeingDeleted && DoNotRemoveFromGame == false)
	{
		CWorldSA * world = (CWorldSA *)pGame->GetWorld();
		world->Remove(this->GetInterface());

		DWORD dwThis = (DWORD)this->GetInterface();
		DWORD dwFunc = this->GetInterface()->vtbl->Remove;
		_asm
		{
			mov		ecx, dwThis
			call	dwFunc
		}

		dwFunc = this->GetInterface()->vtbl->SCALAR_DELETING_DESTRUCTOR; // we use the vtbl so we can be type independent
		_asm	
		{
			mov		ecx, dwThis
			push	1			//delete too
			call	dwFunc
		}

		this->BeingDeleted = true;
		((CPoolsSA *)pGame->GetPools())->RemoveObject((CObject *)this);
		OutputDebugString("Destroying Object\n");
	}
}

void CObjectSA::Explode()
{
	DWORD dwFunc = FUNC_CObject_Explode;
	DWORD dwThis = (DWORD)this->GetInterface();

	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
	}
}

void CObjectSA::SetScale( float faScale )
{
	DWORD dwFunc = 0x4745E0;
	DWORD dwThis = (DWORD)this->GetInterface();
	_asm
	{
		push	faScale
		mov		ecx, dwThis
		call	dwFunc
	}

//	*(FLOAT *)(this->GetInterface() + 348) = fScale;
}

void CObjectSA::SetHealth ( float fHealth )
{
    *(float *)(this->GetInterface() + 340) = fHealth;
}

float CObjectSA::GetHealth ( void )
{
    return *(float *)(this->GetInterface() + 340);
}

