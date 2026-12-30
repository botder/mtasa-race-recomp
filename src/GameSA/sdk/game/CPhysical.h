/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		sdk/game/CPhysical.h
*  PURPOSE:		Physical entity interface
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAME_PHYSICAL
#define __CGAME_PHYSICAL

#include "CEntity.h"

class CPhysical : public CEntity
{
public:

	virtual CVector	*   GetMoveSpeed                ( CVector * vecMoveSpeed )=0;
	virtual CVector	*   GetTurnSpeed                ( CVector * vecTurnSpeed )=0;
	virtual VOID		SetMoveSpeed                ( CVector * vecMoveSpeed )=0;
	virtual VOID		SetTurnSpeed                ( CVector * vecTurnSpeed )=0;


	virtual VOID		ProcessCollision()=0;



/*	virtual VOID		SetMass(FLOAT fMass)=0;
	virtual VOID		SetMassMultiplier(FLOAT fMassMultiplier)=0;
	virtual FLOAT		GetMassMultiplier()=0;
	virtual VOID		SetAirResistance(FLOAT fAirResistance)=0;
	virtual FLOAT		GetAirResistance()=0;
	virtual VOID		SetCenterOfMass(CVector * vecCenterOfMass)=0;
	virtual CVector	* GetCenterOfMass()=0;
	virtual BOOL		GetExtraHeavy()=0;
	virtual VOID		SetExtraHeavy(BOOL bExtraHeavy)=0;
	virtual BOOL		GetDoGravity()=0;
	virtual VOID		SetDoGravity(BOOL bDoGravity)=0;
	virtual BOOL		GetInfiniteMass()=0;
	virtual VOID		SetInfiniteMass(BOOL bInfiniteMass)=0;
	virtual BOOL		GetPositionFrozen()=0;
	virtual VOID		SetPositionFrozen(BOOL bPositionFrozen)=0;
	virtual BYTE		GetLastMaterialToHaveBeenStandingOn()=0;*/

};

#endif