#ifndef PROCESS_H
#define PROCESS_H

#include <sys/types.h>

pid_t spawn_process(const char *path, const char *name, const char *arg);

void wait_for_children(const char *who);

#endif /* PROCESS_H */