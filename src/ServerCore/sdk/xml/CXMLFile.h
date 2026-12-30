/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/xml/CXMLFile.h
*  PURPOSE:     XML file interface
*
*****************************************************************************/

#ifndef __CXMLFILE_H
#define __CXMLFILE_H

#include "CXMLErrorCodes.h"

class CXMLNode;

class CXMLFile
{
public:
    virtual                         ~CXMLFile           ( void ) {};

    virtual const char*             GetFilename         ( void ) = 0;
    virtual void                    SetFilename         ( const char* szFilename ) = 0;

    virtual bool                    Parse               ( void ) = 0;
    virtual bool                    Write               ( void ) = 0;
    virtual void                    Clear               ( void ) = 0;
    virtual void                    Reset               ( void ) = 0;

    virtual CXMLNode*               CreateRootNode      ( const char* szTagName ) = 0;
    virtual CXMLNode*               GetRootNode         ( void ) = 0;

    virtual CXMLErrorCodes::Code    GetLastError        ( char* szBuffer, unsigned int uiBufferSize ) = 0;
    virtual void                    SetLastError        ( CXMLErrorCodes::Code errCode, const char* szDescription ) = 0;
};

#endif
