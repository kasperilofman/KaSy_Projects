#include "types.h"
#include "stat.h"
#include "user.h"

// test for getreadcount(), two values should differ by 10.

int
main(int argc, char *argv[])
{
    int fd;
    int i;
    char buf[10];
    
    printf(1, "before: %d\n", getreadcount());
    
    fd = open("README", 0);
    if(fd < 0){
        printf(1, "cannot open README\n");
        exit();
    }
    // 10 read calls
    for (i = 0; i < 10; i++)
    {
        read(fd, buf, sizeof(buf));
    }
    close(fd);

    printf(1, "after: %d\n", getreadcount());

    exit();
}