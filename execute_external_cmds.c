#include "header.h"

extern int status;
extern int Stopped_count;
extern char Input_string[50];
extern pid_t pid;
extern char Prompt_String[20];
extern Slist *Head;


/* Main funciton to execute the external commands */
void execute_external_commands(char *input_string)
{
	//converting the input string[1_D] array to 2_D array
	char *args[50];
	int command_count = 0;
	char *token = strtok(input_string, " ");
	while(token != NULL)
	{
		args[command_count] = malloc(strlen(token) + 1);
		strcpy(args[command_count], token);
		args[command_count][strlen(token)] = '\0';

		token = strtok(NULL, " ");
		command_count++;
	}
	args[command_count] = NULL;

	int index = 0, pipe_present = 0;
	while(args[index] != NULL)
	{
		if(strcmp(args[index], "|") == 0)
		{
			pipe_present = 1;
			break;
		}
		index++;
	}

	if(pipe_present == 0)
	{
		//executing commands without the pipe
		execvp(args[0], args);
	}
	else
	{
		//executing the commands with pipe
		n_pipe(command_count, args);
		fflush(stdout);
	}
}


/* HELPER FUNCTIONS */

/* Function to handle the n_pipe case */
int n_pipe(int command_count, char *args[])
{
	int pipe_count = 0;

	for (int i = 0; i < command_count; i++)
		if (strcmp(args[i], "|") == 0)
			pipe_count++;

	int arr[pipe_count];
	int k = 0;

	for (int i = 0; i < command_count; i++)
	{
		if (strcmp(args[i], "|") == 0)
		{
			arr[k++] = i;
			args[i] = NULL;
		}
	}

	if(arr[0] == 0)
	{
		printf("ERROR: '|' shouldn't be present at first\n");
		return -1;
	}

	if(arr[pipe_count - 1] == command_count - 1)
	{
		printf("ERROR: '|' shouldn't be passed as last argument\n");
	}

	for(int i = 1; i < pipe_count; i++)
	{
		if(arr[i] - arr[i - 1] == 1)
		{
			printf("ERROR: '|' Shouldn't be passed consecutively\n");
			return -1;
		}
	}

	int pip[2];
	int indx = 0;

	for (int i = 0; i <= pipe_count; i++)
	{
		if (i < pipe_count)
			pipe(pip);

		pid = fork();

		if(pid == 0)
		{
			if (i < pipe_count)
			{
				dup2(pip[1], 1);
				close(pip[0]);
				close(pip[1]);
			}

			execvp(args[indx], &args[indx]);
			perror("execvp");
			_exit(1);
		}
		else if(pid > 0)
		{
			if (i < pipe_count)
			{
				dup2(pip[0], 0);
				close(pip[0]);
				close(pip[1]);
			}

			if (i < pipe_count)
				indx = arr[i] + 1;
			
			/* waiting for the child to complete */
			wait(NULL);
		}
		else
		{
			perror("ERROR");
			return 0;
		}
	}

	return 0;
}


/* Own handler function to handle the signals */
void my_handler(int signum)
{
	if(signum == SIGINT)
	{
		if(pid == 0)
		{
			if(!strlen(Input_string))
			{
				printf(ANSI_COLOR_GREEN "\n%s:~ " ANSI_COLOR_RESET, Prompt_String);
				fflush(stdout);
			}
			else
				printf("\n");
		}
		else if(pid > 0)
		{
			printf("\n");
		}
	}
	else if(signum == SIGTSTP)
	{
		if(pid == 0)
		{
			if(!strlen(Input_string))
			{
				printf(ANSI_COLOR_GREEN "\n%s:~ " ANSI_COLOR_RESET, Prompt_String);
				fflush(stdout);
			}
			else
				printf("\n");
		}
		else if(pid > 0)
		{
			insert_at_first(&Head);
			printf("\n[%d]+\tStopped\t\t%s\n", ++Stopped_count, Head -> cmd);
			fflush(stdout);
		}
	}
	else if(signum == SIGCHLD)
	{
		/* Clearing the resources of child which running in the background */
		waitpid(-1, &status, WNOHANG);
	}
}


/* Function to insert the last stopped process at the first of the list */
int insert_at_first(Slist **Head)
{
	Slist *new = malloc(sizeof(Slist));

	if(new == NULL)
	{
		return -1;
	}
	strcpy(new -> cmd, Input_string);
	new -> cmd[strlen(Input_string)] = '\0';
	new -> pid = pid;

	if(*Head == NULL)
	{
		*Head = new;
		return 0;
	}

	new -> link = *Head;
	*Head = new;
	return 0;
}
