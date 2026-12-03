#ifndef SERVER_H
#define SERVER_H
#include <netinet/in.h>
typedef struct {
  int sfd, cfd, port;
  struct sockaddr_in saddr, caddr;
} Server;

void serverInit(Server *s, int port);
void serverRead(Server *s);
void serverWrite(Server *s);
#endif
