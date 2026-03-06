#include "header.h"

/* Function to scan the input for "PS1=" */
int scan_input(char *Prompt_String, char *Input_string)
{
	char *PS = strstr(Input_string, "PS1=");
	if(PS != NULL)
	{
		if(strlen(Input_string) == 4)
		{
			printf("Error : New prompt string is not passed\nUsage : PS1=<New_Prompt_String>\n");
			return -1;
		}
		char *space = strchr(Input_string, ' ');
		
		if(space != NULL)
		{
			printf("Error : The prompt string has the space in it\nUsage : PS1=<New_Prompt_String>\n");
			return -1;
		}
		else
		{
			strcpy(Prompt_String, Input_string + 4);
			return -1;
		}
	}
	return 0;
}	
