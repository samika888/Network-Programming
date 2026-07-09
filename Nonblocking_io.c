/*
 * NON-BLOCKING I/O EXAMPLE
 * -------------------------
 * The FIFO is opened with O_NONBLOCK, so read() returns
 * IMMEDIATELY even if no data is available (errno == EAGAIN).
 * The program stays free to do other work (here, just print
 * a "polling" message) instead of freezing like blocking IO.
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

    if (mkfifo(FIFO_NAME, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    printf("[Non-blocking IO] Opening FIFO in non-blocking mode...\n");

    /* O_NONBLOCK makes open() and read() non-blocking */
    int fd = open(FIFO_NAME, O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    int poll_count = 0;
    while (1) {
        ssize_t n = read(fd, buf, BUF_SIZE - 1);

        if (n > 0) {
            buf[n] = '\0';
            printf("[Non-blocking IO] Got data: %s", buf);
            poll_count = 0;
        } else if (n == 0) {
            /* Writer closed the pipe; no writer currently connected */
            usleep(500000);
        } else if (errno == EAGAIN || errno == EWOULDBLOCK) {
            /* No data right now - this is where "other work" would go */
            poll_count++;
            printf("[Non-blocking IO] No data yet (poll #%d), doing other work...\n", poll_count);
            usleep(500000); /* just to avoid spamming the terminal */
        } else {
            perror("read");
            break;
        }
    }

    close(fd);
    return 0;
}