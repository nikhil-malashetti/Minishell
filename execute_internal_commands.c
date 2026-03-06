#include "header.h"

extern int Stopped_count;
extern int status;
extern pid_t pid;
extern Slist *Head;

/* Main function to execute the internal commands*/
void execute_internal_commands(char *input_string)
{
	char *command = get_command(input_string);
	if(strcmp(command, "cd") == 0)
	{
		/* removing extra spaces */
		char *path = input_string + 3;

		if(chdir(path) == -1)
		{
			perror(path);
		}
		return;
	}
	else if(strcmp(command, "pwd") == 0)
	{
		char pwd[50];
		getcwd(pwd, sizeof(pwd));
		printf(ANSI_COLOR_BLUE "%s\n" ANSI_COLOR_RESET, pwd);
		return;
	}
	else if(strcmp(command, "exit") == 0)
		exit(0);
	else if(strcmp(command, "echo") == 0)
		handle_echo(input_string);
	else if(strcmp(command, "fg") == 0)
	{
		if(Head == NULL)
		{
			printf("-bash: fg: current: no such job\n");
			return;
		}

		/* Continueing the stoped process */
		kill(Head -> pid, SIGCONT);

		printf("%s\t%d\n", Head -> cmd, Head -> pid);
		waitpid(Head -> pid, &status, WUNTRACED);
		if(WIFEXITED(status) || WIFSIGNALED(status))
		{
			delete_at_first(&Head);
			Stopped_count--;
		}
	}
	else if(strcmp(command, "bg") == 0)
	{
		signal(SIGCHLD, my_handler);

		if(Head == NULL)
		{
			printf("-bash: bg: current: no such job\n");
			return;
		}

		kill(Head -> pid, SIGCONT);
		
		printf("[%d]+ %s &\n",Stopped_count, Head -> cmd);
		delete_at_first(&Head);
		Stopped_count--;
	}
	else if(strcmp(command, "jobs") == 0)
	{
		print_stopped_process(Head);
	}
	else if(strcmp(command, "clear") == 0)
		system("clear");

}


/* HELPER FUNCTIONS */

/* FUnction to remove spaces from the input string */
void remove_spaces_from_command(char *input_string)
{
	int i = 0;

	//skipping leading white spaces
	while (input_string[0] == ' ' || input_string[0] == '\t')
	{
		int j = 0;
		while (input_string[j] != '\0')
		{
			input_string[j] = input_string[j + 1];
			j++;
		}
	}
	
	while(input_string[i] != '\0')
	{
		if((input_string[i] == ' ' || input_string[i] == '\t') && (input_string[i + 1] == ' ' || input_string[i + 1] == '\t'))
		{
			int j = i;
			while(input_string[j] != '\0')
			{
				input_string[j] = input_string[j + 1];
				j++;
			}
		}
		else
			i++;
	}
}


/* Function to handle the echo related commands */
void handle_echo(char *input_string)
{
	if(strcmp(input_string, "echo $$") == 0)
		printf("%d\n", getpid());
	else if(strcmp(input_string, "echo $?") == 0)
		printf("%d\n", WEXITSTATUS(status));
	else if(strcmp(input_string, "echo $SHELL") == 0)
	{
		char *buffer;
		buffer = getenv("SHELL");
		printf("%s\n", buffer);
	}
}

/* Function to print the stopped process */
void print_stopped_process(Slist *head)
{
	if (head == NULL)
	{
		printf("INFO: No stopped jobs\n");
		return;
	}
	else
	{
		int i = 1;
		while (head)
		{
			printf("[%d]\tStopped\t\t%s\t%d\n",i++, head -> cmd, head -> pid);
			head = head -> link;
		}
	}
}


/* Function to delete the envoked process */
void delete_at_first(Slist **head)
{
	if(*head == NULL)
		return;

	Slist *temp = *head;
	*head = (*head) -> link;
	free(temp);
}
