#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

#if !defined(M2CTX) && !defined(PERMUTER)
#define INCLUDE_ASM(NAME) asm void NAME(void)
#else
#define INCLUDE_ASM(NAME)
#endif

#endif
