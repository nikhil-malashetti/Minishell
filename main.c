#include "header.h"

/* Declaring the promtp_string and input_string as global entities */
char Prompt_String[20] = "minishell";
char Input_string[50];

/* Head pointer to store the stopped process list */
Slist *Head = NULL;

pid_t pid;
int status, Stopped_count;

/* Array of strings to store the bultin commands */
char *builtin_commands[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
	"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
	"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", "fg", "bg", "jobs", "clear", NULL};

/* To store the external commmands */
char *external_commands[153];

int main()
{
	/* Getting the external commands */
	extract_external_commands(external_commands);

	/* Registering the signals */
	signal(SIGINT, my_handler);
	signal(SIGTSTP, my_handler);

	/* Clearing the terminal */
	system("clear");

	while(1)
	{
		printf(ANSI_COLOR_GREEN "%s:~ " ANSI_COLOR_RESET, Prompt_String);

		bzero(Input_string, 50);

		/* Get input from the user */
		scanf("%[^\n]", Input_string);
		getchar();

		if(strlen(Input_string) == 0)
			continue;
		
		/* Removing spaces from input string */
		remove_spaces_from_command(Input_string);

		/* Getting the command to execute */
		char *command = get_command(Input_string);

		/* Scanning input for "PS1=" */
		if(scan_input(Prompt_String, Input_string) != 0)
			continue;


		/* Checking whether the command is bultin, external or not both */
		int cmd_result = check_command_type(command);
		if(cmd_result == BUILTIN)
		{
			/* Executing the internal commands */
			execute_internal_commands(Input_string);
		}
		else if(cmd_result == EXTERNAL)
		{
			/* Creating the child process to execute the external commands */
			pid = fork();
			if(pid == 0)
			{
				signal(SIGINT, SIG_DFL);
				signal(SIGTSTP, SIG_DFL);
				execute_external_commands(Input_string);
				exit(0);
			}
			else if(pid > 0)
			{
				/* Waitign for the child to terminate or stop */
				waitpid(pid, &status, WUNTRACED);
				pid = 0;
			}
			else
			{
				perror("fork");
				exit(0);
			}
		}
		else
			printf("%s: Command not found\n", Input_string);
	}

	return 0;
}
