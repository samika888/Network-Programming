/*
 * SIGNAL-DRIVEN I/O EXAMPLE
 * --------------------------
 * The kernel is told (via O_ASYNC + F_SETOWN) to send this
 * process a SIGIO signal whenever the FIFO becomes ready
 * for I/O. The main program is free to do other work; a
 * signal handler is invoked only when data is actually ready.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

#define FIFO_NAME "/tmp/myfifo"
#define BUF_SIZE 128

static int fd;
static volatile sig_atomic_t data_ready = 0;

/* Signal handler: just sets a flag (keep handlers minimal/async-safe) */
void sigio_handler(int signo) {
    (void)signo;
    data_ready = 1;
}

int main(void) {
    setvbuf(stdout, NULL, _IOLBF, 0); /* line-buffered so output shows immediately even when redirected */
    char buf[BUF_SIZE];

    if (mkfifo(FIFO_NAME, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    /* Open in non-blocking mode (recommended alongside O_ASYNC) */
    fd = open(FIFO_NAME, O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    /* 1. Install the SIGIO handler */
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = sigio_handler;
    sigaction(SIGIO, &sa, NULL);

    /* 2. Tell the kernel THIS process should own SIGIO for this fd */
    if (fcntl(fd, F_SETOWN, getpid()) == -1) {
        perror("fcntl F_SETOWN");
        exit(EXIT_FAILURE);
    }

    /* 3. Enable asynchronous (signal-driven) notification on the fd */
    int flags = fcntl(fd, F_GETFL);
    if (fcntl(fd, F_SETFL, flags | O_ASYNC) == -1) {
        perror("fcntl F_SETFL O_ASYNC");
        exit(EXIT_FAILURE);
    }

    printf("[Signal-driven IO] Waiting for SIGIO... doing other work meanwhile.\n");

    int work_count = 0;
    while (1) {
        if (data_ready) {
            data_ready = 0;
            ssize_t n;
            /* Drain all currently available data */
            while ((n = read(fd, buf, BUF_SIZE - 1)) > 0) {
                buf[n] = '\0';
                printf("[Signal-driven IO] Got data: %s", buf);
            }
        }

        /* Simulate the process doing other useful work */
        work_count++;
        printf("[Signal-driven IO] Doing other work... (%d)\n", work_count);
        sleep(1);
    }

    close(fd);
    return 0;
}