#include "header.h"

/* Function to extract the extract the external commands */
void extract_external_commands(char *external_commands[153])
{
	char ch;
	char command[20];
	int fd = open("external_commands.txt", O_RDONLY);
	if(fd < 0)
	{
		perror("open");
		return;
	}
	for(int i = 0; i < 152; i++)
	{
		int j = 0;
		read(fd, &ch, 1);
		/* getting the commands one by one */
		while(ch != '\n')
		{
			command[j++] = ch;
			read(fd, &ch, 1);
		}
		command[j] = '\0';
		external_commands[i] = malloc(strlen(command) + 1);
		strcpy(external_commands[i], command);
	}
	external_commands[152] = NULL;

	close(fd);
}
