/*
 * The prebuilt freetype2110.lib was made for an old msvcrt.dll, which exported these two variables
 * and longjmp. The static Universal CRT offers the variables only through functions, and no import
 * pointer for longjmp.
 */
#include <ctype.h>
#include <setjmp.h>
#include <stdlib.h>

static int mb_cur_max = 1;                  /* the "C" locale */
static const unsigned short* pctype;

int* _imp____mb_cur_max = &mb_cur_max;
const unsigned short** _imp___pctype = &pctype;
void (__cdecl* _imp__longjmp)(jmp_buf, int) = longjmp;

static int __cdecl init_pctype(void)
{
    pctype = __pctype_func();
    return 0;
}

#pragma section(".CRT$XIU", long, read)
__declspec(allocate(".CRT$XIU")) int (__cdecl* init_pctype_entry)(void) = init_pctype;
