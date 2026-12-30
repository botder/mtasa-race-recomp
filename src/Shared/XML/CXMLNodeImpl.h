/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLNodeImpl.h
*  PURPOSE:     XML node class
*
*****************************************************************************/

#ifndef __CXMLNODEIMPL_H
#define __CXMLNODEIMPL_H

#include "sdk/xml/CXMLNode.h"
#include <xercesc/dom/DOM.hpp>
#include "CXMLAttributesImpl.h"

#include <list>

class CXMLFileImpl;

class CXMLNodeImpl : public CXMLNode
{
public:
                                            CXMLNodeImpl        ( CXMLFileImpl* pFile, CXMLNodeImpl* pParent, XERCES_CPP_NAMESPACE::DOMElement* pNode );
                                            ~CXMLNodeImpl       ( void );

    CXMLNode*                               CreateSubNode       ( const char* szTagName );
    void                                    DeleteSubNode       ( CXMLNode* pNode );
    void                                    DeleteAllSubNodes   ( void );

    unsigned int                            GetSubNodeCount     ( void );
    CXMLNode*                               GetSubNode          ( unsigned int uiIndex );
    CXMLNode*                               FindSubNode         ( const char* szTagName, unsigned int uiIndex = 0 );

    CXMLAttributes*                         GetAttributes       ( void );
    CXMLNode*                               GetParent           ( void );

    void                                    GetTagName          ( char* szBuffer, unsigned int uiBufferSize );

    void                                    GetTagContent       ( char* szBuffer, unsigned int uiBufferSize );
    bool                                    GetTagContent       ( bool& bContent );
    bool                                    GetTagContent       ( int& iContent );
    bool                                    GetTagContent       ( unsigned int& uiContent );
    bool                                    GetTagContent       ( float& fContent );

    void                                    SetTagContent       ( const char* szContent );
    void                                    SetTagContent       ( bool bContent );
    void                                    SetTagContent       ( int iContent );
    void                                    SetTagContent       ( unsigned int uiContent );
    void                                    SetTagContent       ( float fContent );
    void                                    SetTagContentf      ( const char* szFormat, ... );

    XERCES_CPP_NAMESPACE::DOMElement*       GetNode             ( void );
    void                                    DeleteWrapper       ( void );

    void                                    AddToList           ( CXMLNodeImpl* pNode );
    void                                    RemoveFromList      ( CXMLNodeImpl* pNode );

private:
    bool                                    StringToLong        ( const char* szString, long& lValue );

    CXMLFileImpl*                           m_pFile;
    CXMLNodeImpl*                           m_pParent;
    XERCES_CPP_NAMESPACE::DOMElement*       m_pNode;
    XERCES_CPP_NAMESPACE::DOMDocument*      m_pDocument;

    std::list < CXMLNodeImpl* >             m_Children;
    bool                                    m_bCanRemoveFromList;

    CXMLAttributesImpl*                     m_pAttributes;
};

#endif
