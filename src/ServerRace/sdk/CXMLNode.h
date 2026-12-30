/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        sdk/CXMLNode.h
*  PURPOSE:     XML node interface (only the used methods have names from the archive)
*
*****************************************************************************/

#ifndef __CXMLNODE_H
#define __CXMLNODE_H

class CXMLAttributes;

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

    virtual CXMLAttributes&     GetAttributes       ( void ) = 0;
    virtual void                GetTagName          ( char* szBuffer, unsigned int uiLength ) = 0;
    virtual const char*         GetTagName          ( void ) = 0;

    // Visual C++ puts overloaded functions into the vtable in reverse order
    virtual bool                GetTagContent       ( char* szContent, unsigned int uiLength ) = 0;
    virtual bool                GetTagContent       ( bool& bContent ) = 0;
    virtual bool                GetTagContent       ( int& iContent ) = 0;
    virtual bool                GetTagContent       ( unsigned int& uiContent ) = 0;
    virtual bool                GetTagContent       ( float& fContent ) = 0;
};

#endif
