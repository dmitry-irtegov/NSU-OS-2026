#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

static const struct sockaddr_un address = {
    .sun_family = AF_UNIX,
    .sun_path = "lab30.sock"
};
