#include "shell.h"
#include "signals.h"

void ignore_signal(int sig )
{
    (void) sig;
}

void reap_background_jobs(int sig)
{
    (void) sig ;

    int status ; 

    pid_t pid ; 

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0)
    {
        printf("\n[background job %d finished]\n", pid);
    }
}