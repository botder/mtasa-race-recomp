/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLAttributesImpl.h
*  PURPOSE:     XML attribute container class
*
*****************************************************************************/

#ifndef __CXMLATTRIBUTESIMPL_H
#define __CXMLATTRIBUTESIMPL_H

#include "sdk/xml/CXMLAttributes.h"
#include <xercesc/dom/DOM.hpp>
#include "CXMLAttributeImpl.h"

#include <list>

class CXMLAttributesImpl : public CXMLAttributes
{
public:
                                                CXMLAttributesImpl      ( XERCES_CPP_NAMESPACE::DOMElement* pNode );
                                                ~CXMLAttributesImpl     ( void );

    unsigned int                                Count                   ( void );
    CXMLAttribute*                              Get                     ( unsigned int uiIndex );
    CXMLAttribute*                              Find                    ( const char* szName );

    void                                        Set                     ( const char* szName, const char* szValue );
    void                                        Set                     ( const char* szName, bool bValue );
    void                                        Set                     ( const char* szName, int iValue );
    void                                        Set                     ( const char* szName, unsigned int uiValue );
    void                                        Set                     ( const char* szName, float fValue );
    void                                        Setf                    ( const char* szName, const char* szFormat, ... );

    void                                        Delete                  ( CXMLAttribute* pAttribute );
    void                                        DeleteAll               ( void );

    XERCES_CPP_NAMESPACE::DOMElement*           GetNode                 ( void );
    void                                        DeleteWrapper           ( void );

    CXMLAttributeImpl*                          AddToList               ( CXMLAttributeImpl* pAttribute );
    void                                        RemoveFromList          ( CXMLAttributeImpl* pAttribute );

private:
    void                                        CreateAttributes        ( void );
    CXMLAttributeImpl*                          CreateAttribute         ( XERCES_CPP_NAMESPACE::DOMAttr* pAttribute );

    XERCES_CPP_NAMESPACE::DOMElement*           m_pNode;
    XERCES_CPP_NAMESPACE::DOMNamedNodeMap*      m_pNodeMap;

    std::list < CXMLAttributeImpl* >            m_Attributes;
    bool                                        m_bCanRemoveFromList;
};

#endif
