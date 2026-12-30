/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CConfigFile.h
*  PURPOSE:     Reads "name value" lines from a text file
*
*****************************************************************************/

#ifndef __CCONFIGFILE_H
#define __CCONFIGFILE_H

#include <stdio.h>

class CConfigFile
{
public:
                            CConfigFile                 ( const char* szFilename );
                            ~CConfigFile                ( void );

    bool                    GetValue                    ( const char* szName, char* szValue, int iIndex = 1 );
    int                     GetCount                    ( const char* szName );
    int                     GetArgumentCount            ( const char* szName, int iIndex );

    bool                    IsOpen                      ( void );

private:
    char*                   m_szFilename;
    FILE*                   m_pFile;
};

#endif
