/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		sdk/game/CPlayerInfo.h
*  PURPOSE:		Player entity information interface
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAME_PLAYERINFO
#define __CGAME_PLAYERINFO

#include "Common.h"
#include "CWanted.h"
#include "CVehicle.h"

class CPlayerInfo
{
public:
	virtual void			SetClothesTextureAndModel	( const char * szTexture, const char * szModel, int iType )=0;
	virtual void			RebuildPlayer				( void )=0;
	virtual CWanted		*	GetWanted					( void )=0;
};

#endif