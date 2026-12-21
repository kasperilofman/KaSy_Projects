
// test for getsyscount(num, reset)
// diff = 10, reset reutrns old count, count after reset = 0,
// open and write counts above 0, invalid number = -1

#include "types.h"
#include "stat.h"
#include "user.h"
#include "syscall.h"

int
main(int argc, char *argv[])
{
  int fd, i, before, after;
  char buf[10];

  fd = open("README", 0);
  if(fd < 0){
    printf(1, "cannot open README\n");
    exit();
  }

  before = getsyscount(SYS_read, 0);

  
  for(i = 0; i < 10; i++)
    read(fd, buf, sizeof(buf));
  after = getsyscount(SYS_read, 0);

  // 10 reads, counting them with SYS_read
  printf(1, "read: before=%d after=%d diff=%d\n", before, after, after - before);

  // reset the read counter (returns the old value), then check it is 0
  printf(1, "reset returned %d\n", getsyscount(SYS_read, 1));
  printf(1, "read after reset: %d\n", getsyscount(SYS_read, 0));

  // counts for other syscalls
  printf(1, "open count: %d\n", getsyscount(SYS_open, 0));
  printf(1, "write count: %d\n", getsyscount(SYS_write, 0));

    // out-of-range, return -1
  printf(1, "invalid number: %d\n", getsyscount(999, 0));

  close(fd);
  exit();
}