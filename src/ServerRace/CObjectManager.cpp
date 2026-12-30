/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CObjectManager.cpp
*  PURPOSE:     Holds all map objects
*
*****************************************************************************/

#include "StdInc.h"

bool CObjectManager::ReadModel ( CXMLNode* pNode, CObject* pObject )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "model", 0 );
    if ( pSubNode )
    {
        unsigned int uiModel = 0;
        if ( pSubNode->GetTagContent ( uiModel ) )
        {
            if ( CObject::IsValidModel ( uiModel ) )
            {
                pObject->SetModel ( uiModel );
                return true;
            }

            CLogger::ErrorPrintf ( "invalid model id specified in object tag\n" );
            return false;
        }

        CLogger::ErrorPrintf ( "invalid model value specified in object tag\n" );
        return false;
    }

    CLogger::ErrorPrintf ( "no model id specified object tag\n" );
    return false;
}


bool CObjectManager::ReadPosition ( CXMLNode* pNode, CObject* pObject )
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
            pObject->SetPosition ( CVector ( static_cast < float > ( atof ( szX ) ), static_cast < float > ( atof ( szY ) ), static_cast < float > ( atof ( szZ ) ) ) );

            return true;
        }

        CLogger::ErrorPrintf ( "invalid position syntax (syntax: 'X Y Z')\n" );
        return false;
    }

    CLogger::ErrorPrintf ( "missing 'position' tag in object tag\n" );
    return false;
}


void CObjectManager::Delete ( CObject* pObject )
{
    m_List.remove ( pObject );
    delete pObject;
}


bool CObjectManager::ReadRotation ( CXMLNode* pNode, CObject* pObject )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "rotation", 0 );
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
            pObject->SetRotation ( CVector ( static_cast < float > ( atof ( szX ) ), static_cast < float > ( atof ( szY ) ), static_cast < float > ( atof ( szZ ) ) ) );

            return true;
        }

        CLogger::ErrorPrintf ( "invalid rotation syntax (syntax: 'RX RY RZ')\n" );
        return false;
    }

    return true;
}


void CObjectManager::DeleteAll ( void )
{
    list < CObject* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
    m_usNextID = 0;
}


void CObjectManager::Clear ( void )
{
    DeleteAll ();
}


list < CObject* > ::iterator CObjectManager::IterBegin ( void )
{
    return m_List.begin ();
}


list < CObject* > ::iterator CObjectManager::IterEnd ( void )
{
    return m_List.end ();
}


CObjectManager::~CObjectManager ( void )
{
    DeleteAll ();
}


CObjectManager::CObjectManager ( void )
{
    m_usNextID = 0;
}


CObject* CObjectManager::Create ( void )
{
    CObject* pObject = new CObject;
    pObject->SetID ( m_usNextID++ );
    m_List.push_back ( pObject );
    return pObject;
}


bool CObjectManager::Create ( CXMLNode* pNode )
{
    CObject* pObject = Create ();

    if ( !ReadPosition ( pNode, pObject ) )
    {
        Delete ( pObject );
        return false;
    }

    if ( !ReadRotation ( pNode, pObject ) )
    {
        Delete ( pObject );
        return false;
    }

    if ( !ReadModel ( pNode, pObject ) )
    {
        Delete ( pObject );
        return false;
    }

    return true;
}


unsigned int CObjectManager::Count ( void )
{
    return m_List.size ();
}
