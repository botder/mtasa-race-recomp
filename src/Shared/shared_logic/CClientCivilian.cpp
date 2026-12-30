#include "StdInc.h"

// Nothing calls this function, so the linker removes it. It is taken from the archive, because the original contains
// the acos function of the C library, which nothing else uses.
int CClientCivilian::GetRotation ( void )
{
    int iRotation = 0;
    double dRotation;

    CMatrix pMat;
    m_pCivilian->GetMatrix ( &pMat );

    float fX = pMat.vDirection.fX;
    float fY = pMat.vDirection.fY;
    dRotation = acos ( fY );

    if ( fX <= 0 )
    {
        iRotation = (int)(dRotation * 57.29577951);
    }
    else
    {
        iRotation = 360 - (int)(dRotation * 57.29577951);
    }

    return iRotation;
}


float CClientCivilian::GetDistanceFromCentreOfMassToBaseOfModel ( void )
{
    if ( m_pCivilian )
    {
        return m_pCivilian->GetDistanceFromCentreOfMassToBaseOfModel ();
    }

    return 0;
}


void CClientCivilian::GetMoveSpeed ( CVector& vecMoveSpeed )
{
    m_pCivilian->GetMoveSpeed ( &vecMoveSpeed );
}


void CClientCivilian::GetTurnSpeed ( CVector& vecTurnSpeed )
{
    m_pCivilian->GetTurnSpeed ( &vecTurnSpeed );
}
