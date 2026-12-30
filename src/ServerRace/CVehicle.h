/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVehicle.h
*  PURPOSE:     Vehicle class
*
*****************************************************************************/

#ifndef __CVEHICLE_H
#define __CVEHICLE_H

#include "CVector.h"
#include "CVehicleColor.h"

class CVehicle
{
public:
                            CVehicle                    ( class CVehicleManager* pVehicleManager, unsigned short usModel, unsigned short usUnknown = 0xFFFF );
                            ~CVehicle                   ( void );

    bool                    IsValidModel                ( void );

    unsigned short          GetModel                    ( void )                                                    { return m_usModel; };
    CVehicleColor&          GetColor                    ( void )                                                    { return m_Color; };

    const CMatrix&          GetMatrix                   ( void )                                                    { return m_Matrix; };
    void                    SetMatrix                   ( const CMatrix& Matrix )                                   { m_Matrix = Matrix; };
    const CVector&          GetMoveSpeed                ( void )                                                    { return m_vecMoveSpeed; };
    void                    SetMoveSpeed                ( const CVector& vecMoveSpeed )                             { m_vecMoveSpeed = vecMoveSpeed; };
    const CVector&          GetTurnSpeed                ( void )                                                    { return m_vecTurnSpeed; };
    void                    SetTurnSpeed                ( const CVector& vecTurnSpeed )                             { m_vecTurnSpeed = vecTurnSpeed; };
    float                   GetHealth                   ( void )                                                    { return m_fHealth; };
    void                    SetHealth                   ( float fHealth )                                           { m_fHealth = fHealth; };

    void                    SetFrozen                   ( bool bUnknown );
    bool                    IsFrozen                    ( void );

    void                    GetTurret                   ( float& fX, float& fY );
    void                    SetTurret                   ( float fX, float fY );

private:
    class CVehicleManager*  m_pVehicleManager;
    unsigned short          m_usUnknown4;
    unsigned short          m_usModel;
    CMatrix                 m_Matrix;
    CVector                 m_vecMoveSpeed;
    CVector                 m_vecTurnSpeed;
    float                   m_fHealth;
    CVehicleColor           m_Color;
    bool                    m_bFrozen;
    float                   m_fTurretX;
    float                   m_fTurretY;

public:
    bool                    m_bSiren;
    bool                    m_bGear;
    unsigned short          m_usAdjust;
};

#endif
