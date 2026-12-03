#include "../include/Server.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

static void setnonblock(int fd) {
    int flags = fcntl(fd, F_GETFL);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}
int serverInit(Server* s, int port) {
    memset(s, 0, sizeof(Server));
    s->sfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(s->sfd < 0) 
        return s->sfd;
    setnonblock(s->sfd);
    int opt = 1, bufSize = 2 * 1024 * 1024;
    setsockopt(s->sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    setsockopt(s->sfd, SOL_SOCKET, SO_SNDBUF, &bufSize, sizeof(bufSize));
    setsockopt(s->sfd, SOL_SOCKET, SO_RCVBUF, &bufSize, sizeof(bufSize));
    s->saddr.sin_family = AF_INET;
    s->saddr.sin_addr.s_addr = INADDR_ANY;
    s->saddr.sin_port = htons(port);
    s->port = port;
    return bind(s->sfd, (struct sockaddr*)& s->saddr, sizeof(s->saddr));
}
ssize_t serverRecv(Server* s, void* buffor, int maxLen) {
    socklen_t caddrSize = sizeof(s->caddr);
    return recvfrom(s->sfd, buffor, maxLen, 0, (struct sockaddr* )& s->caddr, &caddrSize);
}
ssize_t serverSend(Server* s, const char* data, size_t dataSize) {
    if(s->caddr.sin_port == 0)
      return -1;
    return sendto(s->sfd, data, dataSize, 0, (struct sockaddr*)& s->caddr, sizeof(s->caddr));
}
void serverClose(Server* s) {
    close(s->sfd);
}
