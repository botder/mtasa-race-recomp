/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        mods/deathmatch/utils/CHTTPResponse.cpp
*  PURPOSE:     HTTP response parsing class
*  DEVELOPERS:  Christian Myhre Lundheim <>
*               Ed Lyons <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include <new>
#include "CHTTPResponse.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

CHTTPResponse::CHTTPResponse ( void )
{
    // Init
    m_uiErrorCode = 0;
    m_szErrorDescription [0] = 0;
    m_iProtocolVersion = HTTP_NONE;
}


CHTTPResponse::~CHTTPResponse ( void )
{

}


bool CHTTPResponse::Parse ( const char* pHeaderBuffer, unsigned int uiHeaderSize )
{
    // Copy the buffer
    char* szTemp = new char [uiHeaderSize];
    memcpy ( szTemp, pHeaderBuffer, uiHeaderSize );

    // Start by reading out the first line
    char* szFirstLine = strtok ( szTemp, "\r\n" );
    if ( !szFirstLine )
    {
        delete [] szTemp;
        return false;
    }

    // Split up the parts (protocol, code and description)
    char* szProtocol = strtok ( szTemp, " " );
    char* szCode = strtok ( NULL, " " );
    char* szDescription = strtok ( NULL, "\r\n" );
    if ( !szProtocol || !szCode || !szDescription )
    {
        delete [] szTemp;
        return false;
    }

    // Store the protocol
    if ( stricmp ( szProtocol, "HTTP/1.0" ) == 0 )
    {
        m_iProtocolVersion = HTTP_10;
    }
    else if ( stricmp ( szProtocol, "HTTP/1.1" ) == 0 )
    {
        m_iProtocolVersion = HTTP_11;
    }
    else
    {
        m_iProtocolVersion = HTTP_NONE;
        delete [] szTemp;
        return false;
    }

    // Store the code
    m_uiErrorCode = atoi ( szCode );
    if ( m_uiErrorCode == 0 )
    {
        delete [] szTemp;
        return false;
    }

    // Store the description
    strncpy ( m_szErrorDescription, szDescription, sizeof ( m_szErrorDescription ) );

    // Delete the buffer
    delete [] szTemp;
    return true;
}


unsigned int CHTTPResponse::GetErrorCode ( void )
{
    return m_uiErrorCode;
}


const char* CHTTPResponse::GetErrorDescription ( void )
{
    return m_szErrorDescription;
}
