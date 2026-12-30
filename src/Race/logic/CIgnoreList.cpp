/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CIgnoreList.cpp
*  PURPOSE:     List of ignored players
*
*****************************************************************************/

#include "StdInc.h"


bool CIgnoreList::Exists ( CClientPlayer* pPlayer )
{
    list < CClientPlayer* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( *iter == pPlayer )
        {
            return true;
        }
    }

    return false;
}
