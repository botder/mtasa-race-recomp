/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CSpawnpoint.h
*  PURPOSE:     Spawnpoint
*
*****************************************************************************/

#ifndef __CSPAWNPOINT_H
#define __CSPAWNPOINT_H

#include "CVector.h"

struct CSpawnpoint
{
    CSpawnpoint ( void )
    {
        usRotation = 0;
        uiUsed = 0;
        usVehicle = 522;
    };

    const CVector&  GetPosition ( void )    { return vecPosition; };
    unsigned short  GetRotation ( void )    { return usRotation; };
    void            SetUsed     ( unsigned int uiTime ) { uiUsed = uiTime; };
    unsigned short  GetVehicle  ( void )    { return usVehicle; };

    CVector         vecPosition;
    unsigned short  usRotation;
    unsigned short  usVehicle;
    unsigned int    uiUsed;
};

#endif
