#include <stdio.h>

unsigned int getLength(unsigned int num5) {
unsigned int len5 = 0;
while (num5 > 0) {
     len5++;
    num5 >>= 1;
    }
    return len5;
}

unsigned int insertPattern(unsigned int num5, unsigned int place, unsigned int pattern5) {
    unsigned int pat_len = getLength(pattern5);
    unsigned int mask = ~(((1 << pat_len) - 1) << place);
    unsigned int cleared_num = num5 & mask;
    unsigned int moved_pat = pattern5 << place;
    unsigned int result = cleared_num | moved_pat;

    return result;
}

void main() {
unsigned int num5= 251658250;  
unsigned int place = 13;       
unsigned int pattern5 = 27;     
unsigned int final_result = insertPattern(num5, place, pattern5);
    printf("Result: %u\n", final_result);
}