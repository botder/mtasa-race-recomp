/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CConfigFile.cpp
*  PURPOSE:     Reads "name value" lines from a text file
*
*****************************************************************************/

#include "StdInc.h"

CConfigFile::CConfigFile ( const char* szFilename )
{
    m_szFilename = new char [ strlen ( szFilename ) + 1 ];
    strcpy ( m_szFilename, szFilename );
    m_pFile = fopen ( szFilename, "r" );
}


CConfigFile::~CConfigFile ( void )
{
    if ( m_pFile )
    {
        fclose ( m_pFile );
    }

    delete [] m_szFilename;
}


bool CConfigFile::GetValue ( const char* szName, char* szValue, int iIndex )
{
    char szResult [256];
    memset ( szResult, 0, sizeof ( szResult ) );

    if ( m_pFile )
    {
        char szLine [256];
        memset ( szLine, 0, sizeof ( szLine ) );

        int iCurrent = 1;
        while ( !feof ( m_pFile ) )
        {
            if ( fgets ( szLine, 256, m_pFile ) )
            {
                if ( szLine [0] != '#' && szLine [0] != '\n' && szLine [0] != '\r' )
                {
                    char szLineName [256];
                    memset ( szLineName, 0, sizeof ( szLineName ) );

                    int i = 0;
                    while ( szLine [i] != ' ' )
                    {
                        if ( szLine [i] == 0 || szLine [i] == '\n' || szLine [i] == '\r' || szLine [i] == '#' )
                            break;

                        if ( szLine [i] == ' ' )
                            szLineName [i] = 0;
                        else
                            szLineName [i] = szLine [i];

                        i++;
                    }

                    if ( stricmp ( szLineName, szName ) == 0 )
                    {
                        if ( iCurrent == iIndex )
                        {
                            if ( szLine [i] == 0 || szLine [i] == '\n' || szLine [i] == '\r' || szLine [i] == '#' )
                            {
                                rewind ( m_pFile );
                                return false;
                            }

                            char* pLine = &szLine [i + 1];
                            if ( *pLine == 0 || *pLine == '\n' || *pLine == '\r' || *pLine == '#' )
                            {
                                rewind ( m_pFile );
                                return false;
                            }

                            char* pResult = szResult;
                            char c = *pLine;
                            while ( c != '#' && c != '\n' && c != '\r' && c != 0 )
                            {
                                pLine++;
                                *pResult = c;
                                c = *pLine;
                                pResult++;
                            }

                            szResult [ strlen ( szResult ) ] = 0;
                            strcpy ( szValue, szResult );
                            rewind ( m_pFile );
                            return true;
                        }

                        iCurrent++;
                    }
                }
            }
        }

        rewind ( m_pFile );
    }
    else
    {
        perror ( m_szFilename );
    }

    return false;
}


int CConfigFile::GetCount ( const char* szName )
{
    int iCount = -1;

    if ( m_pFile )
    {
        iCount = 0;
        char szLine [128] = "";

        while ( !feof ( m_pFile ) )
        {
            fgets ( szLine, 128, m_pFile );
            if ( szLine [0] != '#' && szLine [0] != '\n' && szLine [0] != '\r' )
            {
                char* szLineName = strtok ( szLine, " " );
                if ( stricmp ( szLineName, szName ) == 0 )
                {
                    iCount++;
                }
            }
        }

        rewind ( m_pFile );
    }
    else
    {
        perror ( m_szFilename );
    }

    return iCount;
}


int CConfigFile::GetArgumentCount ( const char* szName, int iIndex )
{
    int iCount = 0;

    if ( m_pFile )
    {
        char szLine [256] = "";
        int iCurrent = 1;

        while ( !feof ( m_pFile ) )
        {
            if ( fgets ( szLine, 256, m_pFile ) )
            {
                if ( szLine [0] != '#' && szLine [0] != '\n' && szLine [0] != '\r' )
                {
                    char* szLineName = strtok ( szLine, " " );
                    if ( stricmp ( szLineName, szName ) == 0 )
                    {
                        if ( iCurrent == iIndex )
                        {
                            char* szArgument = strtok ( NULL, " " );
                            if ( szArgument )
                            {
                                iCount = 1;
                                bool bEnd = false;
                                while ( !bEnd )
                                {
                                    szArgument = strtok ( NULL, " " );
                                    if ( szArgument && *szArgument != '#' )
                                    {
                                        iCount++;
                                    }
                                    else
                                    {
                                        bEnd = true;
                                    }
                                }
                            }

                            break;
                        }

                        iCurrent++;
                    }
                }
            }
        }

        rewind ( m_pFile );
    }
    else
    {
        perror ( m_szFilename );
    }

    return iCount;
}


bool CConfigFile::IsOpen ( void )
{
    return m_pFile != NULL;
}
