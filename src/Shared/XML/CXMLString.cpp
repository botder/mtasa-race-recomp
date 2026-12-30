/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLString.cpp
*  PURPOSE:     Conversion between local and Xerces strings
*
*****************************************************************************/

#include "CXMLString.h"

XERCES_CPP_NAMESPACE_USE

CXMLString::CXMLString ( const char* szString )
{
    m_szString = NULL;
    m_szString = XMLString::transcode ( szString );
}


CXMLString::~CXMLString ( void )
{
    if ( m_szString )
    {
        XMLString::release ( &m_szString );
    }
}
