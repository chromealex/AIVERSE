#include <cstdint>
#include <signal.h>
#include <sys/time.h>
#include <ucontext.h>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <vector>
static uintptr_t buf[400000];static volatile int n=0;
static void h(int,siginfo_t*,void*c){if(n<400000)buf[n++]=((ucontext_t*)c)->uc_mcontext.gregs[REG_RIP];}
struct P{P(){if(!getenv("PROF"))return;struct sigaction a{};a.sa_sigaction=h;a.sa_flags=SA_SIGINFO|SA_RESTART;sigaction(SIGPROF,&a,0);itimerval t{{0,250},{0,250}};setitimer(ITIMER_PROF,&t,0);}
~P(){if(!getenv("PROF"))return;itimerval t{};setitimer(ITIMER_PROF,&t,0);std::map<uintptr_t,int>m;for(int i=0;i<n;++i)m[buf[i]]++;FILE*f=fopen("prof.txt","w");for(auto&[a,c]:m)fprintf(f,"%lx %d\n",a,c);fclose(f);}}p;
