/*
 * listen.c
 * --------
 * Minimal TCP server example: looks up the wildcard address for port 3490
 * with getaddrinfo() (AI_PASSIVE), creates a socket, binds and listens on it,
 * accepts a single client connection, and sends the client "Beej was here!".
 *
 * Build:  cc -o listen listen.c
 * Run:    ./listen
 */
#include "netdb.h"
#include "sys/socket.h"
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  int status;
  int sockfd, new_fd;
  struct addrinfo hints;
  struct addrinfo *servinfo;
  struct sockaddr_storage their_addr;
  socklen_t addr_size;
  int max_queue = 5;

  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;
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

  if ((status = listen(sockfd, max_queue)) == -1) {
    fprintf(stderr, "listen error: %s\n", strerror(errno));
    exit(1);
  }

  addr_size = sizeof their_addr;
  if ((new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &addr_size)) ==
      -1) {
    fprintf(stderr, "accept error: %s\n", strerror(errno));
    exit(1);
  }

  char *msg = "Beej was here!";
  int len, bytes_sent;

  len = strlen(msg);


  // Note that send does not necessarily send all the bytes
  // you told it to send, you really should test if bytes_sent
  // equals len and send the rest of the message again if 
  // they don't match!
  if ((bytes_sent = send(new_fd, msg, len, 0)) == -1) {
    fprintf(stderr, "send error: %s\n", strerror(errno));
    exit(1);
  }

  printf("sent message: %s\n", msg);

  close(sockfd);
  freeaddrinfo(servinfo);
  return 0;
}
