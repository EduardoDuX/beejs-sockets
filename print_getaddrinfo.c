
/*
 * print_func_getaddrinfo.c
 * ------------------------
 * Companion to func_getaddrinfo.c that *prints* the addresses returned by
 * getaddrinfo().
 *
 * Given a hostname on the command line, it resolves it (AF_UNSPEC, so both
 * IPv4 and IPv6 are returned) and walks the resulting addrinfo linked list,
 * converting each binary address to text with inet_ntop() and labeling it
 * "IPv4" or "IPv6".
 *
 * Build:  cc -o showip print_func_getaddrinfo.c
 * Run:    ./showip example.com
 */
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
  struct addrinfo hints, *res, *p;
  int status;
  char ipstr[INET6_ADDRSTRLEN];

  if (argc != 2) {
    fprintf(stderr, "usage: showip hostname\n");
    return 1;
  }

  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;

  if ((status = getaddrinfo(argv[1], NULL, &hints, &res)) != 0) {
    fprintf(stderr, "getaadrinfo: %s\n", gai_strerror(status));
  }

  printf("IP addresses for %s: \n\n", argv[1]);

  for (p = res; p != NULL; p = p->ai_next) {
    void *addr;
    char *ipver;
    struct sockaddr_in *ipv4;
    struct sockaddr_in6 *ipv6;

    if (p->ai_family == AF_INET) {
      ipv4 = (struct sockaddr_in *)p->ai_addr;
      addr = &(ipv4->sin_addr);
      ipver = "IPv4";
    } else {
      ipv6 = (struct sockaddr_in6 *)p->ai_addr;
      addr = &(ipv6->sin6_addr);
      ipver = "IPv6";
    }

    inet_ntop(p->ai_family, addr, ipstr, sizeof ipstr);
    printf("  %s: %s\n", ipver, ipstr);
  }
  freeaddrinfo(res);

  return 0;
}
