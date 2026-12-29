#include "types.h"
#include "stat.h"
#include "user.h"

// Made for hand testing the getsyscount()
// usage: syscount number [reset]
int
main(int argc, char *argv[])
{
  if(argc < 2){
    printf(1, "usage: syscount number [reset]\n");
    exit();
  }
  int reset = argc > 2 && strcmp(argv[2], "reset") == 0;
  printf(1, "count: %d\n", getsyscount(atoi(argv[1]), reset));
  exit();
}