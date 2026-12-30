/*
 * connect_udp.c
 * ------------
 * Minimal UDP client example: resolves localhost on port 3490 with
 * getaddrinfo(), creates a socket, sends a datagram to the server with
 * sendto(), and receives up to 100 bytes from the server with recvfrom().
 *
 * Build:  cc -o connect_udp connect_udp.c
 * Run:    ./connect_udp
 */
#include "netdb.h"
#include "sys/socket.h"
#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  int status;
  int sockfd;
  struct addrinfo hints;
  struct addrinfo *servinfo;

  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_DGRAM;

  if ((status = getaddrinfo("localhost", "3490", &hints, &servinfo)) != 0) {
    fprintf(stderr, "gai error: %s\n", gai_strerror(status));
    exit(1);
  }

  if ((sockfd = socket(servinfo->ai_family, servinfo->ai_socktype,
                       servinfo->ai_protocol)) == -1) {
    fprintf(stderr, "socket error: %s\n", strerror(errno));
    exit(1);
  }

  // We dont need to call bind(), for the kernel will automagically use an open
  // port if ((status = bind(sockfd, servinfo->ai_addr, servinfo->ai_addrlen))
  // != 0) {
  //   fprintf(stderr, "bind error: %s\n", strerror(status));
  // }

  char *request = "Hello!";
  int len, bytes_sent;

  len = strlen(request);
  if ((bytes_sent = sendto(sockfd, request, len, 0, servinfo->ai_addr,
                           servinfo->ai_addrlen)) == -1) {
    fprintf(stderr, "sendto error: %s\n", strerror(errno));
    exit(1);
  }

  char *buffer = (char *)malloc(100 * sizeof(char));
  if (buffer == NULL) {
    fprintf(stderr, "malloc error\n");
    exit(1);
  }

  if (recvfrom(sockfd, buffer, 100, 0, NULL, NULL) == -1) {
    fprintf(stderr, "recvfrom error: %s\n", strerror(errno));
    exit(1);
  }

  printf("received message: %s\n", buffer);

  free(buffer);
  close(sockfd);
  freeaddrinfo(servinfo);
  return 0;
}
