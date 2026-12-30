/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/xml/CXMLAttributes.h
*  PURPOSE:     XML attribute container interface
*
*****************************************************************************/

#ifndef __CXMLATTRIBUTES_H
#define __CXMLATTRIBUTES_H

class CXMLAttribute;

class CXMLAttributes
{
public:
    virtual unsigned int                Count           ( void ) = 0;
    virtual CXMLAttribute*              Get             ( unsigned int uiIndex ) = 0;
    virtual CXMLAttribute*              Find            ( const char* szName ) = 0;

    virtual void                        Set             ( const char* szName, const char* szValue ) = 0;
    virtual void                        Set             ( const char* szName, bool bValue ) = 0;
    virtual void                        Set             ( const char* szName, int iValue ) = 0;
    virtual void                        Set             ( const char* szName, unsigned int uiValue ) = 0;
    virtual void                        Set             ( const char* szName, float fValue ) = 0;
    virtual void                        Setf            ( const char* szName, const char* szFormat, ... ) = 0;

    virtual void                        Delete          ( CXMLAttribute* pAttribute ) = 0;
    virtual void                        DeleteAll       ( void ) = 0;
};

#endif
