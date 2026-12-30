/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLAttributeImpl.h
*  PURPOSE:     XML attribute class
*
*****************************************************************************/

#ifndef __CXMLATTRIBUTEIMPL_H
#define __CXMLATTRIBUTEIMPL_H

#include "sdk/xml/CXMLAttribute.h"
#include <xercesc/dom/DOM.hpp>

class CXMLAttributesImpl;

class CXMLAttributeImpl : public CXMLAttribute
{
public:
                                        CXMLAttributeImpl       ( CXMLAttributesImpl* pAttributes, XERCES_CPP_NAMESPACE::DOMAttr* pAttribute );
                                        ~CXMLAttributeImpl      ( void );

    void                                GetName                 ( char* szBuffer, unsigned int uiBufferSize );
    void                                GetValue                ( char* szBuffer, unsigned int uiBufferSize );

    void                                SetValue                ( const char* szValue );
    void                                SetValue                ( bool bValue );
    void                                SetValue                ( int iValue );
    void                                SetValue                ( unsigned int uiValue );
    void                                SetValue                ( float fValue );
    void                                SetValuef               ( const char* szFormat, ... );

    XERCES_CPP_NAMESPACE::DOMAttr*      GetAttribute            ( void );
    void                                DeleteWrapper           ( void );

private:
    CXMLAttributesImpl*                 m_pAttributes;
    XERCES_CPP_NAMESPACE::DOMAttr*      m_pAttribute;
};

#endif
