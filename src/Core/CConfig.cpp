/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CConfig.cpp
*  PURPOSE:     Reads mta/blue.conf
*
*****************************************************************************/

#include "StdInc.h"

#define MAX_LINE_LENGTH     256

CConfig::CConfig ( const char* szFilename )
{
    m_szFilename = ( char* ) operator new ( strlen ( szFilename ) + 1 );
    strcpy ( m_szFilename, szFilename );
}


CConfig::~CConfig ( void )
{
    delete m_szFilename;
}


// Finds the line with the given name and copies what follows it. The index tells which of several lines to use, starting with 1.
bool CConfig::GetValue ( const char* szName, char* szValue, int iIndex )
{
    char szBuffer [ MAX_LINE_LENGTH ];
    memset ( szBuffer, 0, MAX_LINE_LENGTH );

    FILE* pFile = fopen ( m_szFilename, "r" );
    if ( pFile )
    {
        char szLine [ MAX_LINE_LENGTH ];
        memset ( szLine, 0, MAX_LINE_LENGTH );

        int iFound = 1;
        while ( !feof ( pFile ) )
        {
            if ( fgets ( szLine, MAX_LINE_LENGTH, pFile ) && szLine [ 0 ] != '#' && szLine [ 0 ] != '\n' )
            {
                // Read the name
                char szTemp [ MAX_LINE_LENGTH ];
                memset ( szTemp, 0, MAX_LINE_LENGTH );

                int i = 0;
                while ( szLine [ i ] != ' ' && szLine [ i ] != 0 && szLine [ i ] != '\n' && szLine [ i ] != '#' )
                {
                    szTemp [ i ] = ( szLine [ i ] == ' ' ) ? '\0' : szLine [ i ];
                    i++;
                }

                if ( strcmp ( szTemp, szName ) == 0 )
                {
                    if ( iFound == iIndex )
                    {
                        if ( szLine [ i ] == 0 || szLine [ i ] == '\n' || szLine [ i ] == '#' )
                        {
                            fclose ( pFile );
                            return false;
                        }

                        // Skip the space
                        i++;
                        if ( szLine [ i ] == 0 || szLine [ i ] == '\n' || szLine [ i ] == '#' )
                        {
                            fclose ( pFile );
                            return false;
                        }

                        // Read the value
                        int j = 0;
                        while ( szLine [ i ] != '#' && szLine [ i ] != '\n' && szLine [ i ] != 0 )
                        {
                            szBuffer [ j ] = szLine [ i ];
                        i++;
                        j++;
                        }
                        szBuffer [ strlen ( szBuffer ) ] = 0;

                        strcpy ( szValue, szBuffer );
                        fclose ( pFile );
                        return true;
                    }

                    iFound++;
                }
            }
        }

        fclose ( pFile );
    }
    else
    {
        perror ( m_szFilename );
    }

    return false;
}


bool CConfig::Exists ( void )
{
    bool bExists = false;

    FILE* pFile = fopen ( m_szFilename, "r" );
    if ( pFile )
    {
        bExists = true;
        fclose ( pFile );
    }

    return bExists;
}
