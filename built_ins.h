#include <stdio.h>
#include <unistd.h>

extern const char* built_in_list[];
extern int (*built_in_funcs[]) (char**);

int built_in_size();
