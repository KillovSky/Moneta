/* Camada de sistema da Moneta: sockets, ambiente, arquivos e console.
 * É o único arquivo do projeto que muda de comportamento entre sistemas. */
#ifndef _WIN32
#define _DEFAULT_SOURCE
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#else
#include <netdb.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#define SOCKET int
#define INVALID_SOCKET (-1)
#define closesocket close
#define _popen popen
#define _pclose pclose
#endif

void system_init(void)
{
#ifdef _WIN32
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        exit(1);
    SetConsoleOutputCP(CP_UTF8);
#else
    /* Uma conexão fechada pelo servidor deve virar erro de envio, não encerrar o processo. */
    signal(SIGPIPE, SIG_IGN);
#endif
}

/* O DISPLAY do COBOL fica em buffer quando a saída é redirecionada. */
void system_flush(void)
{
    fflush(stdout);
}

/* Copia a variável para buffer e devolve o tamanho, ou 0 se ausente ou grande demais. */
int system_environment(const char *name, char *buffer, int capacity)
{
    const char *value = getenv(name);
    size_t length = value == NULL ? 0 : strlen(value);

    if (length == 0 || length > (size_t)capacity)
        return 0;
    memcpy(buffer, value, length);
    return (int)length;
}

static int read_stream(FILE *stream, char *buffer, int capacity)
{
    size_t length = fread(buffer, 1, (size_t)capacity, stream);

    return ferror(stream) || length == (size_t)capacity ? -1 : (int)length;
}

int system_read(const char *path, char *buffer, int capacity)
{
    FILE *file = fopen(path, "rb");
    int length;

    if (file == NULL)
        return -1;
    length = read_stream(file, buffer, capacity);
    fclose(file);
    return length;
}

int system_capture(const char *command, char *buffer, int capacity)
{
    FILE *pipe = _popen(command, "r");
    int length;

    if (pipe == NULL)
        return -1;
    length = read_stream(pipe, buffer, capacity);
    return _pclose(pipe) == 0 ? length : -1;
}

/* Tenta cada endereço do nome, IPv4 ou IPv6. Devolve o descritor ou -1. */
int net_connect(const char *host, const char *port)
{
    struct addrinfo hints, *list, *entry;
    SOCKET handle = INVALID_SOCKET;
#ifdef _WIN32
    DWORD timeout = 60000;
#else
    struct timeval timeout = {60, 0};
#endif

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port, &hints, &list) != 0)
        return -1;

    for (entry = list; entry != NULL; entry = entry->ai_next) {
        handle = socket(entry->ai_family, entry->ai_socktype, entry->ai_protocol);
        if (handle == INVALID_SOCKET)
            continue;
        setsockopt(handle, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof timeout);
        setsockopt(handle, SOL_SOCKET, SO_SNDTIMEO, (const char *)&timeout, sizeof timeout);
        if (connect(handle, entry->ai_addr, (int)entry->ai_addrlen) == 0)
            break;
        closesocket(handle);
        handle = INVALID_SOCKET;
    }
    freeaddrinfo(list);
    return handle == INVALID_SOCKET ? -1 : (int)handle;
}

int net_send(int handle, const char *data, int length)
{
    int sent = 0;

    while (sent < length) {
        int written = (int)send((SOCKET)handle, data + sent, length - sent, 0);
        if (written <= 0)
            return 0;
        sent += written;
    }
    return 1;
}

/* Lê até o servidor fechar a conexão. Devolve o total, ou -1 em erro ou excesso. */
int net_receive(int handle, char *buffer, int capacity)
{
    int used = 0;

    for (;;) {
        int received = (int)recv((SOCKET)handle, buffer + used, capacity - used, 0);
        if (received == 0)
            return used;
        if (received < 0)
            return -1;
        used += received;
        if (used == capacity)
            return -1;
    }
}

void net_close(int handle)
{
    closesocket((SOCKET)handle);
}
