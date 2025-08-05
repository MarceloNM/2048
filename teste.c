#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
// linux #include <termios.h>
// linux #include <unistd.h>
#include <time.h>
#include <locale.h>
#include <math.h>

int cores[] = {100,37,36,35,34,33,32,31,106,105,104,103,102,101,46,45,41};
int nums[] = {0,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536};

int main(void) {

    int x;

    for (int i = 1; i < 16; i++) {

        x = log2(nums[i]);
        // printf("%d ", x);
        printf("\033[%dm%d ",cores[x],nums[x]);

    }

    printf("\033[0m ");

    return 0;
}