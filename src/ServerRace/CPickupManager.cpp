/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPickupManager.cpp
*  PURPOSE:     Holds all pickups
*
*****************************************************************************/

#include "StdInc.h"

bool CPickupManager::ReadRespawn ( CXMLNode* pNode, CPickup* pPickup )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "respawn", 0 );
    if ( pSubNode )
    {
        unsigned int uiRespawnTime = 0;
        if ( pSubNode->GetTagContent ( uiRespawnTime ) )
        {
            pPickup->SetRespawnTime ( uiRespawnTime );
            return true;
        }

        CLogger::ErrorPrintf ( "invalid respawn time specified in pickup tag\n" );
        return false;
    }

    return true;
}


unsigned int CPickupManager::Count ( void )
{
    return m_List.size ();
}


bool CPickupManager::ReadPosition ( CXMLNode* pNode, CPickup* pPickup )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "position", 0 );
    if ( pSubNode )
    {
        char szBuffer [128];
        pSubNode->GetTagContent ( szBuffer, 128 );

        char* szX = strtok ( szBuffer, " " );
        char* szY = strtok ( NULL, " " );
        char* szZ = strtok ( NULL, " " );
        char* szNext = strtok ( NULL, " " );
        if ( szX && szY && szZ && !szNext )
        {
            pPickup->SetPosition ( CVector ( static_cast < float > ( atof ( szX ) ), static_cast < float > ( atof ( szY ) ), static_cast < float > ( atof ( szZ ) ) ) );

            return true;
        }

        CLogger::ErrorPrintf ( "invalid position syntax (syntax: 'X Y Z')\n" );
        return false;
    }

    CLogger::ErrorPrintf ( "missing 'position' tag in pickup tag\n" );
    return false;
}


CPickup* CPickupManager::Get ( unsigned short usID )
{
    list < CPickup* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( (*iter)->GetID () == usID )
        {
            return *iter;
        }
    }

    return NULL;
}


void CPickupManager::DeleteAll ( void )
{
    list < CPickup* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
    m_usNextID = 0;
}


list < CPickup* > ::iterator CPickupManager::IterBegin ( void )
{
    return m_List.begin ();
}


list < CPickup* > ::iterator CPickupManager::IterEnd ( void )
{
    return m_List.end ();
}


void CPickupManager::Clear ( void )
{
    DeleteAll ();
}


void CPickupManager::Delete ( CPickup* pPickup )
{
    m_List.remove ( pPickup );
    delete pPickup;
}


CPickupManager::CPickupManager ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager )
{
    m_pPlayerManager = pPlayerManager;
    m_pVehicleManager = pVehicleManager;
    m_usNextID = 0;
}


CPickupManager::~CPickupManager ( void )
{
    DeleteAll ();
}


CPickup* CPickupManager::Add ( CPickup* pPickup )
{
    pPickup->SetID ( m_usNextID++ );
    m_List.push_back ( pPickup );
    return pPickup;
}


CPickup* CPickupManager::Create ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "type", 0 );
    if ( pSubNode )
    {
        char szBuffer [64];
        pSubNode->GetTagContent ( szBuffer, 64 );

        if ( stricmp ( szBuffer, "vehiclechange" ) == 0 )
        {
            return Add ( new CVehiclePickup ( m_pPlayerManager, m_pVehicleManager, 0 ) );
        }
        else if ( stricmp ( szBuffer, "nitro" ) == 0 )
        {
            return Add ( new CNitroPickup ( m_pPlayerManager, m_pVehicleManager ) );
        }
        else if ( stricmp ( szBuffer, "repair" ) == 0 )
        {
            return Add ( new CRepairPickup ( m_pPlayerManager, m_pVehicleManager ) );
        }
    }
    else
    {
        CLogger::ErrorPrintf ( "no pickup type specified\n" );
    }

    return NULL;
}


bool CPickupManager::Load ( CXMLNode* pNode )
{
    CPickup* pPickup = Create ( pNode );
    if ( !pPickup )
        return false;

    if ( !pPickup->LoadFromXML ( pNode ) )
    {
        Delete ( pPickup );
        return false;
    }

    if ( !ReadPosition ( pNode, pPickup ) )
    {
        Delete ( pPickup );
        return false;
    }

    if ( !ReadRespawn ( pNode, pPickup ) )
    {
        Delete ( pPickup );
        return false;
    }

    return true;
}
