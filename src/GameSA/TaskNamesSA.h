/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/TaskNamesSA.h
*  PURPOSE:		Static task name definitions
*  DEVELOPERS:	Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_TASKNAMES
#define __CGAMESA_TASKNAMES

struct sTaskName
{
	char		szName[100];
};

extern char sNoTaskName [];

// Not extern: every file that includes this header has a copy of its own, and nothing
// fills any of them. That is what the original has, 38 times.
static sTaskName TaskNames [2] = { { "" }, { "" } };
#endif
