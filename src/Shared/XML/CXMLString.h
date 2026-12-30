/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLString.h
*  PURPOSE:     Conversion between local and Xerces strings
*
*****************************************************************************/

#ifndef __CXMLSTRING_H
#define __CXMLSTRING_H

#include <xercesc/util/XMLString.hpp>

// Holds the Xerces version of a local string
class CXMLString
{
public:
                            CXMLString          ( const char* szString );
                            ~CXMLString         ( void );

                            operator const XMLCh*   ( void ) const  { return m_szString; };

private:
    XMLCh*                  m_szString;
};

// Holds the local version of a Xerces string
class CXMLLocalString
{
public:
                            CXMLLocalString     ( const XMLCh* szString )   { m_szString = XERCES_CPP_NAMESPACE::XMLString::transcode ( szString ); };
                            ~CXMLLocalString    ( void )                    { XERCES_CPP_NAMESPACE::XMLString::release ( &m_szString ); };

                            operator const char*    ( void ) const          { return m_szString; };

private:
    char*                   m_szString;
};

#endif
