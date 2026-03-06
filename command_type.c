#include "header.h"

extern char *builtin_commands[];
extern char *external_commands[153];

/* Function to check command type */
int check_command_type(char *command)
{
	int i = 0;

	/* Checking for bultin commands */
	while(builtin_commands[i] != NULL)
	{
		if(strcmp(command, builtin_commands[i]) == 0)
			return BUILTIN;
		
		i++;
	}

	i = 0;

	/* Checking for external commands */
	while(external_commands[i] != NULL)
	{
		if(strcmp(command, external_commands[i]) == 0)
			return EXTERNAL;
		
		i++;
	}

	return NO_COMMAND;
}
