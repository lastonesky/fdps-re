#include "host_args.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *host_arg(const char *name) {
    char key[64];
    snprintf(key, sizeof key, "FDPS_%s", name);
    return getenv(key);
}

int host_arg_flag(const char *name) {
    const char *v = host_arg(name);
    return v != NULL && strcmp(v, "0") != 0;
}
