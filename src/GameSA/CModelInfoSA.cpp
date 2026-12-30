/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CModelInfoSA.cpp
*  PURPOSE:		Entity model information handler
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Cecill Etheredge <ijsf@gmx.net>
*               Christian Myhre Lundheim <>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"

extern CGameSA * pGame;


BOOL CModelInfoSA::IsBoat ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsBoat ( )");
	DWORD dwFunction = FUNC_IsBoatModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}

BOOL CModelInfoSA::IsCar ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsCar ( )");
	DWORD dwFunction = FUNC_IsCarModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}

BOOL CModelInfoSA::IsTrain ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsTrain ( )");
	DWORD dwFunction = FUNC_IsTrainModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}	

BOOL CModelInfoSA::IsHeli ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsHeli ( )");
	DWORD dwFunction = FUNC_IsHeliModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}	

BOOL CModelInfoSA::IsPlane ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsPlane ( )");
	DWORD dwFunction = FUNC_IsPlaneModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}	

BOOL CModelInfoSA::IsBike ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsBike ( )");
	DWORD dwFunction = FUNC_IsBikeModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}

BOOL CModelInfoSA::IsFakePlane ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsFakePlane ( )");
	DWORD dwFunction = FUNC_IsFakePlaneModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}	

BOOL CModelInfoSA::IsMonsterTruck ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsMonsterTruck ( )");
	DWORD dwFunction = FUNC_IsMonsterTruckModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}

BOOL CModelInfoSA::IsQuadBike ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsQuadBike ( )");
	DWORD dwFunction = FUNC_IsQuadBikeModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}	

BOOL CModelInfoSA::IsBmx ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsBmx ( )");
	DWORD dwFunction = FUNC_IsBmxModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}	

BOOL CModelInfoSA::IsTrailer ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsTrailer ( )");
	DWORD dwFunction = FUNC_IsTrailerModel;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}	

BOOL CModelInfoSA::IsVehicle ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsVehicle ( )");
	DWORD dwFunction = FUNC_IsVehicleModelType;
	DWORD ModelID = m_dwModelID;
	BYTE bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunction
		mov		bReturn, al
		add		esp, 4
	}
	return (BOOL)bReturn;
}	

char * CModelInfoSA::GetNameIfVehicle ( )
{
	DEBUG_TRACE("char * CModelInfoSA::GetNameIfVehicle ( )");
//	if(this->IsVehicle())
//	{
		DWORD dwModelInfo = ARRAY_ModelInfo;
		DWORD dwFunc = FUNC_CText_Get;
		DWORD ModelID = m_dwModelID;
		DWORD dwReturn = 0;

		_asm
		{		
			push	eax
			push	ebx
			push	ecx

			mov		ebx, ModelID
			lea		ebx, [ebx*4]
			add		ebx, ARRAY_ModelInfo
			mov		eax, [ebx]
			add		eax, 50

			push	eax
			mov		ecx, CLASS_CText
			call	dwFunc

			mov		dwReturn, eax

			pop		ecx
			pop		ebx
			pop		eax
		}
		return (char *)dwReturn;
//	}
//	return NULL;
}

VOID CModelInfoSA::Request( BOOL bAndLoad, BOOL bWaitForLoad )
{
	DEBUG_TRACE("VOID CModelInfoSA::Request( BOOL bAndLoad, BOOL bWaitForLoad )");
	if(IsLoaded()) return; // don't bother loading it if it already is

	DWORD dwFunction = FUNC_RequestModel;
	DWORD ModelID = m_dwModelID;
	_asm
	{
		push	0
		push	ModelID
		call	dwFunction
		add		esp, 8
	}

	int iTimeToWait = 10;
	if(bAndLoad)
	{
		LoadAllRequestedModels();
		if(bWaitForLoad)
		{
			while(!this->IsLoaded() && iTimeToWait != 0)
			{
				iTimeToWait--;
				Sleep(10);
			}
		}
	}
}

VOID CModelInfoSA::Remove ( )
{
	DEBUG_TRACE("VOID CModelInfoSA::Remove ( )");
	DWORD dwFunction = FUNC_RemoveModel;
	DWORD ModelID = m_dwModelID;
	_asm
	{
		push	ModelID
		call	dwFunction
		add		esp, 4
	}
}

VOID CModelInfoSA::LoadAllRequestedModels ( )
{
	DEBUG_TRACE("VOID CModelInfoSA::LoadAllRequestedModels ( )");

	DWORD dwFunction = FUNC_LoadAllRequestedModels;
    
    //if ( m_dwModelID >= 400 && m_dwModelID < 615 )
        //dwSlot = 1;
	_asm
	{
		push	0
		call	dwFunction
		add		esp, 4
	}
}

BYTE CModelInfoSA::GetLevelFromPosition ( CVector * vecPosition )
{
	DEBUG_TRACE("BYTE CModelInfoSA::GetLevelFromPosition ( CVector * vecPosition )");
	DWORD dwFunction = FUNC_GetLevelFromPosition;
	BYTE bReturn = 0;
	_asm
	{
		push	vecPosition
		call	dwFunction
		add		esp, 4
		mov		bReturn, al
	}
	return bReturn;
}

BOOL CModelInfoSA::IsLoaded ( )
{
	DEBUG_TRACE("BOOL CModelInfoSA::IsLoaded ( )");
	//return (BOOL)*(BYTE *)(ARRAY_ModelLoaded + ((dwModelID + m_dwModelID * 4)*4));
	DWORD dwFunc = FUNC_CStreaming__HasModelLoaded;
	DWORD ModelID = m_dwModelID;

	BOOL bReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunc
		movzx	eax, al
		mov		bReturn, eax
		pop		eax
	}
	return bReturn;
}

BYTE CModelInfoSA::GetFlags ( )
{
	DWORD dwFunc = FUNC_GetModelFlags;
	DWORD ModelID = m_dwModelID;
	BYTE bFlags = 0;
	_asm
	{
		push	ModelID
		call	dwFunc
		add		esp, 4
		mov		bFlags, al
	}
	return bFlags;
}

CBoundingBox * CModelInfoSA::GetBoundingBox ( )
{
	DWORD dwFunc = FUNC_GetBoundingBox;
	DWORD ModelID = m_dwModelID;
	CBoundingBox * dwReturn = 0;
	_asm
	{
		push	ModelID
		call	dwFunc
		add		esp, 4
		mov		dwReturn, eax
	}
	return dwReturn;
}

bool CModelInfoSA::IsValid ( )
{
	DWORD dwModelInfo = 0;
	DWORD ModelID = m_dwModelID;
    _asm
    {
        mov     eax, ModelID
        mov     eax, ARRAY_ModelInfo[eax*4]
        mov     dwModelInfo, eax
    }

	if ( dwModelInfo )
		return true;
	else
		return false;
}

float CModelInfoSA::GetDistanceFromCentreOfMassToBaseOfModel ( )
{

	DWORD dwModelInfo = 0;
	DWORD ModelID = m_dwModelID;
	FLOAT fReturn = 0;
    _asm
    {
        mov     eax, ModelID
        mov     eax, ARRAY_ModelInfo[eax*4]
		mov		eax, [eax+20]
        cmp     eax, 0
        jz      skip
		fld		[eax + 8]
		fchs
		fstp	fReturn
skip:
    }
	return fReturn;
}

void CModelInfoSA::AddRef ( void )
{
	if ( m_dwReferences == 0 )
	{
		if ( !IsLoaded () )
			Request ( TRUE, TRUE );
	}

	m_dwReferences++;
}

void CModelInfoSA::RemoveRef ( void )
{
	m_dwReferences--;
	if ( m_dwReferences == 0 )
		Remove ();
}

// Imported from CPedModelInfoSA!
