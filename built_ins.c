#include "built_ins.h"

int kvsh_cd(char** args);
int kvsh_help(char** args);
int kvsh_exit(char** args);

const char* built_in_list[] = 
	{
		"cd",
		"help",
		"exit"
	};

int (*built_in_funcs[]) (char**) =
	{
		&kvsh_cd,
		&kvsh_help,
		&kvsh_exit
	};

int built_in_size() {
	return sizeof(built_in_list) / sizeof(char*);
}

int kvsh_cd(char** args) {
	if (args[1] == NULL)
		fprintf(stderr, "kvsh: expected argument \"cd\"\n");
	else if (chdir(args[1]) != 0)
		fprintf(stderr, "kvsh: could not change directory\n");

	return 1;
}

int kvsh_help(char** args) {
	// bruh go look it up
	return 1;
}

int kvsh_exit(char** args) {
	return 0;
}
