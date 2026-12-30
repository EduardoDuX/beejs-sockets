/*
 * listen_udp.c
 * ------------
 * Minimal UDP server example: looks up the wildcard address for port 3490
 * with getaddrinfo() (AI_PASSIVE), creates a socket, binds it, receives a
 * datagram from a client with recvfrom(), and sends the client
 * "Beej was here!" back with sendto().
 *
 * Build:  cc -o listen_udp listen_udp.c
 * Run:    ./listen_udp
 */
#include "netdb.h"
#include <unistd.h>
#include "sys/socket.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  int status;
  int sockfd;
  struct addrinfo hints;
  struct addrinfo *servinfo;
  struct sockaddr_storage their_addr;
  socklen_t addr_size;

  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_DGRAM;
  hints.ai_flags = AI_PASSIVE;

  if ((status = getaddrinfo(NULL, "3490", &hints, &servinfo)) != 0) {
    fprintf(stderr, "gai error: %s\n", gai_strerror(status));
    exit(1);
  }

  if ((sockfd = socket(servinfo->ai_family, servinfo->ai_socktype,
                       servinfo->ai_protocol)) == -1) {
    fprintf(stderr, "socket error: %s\n", strerror(errno));
    exit(1);
  }

  // Here we actually must choose a port to listen on
  if ((status = bind(sockfd, servinfo->ai_addr, servinfo->ai_addrlen)) != 0) {
    fprintf(stderr, "bind error: %s\n", strerror(errno));
    exit(1);
  }

  char client_msg[100];
  addr_size = sizeof their_addr;
  if (recvfrom(sockfd, client_msg, sizeof client_msg, 0,
               (struct sockaddr *)&their_addr, &addr_size) == -1) {
    fprintf(stderr, "recvfrom error: %s\n", strerror(errno));
    exit(1);
  }

  char *msg = "Beej was here!";
  int len, bytes_sent;

  len = strlen(msg);

  // Note that sendto does not necessarily send all the bytes
  // you told it to send, you really should test if bytes_sent
  // equals len and send the rest of the message again if
  // they don't match!
  if ((bytes_sent = sendto(sockfd, msg, len, 0,
                           (struct sockaddr *)&their_addr, addr_size)) == -1) {
    fprintf(stderr, "sendto error: %s\n", strerror(errno));
    exit(1);
  }

  printf("sent message: %s\n", msg);
  close(sockfd);

  freeaddrinfo(servinfo);
  return 0;
}
