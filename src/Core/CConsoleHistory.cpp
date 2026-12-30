/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CConsoleHistory.cpp
*  PURPOSE:     Typed console lines
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

using std::list;

CConsoleHistory::CConsoleHistory ( unsigned int uiHistoryLength )
{
    m_uiHistoryLength = uiHistoryLength;
}


CConsoleHistory::~CConsoleHistory ( void )
{
    // Clear our history
    Clear ();
}


void CConsoleHistory::Add ( const char* szLine )
{
    // Get the last typed string
    char* szLast = NULL;
    if ( m_History.size () > 0 )
    {
        szLast = m_History.front ();
    }

    // If the string is not empty and they differ
    if ( szLine[0] != 0 && ( !szLast || stricmp ( szLast, szLine ) != 0 ) )
    {
        // Allocate and add the line to the list, gets deleted in destructor
        char* szTemp = new char [ strlen ( szLine ) + 1 ];
        strcpy ( szTemp, szLine );
        m_History.push_front ( szTemp );

        // Is the list too big? Remove the last item
        if ( m_History.size () > m_uiHistoryLength )
        {
            DeleteLastEntry ();
        }
    }
}


void CConsoleHistory::Clear ( void )
{
    // Delete all the history strings
    list < char* > ::iterator iter;
    for ( iter = m_History.begin (); iter != m_History.end (); iter++ )
    {
        delete [] *iter;
    }

    // Clear the list
    m_History.clear ();
}


const char* CConsoleHistory::Get ( unsigned int uiIndex )
{
    // Grab the item with the chosen index
    unsigned int uiTemp = 0;
    list < char* > ::iterator iter;
    for ( iter = m_History.begin (); iter != m_History.end (); iter++ )
    {
        if ( uiTemp == uiIndex )
        {
            return *iter;
        }

        ++uiTemp;
    }

    // Couldn't find it, return NULL
    return NULL;
}


void CConsoleHistory::DeleteLastEntry ( void )
{
    // We got entries?
    if ( m_History.size () > 0 )
    {
        // Grab it and remove it from the list
        char* szTemp = m_History.back ();
        m_History.remove ( szTemp );

        // Delete the string
        delete [] szTemp;
    }
}
