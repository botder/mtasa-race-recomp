#include "StdInc.h"

// Passenger seats for the models 400 to 611, 255 is none at all
static unsigned char g_ucMaxPassengers [ 212 ] =
{
    3, 1, 1, 1, 3, 3, 0, 1, 1, 3, 1, 1, 1, 3, 1, 1, 3, 1, 3, 1,
    3, 3, 1, 1, 1, 0, 3, 3, 3, 1, 0, 8, 0, 1, 1, 255, 1, 8, 3, 1,
    3, 0, 1, 1, 1, 3, 0, 1, 0, 255, 255, 1, 0, 0, 0, 1, 1, 1, 3, 3,
    1, 1, 1, 1, 1, 1, 3, 3, 1, 1, 3, 1, 0, 0, 1, 1, 0, 1, 1, 3,
    1, 0, 3, 2, 0, 0, 0, 3, 1, 1, 3, 1, 3, 0, 1, 1, 1, 3, 3, 1,
    1, 1, 1, 1, 1, 1, 1, 3, 1, 0, 0, 1, 0, 0, 1, 1, 3, 1, 1, 0,
    0, 1, 1, 1, 1, 1, 1, 1, 1, 3, 0, 0, 0, 1, 1, 1, 1, 255, 255, 0,
    3, 1, 1, 1, 1, 1, 3, 3, 1, 1, 3, 3, 1, 0, 1, 1, 1, 1, 1, 1,
    3, 3, 1, 1, 0, 1, 3, 3, 0, 255, 255, 0, 0, 1, 0, 1, 1, 1, 1, 3,
    3, 1, 3, 0, 255, 3, 1, 1, 1, 1, 255, 255, 1, 1, 1, 0, 3, 3, 3, 1,
    1, 1, 1, 1, 3, 1, 255, 255, 255, 3, 255, 0
};

CClientVehicle* CClientVehicleManager::Create ( unsigned short usModelID, unsigned long ulID )
{
    return new CClientVehicle ( m_pManager, usModelID, ulID );
}


bool CClientVehicleManager::IsValidModel ( unsigned long ulModelID )
{
    return ( ulModelID >= 400 && ulModelID <= 611 &&
             ulModelID != 449 && ulModelID != 537 && ulModelID != 538 && ulModelID != 569 &&
             ulModelID != 570 && ulModelID != 590 && ulModelID != 435 && ulModelID != 450 &&
             ulModelID != 591 && ulModelID != 606 && ulModelID != 607 && ulModelID != 584 &&
             ulModelID != 608 && ulModelID != 611 && ulModelID != 610 );
}


eClientVehicleType CClientVehicleManager::GetVehicleType ( unsigned long ulModelID )
{
    if ( IsValidModel ( ulModelID ) )
    {
        CModelInfo* pModelInfo = g_pGame->GetModelInfo ( ulModelID );
        if ( pModelInfo )
        {
            if ( pModelInfo->IsCar () ) return CLIENTVEHICLE_CAR;
            if ( pModelInfo->IsBike () ) return CLIENTVEHICLE_BIKE;
            if ( pModelInfo->IsPlane () ) return CLIENTVEHICLE_PLANE;
            if ( pModelInfo->IsHeli () ) return CLIENTVEHICLE_HELI;
            if ( pModelInfo->IsBoat () ) return CLIENTVEHICLE_BOAT;
            if ( pModelInfo->IsQuadBike () ) return CLIENTVEHICLE_QUADBIKE;
            if ( pModelInfo->IsBmx () ) return CLIENTVEHICLE_BMX;
            if ( pModelInfo->IsMonsterTruck () ) return CLIENTVEHICLE_MONSTERTRUCK;
            if ( pModelInfo->IsTrailer () ) return CLIENTVEHICLE_TRAILER;
            if ( pModelInfo->IsTrain () ) return CLIENTVEHICLE_TRAIN;
        }
    }

    return CLIENTVEHICLE_NONE;
}


unsigned char CClientVehicleManager::GetMaxPassengerCount ( unsigned long ulModelID )
{
    if ( ulModelID >= 400 && ulModelID <= 611 )
    {
        return g_ucMaxPassengers [ ulModelID - 400 ];
    }

    return 0xFF;
}


unsigned char CClientVehicleManager::ConvertIndexToGameSeat ( unsigned long ulModelID, unsigned char ucIndex )
{
    switch ( GetMaxPassengerCount ( ulModelID ) )
    {
        case 1:
        {
            if ( ucIndex == 0 )
                return 0;
            else if ( ucIndex == 1 )
                return 8;
            else
                return 0xFF;
        }

        case 3:
        {
            switch ( ucIndex )
            {
                case 0: return 0;
                case 1: return 8;
                case 2: return 11;
                case 3: return 9;
                default: return 0xFF;
            }
        }

        case 8:
        {
            if ( ucIndex == 0 )
                return 0;
            else
                return 8;
        }

        case 0:
        case 0xFF:
        {
            if ( ucIndex == 0 )
                return 0;
            else
                return 0xFF;
        }

        default:
            break;
    }

    return 0xFF;
}


bool CClientVehicleManager::HasLandingGear ( unsigned long ulModelID )
{
    return ( ulModelID == 592 || ulModelID == 577 || ulModelID == 553 || ulModelID == 476 ||
             ulModelID == 519 || ulModelID == 520 || ulModelID == 513 );
}


bool CClientVehicleManager::HasAdjustableProperty ( unsigned long ulModelID )
{
    if ( ulModelID == 520 || ulModelID == 525 || ulModelID == 524 || ulModelID == 486 || ulModelID == 406 ||
             ulModelID == 443 || ulModelID == 531 || ulModelID == 530 || ulModelID == 592 )
    {
        return true;
    }

    return false;
}


void CClientVehicleManager::DoPulse ( void )
{
    list < CClientVehicle* > ::iterator iter = m_pList->begin ();
    for ( ; iter != m_pList->end (); iter++ )
    {
        (*iter)->StreamedInPulse ();
    }
}


void CClientVehicleManager::DeleteAll ( void )
{
    while ( m_pList->size () > 0 )
    {
        delete *m_pList->begin ();
    }
}


CClientVehicleManager::CClientVehicleManager ( CClientManager* pManager, SClientLists* pLists )
{
    m_pManager = pManager;
    m_pLists = pLists;
    m_pList = new list < CClientVehicle* >;
    m_pLists->pVehicles = m_pList;
}


CClientVehicleManager::~CClientVehicleManager ( void )
{
    DeleteAll ();
    delete m_pList;
    m_pLists->pVehicles = NULL;
}
