#ifndef SERVER_H
#define SERVER_H
#include <netinet/in.h>
typedef struct {
  int sfd, port;
  struct sockaddr_in saddr, caddr;
} Server;

int serverInit(Server *s, int port);
ssize_t serverRecv(Server *s, void* buffor, int maxLen);
ssize_t serverSend(Server *s, const char *data, size_t dataSize);
void serverClose(Server *s);
#endif
