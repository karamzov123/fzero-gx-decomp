#ifndef DOLPHIN_OS_OSASSERT_H
#define DOLPHIN_OS_OSASSERT_H

/* SDK assertions: checked in the debug library, empty statements in this release one. They still count as
   statements toward MWCC's -inline auto size limit, so they decide which small SDK functions
   stay out of line. */
#define ASSERT(cond) ((void)0)
#define ASSERTMSG(cond, msg) ((void)0)

#endif
