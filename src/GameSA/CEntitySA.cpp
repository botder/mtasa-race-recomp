/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CEntitySA.cpp
*  PURPOSE:		Base entity
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Kent Simon <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Jax <>
*               Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

extern CGameSA * pGame;

/*VOID CEntitySA::SetModelAlpha ( int iAlpha )
{
	this->internalInterface->ModelClump->SetAlpha(iAlpha);
}*/
VOID CEntitySA::SetPosition(float fX, float fY, float fZ)
{
	DEBUG_TRACE("VOID CEntitySA::SetPosition(float fX, float fY, float fZ)");
    CVector * vecPos;
    if ( m_pInterface->Placeable.matrix )
    {
        vecPos = &m_pInterface->Placeable.matrix->vPos;
    }
    else
    {
        vecPos = &m_pInterface->Placeable.m_transform.m_translate;
    }

    if ( vecPos )
    {
        vecPos->fX = fX;
        vecPos->fY = fY;
        vecPos->fZ = fZ;
    }
}

VOID CEntitySA::Teleport ( float fX, float fY, float fZ )
{
    DEBUG_TRACE("VOID CEntitySA::Teleport ( float fX, float fY, float fZ )");
    if ( m_pInterface->Placeable.matrix )
    {
	    DWORD dwFunc = m_pInterface->vtbl->Teleport;
	    DWORD dwThis = (DWORD) m_pInterface;
	    _asm
	    {
		    mov		ecx, dwThis
		    push	1
		    push	fZ
		    push	fY
		    push	fX
		    call	dwFunc
	    }
    }
    else
    {
        SetPosition ( fX, fY, fZ );
    }


}

VOID CEntitySA::ProcessControl ( void )
{
    DEBUG_TRACE("VOID CEntitySA::ProcessControl ( void )");
	DWORD dwFunc = m_pInterface->vtbl->ProcessControl;
	DWORD dwThis = (DWORD) m_pInterface;
	if ( dwFunc )
	{
		_asm
		{
			mov		ecx, dwThis
			call	dwFunc
		}
	}
}

VOID CEntitySA::SetupLighting ( )
{
    DEBUG_TRACE("VOID CEntitySA::SetupLighting ( )");
	DWORD dwFunc = m_pInterface->vtbl->SetupLighting;
	DWORD dwThis = (DWORD) m_pInterface;
	if ( dwFunc )
	{
		_asm
		{
			mov		ecx, dwThis
			call	dwFunc
		}
	}
}

VOID CEntitySA::Render ( )
{
    DEBUG_TRACE("VOID CEntitySA::Render ( )");
	DWORD dwFunc = 0x59F180; //m_pInterface->vtbl->Render;
	DWORD dwThis = (DWORD) m_pInterface;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
	}

/*	DWORD dwFunc = 0x553260;
	DWORD dwThis = (DWORD) m_pInterface;

	_asm
	{
		push	dwThis
		call	dwFunc
		add		esp, 4
	}*/


}


VOID CEntitySA::SetOrientation ( float fX, float fY, float fZ )
{
    DEBUG_TRACE("VOID CEntitySA::SetOrientation ( float fX, float fY, float fZ )");
	pGame->GetWorld()->Remove ( this );
	DWORD dwThis = (DWORD) m_pInterface;
	DWORD dwFunc = FUNC_SetOrientation;
	_asm
	{
        // ChrML: I've switched the X and Z at this level because that's how the real rotation
        //        is. GTA has kinda swapped them in this function.

		push	fX
		push	fY
		push	fZ
		mov		ecx, dwThis
		call	dwFunc
	}

	dwFunc = 0x446F90;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
	}

	dwFunc = 0x532B00;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
	}

	pGame->GetWorld()->Add ( this );
}

VOID CEntitySA::FixBoatOrientation ( void )
{
    DEBUG_TRACE("VOID CEntitySA::FixBoatOrientation ( void )");
	pGame->GetWorld()->Remove ( this );
	DWORD dwThis = (DWORD) m_pInterface;
	DWORD dwFunc = 0x446F90;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
	}

	dwFunc = 0x532B00;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
	}

	pGame->GetWorld()->Add ( this );
}

VOID CEntitySA::SetPosition( CVector * vecPosition )
{
	DEBUG_TRACE("VOID CEntitySA::SetPosition( CVector * vecPosition )");
/*	FLOAT fX = vecPosition->fX;
	FLOAT fY = vecPosition->fY;
	FLOAT fZ = vecPosition->fZ;
	DWORD dwFunc = 0x5A17B0;
	DWORD dwThis = (DWORD) m_pInterface;
	_asm
	{
		mov		ecx, dwThis
		push 0
		push fZ
		push fY
		push fX
		call	dwFunc
	}*/

    if ( vecPosition )
        SetPosition ( vecPosition->fX, vecPosition->fY, vecPosition->fZ );
}

CVector * CEntitySA::GetPosition( )
{
	DEBUG_TRACE("CVector * CEntitySA::GetPosition( )");
    if ( m_pInterface->Placeable.matrix )
	    return &m_pInterface->Placeable.matrix->vPos;
    else
        return &m_pInterface->Placeable.m_transform.m_translate; 
}
void CEntitySA::SetRoll ( CVector * vecRoll )
{
    if ( m_pInterface->Placeable.matrix )
    {
        m_pInterface->Placeable.matrix->vRoll = *vecRoll;
    }
}   
void CEntitySA::SetDirection ( CVector * vecDir )
{
    if ( m_pInterface->Placeable.matrix )
    {
        m_pInterface->Placeable.matrix->vDirection = *vecDir;
    }
}

void CEntitySA::SetWas ( CVector * vecWas )
{
    if ( m_pInterface->Placeable.matrix )
    {
        m_pInterface->Placeable.matrix->vWas = *vecWas;
    }
}


CMatrix * CEntitySA::GetMatrix ( CMatrix * matrix )
{
	DEBUG_TRACE("CMatrix * CEntitySA::GetMatrix ( CMatrix * matrix )");
    if ( this->GetInterface()->Placeable.matrix && matrix )
    {
	    memcpy(&matrix->vDirection,		&this->GetInterface()->Placeable.matrix->vDirection, sizeof(CVector));
	    memcpy(&matrix->vPos,			&this->GetInterface()->Placeable.matrix->vPos, sizeof(CVector));
	    memcpy(&matrix->vWas,			&this->GetInterface()->Placeable.matrix->vWas, sizeof(CVector));
	    memcpy(&matrix->vRoll,			&this->GetInterface()->Placeable.matrix->vRoll, sizeof(CVector));
	    return matrix;
    }
    else
    {
        return NULL;
    }
}

VOID CEntitySA::SetMatrix ( CMatrix * matrix )
{
	DEBUG_TRACE("VOID CEntitySA::SetMatrix ( CMatrix * matrix )");
    if ( m_pInterface->Placeable.matrix && matrix )
    {
	    memcpy(&m_pInterface->Placeable.matrix->vDirection,		&matrix->vDirection, sizeof(CVector));
	    memcpy(&m_pInterface->Placeable.matrix->vPos,			&matrix->vPos, sizeof(CVector));
	    memcpy(&m_pInterface->Placeable.matrix->vWas,			&matrix->vWas, sizeof(CVector));
	    memcpy(&m_pInterface->Placeable.matrix->vRoll,			&matrix->vRoll, sizeof(CVector));

        m_pInterface->Placeable.m_transform.m_translate = matrix->vPos;
    }
}

WORD CEntitySA::GetModelIndex ()
{
	DEBUG_TRACE("WORD CEntitySA::GetModelIndex ()");
	return m_pInterface->m_nModelIndex;
}

eEntityType CEntitySA::GetEntityType ()
{
	DEBUG_TRACE("eEntityType CEntitySA::GetEntityType ()");
	WORD wModelIndex = m_pInterface->m_nModelIndex;

	if ( wModelIndex > 0 && wModelIndex < 126 )
		return ENTITY_TYPE_PED;
	else if ( wModelIndex > 400 && wModelIndex < 612 )
		return ENTITY_TYPE_VEHICLE;
	else
		return ENTITY_TYPE_OBJECT;
}

FLOAT CEntitySA::GetDistanceFromCentreOfMassToBaseOfModel()
{
	DEBUG_TRACE("FLOAT CEntitySA::GetDistanceFromCentreOfMassToBaseOfModel()");
	DWORD dwFunc = FUNC_GetDistanceFromCentreOfMassToBaseOfModel;
	DWORD dwThis = (DWORD) m_pInterface;
	FLOAT fReturn;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
		fstp	fReturn
	}
	return fReturn;
}	

VOID CEntitySA::SetEntityStatus( eEntityStatus bStatus )
{
	DEBUG_TRACE("VOID CEntitySA::SetEntityStatus( eEntityStatus bStatus )");
	m_pInterface->nStatus = bStatus;
}

BYTE CEntitySA::GetEntityStatus( )
{
	DEBUG_TRACE("eEntityStatus CEntitySA::GetEntityStatus( )");
	return m_pInterface->nStatus;
}

VOID CEntitySA::SetAlpha(DWORD dwAlpha)
{
	DEBUG_TRACE("VOID CEntitySA::SetAlpha(DWORD dwAlpha)");
	DWORD dwFunc = FUNC_SetRwObjectAlpha;
	DWORD dwThis = (DWORD) m_pInterface;
	_asm
	{
		mov		ecx, dwThis
		push	dwAlpha
		call	dwFunc
	}
}

bool CEntitySA::IsOnScreen ()
{
	DEBUG_TRACE("bool CEntitySA::IsOnScreen ()");
	DWORD dwFunc = FUNC_IsVisible; //FUNC_IsOnScreen;
	DWORD dwThis = (DWORD) m_pInterface;
	bool bReturn = false;
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
		mov		bReturn, al
	}
	return bReturn;
}


bool CEntitySA::IsVisible ( void )
{
    return m_pInterface->bIsVisible;
}


void CEntitySA::SetVisible ( bool bVisible )
{
    m_pInterface->bIsVisible = bVisible;
}

VOID CEntitySA::MatrixConvertFromEulerAngles ( float fX, float fY, float fZ, int iUnknown )
{
    CMatrix_Padded * matrixPadded = m_pInterface->Placeable.matrix;
    if ( matrixPadded )
    {
        DWORD dwFunc = FUNC_CMatrix__ConvertFromEulerAngles;
        _asm
        {
            push    iUnknown
            push    fZ
            push    fY
            push    fX
            mov     ecx, matrixPadded
            call    dwFunc
        }
    }
}

VOID CEntitySA::MatrixConvertToEulerAngles ( float * fX, float * fY, float * fZ, int iUnknown )
{
    CMatrix_Padded * matrixPadded = m_pInterface->Placeable.matrix;
    if ( matrixPadded )
    {
        DWORD dwFunc = FUNC_CMatrix__ConvertToEulerAngles;
        _asm
        {
            push    iUnknown
            push    fZ
            push    fY
            push    fX
            mov     ecx, matrixPadded
            call    dwFunc
        }
    }
}

bool CEntitySA::IsPlayingAnimation ( char * szAnimName )
{
    DWORD dwReturn = 0;
    DWORD dwFunc = FUNC_RpAnimBlendClumpGetAssociation;
    DWORD dwThis = (DWORD)m_pInterface->m_pRwObject;

    _asm
    {
        push    szAnimName
        push    dwThis
        call    dwFunc
        add     esp, 8
        mov     dwReturn, eax
    }
    if ( dwReturn )
        return true;
    else
        return false;
}

