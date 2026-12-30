/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        sdk/model/CModelManagerInterface.h
*  PURPOSE:     Interface of the list of loaded models
*
*****************************************************************************/

#ifndef __CMODELMANAGERINTERFACE_H
#define __CMODELMANAGERINTERFACE_H

// A model ID is the address of the loaded model
class CModelManagerInterface
{
public:
    virtual ~CModelManagerInterface ( void ) {}

    virtual unsigned long Load ( const char* szFilename, const char* szName ) = 0;
    virtual unsigned long GetModelID ( const char* szName ) = 0;
    virtual void Remove ( unsigned long ulModelID ) = 0;
    virtual void RemoveAll ( void ) = 0;
};

#endif
