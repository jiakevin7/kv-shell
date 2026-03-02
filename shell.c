// Kevin Jia's shell implementation
// Major inspiration from Stephen Brennan's guide
// https://brennan.io/2015/01/16/write-a-shell-in-c/

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "built_ins.h"

#define KVSH_BUF_SIZE 100
char* kvsh_getline(void)
{
	int bufsize = KVSH_BUF_SIZE;
	char* buf = malloc(sizeof(char) * bufsize);
	unsigned int position = 0;
	
	for (;;)
	{
		char c = getchar();

		if (c == '\n' || c == EOF) 
		{
			buf[position] = '\0';
			return buf;
		}

		buf[position++] = c;

		if (position == bufsize)
		{
			bufsize *= 2;
			buf = realloc(buf, sizeof(char) * bufsize);
			if (!buf) {
        fprintf(stderr, "kvsh: allocation error\n");
        exit(EXIT_FAILURE);
      }
		}
	}

	assert((0, "KVSH_getline passed into unknown territory"));
}

int kvsh_launch(char** args)
{
	pid_t pid, wpid;
	int status;
	
	pid = fork();
	if (pid == 0) 
	{
		if (execvp(args[0], args) == -1)
			perror("kvsh");

		exit(EXIT_FAILURE);
	}
	else if (pid < 0)
	{
		fprintf(stderr, "kvsh: error spawning child process");
	}
	else
	{
		do {
			wpid = waitpid(pid, &status, WUNTRACED);
		} while (!WIFEXITED(status) && !WIFSTOPPED(status));
	}

	return 1;
}

#define KVSH_TOK_SIZE 10
#define KVSH_TOK_DELIMS " \t\r"
char** kvsh_parse(char* line)
{
	int toksize = KVSH_TOK_SIZE;
	char** tokens = malloc(sizeof(char*) * toksize);
	char* token;
	unsigned int position = 0;
	
	token = strtok(line, KVSH_TOK_DELIMS);
	while (token != NULL)
	{
		tokens[position++] = token;
		
		if (position == toksize)
		{
			toksize *= 2;
			tokens = realloc(tokens, sizeof(char*) * toksize);
			if (!tokens) {
        fprintf(stderr, "kvsh: allocation error\n");
        exit(EXIT_FAILURE);
      }
		}

		token = strtok(NULL, KVSH_TOK_DELIMS);
	}

	tokens[position] = NULL;
	return tokens;
}

int kvsh_execute(char** args)
{

	for (int i = 0; i < built_in_size(); ++i)
		if (strcmp(args[0], built_in_list[i]) == 0)
			return built_in_funcs[i](args);

	return kvsh_launch(args);
}

void kvsh_loop()
{
	char* line;
	char** args;
	int status;

	do {
		printf("> ");
		line = kvsh_getline();
		args = kvsh_parse(line);

		status = kvsh_execute(args);

		free(line);
		free(args);
	} while (status);
}


int main(int argc, char** argv)
{
	kvsh_loop();

	return EXIT_SUCCESS;
}
