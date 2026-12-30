/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/xml/CXML.h
*  PURPOSE:     XML interface
*
*****************************************************************************/

#ifndef __CXML_H
#define __CXML_H

#include "CXMLFile.h"

class CXML
{
public:
    virtual CXMLFile*           CreateXML           ( const char* szFilename ) = 0;
    virtual void                DeleteXML           ( CXMLFile* pFile ) = 0;
};

#endif
