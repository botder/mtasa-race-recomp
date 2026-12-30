/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CSpawnpointManager.cpp
*  PURPOSE:     Holds all spawnpoints
*
*****************************************************************************/

#include "StdInc.h"

bool CSpawnpointManager::ReadPosition ( CXMLNode* pNode, CSpawnpoint* pSpawnpoint )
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
            pSpawnpoint->vecPosition = CVector ( static_cast < float > ( atof ( szX ) ), static_cast < float > ( atof ( szY ) ), static_cast < float > ( atof ( szZ ) ) );

            return true;
        }

        CLogger::ErrorPrintf ( "invalid position syntax (syntax: 'X Y Z')\n" );
        return false;
    }

    CLogger::ErrorPrintf ( "missing 'position' tag in spawnpoint tag\n" );
    return false;
}


bool CSpawnpointManager::ReadRotation ( CXMLNode* pNode, CSpawnpoint* pSpawnpoint )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "rotation", 0 );
    if ( pSubNode )
    {
        unsigned int uiRotation = 0;
        if ( pSubNode->GetTagContent ( uiRotation ) )
        {
            if ( uiRotation <= 360 )
            {
                pSpawnpoint->usRotation = 360 - uiRotation;
                return true;
            }

            CLogger::DebugPrintf ( "WARNING: invalid rotation specified in spawnpoint (defaulting to 0)\n" );
        }
    }

    return true;
}


bool CSpawnpointManager::ReadVehicle ( CXMLNode* pNode, CSpawnpoint* pSpawnpoint )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "vehicle", 0 );
    if ( pSubNode )
    {
        unsigned int uiModel = 0;
        if ( pSubNode->GetTagContent ( uiModel ) )
        {
            if ( CVehicleManager::IsValidModel ( uiModel ) )
            {
                pSpawnpoint->usVehicle = uiModel;
                return true;
            }

            CLogger::ErrorPrintf ( "invalid vehicle id specified in spawnpoint (range 400-611 excluding trains and trailers)\n" );
            return false;
        }

        CLogger::ErrorPrintf ( "invalid value specified in spawnpoint's 'vehicle' tag\n" );
        return false;
    }

    CLogger::ErrorPrintf ( "no vehicle specified spawnpoint tag\n" );
    return false;
}


void CSpawnpointManager::DeleteAll ( void )
{
    list < CSpawnpoint* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
}


CSpawnpoint* CSpawnpointManager::GetLeastUsed ( CPlayerManager* pPlayerManager )
{
    CSpawnpoint* pReturn = NULL;
    unsigned int uiLeast = 0xFFFFFFFF;

    list < CSpawnpoint* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        CSpawnpoint* pSpawnpoint = *iter;
        unsigned int uiUsed = pSpawnpoint->uiUsed;
        if ( uiUsed < uiLeast )
        {
            uiLeast = uiUsed;
            pReturn = pSpawnpoint;
        }
    }

    return pReturn;
}

CSpawnpoint* CSpawnpointManager::Create ( void )
{
    CSpawnpoint* pSpawnpoint = new CSpawnpoint;
    m_List.push_back ( pSpawnpoint );
    return pSpawnpoint;
}


bool CSpawnpointManager::Load ( CXMLNode* pNode )
{
    CSpawnpoint* pSpawnpoint = Create ();

    if ( !ReadPosition ( pNode, pSpawnpoint ) )
    {
        Delete ( pSpawnpoint );
        return false;
    }

    if ( !ReadRotation ( pNode, pSpawnpoint ) )
    {
        Delete ( pSpawnpoint );
        return false;
    }

    if ( !ReadVehicle ( pNode, pSpawnpoint ) )
    {
        Delete ( pSpawnpoint );
        return false;
    }

    return true;
}


void CSpawnpointManager::Delete ( CSpawnpoint* pSpawnpoint )
{
    m_List.remove ( pSpawnpoint );
    delete pSpawnpoint;
}
