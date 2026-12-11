/* Trace shim: the reused FD2 render backend calls fd2_tlog(). */
#ifndef FDPS_DEMO_TRACE_H
#define FDPS_DEMO_TRACE_H
#define fd2_tlog(...) ((void)0)
#endif
