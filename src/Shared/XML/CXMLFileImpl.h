/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLFileImpl.h
*  PURPOSE:     XML file class
*
*****************************************************************************/

#ifndef __CXMLFILEIMPL_H
#define __CXMLFILEIMPL_H

#include "sdk/xml/CXMLFile.h"
#include <xercesc/dom/DOM.hpp>

class CXMLNodeImpl;

class CXMLFileImpl : public CXMLFile
{
public:
                                                CXMLFileImpl        ( const char* szFilename );
                                                ~CXMLFileImpl       ( void );

    const char*                                 GetFilename         ( void );
    void                                        SetFilename         ( const char* szFilename );

    bool                                        Parse               ( void );
    bool                                        Write               ( void );
    void                                        Clear               ( void );
    void                                        Reset               ( void );

    CXMLNode*                                   CreateRootNode      ( const char* szTagName );
    CXMLNode*                                   GetRootNode         ( void );

    CXMLErrorCodes::Code                        GetLastError        ( char* szBuffer, unsigned int uiBufferSize );
    void                                        SetLastError        ( CXMLErrorCodes::Code errCode, const char* szDescription );

    XERCES_CPP_NAMESPACE::DOMDocument*          GetDocument         ( void );
    void                                        SetRootNode         ( CXMLNodeImpl* pNode );

private:
    void                                        BuildWrapperTree    ( void );
    void                                        BuildSubElements    ( CXMLNodeImpl* pNode );
    void                                        ClearWrapperTree    ( void );

    char*                                       m_szFilename;

    CXMLErrorCodes::Code                        m_errLastError;
    char                                        m_szLastError [128];

    XERCES_CPP_NAMESPACE::DOMImplementation*    m_pImplementation;
    XERCES_CPP_NAMESPACE::DOMBuilder*           m_pBuilder;
    XERCES_CPP_NAMESPACE::DOMDocument*          m_pDocument;
    bool                                        m_bBuilderOwnsDocument;

    CXMLNodeImpl*                               m_pRootNode;
};

#endif
