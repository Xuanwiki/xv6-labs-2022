#include "kernel/param.h"
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    int i;
    char *nargv[MAXARG];

    if(argc < 3 || (argv[1][0] < '0' || argv[1][0] > '9')){
        fprintf(2, "Usage: %s mask command\n", argv[0]);
        exit(1);
    }

    if (atoi(argv[1]) < 0) {
        fprintf(2, "trace: mask must be non-negative\n");
        exit(1);
    }

    int mask = atoi(argv[1]);
    trace(mask);
    
    for(i = 2; i < argc && i < MAXARG; i++){
        nargv[i-2] = argv[i];
    }
    nargv[argc-2] = 0;
    
    exec(nargv[0], nargv);
    exit(0);
}