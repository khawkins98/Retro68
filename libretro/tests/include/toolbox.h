#ifndef RETRO68_TEST_TOOLBOX_H
#define RETRO68_TEST_TOOLBOX_H
#include <stddef.h>
typedef unsigned char Str255[256];
typedef signed char SInt8;
typedef short OSErr;
enum { noErr=0, paramErr=-50, dupFNErr=-48, fnfErr=-43 };
enum { fsRdPerm=1, fsWrPerm=2, fsRdWrPerm=3, fsFromStart=1, fsFromMark=3, fsFromLEOF=2 };
void Debugger(void);
void *NewPtrClear(size_t);
void ExitToShell(void);
OSErr FSWrite(short,long *,const void *);
OSErr FSRead(short,long *,void *);
OSErr HCreate(short,long,const unsigned char *,long,long);
OSErr HOpenDF(short,long,const unsigned char *,SInt8,short *);
OSErr HOpen(short,long,const unsigned char *,SInt8,short *);
OSErr SetEOF(short,long);
OSErr GetVRefNum(short,short *);
OSErr FSClose(short);
OSErr FlushVol(const unsigned char *,short);
OSErr SetFPos(short,short,long);
OSErr GetFPos(short,long *);
void GetDateTime(unsigned long *);
unsigned long TickCount(void);
void c2pstrcpy(unsigned char *,const char *);
#endif
