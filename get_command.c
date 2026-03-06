#include "header.h"

/* Function to get the command to execute */
char *get_command(char *input_string)
{
	char *command;
	int length_of_command = 0;
	int indx = 0;

	/* Removing initial spaces from input string if any */
	while(input_string[indx] == ' ' || input_string[indx] == '\t')
		indx++;

	/* Checking for the first space or NULL character */
	while(input_string[indx] != '\0' && input_string[indx] != ' ' && input_string[indx] != '\t')
	{
		indx++;
		length_of_command++;
	}

	command = malloc(length_of_command + 1);
	strncpy(command, input_string + indx - length_of_command, length_of_command);
	command[length_of_command] = '\0';

	return command;
}
