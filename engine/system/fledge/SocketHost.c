// The calls of the operating system for sockets.fdg, in one form: Winsock and the other systems name them, their numbers and their types
// differently, and only their own headers know how. C, since the library that it belongs to is C (docs/fledge/media.md, "Thin layer").
#ifndef __EMSCRIPTEN__
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
BOOLEAN NTAPI SystemFunction036(PVOID to, ULONG size); /* RtlGenRandom: advapi32, no library more */
typedef int address_size;
#define HANDLE_OF(s) ((SOCKET)(s))
#else
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <arpa/inet.h>
#if !defined(__ANDROID__) || __ANDROID_API__ >= 24
#define NEMI_HAS_INTERFACES
#include <ifaddrs.h>
#include <net/if.h>
#endif
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>
typedef socklen_t address_size;
#define HANDLE_OF(s) ((int)(s))
#endif
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif
enum { ADDRESS = 128, AGAIN = -1, GONE = -2 };

// What sockets.fdg reads and writes itself
_Static_assert(sizeof(struct sockaddr_storage) == ADDRESS && AF_INET == 2, "sockaddr");
_Static_assert(sizeof(struct sockaddr_in) == 16 && offsetof(struct sockaddr_in, sin_port) == 2 && offsetof(struct sockaddr_in, sin_addr) == 4, "IPv4");
_Static_assert(sizeof(struct sockaddr_in6) == 28 && offsetof(struct sockaddr_in6, sin6_port) == 2 && offsetof(struct sockaddr_in6, sin6_addr) == 8, "IPv6");

static bool would_wait(void) {
#ifdef _WIN32
    const int e = WSAGetLastError();
    return e == WSAEWOULDBLOCK || e == WSAEINPROGRESS;
#else
    return errno == EWOULDBLOCK || errno == EAGAIN || errno == EINPROGRESS;
#endif
}

static int64_t handle(int64_t s) { return HANDLE_OF(s) == HANDLE_OF(-1) ? -1 : s; }

static void start(void) {
#ifdef _WIN32
    static volatile LONG done; // a second start at the same time does no harm
    WSADATA d;
    if (!done && WSAStartup(MAKEWORD(2, 2), &d) == 0) InterlockedExchange(&done, 1);
#endif
}

static bool option(int64_t s, int level, int name, int value) {
    return setsockopt(HANDLE_OF(s), level, name, (const char *)&value, sizeof value) == 0;
}

int32_t nemi_system_v6(void) { return AF_INET6; }

bool nemi_system_has_length(void) { return offsetof(struct sockaddr, sa_family) == 1; }

int64_t nemi_system_socket(int32_t family, bool stream) {
    start();
    return handle((int64_t)socket(family, stream ? SOCK_STREAM : SOCK_DGRAM, stream ? IPPROTO_TCP : IPPROTO_UDP));
}

bool nemi_system_set(int64_t s, int32_t what, int32_t value) {
    switch (what) { // BOTH and the others of sockets.fdg
    case 0: return option(s, IPPROTO_IPV6, IPV6_V6ONLY, !value);
    case 1: return option(s, SOL_SOCKET, SO_RCVBUF, value) && option(s, SOL_SOCKET, SO_SNDBUF, value);
    case 2: return option(s, SOL_SOCKET, SO_BROADCAST, value);
    case 3: return option(s, SOL_SOCKET, SO_REUSEADDR, value);
    case 4:
#ifdef SO_NOSIGPIPE
        option(s, SOL_SOCKET, SO_NOSIGPIPE, value);
#endif
        return option(s, IPPROTO_TCP, TCP_NODELAY, value);
    default: {
#ifdef _WIN32
        u_long on = (u_long)value;
        return ioctlsocket(HANDLE_OF(s), FIONBIO, &on) == 0;
#else
        const int now = fcntl(HANDLE_OF(s), F_GETFL, 0);
        return fcntl(HANDLE_OF(s), F_SETFL, value ? now | O_NONBLOCK : now & ~O_NONBLOCK) == 0;
#endif
    }
    }
}

bool nemi_system_bind(int64_t s, const uint8_t *address, int32_t size) { return bind(HANDLE_OF(s), (const struct sockaddr *)address, (address_size)size) == 0; }

bool nemi_system_listen(int64_t s, int32_t backlog) { return listen(HANDLE_OF(s), backlog) == 0; }

bool nemi_system_connect(int64_t s, const uint8_t *address, int32_t size) {
    return connect(HANDLE_OF(s), (const struct sockaddr *)address, (address_size)size) == 0 || would_wait();
}

int32_t nemi_system_connected(int64_t s) {
    int error = 0;
    address_size size = sizeof error;
    if (getsockopt(HANDLE_OF(s), SOL_SOCKET, SO_ERROR, (char *)&error, &size) != 0 || error) return -1;
    struct sockaddr_storage peer;
    size = sizeof peer;
    return getpeername(HANDLE_OF(s), (struct sockaddr *)&peer, &size) == 0;
}

int64_t nemi_system_accept(int64_t s, uint8_t *address) {
    address_size size = ADDRESS;
    return handle((int64_t)accept(HANDLE_OF(s), (struct sockaddr *)address, &size));
}

int32_t nemi_system_send_to(int64_t s, void *data, int32_t size, const uint8_t *address, int32_t length) {
    return (int32_t)sendto(HANDLE_OF(s), data, size, 0, (const struct sockaddr *)address, (address_size)length);
}

int32_t nemi_system_recv_from(int64_t s, void *data, int32_t size, uint8_t *address) {
    address_size length = ADDRESS;
    memset(address, 0, sizeof(struct sockaddr_in6)); // nothing of the last peer stays behind a shorter address
    return (int32_t)recvfrom(HANDLE_OF(s), data, size, 0, (struct sockaddr *)address, &length);
}

static int32_t counted(int64_t n) { return n >= 0 ? (int32_t)n : would_wait() ? AGAIN : GONE; }

int32_t nemi_system_send(int64_t s, void *data, int32_t size) { return counted(send(HANDLE_OF(s), data, size, MSG_NOSIGNAL)); }

int32_t nemi_system_recv(int64_t s, void *data, int32_t size) { return counted(recv(HANDLE_OF(s), data, size, 0)); }

bool nemi_system_name(int64_t s, uint8_t *address) {
    address_size size = ADDRESS;
    return getsockname(HANDLE_OF(s), (struct sockaddr *)address, &size) == 0;
}

void nemi_system_close(int64_t s) {
#ifdef _WIN32
    closesocket(HANDLE_OF(s));
#else
    close(HANDLE_OF(s));
#endif
}

int32_t nemi_system_print(int32_t family, const uint8_t *address, int32_t at, uint8_t *out, int32_t size) {
    return inet_ntop(family, address + at, (char *)out, (address_size)size) ? (int32_t)strlen((char *)out) : 0;
}

void *nemi_system_look_up(const char *host, const char *service, bool configured) {
    start();
    struct addrinfo hints = {0}, *list = NULL;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_flags = configured ? AI_ADDRCONFIG : 0;
    return getaddrinfo(host, service, &hints, &list) == 0 ? list : NULL;
}

int32_t nemi_system_found(void *list, int32_t i, uint8_t *address) {
    const struct addrinfo *one = list;
    while (one && i-- > 0) one = one->ai_next;
    if (!one || one->ai_addrlen > ADDRESS) return 0;
    memset(address, 0, ADDRESS);
    memcpy(address, one->ai_addr, one->ai_addrlen);
    return (int32_t)one->ai_addrlen;
}

void nemi_system_forget(void *list) { freeaddrinfo(list); }

static int32_t subnet(uint8_t *rows, int32_t count, int32_t most, const struct sockaddr_in *address, const struct sockaddr_in *mask) {
    if (count >= most) return count;
    memcpy(rows + count * 8, &address->sin_addr, 4);
    memcpy(rows + count * 8 + 4, &mask->sin_addr, 4);
    return count + 1;
}

int32_t nemi_system_subnets(int64_t s, uint8_t *rows, int32_t most) {
    int32_t count = 0;
    const int wanted = IFF_UP | IFF_BROADCAST;
#ifdef _WIN32
    static const DWORD kList = SIO_GET_INTERFACE_LIST;
    INTERFACE_INFO *list = malloc((size_t)most * sizeof *list);
    DWORD bytes = 0;
    if (list && WSAIoctl(HANDLE_OF(s), kList, NULL, 0, list, (DWORD)((size_t)most * sizeof *list), &bytes, NULL, NULL) == 0)
        for (size_t i = 0; i < bytes / sizeof *list; ++i)
            if (((int)list[i].iiFlags & wanted) == wanted) count = subnet(rows, count, most, &list[i].iiAddress.AddressIn, &list[i].iiNetmask.AddressIn);
    free(list);
#elif defined(NEMI_HAS_INTERFACES)
    (void)s;
    struct ifaddrs *list = NULL;
    if (getifaddrs(&list) != 0) return 0;
    for (const struct ifaddrs *i = list; i; i = i->ifa_next)
        if (i->ifa_addr && i->ifa_netmask && i->ifa_addr->sa_family == AF_INET && ((int)i->ifa_flags & wanted) == wanted)
            count = subnet(rows, count, most, (const struct sockaddr_in *)i->ifa_addr, (const struct sockaddr_in *)i->ifa_netmask);
    freeifaddrs(list);
#else
    (void)s, (void)rows, (void)most, (void)wanted, (void)subnet;
#endif
    return count;
}

// Bytes that nobody can guess, for keys. Without them the program must not go on.
void nemi_system_random(uint8_t *to, int64_t size) {
#ifdef _WIN32
    if (!SystemFunction036(to, (ULONG)size)) abort();
#elif defined(__APPLE__)
    arc4random_buf(to, (size_t)size);
#else
    FILE *file = fopen("/dev/urandom", "rb");
    if (!file || fread(to, 1, (size_t)size, file) != (size_t)size) abort();
    fclose(file);
#endif
}
#endif
