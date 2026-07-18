#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>


#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 64



// تقسيم الأمر إلى argv
void parse_command(char *command, char *argv[])
{
    int index = 0;


    char *token = strtok(command, " ");


    while(token != NULL && index < MAX_ARGS - 1)
    {
        argv[index] = token;

        index++;

        token = strtok(NULL, " ");
    }


    argv[index] = NULL;
}

// I/O Redirection

void handle_redirection(char *argv[])
{
    for(int i = 0 ; argv[i] != NULL ; i++)
    {
        if(strcmp(argv[i], ">") == 0)
        {
            int fd = open(argv[i+1] , O_WRONLY | O_RDONLY | O_TRUNC , 0644) ;

            if (fd < 0)
            {
                perror("open");
                exit(EXIT_FAILURE);
            }

            if(fd == 0)
            {
                dup2(fd,STDOUT_FILENO) ; 
                close(fd);

                argv[i] = NULL;
                break;
            }
        }

        if(strcmp(argv[i] ,  ">>") == 0)
        {
            int fd = open(argv[i+1] , O_WRONLY | O_RDONLY | O_APPEND , 0644) ;

            if (fd < 0)
            {
                perror("open");
                exit(EXIT_FAILURE);
            }

            if(fd == 0)
            {
                dup2(fd,STDOUT_FILENO) ; 
                close(fd);

                argv[i] = NULL;
                break;
            }
        }

         if(strcmp(argv[i], "<") == 0)
        {
            int fd = open(argv[i+1] ,O_RDONLY) ;

            if (fd < 0)
            {
                perror("open");
                exit(EXIT_FAILURE);
            }

            if(fd == 0)
            {
                dup2(fd,STDIN_FILENO) ; 
                close(fd);

                argv[i] = NULL;
                break;
            }
        }


    }

}




// تنفيذ أوامر Shell الداخلية
int execute_builtin(char *argv[])
{

    // exit
    if(strcmp(argv[0], "exit") == 0)
    {
        return 2; 
    }



    // cd
    if(strcmp(argv[0], "cd") == 0)
    {

        if(argv[1] == NULL)
        {
            printf("cd: missing argument\n");
        }

        else
        {
            if(chdir(argv[1]) != 0)
            {
                perror("cd");
            }
        }


        return 1;
    }




    // pwd
    if(strcmp(argv[0], "pwd") == 0)
    {

        char cwd[1024];


        if(getcwd(cwd, sizeof(cwd)) != NULL)
        {
            printf("%s\n", cwd);
        }

        else
        {
            perror("pwd");
        }


        return 1;
    }



    // ليس Built-in
    return 0;
}




int main()
{

    char command[MAX_COMMAND_LENGTH];

    char *argv[MAX_ARGS];



    while(1)
    {

        printf("myshell> ");

        fflush(stdout);



        // قراءة الأمر
        if(fgets(command, sizeof(command), stdin) == NULL)
        {
            break;
        }



        // إزالة Enter
        command[strcspn(command, "\n")] = '\0';



        // تجاهل السطر الفارغ
        if(strlen(command) == 0)
        {
            continue;
        }



        // تحويل النص إلى argv
        parse_command(command, argv);



        // تنفيذ Built-in Commands
        int builtin = execute_builtin(argv);



        // exit
        if(builtin == 2)
        {
            break;
        }



        // إذا كان Built-in
        if(builtin == 1)
        {
            continue;
        }



        // إنشاء Process جديدة
        pid_t pid = fork();



        if(pid < 0)
        {
            perror("fork failed");
            continue;
        }



        // Child Process
        if(pid == 0)
        {

            handle_redirection(argv) ;

            execvp(argv[0], argv);


            // إذا فشل exec
            perror("command not found");


            exit(EXIT_FAILURE);

        }



        // Parent Process
        else
        {

            waitpid(pid, NULL, 0);

        }


    }



    return 0;
}