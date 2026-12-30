/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMapList.h
*  PURPOSE:     List of the files in the maps directory
*
*****************************************************************************/

#ifndef __CMAPLIST_H
#define __CMAPLIST_H

#include <list>
#include <string.h>

class CMapListItem
{
public:
    const char* GetName ( void )    { return m_szName; };

    CMapListItem ( const char* szName, unsigned int uiIndex )
    {
        m_uiIndex = uiIndex;
        strncpy ( m_szName, szName, 64 );
        m_bPlayed = false;
    };

    ~CMapListItem ( void )
    {
    };

    char                    m_szName [64];
    bool                    m_bPlayed;
    unsigned int            m_uiIndex;
};

class CMapList
{
public:
                                        CMapList                    ( void );
                                        ~CMapList                   ( void );

    CMapListItem*                       Add                         ( const char* szName );
    void                                DeleteAll                   ( void );

    CMapListItem*                       Get                         ( const char* szName );
    CMapListItem*                       Get                         ( unsigned int uiIndex );
    CMapListItem*                       GetRandom                   ( void );

    unsigned int                        Count                       ( void )                                        { return m_List.size (); };
    list < CMapListItem* > ::iterator   IterBegin                   ( void )                                        { return m_List.begin (); };
    list < CMapListItem* > ::iterator   IterEnd                     ( void )                                        { return m_List.end (); };

    bool                                Refresh                     ( void );

private:
    list < CMapListItem* >              m_List;
    unsigned int                        m_uiFiles;
    LONGLONG                            m_llNewestTime;
    unsigned int                        m_uiLastRandom;
};

#endif
