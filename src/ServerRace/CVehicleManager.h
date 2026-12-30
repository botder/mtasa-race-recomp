/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVehicleManager.h
*  PURPOSE:     Holds all vehicles
*
*****************************************************************************/

#ifndef __CVEHICLEMANAGER_H
#define __CVEHICLEMANAGER_H

#include "CVehicle.h"
#include "CVehicleColorManager.h"

#include <list>

class CVehicleManager
{
    friend class CVehicle;

public:
                                        CVehicleManager             ( void );
                                        ~CVehicleManager            ( void );

    CVehicleColorManager*   GetColorManager             ( void );

    void                                DeleteAll                   ( void );

    CVehicleColor                       GetRandomColor              ( unsigned short usModel );

    static bool                         IsValidModel                ( unsigned int uiModel );
    static bool                         HasLandingGear              ( unsigned int uiModel );
    static bool                         HasAdjustableProperty       ( unsigned int uiModel );

private:
    CVehicle*                           AddToList                   ( CVehicle* pVehicle );
    void                                RemoveFromList              ( CVehicle* pVehicle );

    CVehicleColorManager*               m_pColorManager;
    list < CVehicle* >                  m_List;
    bool                                m_bRemoving;
};

#endif
