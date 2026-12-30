/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLImpl.h
*  PURPOSE:     XML class
*
*****************************************************************************/

#ifndef __CXMLIMPL_H
#define __CXMLIMPL_H

#include "sdk/xml/CXML.h"

class CXMLImpl : public CXML
{
public:
                        CXMLImpl            ( void );
                        ~CXMLImpl           ( void );

    CXMLFile*           CreateXML           ( const char* szFilename );
    void                DeleteXML           ( CXMLFile* pFile );

private:
    bool                m_bInitialized;
};

#endif
