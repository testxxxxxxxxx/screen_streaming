#include "../include/Server.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

int serverInit(Server* s, int port) {
    s->sfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    int opt = 1, bufSize = 2 * 1024 * 1024;
    setsockopt(s->sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    setsockopt(s->sfd, SOL_SOCKET, SO_SNDBUF, &bufSize, sizeof(bufSize));
    setsockopt(s->sfd, SOL_SOCKET, SO_RCVBUF, &bufSize, sizeof(bufSize));
    s->saddr.sin_family = AF_INET;
    s->saddr.sin_addr.s_addr = INADDR_ANY;
    s->saddr.sin_port = htons(s->port);
    return bind(s->sfd, (struct sockaddr*)& s->saddr, sizeof(s->saddr));
}
void serverRead(Server* s) {

}
void serverWrite(Server* s) {

}
void serverClose(Server* s) {
    close(s->sfd);
}
