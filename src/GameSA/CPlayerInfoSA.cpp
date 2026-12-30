/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        game_sa/CPlayerInfoSA.cpp
*  PURPOSE:     Player ped type information
*  DEVELOPERS:  Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

void CPlayerInfoSA::SetClothesTextureAndModel ( const char * szTexture, const char * szModel, int iType )
{
	DEBUG_TRACE("void CPlayerInfoSA::SetClothesTextureAndModel ( const char * szTexture, const char * szModel, int iType )");
	DWORD dwFunc = FUNC_CPedClothesDesc_SetTextureAndModel;
	DWORD dwThis = (DWORD)this->internalInterface->PlayerPedData.m_pClothes;
	_asm
	{
		mov		ecx, dwThis
		push	iType
		push	szModel
		push	szTexture
		call	dwFunc
	}
}


void CPlayerInfoSA::RebuildPlayer ( void )
{
	DEBUG_TRACE("void CPlayerInfoSA::RebuildPlayer ( void )");
	DWORD dwFunc = FUNC_CClothes_RebuildPlayer;
	DWORD dwPed = (DWORD)this->internalInterface->pPed;
	_asm
	{
		push	0
		push	dwPed
		call	dwFunc
		add		esp, 8
	}
}


CWanted * CPlayerInfoSA::GetWanted ( )
{
	DEBUG_TRACE("CWanted * CPlayerInfoSA::GetWanted ( )");

	if ( !wanted )
		wanted = new CWantedSA(this->internalInterface->PlayerPedData.m_Wanted); 

	return wanted;
}
