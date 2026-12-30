/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CExplosionSA.cpp
*  PURPOSE:		Explosion
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"

/**
 * \todo Handle objects creating explosions
 */
BOOL CExplosionSA::IsActive()
{
	DEBUG_TRACE("BOOL CExplosionSA::IsActive()");
	return this->GetInterface()->m_cExplosionActive;
}

VOID CExplosionSA::Remove()
{
	DEBUG_TRACE("VOID CExplosionSA::Remove()");
	this->GetInterface()->m_cExplosionActive = FALSE;
}

