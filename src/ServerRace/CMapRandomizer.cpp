/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMapRandomizer.cpp
*  PURPOSE:     Plays the maps in random order without repeating one
*
*****************************************************************************/

#include "StdInc.h"
#include <algorithm>

bool CMapRandomizer::Exists ( const char* szName )
{
    char szPath [96];
    _snprintf ( szPath, 96, "maps/%s.map", szName );

    WIN32_FIND_DATA FindData;
    HANDLE hFind = FindFirstFile ( szPath, &FindData );
    if ( hFind == INVALID_HANDLE_VALUE )
    {
        return false;
    }

    FindClose ( hFind );
    return true;
}

bool CMapRandomizer::GetNext ( char* szBuffer )
{
    while ( m_Maps.size () > 0 )
    {
        char* szName = m_Maps.back ();
        m_Maps.pop_back ();
        strcpy ( szBuffer, szName );
        delete [] szName;

        if ( Exists ( szBuffer ) )
        {
            return true;
        }
    }

    return false;
}

void CMapRandomizer::Clear ( void )
{
    vector < char* > ::iterator iter = m_Maps.begin ();
    for ( ; iter != m_Maps.end (); iter++ )
    {
        delete [] *iter;
    }

    m_Maps.clear ();
}

void CMapRandomizer::Fill ( CMapList* pMapList )
{
    Clear ();

    list < CMapListItem* > ::iterator iter = pMapList->IterBegin ();
    for ( ; iter != pMapList->IterEnd (); iter++ )
    {
        const char* szName = (*iter)->m_szName;
        size_t sizeName = strlen ( szName ) + 1;
        char* szCopy = new char [ sizeName ];
        memcpy ( szCopy, szName, sizeName );
        m_Maps.push_back ( szCopy );
    }

    if ( m_Maps.size () > 0 )
    {
        random_shuffle ( m_Maps.begin (), m_Maps.end () );
    }
}
