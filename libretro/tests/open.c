/* Exercise the real syscalls.c translation unit through File Manager doubles. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <reent.h>
#include <toolbox.h>

int _open_r(struct _reent *,const char *,int,int);
int test_thread_errno;
static int failures,exists,creates,opens,truncates,fallbacks;
static OSErr create_error,open_error;
static char contents[32];
static size_t length;
static const char sentinel[]="existing sentinel bytes";

#define CHECK(condition) do { if(!(condition)) { \
 fprintf(stderr,"line %d: %s\n",__LINE__,#condition); ++failures; } } while(0)
static void reset(int present)
{
 exists=present; creates=opens=truncates=fallbacks=0;
 create_error=open_error=0;
 length=present ? sizeof sentinel : 0;
 memcpy(contents,sentinel,sizeof sentinel);
}
static int unchanged(void)
{
 return length==sizeof sentinel && !memcmp(contents,sentinel,sizeof sentinel);
}
OSErr HCreate(short volume,long directory,const unsigned char *name,long creator,long type)
{
 (void)volume;(void)directory;(void)creator;(void)type;
 CHECK(name[0]==8 && !memcmp(name+1,"sentinel",8));
 ++creates;
 if(create_error) return create_error;
 if(exists) return dupFNErr;
 exists=1; length=0; return noErr;
}
OSErr HOpenDF(short volume,long directory,const unsigned char *name,SInt8 permission,short *ref)
{
 (void)volume;(void)directory;(void)name;(void)permission;
 ++opens;
 if(open_error) return open_error;
 if(!exists) return fnfErr;
 *ref=27; return noErr;
}
OSErr HOpen(short v,long d,const unsigned char *n,SInt8 p,short *ref)
{
 ++fallbacks;open_error=0;return HOpenDF(v,d,n,p,ref);
}
OSErr SetEOF(short ref,long size)
{
 CHECK(ref==27 && size==0);++truncates;length=0;return noErr;
}
void c2pstrcpy(unsigned char *out,const char *in)
{
 out[0]=strlen(in);memcpy(out+1,in,out[0]);
}
/* Other syscall entry points are linked but are not part of this test. */
void Debugger(void){abort();}
void *NewPtrClear(size_t size){return calloc(1,size);}
void ExitToShell(void){abort();}
ssize_t _consolewrite(int fd,const void *p,size_t n){(void)fd;(void)p;return n;}
ssize_t _consoleread(int fd,void *p,size_t n){(void)fd;(void)p;(void)n;return 0;}
OSErr FSWrite(short r,long *n,const void *p){(void)r;(void)n;(void)p;return 0;}
OSErr FSRead(short r,long *n,void *p){(void)r;(void)n;(void)p;return 0;}
OSErr GetVRefNum(short r,short *v){(void)r;*v=0;return 0;}
OSErr FSClose(short r){(void)r;return 0;}
OSErr FlushVol(const unsigned char *n,short v){(void)n;(void)v;return 0;}
OSErr SetFPos(short r,short m,long n){(void)r;(void)m;(void)n;return 0;}
OSErr GetFPos(short r,long *n){(void)r;*n=0;return 0;}
void GetDateTime(unsigned long *n){*n=0;}
unsigned long TickCount(void){return 0;}

int main(void)
{
 struct _reent reent={0};
 reset(1);errno=EDOM;_REENT_ERRNO(&reent)=0;
 CHECK(_open_r(&reent,"sentinel",O_CREAT|O_EXCL|O_WRONLY|O_TRUNC,0)==-1);
 CHECK(_REENT_ERRNO(&reent)==EEXIST && errno==EDOM);
 CHECK(creates==1 && opens==0 && truncates==0 && unchanged());

 reset(1);_REENT_ERRNO(&reent)=0;
 CHECK(_open_r(&reent,"sentinel",O_CREAT|O_EXCL|O_RDWR,0)==-1);
 CHECK(_REENT_ERRNO(&reent)==EEXIST && opens==0 && unchanged());

 reset(0);_REENT_ERRNO(&reent)=EDOM;
 CHECK(_open_r(&reent,"sentinel",O_CREAT|O_EXCL|O_RDWR,0)==37);
 CHECK(exists && creates==1 && opens==1 && !truncates && length==0);
 CHECK(_REENT_ERRNO(&reent)==EDOM);

 for(int exclusive=0;exclusive<=1;++exclusive) {
  reset(1);create_error=-9999;_REENT_ERRNO(&reent)=0;
  CHECK(_open_r(&reent,"sentinel",O_CREAT|O_TRUNC|O_WRONLY|(exclusive?O_EXCL:0),0)==-1);
  CHECK(_REENT_ERRNO(&reent)==EIO && opens==0 && truncates==0 && unchanged());
 }

 reset(1);
 CHECK(_open_r(&reent,"sentinel",O_CREAT|O_WRONLY,0)==37);
 CHECK(creates==1 && opens==1 && !truncates && unchanged());
 reset(1);
 CHECK(_open_r(&reent,"sentinel",O_CREAT|O_WRONLY|O_TRUNC,0)==37);
 CHECK(creates==1 && opens==1 && truncates==1 && length==0);
 reset(0);
 CHECK(_open_r(&reent,"sentinel",O_CREAT|O_WRONLY|O_TRUNC,0)==37);
 CHECK(exists && creates==1 && opens==1 && truncates==1 && length==0);
 reset(0);open_error=paramErr;
 CHECK(_open_r(&reent,"sentinel",O_CREAT|O_EXCL|O_RDWR,0)==37);
 CHECK(fallbacks==1 && creates==1);
 if(failures) return 1;
 puts("exclusive creation preserves existing bytes, reports errors and retains nonexclusive behavior");
 return 0;
}
