#include "StdInc.h"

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
