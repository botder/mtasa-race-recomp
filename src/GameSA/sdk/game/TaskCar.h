/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		sdk/game/TaskCar.h
*  PURPOSE:		Car task interface
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAME_TASKCAR
#define __CGAME_TASKCAR

#include "Task.h"

enum
{
    DOOR_FRONT_LEFT = 0,
    DOOR_FRONT_RIGHT = 8,
    DOOR_REAR_RIGHT = 9,
    DOOR_REAR_LEFT = 11
};

class CTaskComplexEnterCarAsDriver : public CTaskComplex
{
public:
    virtual int     GetTargetDoor()=0;
    virtual int     GetEnterCarStartTime()=0;
};

class CTaskComplexEnterCarAsPassenger : public CTaskComplex
{
public:
    virtual int     GetTargetDoor()=0;
    virtual int     GetEnterCarStartTime()=0;
};

class CTaskComplexEnterBoatAsDriver : public CTaskComplex
{
public:
};

class CTaskComplexLeaveCar : public CTaskComplex
{
public:
};

#endif