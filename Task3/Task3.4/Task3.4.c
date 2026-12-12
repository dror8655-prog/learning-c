#include <stdio.h>
unsigned int getLength(unsigned int num4) {
    unsigned int length4 = 0;
    while (num4 > 0) {
        length4++;
        num4 >>= 1;
    }
    return length4;
}
unsigned int replicatePattern(unsigned int num4) {
    unsigned int original = num4;
    unsigned int original_len = getLength(num4);
    unsigned int result4 = num4;
    unsigned int current_len = original_len;
    
    
    while (current_len + original_len <= 32) {
        result4 = (result4 << original_len) | original;
        current_len += original_len;
    }
    return result4;
}
void main()
{
unsigned int num4 =11;
unsigned int final_result = replicatePattern(num4);

printf("original number : %u\n", num4);
printf("new num: %u\n", final_result);





}