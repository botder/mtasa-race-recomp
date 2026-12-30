/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/xml/CXMLNode.h
*  PURPOSE:     XML node interface
*
*****************************************************************************/

#ifndef __CXMLNODE_H
#define __CXMLNODE_H

#include "CXMLAttributes.h"

class CXMLNode
{
public:
    virtual                     ~CXMLNode           ( void ) {};

    virtual CXMLNode*           CreateSubNode       ( const char* szTagName ) = 0;
    virtual void                DeleteSubNode       ( CXMLNode* pNode ) = 0;
    virtual void                DeleteAllSubNodes   ( void ) = 0;

    virtual unsigned int        GetSubNodeCount     ( void ) = 0;
    virtual CXMLNode*           GetSubNode          ( unsigned int uiIndex ) = 0;
    virtual CXMLNode*           FindSubNode         ( const char* szTagName, unsigned int uiIndex = 0 ) = 0;

    virtual CXMLAttributes*     GetAttributes       ( void ) = 0;
    virtual CXMLNode*           GetParent           ( void ) = 0;

    virtual void                GetTagName          ( char* szBuffer, unsigned int uiBufferSize ) = 0;

    // Visual C++ puts overloaded functions into the vtable in reverse order: the order here matters to race.dll
    virtual void                GetTagContent       ( char* szBuffer, unsigned int uiBufferSize ) = 0;
    virtual bool                GetTagContent       ( bool& bContent ) = 0;
    virtual bool                GetTagContent       ( int& iContent ) = 0;
    virtual bool                GetTagContent       ( unsigned int& uiContent ) = 0;
    virtual bool                GetTagContent       ( float& fContent ) = 0;

    virtual void                SetTagContent       ( const char* szContent ) = 0;
    virtual void                SetTagContent       ( bool bContent ) = 0;
    virtual void                SetTagContent       ( int iContent ) = 0;
    virtual void                SetTagContent       ( unsigned int uiContent ) = 0;
    virtual void                SetTagContent       ( float fContent ) = 0;
    virtual void                SetTagContentf      ( const char* szFormat, ... ) = 0;
};

#endif
