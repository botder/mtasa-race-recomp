/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CCheckpointManager.cpp
*  PURPOSE:     Holds all checkpoints
*
*****************************************************************************/

#include "StdInc.h"

bool CCheckpointManager::ReadType ( CXMLNode* pNode, CCheckpoint* pCheckpoint )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "type", 0 );
    if ( pSubNode )
    {
        char szBuffer [32];
        pSubNode->GetTagContent ( szBuffer, 32 );

        if ( stricmp ( szBuffer, "normal" ) == 0 )
        {
            pCheckpoint->SetType ( 0 );
        }
        else if ( stricmp ( szBuffer, "corona" ) == 0 )
        {
            pCheckpoint->SetType ( 1 );
        }
        else
        {
            // The original does not pass the type
            CLogger::ErrorPrintf ( "unable to recognize checkpoint type '%s'\n" );
            return false;
        }
    }

    return true;
}


bool CCheckpointManager::ReadSize ( CXMLNode* pNode, CCheckpoint* pCheckpoint )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "size", 0 );
    if ( pSubNode )
    {
        float fSize;
        if ( pSubNode->GetTagContent ( fSize ) )
        {
            if ( fSize < 0.05f )
                fSize = 0.05f;
            else if ( fSize > 3.95f )
                fSize = 3.95f;

            pCheckpoint->SetSize ( fSize );
            return true;
        }

        CLogger::ErrorPrintf ( "invalid value specified in checkpoint's 'size' tag\n" );
        return false;
    }

    return true;
}


bool CCheckpointManager::ReadVehicle ( CXMLNode* pNode, CCheckpoint* pCheckpoint )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "vehicle", 0 );
    if ( pSubNode )
    {
        unsigned int uiModel = 0;
        if ( pSubNode->GetTagContent ( uiModel ) )
        {
            if ( CVehicleManager::IsValidModel ( uiModel ) || uiModel == 0 )
            {
                pCheckpoint->SetVehicle ( uiModel );
                return true;
            }

            CLogger::ErrorPrintf ( "invalid vehicle id specified in checkpoint (range 400-611 excluding trains and trailers)\n" );
            return false;
        }

        CLogger::ErrorPrintf ( "invalid value specified in checkpoint's 'vehicle' tag\n" );
        return false;
    }

    return true;
}


bool CCheckpointManager::ReadColor ( CXMLNode* pNode, CCheckpoint* pCheckpoint )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "color", 0 );
    if ( pSubNode )
    {
        char szBuffer [128];
        pSubNode->GetTagContent ( szBuffer, 128 );

        char* szRed = strtok ( szBuffer, " " );
        char* szGreen = strtok ( NULL, " " );
        char* szBlue = strtok ( NULL, " " );
        char* szNext = strtok ( NULL, " " );
        if ( szRed && szGreen && szBlue && !szNext )
        {
            pCheckpoint->SetColor ( atoi ( szRed ), atoi ( szGreen ), atoi ( szBlue ) );
            return true;
        }

        CLogger::ErrorPrintf ( "invalid color syntax (syntax: 'R G B')\n" );
        return false;
    }

    return true;
}


bool CCheckpointManager::ReadPosition ( CXMLNode* pNode, CCheckpoint* pCheckpoint )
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
            pCheckpoint->SetPosition ( CVector ( static_cast < float > ( atof ( szX ) ), static_cast < float > ( atof ( szY ) ), static_cast < float > ( atof ( szZ ) ) ) );
            return true;
        }

        CLogger::ErrorPrintf ( "invalid position syntax (syntax: 'X Y Z')\n" );
        return false;
    }

    CLogger::ErrorPrintf ( "missing 'position' tag in checkpoint tag\n" );
    return false;
}


void CCheckpointManager::DeleteAll ( void )
{
    list < CCheckpoint* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
    m_ucNextID = 0;
}


CCheckpoint* CCheckpointManager::GetNext ( CCheckpoint* pCheckpoint )
{
    bool bFound = false;

    list < CCheckpoint* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( bFound )
        {
            return *iter;
        }

        if ( *iter == pCheckpoint )
        {
            bFound = true;
        }
    }

    return NULL;
}


void CCheckpointManager::Delete ( CCheckpoint* pCheckpoint )
{
    m_List.remove ( pCheckpoint );
    delete pCheckpoint;
}


CCheckpoint* CCheckpointManager::GetFirst ( void )
{
    if ( m_List.size () > 0 )
    {
        return m_List.front ();
    }

    return NULL;
}


CCheckpoint* CCheckpointManager::GetLast ( void )
{
    if ( m_List.size () > 0 )
    {
        return m_List.back ();
    }

    return NULL;
}


CCheckpoint* CCheckpointManager::Create ( void )
{
    CCheckpoint* pCheckpoint = new CCheckpoint;
    pCheckpoint->SetID ( m_ucNextID++ );
    m_List.push_back ( pCheckpoint );
    return pCheckpoint;
}


bool CCheckpointManager::Load ( CXMLNode* pNode )
{
    CCheckpoint* pCheckpoint = Create ();

    if ( !ReadPosition ( pNode, pCheckpoint ) )
    {
        Delete ( pCheckpoint );
        return false;
    }

    if ( !ReadType ( pNode, pCheckpoint ) )
    {
        Delete ( pCheckpoint );
        return false;
    }

    if ( !ReadSize ( pNode, pCheckpoint ) )
    {
        Delete ( pCheckpoint );
        return false;
    }

    if ( !ReadVehicle ( pNode, pCheckpoint ) )
    {
        Delete ( pCheckpoint );
        return false;
    }

    if ( !ReadColor ( pNode, pCheckpoint ) )
    {
        Delete ( pCheckpoint );
        return false;
    }

    return true;
}
