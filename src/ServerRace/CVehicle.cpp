/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVehicle.cpp
*  PURPOSE:     Vehicle class
*
*****************************************************************************/

#include "StdInc.h"

CVehicle::~CVehicle ( void )
{
    m_pVehicleManager->RemoveFromList ( this );
}


bool CVehicle::IsValidModel ( void )
{
    return CVehicleManager::IsValidModel ( m_usModel );
}


void CVehicle::SetFrozen ( bool bUnknown )
{
    m_bFrozen = bUnknown;
}


bool CVehicle::IsFrozen ( void )
{
    return m_bFrozen;
}


void CVehicle::GetTurret ( float& fX, float& fY )
{
    fX = m_fTurretX;
    fY = m_fTurretY;
}


void CVehicle::SetTurret ( float fX, float fY )
{
    m_fTurretX = fX;
    m_fTurretY = fY;
}


CVehicle::CVehicle ( CVehicleManager* pVehicleManager, unsigned short usModel, unsigned short usUnknown )
{
    m_pVehicleManager = pVehicleManager;
    m_usModel = usModel;
    m_usUnknown4 = usUnknown;
    m_bFrozen = false;
    m_fHealth = 1000.0f;

    pVehicleManager->AddToList ( this );
    m_Color = m_pVehicleManager->GetRandomColor ( m_usModel );
}
