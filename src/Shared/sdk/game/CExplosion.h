/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		sdk/game/CExplosion.h
*  PURPOSE:		Explosition interface
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAME_EXPLOSION
#define __CGAME_EXPLOSION

#include <CVector.h>
#include "CEntity.h"

enum eExplosionType
{
	EXP_TYPE_GRENADE,
	EXP_TYPE_MOLOTOV,
	EXP_TYPE_ROCKET,
	EXP_TYPE_ROCKET_WEAK,
	EXP_TYPE_CAR,
	EXP_TYPE_CAR_QUICK,
	EXP_TYPE_BOAT,
	EXP_TYPE_HELI,
	EXP_TYPE_MINE,
	EXP_TYPE_OBJECT,
	EXP_TYPE_TANK_GRENADE,
	EXP_TYPE_SMALL,
	EXP_TYPE_TINY,
};

class CExplosion
{
public:
};

#endif