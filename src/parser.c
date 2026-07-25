#include "shell.h"
#include "parser.h"


void parse_command(char *command , char *argv[])
{
    int index = 0 ;

    char *token = strtok(command , " ") ; 

    while(token != NULL && index < MAX_ARGS - 1)
    {
        argv[index] = token ; 
        index++ ;
        token = strtok(NULL , " ") ; 
    }

    argv[index] = NULL ;
    
}

int split_by_pipe (char *command , char *commands[])
{
    int count = 0 ; 

    char *token = strtok(command , "|");

   while(token != NULL && count < MAX_ARGS -1 )
    {
        commands[count] = token ;
        count++ ;
        token = strtok(NULL , "|") ;
    }

    return count ;

}