#include "../include/Server.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

void serverInit(Server* s, int port) {
    s->sfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(s->sfd < 0) {
        perror("socket init error");
        exit(s->sfd);
    }
    int opt = 1;
    setsockopt(s->sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    s->saddr.sin_family = AF_INET;
    s->saddr.sin_addr.s_addr = INADDR_ANY;
    s->saddr.sin_port = htons(s->port);
    int status = bind(s->sfd, (struct sockaddr*)& s->saddr, sizeof(s->saddr));
    if(status < 0) {
        perror("bind socket error");
        exit(status);
    } 
}
void serverRead(Server* s) {

}
void serverWrite(Server* s) {

}
