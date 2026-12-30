/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CConsoleHistory.h
*  PURPOSE:     Typed console lines
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCONSOLEHISTORY_H
#define __CCONSOLEHISTORY_H

#include <list>

class CConsoleHistory
{
public:
                    CConsoleHistory             ( unsigned int uiHistoryLength );
                    ~CConsoleHistory            ( void );

    void            Add                         ( const char* szLine );
    void            Clear                       ( void );

    const char*     Get                         ( unsigned int uiIndex );

private:
    void            DeleteLastEntry             ( void );

    std::list < char* > m_History;
    unsigned int        m_uiHistoryLength;
};

#endif
