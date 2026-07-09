#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void signalHandler(int sig)
{
    printf("\nSignal %d received.\n", sig);
    printf("Server is shutting down gracefully...\n");
    exit(0);
}

int main()
{
    signal(SIGINT, signalHandler);

    printf("Server is running...\n");
    printf("Press Ctrl+C to stop the server.\n");

    while (1)
    {
        printf("Waiting for client connection...\n");
        sleep(2);
    }

    return 0;
}