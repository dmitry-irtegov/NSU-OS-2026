#ifndef LAB30_H
#define LAB30_H

#include <errno.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

enum { BUFFER_SIZE = 4096 };

static const struct sockaddr_un server_address = {
    .sun_family = AF_UNIX,
    .sun_path = "lab30.sock"
};

static ssize_t read_chunk(int fd, void *buffer, size_t capacity)
{
    ssize_t count;

    do {
        count = read(fd, buffer, capacity);
    } while (count == -1 && errno == EINTR);
    return count;
}

static int write_all(int fd, const unsigned char *buffer, size_t length)
{
    while (length > 0) {
        ssize_t count = write(fd, buffer, length);

        if (count < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (count == 0) {
            errno = EIO;
            return -1;
        }
        buffer += count;
        length -= (size_t)count;
    }
    return 0;
}

#endif
