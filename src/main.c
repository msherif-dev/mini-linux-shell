#include "shell.h"
#include "parser.h"
#include "redirection.h"
#include "builtin.h"
#include "pipeline.h"
#include "signals.h"

int main(void)
{
    char command[MAX_COMMAND_LENGTH];
    char *argv[MAX_ARGS];

    signal(SIGINT, ignore_signal);
    signal(SIGCHLD, reap_background_jobs);

    while (1)
    {
        printf("myshell> ");
        fflush(stdout);

        // قراءة الأمر
        if (fgets(command, sizeof(command), stdin) == NULL)
        {
            break;
        }

        // إزالة Enter
        command[strcspn(command, "\n")] = '\0';

        // تجاهل السطر الفارغ
        if (strlen(command) == 0)
        {
            continue;
        }

        // تحقق هل يوجد | في الأمر
        char command_copy[MAX_COMMAND_LENGTH];
        strcpy(command_copy, command);

        char *commands[MAX_ARGS];
        int num_commands = split_by_pipe(command_copy, commands);

        // إذا كان هناك أكثر من أمر واحد (يوجد pipe)
        if (num_commands > 1)
        {
            execute_pipeline(commands, num_commands);
            continue;
        }

        // تحويل النص إلى argv (حالة الأمر الواحد بدون pipe)
        parse_command(command, argv);

        // تنفيذ Built-in Commands
        int builtin = execute_builtin(argv);

        // exit
        if (builtin == 2)
        {
            break;
        }

        // إذا كان Built-in
        if (builtin == 1)
        {
            continue;
        }

        // تحقق هل الأمر منتهٍ بـ & (تشغيل في الخلفية)
        int is_background = 0;
        int last_index = 0;

        while (argv[last_index] != NULL)
        {
            last_index++;
        }

        // آخر عنصر في argv هو &
        if (last_index > 0 && strcmp(argv[last_index - 1], "&") == 0)
        {
            is_background = 1;
            argv[last_index - 1] = NULL;
        }

        // إنشاء Process جديدة
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork failed");
            continue;
        }

        // Child Process
        if (pid == 0)
        {
            // إرجاع السلوك الافتراضي لـ Ctrl+C داخل الطفل
            signal(SIGINT, SIG_DFL);

            handle_redirection(argv);

            execvp(argv[0], argv);

            // إذا فشل exec
            perror("command not found");
            exit(EXIT_FAILURE);
        }
        // Parent Process
        else
        {
            if (is_background)
            {
                // لا تنتظر، اطبع رقم العملية وارجع للـ prompt فوراً
                printf("[background job started] pid: %d\n", pid);
            }
            else
            {
                waitpid(pid, NULL, 0);
            }
        }
    }

    return 0;
}
