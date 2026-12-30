/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CCheckpoint.cpp
*  PURPOSE:     Checkpoint
*
*****************************************************************************/

#include "StdInc.h"

unsigned char CCheckpoint::GetID ( void )
{
    return m_ucID;
}


void CCheckpoint::SetID ( unsigned char ucID )
{
    m_ucID = ucID;
}


unsigned char CCheckpoint::GetType ( void )
{
    return m_ucType;
}


void CCheckpoint::SetType ( unsigned char ucType )
{
    m_ucType = ucType;
}


void CCheckpoint::GetPosition ( CVector& vecPosition )
{
    vecPosition = m_vecPosition;
}


void CCheckpoint::SetPosition ( const CVector& vecPosition )
{
    m_vecPosition = vecPosition;
}


float CCheckpoint::GetSize ( void )
{
    return m_fSize;
}


void CCheckpoint::SetSize ( float fSize )
{
    m_fSize = fSize;
}


unsigned short CCheckpoint::GetVehicle ( void )
{
    return m_usVehicle;
}


void CCheckpoint::SetVehicle ( unsigned short usVehicle )
{
    m_usVehicle = usVehicle;
}


unsigned char CCheckpoint::GetRed ( void )
{
    return m_ucRed;
}


unsigned char CCheckpoint::GetGreen ( void )
{
    return m_ucGreen;
}


unsigned char CCheckpoint::GetBlue ( void )
{
    return m_ucBlue;
}


void CCheckpoint::SetColor ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue )
{
    m_ucRed = ucRed;
    m_ucGreen = ucGreen;
    m_ucBlue = ucBlue;
}


CCheckpoint::CCheckpoint ( void )
{
    m_ucID = 0;
    m_ucType = 0;
    m_fSize = 1.0f;
    m_usVehicle = 0;
    m_ucRed = 0;
    m_ucGreen = 0;
    m_ucBlue = 255;
}


CCheckpoint::~CCheckpoint ( void )
{
}
