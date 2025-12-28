#include <asm-generic/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>

struct MyString {
  char *data;
  size_t lenghth;
  size_t capacity;
};

void die(const char* msg) {
  printf("%s", msg);
};

void msg(const char* msg) {
  printf("%s", msg);
};


void do_something(int connfd) {
  char rbuf[64] = {};

  ssize_t n = read(connfd, rbuf, sizeof(rbuf) - 1);
  if (n < 0) {
    msg("read() error");
    return;
  }

  printf("client says %s\n", rbuf);
  char wbuf[] = "world!";
  write(connfd, wbuf, strlen(wbuf));
};


int main(void) {
  // fd = socket()

  // bind(fd, address)
  // listen(fd)
  // while (true) {
  //  conn_fd = accept(fd)
  //  do_something_with(conn_fd)
  //  close()
  // }
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  int val = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));

  struct sockaddr_in addr = {};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(1234);
  addr.sin_addr.s_addr = htonl(0);
  int rv = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
  if (rv) {
    die("bind()");
  }

  rv = listen(fd, SOMAXCONN);

  while (true) {
    struct sockaddr_in client_addr = {};
    socklen_t addrlen = sizeof(client_addr);
    int connfd = accept(fd, (struct sockaddr *)&client_addr, &addrlen);

    if(connfd < 0) {
      continue; // error
    }

    do_something(connfd);
    close(connfd);
  }
}
