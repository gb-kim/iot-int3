#include "dw_features.h"
#include "dw_types.h"

#if (F_RUN_ON_WINDOWS)

#include "BackTrace.h"
void dutil::InstallSigFaultHandler()
{
    // not support for windows platform
}

#else

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <string>
#include <execinfo.h>
#include "BackTrace.h"
#include "LogUtil.h"

void seg_fault_handler(int sig) 
{
	const int TRACE_SIZE = 100;
	void  *frame_addrs[TRACE_SIZE];
	//char  **frame_strings;
	int   nptrs;
	char  progPath[512];
	
    progPath[readlink("/proc/self/exe", progPath, 511)]=0;
    
    nptrs         = backtrace(frame_addrs, TRACE_SIZE);
    //frame_strings = backtrace_symbols(frame_addrs, nptrs);
    
    std::string  frame_log;
    for (int i = 0; i < nptrs; i++)
    {
    	char line[256];
    	sprintf(line, "%p\r\n", frame_addrs[i]);
    	frame_log += line;
    }
    
    LOG_EVENT("segment fault (check below address with addr2line tool in x86 tool chain)\r\n");
    LOG_EVENT("%s\r\n", frame_log.c_str());
    
    DPRINTF("segment fault (check below address with addr2line tool in x86 tool chain)\r\n");
    DPRINTF("%s\r\n", frame_log.c_str());
	
	#if (0)
	for (int i = 0; i < nptrs; i++)
	{
		char syscmd[256];
		sprintf(syscmd, "addr2line %p -e %s", frame_addrs[i], progPath);
		system(syscmd);
	}
	#endif
	
	exit(1);

    DW_UNUSED(sig);
}

void dutil::InstallSigFaultHandler()
{
	// install our signal handler
	struct sigaction sa;

	sa.sa_handler = seg_fault_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	
	sigaction(SIGSEGV, &sa, NULL);
}

#endif
