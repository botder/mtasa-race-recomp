#ifndef __CClientModelObjects_H
#define __CClientModelObjects_H

// The first two members of CClientManager. The map editor never sets them, only the layout of their vtables is visible.
class CClientModelObject
{
public:
    virtual void Unknown0 ( void ) = 0;
    virtual void Unknown4 ( void ) = 0;
    virtual void SetVisible ( bool bVisible ) = 0;
    virtual void UnknownC ( void ) = 0;
    virtual void SetPosition ( CVector* pvecPosition ) = 0;
};

class CClientModelNames
{
public:
    virtual void Unknown0 ( void ) = 0;
    virtual void Load ( const char* szFilename, const char* szName ) = 0;
    virtual unsigned long GetModelID ( const char* szName ) = 0;
};

class CClientModelObjects
{
public:
    virtual void Unknown0 ( void ) = 0;
    virtual CClientModelObject* Create ( unsigned long ulModelID ) = 0;
    virtual void Destroy ( CClientModelObject* pObject ) = 0;
};

#endif
