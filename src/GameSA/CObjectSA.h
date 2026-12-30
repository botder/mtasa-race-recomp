/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CObjectSA.h
*  PURPOSE:		Header file for object entity class
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Jax <>
*               Cecill Etheredge <ijsf@gmx.net>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "CVehicleSA.h"
#include "CPedSA.h"

#ifndef __CGAMESA_OBJECT
#define __CGAMESA_OBJECT

#include <game/CObject.h>
#include "CPhysicalSA.h"


#define FUNC_CObject_Create				0x5A1F60
#define FUNC_CObject_Explode			0x5A1340

class CObjectSAInterface : public CPhysicalSAInterface // + 372 = burn time stop , +348 = scale // +340 = health
{
	DWORD Padding[29];
};

class CObjectSA : public CObject, public CPhysicalSA
{
private:

public:
	                            CObjectSA           ( CObjectSAInterface * objectInterface );
	                            CObjectSA           ( DWORD dwModel );
	                            ~CObjectSA          ( void );


	void                        Explode             ( void );
	void                        SetScale            ( float fScale );
    void                        SetHealth           ( float fHealth );
    float                       GetHealth           ( void );

	FORWARD_CEntity ( CEntitySA )
	FORWARD_CPhysical ( CPhysicalSA )
};

/*
#define COBJECTSA_DEFINED
#define COBJECTSAINTERFACE_DEFINED
*/

#endif