/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        mods/deathmatch/logic/CVehicleColorManager.h
*  PURPOSE:     Vehicle entity color manager class
*  DEVELOPERS:  Christian Myhre Lundheim <>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CVEHICLECOLORMANAGER_H
#define __CVEHICLECOLORMANAGER_H

#include "CVehicleColors.h"

class CVehicleColorManager
{
public:
                            CVehicleColorManager                ( void );
                            ~CVehicleColorManager               ( void );

    bool                    Load                                ( const char* szFilename );
    bool                    Generate                            ( const char* szFilename );
    void                    Reset                               ( void );

    void                    AddColor                            ( unsigned short usModel, const CVehicleColor& colVehicle );
    CVehicleColor           GetRandomColor                      ( unsigned short usModel );

private:
    CVehicleColors          m_Colors [212];
};

#endif
