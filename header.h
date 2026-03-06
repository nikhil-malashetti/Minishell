#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define BUILTIN	1
#define EXTERNAL 2
#define NO_COMMAND 3

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

/* Structure to store the stopped process */
typedef struct list
{
	char cmd[50];
	int pid;
	struct list *link;
}Slist;

/* Function to scan the input */
int scan_input(char *prompt, char *input_string);

/* Function to get the command to execute */
char *get_command(char *input_string);

/* Function to extract the external commands */
void extract_external_commands(char *external_commands[153]);

/* Function to check for command type */
int check_command_type(char *command);

/* Function to exwcute the external commands */
void execute_internal_commands(char *input_string);

/* FUnction to execute the intenal commmands */
void execute_external_commands(char *input_string);

/* Function to handle n_pipe cases */
int n_pipe(int command_count, char *args[]);

/* Function to handle the echo */
void handle_echo(char *input_string);

/* Function to remove spaces */
void remove_spaces_from_command(char *input_string);

/* Own signal handler function to handel the signals */
void my_handler(int signum);

/* Function to insert the stopped jobs at first of the linked list */
int insert_at_first(Slist **Head);

/* Function to print the stopped lists */
void print_stopped_process(Slist *head);

/* Function to delete the nodes, stored at first of the linked list */
void delete_at_first(Slist **head);
#endif

