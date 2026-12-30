/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMapList.cpp
*  PURPOSE:     List of the files in the maps directory
*
*****************************************************************************/

#include "StdInc.h"

void CMapList::DeleteAll ( void )
{
    list < CMapListItem* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
}


CMapListItem* CMapList::Get ( const char* szName )
{
    if ( szName )
    {
        list < CMapListItem* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( stricmp ( (*iter)->m_szName, szName ) == 0 )
            {
                return *iter;
            }
        }
    }

    return NULL;
}


CMapListItem* CMapList::Get ( unsigned int uiIndex )
{
    list < CMapListItem* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( (*iter)->m_uiIndex == uiIndex )
        {
            return *iter;
        }
    }

    return NULL;
}


CMapListItem* CMapList::GetRandom ( void )
{
    unsigned int uiCount = m_List.size ();
    if ( uiCount > 0 )
    {
        unsigned int uiRandom = rand () % uiCount;
        if ( uiCount >= 2 && m_uiLastRandom == uiRandom )
        {
            if ( uiRandom == 0 )
                uiRandom = 1;
            else
                uiRandom--;
        }

        m_uiLastRandom = uiRandom;

        unsigned int uiCurrent = 0;
        list < CMapListItem* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            if ( uiCurrent == uiRandom )
            {
                return *iter;
            }

            uiCurrent++;
        }
    }

    return NULL;
}


CMapList::~CMapList ( void )
{
    DeleteAll ();
}


CMapList::CMapList ( void )
{
    m_uiFiles = 0;
    m_llNewestTime = 0;
    m_uiLastRandom = 0;
}


CMapListItem* CMapList::Add ( const char* szName )
{
    unsigned int uiIndex = m_List.size ();
    CMapListItem* pItem = new CMapListItem ( szName, uiIndex );
    m_List.push_back ( pItem );
    return pItem;
}


bool CMapList::Refresh ( void )
{
    DeleteAll ();

    WIN32_FIND_DATA FindData;
    HANDLE hFind = FindFirstFile ( "maps/*.map", &FindData );
    if ( hFind != INVALID_HANDLE_VALUE )
    {
        FindData.cFileName [strlen ( FindData.cFileName ) - 4] = 0;

        LONGLONG llNewestTime = *(LONGLONG*) &FindData.ftLastWriteTime;
        unsigned int uiFiles = 1;
        Add ( FindData.cFileName );

        while ( FindNextFile ( hFind, &FindData ) )
        {
            FindData.cFileName [strlen ( FindData.cFileName ) - 4] = 0;
            uiFiles++;

            LONGLONG llTime = *(LONGLONG*) &FindData.ftLastWriteTime;
            if ( llTime > llNewestTime )
            {
                llNewestTime = llTime;
            }

            Add ( FindData.cFileName );
        }

        FindClose ( hFind );

        if ( llNewestTime > m_llNewestTime || uiFiles > m_uiFiles )
        {
            m_uiFiles = uiFiles;
            m_llNewestTime = llNewestTime;
            return true;
        }
    }
    else
    {
        if ( m_uiFiles != 0 )
        {
            m_uiFiles = 0;
            return true;
        }
    }

    return false;
}
