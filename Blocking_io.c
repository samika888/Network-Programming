/*
 * BLOCKING I/O EXAMPLE
 * ---------------------
 * The read() call here BLOCKS (program pauses) until data
 * actually arrives on the FIFO. Nothing else can happen
 * in this process while it waits.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

#define FIFO_NAME "/tmp/myfifo"
#define BUF_SIZE 128

int main(void) {
    setvbuf(stdout, NULL, _IOLBF, 0); /* line-buffered so output shows immediately even when redirected */
    char buf[BUF_SIZE];

    /* Create the FIFO if it doesn't already exist */
    if (mkfifo(FIFO_NAME, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    printf("[Blocking IO] Opening FIFO for reading (blocking mode)...\n");

    /* Default open() on a FIFO is BLOCKING */
    int fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    printf("[Blocking IO] FIFO opened. Waiting for data (this call will block)...\n");

    while (1) {
        ssize_t n = read(fd, buf, BUF_SIZE - 1);
        if (n > 0) {
            buf[n] = '\0';
            printf("[Blocking IO] Got data: %s", buf);
        } else if (n == 0) {
            printf("[Blocking IO] Writer closed the pipe. Waiting again...\n");
            close(fd);
            fd = open(FIFO_NAME, O_RDONLY); /* reopen to wait for next writer */
        }
    }

    close(fd);
    return 0;
}