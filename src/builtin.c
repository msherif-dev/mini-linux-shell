#include "shell.h"
#include "builtin.h"

int execute_builtin(char *argv[])
{
    // Exit
    if (strcmp(argv[0] , "exit") == 0 )
    {
        return 2 ;
    }


    // cd 
    if (strcmp(argv[0] , "cd") == 0 )
    {
        if (argv[1] == NULL)
        {
            printf("mising argument >> ");
            
        }
        else
        {
            if(chdir(argv[1]) != 0)
            {
                perror("cd");
            }

        }

        return 1 ;
    }

    // pwd 
    if(strcmp(argv[0] , "pwd") == 0)
    {
        char cwd [MAX_COMMAND_LENGTH] ;

        if(getcwd(cwd , sizeof(cwd)) != NULL)
        {
            printf("%s \n" , cwd) ;
        }
        else
        {
            perror("pwd");
        }
        return 1 ;
    }

    return 0;

}