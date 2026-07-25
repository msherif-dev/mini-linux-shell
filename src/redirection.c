#include "redirection.h"
#include "shell.h"


void handle_redirection(char *argv[])
{
    for (int i = 0 ; argv [i] != NULL ; i++)
    {
        if(strcmp(argv[i] , ">") == 0)
        {
            int fd = open(argv[i + 1] ,  O_WRONLY | O_CREAT | O_TRUNC, 0644);

            if (fd < 0)
            {
                perror("open");
                exit(EXIT_FAILURE);
            }

            dup2(fd , STDOUT_FILENO);
            close(fd);

            argv[i] = NULL;
            break;  

        } 
        
        if(strcmp(argv[i] , ">>") == 0)
        {
            int fd = open(argv[i + 1] ,  O_WRONLY | O_CREAT | O_APPEND, 0644);

            if (fd < 0)
            {
                perror("open");
                exit(EXIT_FAILURE);
            }

            dup2(fd , STDOUT_FILENO);
            close(fd);

            argv[i] = NULL;
            break;  

        }
        if (strcmp(argv[i], "<") == 0)
        {
            int fd = open(argv[i + 1], O_RDONLY);

            if (fd < 0)
            {
                perror("open");
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDIN_FILENO);
            close(fd);

            argv[i] = NULL;
            break;
        }


    }

}