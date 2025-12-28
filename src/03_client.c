#include <asm-generic/socket.h>
#include <errno.h>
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

static void die(const char* msg) {
  fprintf(stderr,"%s", msg);
};

static void msg(const char* msg) {
  int err = errno;
  fprintf(stderr, "[%d] %s", err, msg);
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
  int fd = socket(AF_INET, SOCK_STREAM, 0);

  struct sockaddr_in addr = {};
  addr.sin_family = AF_INET;
  addr.sin_port = ntohs(1234);
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  int rv = connect(fd, (const struct sockaddr *)&addr, sizeof(addr));
  if (rv) {
    die("connect()");
  }

  char msg[] = "hello";
  write(fd, msg, strlen(msg));

  char rbuf[64] = {};
  ssize_t n = read(fd, rbuf, sizeof(rbuf) -1);

  if(n<0) {
    die("read");
  }
  printf("server says: %s\n", rbuf);
  close(fd);

  return 0;
} 
