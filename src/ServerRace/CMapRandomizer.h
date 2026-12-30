/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMapRandomizer.h
*  PURPOSE:     Plays the maps in random order without repeating one
*
*****************************************************************************/

#ifndef __CMAPRANDOMIZER_H
#define __CMAPRANDOMIZER_H

#include <vector>

class CMapList;

class CMapRandomizer
{
public:
                            ~CMapRandomizer             ( void )                                                    { Clear (); };

    void                    Fill                        ( CMapList* pMapList );
    void                    Clear                       ( void );

    unsigned int            Count                       ( void )                                                    { return m_Maps.size (); };
    bool                    GetNext                     ( char* szBuffer );

private:
    bool                    Exists                      ( const char* szName );

    vector < char* >        m_Maps;
};

#endif
