/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLImpl.cpp
*  PURPOSE:     XML class
*
*****************************************************************************/

#include "CXMLImpl.h"
#include "CXMLFileImpl.h"

#include <xercesc/util/PlatformUtils.hpp>

XERCES_CPP_NAMESPACE_USE

CXMLImpl::CXMLImpl ( void )
{
    // Init
    m_bInitialized = false;

    // Initialize Xerces
    try
    {
        XMLPlatformUtils::Initialize ();
        m_bInitialized = true;
    }
    catch ( const XMLException& )
    {
    }
}


CXMLImpl::~CXMLImpl ( void )
{
    if ( m_bInitialized )
    {
        XMLPlatformUtils::Terminate ();
    }
}


CXMLFile* CXMLImpl::CreateXML ( const char* szFilename )
{
    if ( m_bInitialized )
    {
        return new CXMLFileImpl ( szFilename );
    }

    return NULL;
}


void CXMLImpl::DeleteXML ( CXMLFile* pFile )
{
    delete pFile;
}
