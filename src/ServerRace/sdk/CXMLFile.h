/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        sdk/CXMLFile.h
*  PURPOSE:     XML file and parser interfaces
*
*****************************************************************************/

#ifndef __CXMLFILE_H
#define __CXMLFILE_H

#include "CXMLNode.h"

class CXMLFile
{
public:
    virtual                     ~CXMLFile           ( void ) {};

    virtual const char*         GetFilename         ( void ) = 0;
    virtual void                SetFilename         ( const char* szFilename ) = 0;

    virtual bool                Parse               ( void ) = 0;
    virtual bool                Write               ( void ) = 0;
    virtual void                Clear               ( void ) = 0;
    virtual void                Reset               ( void ) = 0;

    virtual CXMLNode*           CreateRootNode      ( const char* szTagName ) = 0;
    virtual CXMLNode*           GetRootNode         ( void ) = 0;
};

class CXML
{
public:
    virtual CXMLFile*           CreateXML           ( const char* szFilename ) = 0;
};

#endif
