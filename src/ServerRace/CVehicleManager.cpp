/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVehicleManager.cpp
*  PURPOSE:     Holds all vehicles
*
*****************************************************************************/

#include "StdInc.h"

bool CVehicleManager::IsValidModel ( unsigned int uiModel )
{
    return ( uiModel >= 400 && uiModel <= 611 && uiModel != 449 && uiModel != 537 && uiModel != 538 && uiModel != 569 && uiModel != 570 && uiModel != 590 &&
             uiModel != 435 && uiModel != 450 && uiModel != 591 && uiModel != 606 && uiModel != 607 && uiModel != 584 && uiModel != 608 && uiModel != 611 && uiModel != 610 );
}


bool CVehicleManager::HasLandingGear ( unsigned int uiModel )
{
    return ( uiModel == 592 || uiModel == 577 || uiModel == 553 || uiModel == 476 || uiModel == 519 || uiModel == 520 || uiModel == 513 );
}


bool CVehicleManager::HasAdjustableProperty ( unsigned int uiModel )
{
    return ( uiModel == 520 || uiModel == 525 || uiModel == 524 || uiModel == 486 || uiModel == 406 || uiModel == 443 || uiModel == 531 || uiModel == 530 || uiModel == 592 );
}


CVehicleColor CVehicleManager::GetRandomColor ( unsigned short usModel )
{
    return m_pColorManager->GetRandomColor ( usModel );
}


void CVehicleManager::DeleteAll ( void )
{
    m_bRemoving = true;

    list < CVehicle* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
}


CVehicleManager::~CVehicleManager ( void )
{
    DeleteAll ();
    delete m_pColorManager;
}


void CVehicleManager::RemoveFromList ( CVehicle* pVehicle )
{
    if ( !m_bRemoving )
    {
        m_List.remove ( pVehicle );
    }
}


CVehicleColorManager* CVehicleManager::GetColorManager ( void )
{
    return m_pColorManager;
}


CVehicleManager::CVehicleManager ( void )
{
    m_pColorManager = new CVehicleColorManager;
    m_bRemoving = false;
}


CVehicle* CVehicleManager::AddToList ( CVehicle* pVehicle )
{
    m_List.push_back ( pVehicle );
    return pVehicle;
}
