#ifndef __CClientEntity_H
#define __CClientEntity_H

using std::list;

enum
{
    CCLIENTCAMERA = 0,
    CCLIENTPLAYERMODEL,
    CCLIENTVEHICLE,
    CCLIENTCHECKPOINT,
    CCLIENTRADARMARKER,
    CCLIENTOBJECT,
    CCLIENTCIVILIAN
};

class CClientEntity
{
public:
    CClientEntity ( void ) {};
    virtual ~CClientEntity ( void ) {};

    virtual int GetType ( void ) = 0;
    virtual void GetPosition ( CVector& vecPosition ) = 0;
    virtual void SetPosition ( const CVector& vecPosition ) = 0;
    virtual void ModelRequestCallback ( unsigned short usModelID ) {};
};

#endif
