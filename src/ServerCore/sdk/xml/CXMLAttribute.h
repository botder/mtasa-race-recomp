/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/xml/CXMLAttribute.h
*  PURPOSE:     XML attribute interface
*
*****************************************************************************/

#ifndef __CXMLATTRIBUTE_H
#define __CXMLATTRIBUTE_H

class CXMLAttribute
{
public:
    virtual                     ~CXMLAttribute          ( void ) {};

    virtual void                GetName                 ( char* szBuffer, unsigned int uiBufferSize ) = 0;
    virtual void                GetValue                ( char* szBuffer, unsigned int uiBufferSize ) = 0;

    virtual void                SetValue                ( const char* szValue ) = 0;
    virtual void                SetValue                ( bool bValue ) = 0;
    virtual void                SetValue                ( int iValue ) = 0;
    virtual void                SetValue                ( unsigned int uiValue ) = 0;
    virtual void                SetValue                ( float fValue ) = 0;
    virtual void                SetValuef               ( const char* szFormat, ... ) = 0;
};

#endif
