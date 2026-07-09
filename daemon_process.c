#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

int main()
{
    pid_t pid;

    pid = fork();

    if (pid < 0)
    {
        exit(EXIT_FAILURE);
    }

    if (pid > 0)
    {
        exit(EXIT_SUCCESS);
    }

    if (setsid() < 0)
    {
        exit(EXIT_FAILURE);
    }

    chdir(".");

    umask(0);

    while (1)
    {
        FILE *fp = fopen("daemon_log.txt", "a");

        if (fp != NULL)
        {
            time_t now = time(NULL);
            fprintf(fp, "Daemon running: %s", ctime(&now));
            fclose(fp);
        }

        sleep(5);
    }

    return 0;
}