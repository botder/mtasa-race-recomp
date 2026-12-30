/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        game_sa/CTrailerSA.h
*  PURPOSE:     Header file for trailer vehicle entity class
*  DEVELOPERS:  Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_TRAILER
#define __CGAMESA_TRAILER

#include <game/CTrailer.h>
#include "CAutomobileSA.h"

class CTrailerSAInterface : public CAutomobileSAInterface
{
	// fill this
};

class CTrailerSA : public CTrailer, public CAutomobileSA
{
private:
public:
	                            CTrailerSA( eVehicleTypes dwModelID );

	FORWARD_CEntity ( CAutomobileSA )
	FORWARD_CPhysical ( CAutomobileSA )
	FORWARD_CVehicle ( CAutomobileSA )
	FORWARD_CAutomobile ( CAutomobileSA )
};

#endif