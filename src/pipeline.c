#include "shell.h"
#include "pipeline.h"
#include "parser.h"
#include "redirection.h"

void execute_pipeline(char *commands[], int num_commands)
{
    int i ; 

    int pipefds [2 * (num_commands - 1 )] ; 

    for(i = 0 ; i < num_commands - 1 ; i++ )
    {
        if(pipe(pipefds + i * 2) < 0)
        {
            perror("pipe");
            exit(EXIT_FAILURE);
        }
    }

    for(i = 0 ; i < num_commands ; i++)
    {
        char *argv[MAX_ARGS] ; 

        parse_command(commands[i] , argv) ;

        pid_t pid = fork();

        if(pid < 0)
        {
            perror("fork");
            exit(EXIT_FAILURE);

        }

        if(pid == 0)
        {
            if(i != 0) 
            {
                if (dup2(pipefds[(i - 1) * 2] , STDIN_FILENO)  < 0)
                {
                    perror("dup2");
                    exit(EXIT_FAILURE);
                }
            }

            if(i != num_commands -1)
            {
                if(dup2(pipefds[i * 2 + 1] , STDOUT_FILENO) < 0)
                {
                    perror("dup2");
                    exit(EXIT_FAILURE);
                }

            }

            for (int j = 0; j < 2 * (num_commands - 1); j++)
            {
                close(pipefds[j]);
            }

            handle_redirection(argv);

            execvp(argv[0], argv);

            perror("command not found");
            exit(EXIT_FAILURE);
        }


    }

    for (i = 0; i < 2 * (num_commands - 1); i++)
    {
        close(pipefds[i]);
    }

        for (i = 0; i < num_commands; i++)
    {
        wait(NULL);
    }
}
