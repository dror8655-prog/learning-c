#include <stdio.h>
unsigned int Bitscheck (unsigned int num2)
{
int count=0;

int i;
for(i=0 ; i<32 ; i++)
{
    if(1&num2)
    count++;
    num2>>=1;
}
return count;

}
int lenghcheck (unsigned int num)
{
    int lenght=0;
while (num>0)
{
lenght ++;
num >>=1;
}
return lenght;


}
unsigned int pattercheck (unsigned int pattern3,unsigned int num3)
{
    int JOKER;
    int i=0;
while( i<32)
{

 if(pattern3&num3==pattern3)
{
 JOKER=1;
 break;
}
 else
 JOKER=0;
 num3>>=1;
 i++;

}
return JOKER;
}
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
unsigned int getLength5(unsigned int num5) {
unsigned int len5 = 0;
while (num5 > 0) {
     len5++;
    num5 >>= 1;
    }
    return len5;
}

unsigned int insertPattern(unsigned int num5, unsigned int place, unsigned int pattern5) {
    unsigned int pat_len = getLength5(pattern5);
    unsigned int mask = ~(((1 << pat_len) - 1) << place);
    unsigned int cleared_num = num5 & mask;
    unsigned int moved_pat = pattern5 << place;
    unsigned int result = cleared_num | moved_pat;

    return result;
}
void main ()
{
unsigned int num =1;
int result = Bitscheck(num);

printf("the num of bits is %d\n",result);

unsigned int num2 = 663;

int result2 = lenghcheck(num2);

printf( "the num lenght is: %d\n", result2 );

unsigned int pattern3 =3;

unsigned int num3 = 74;
int result3=pattercheck(pattern3,num3);
if (result3==1)
printf("there is a pattern\n");
else
printf("there is NO  pattern\n");

unsigned int num4 =11;
unsigned int final_result = replicatePattern(num4);

printf("original number : %u\n", num4);
printf("new num: %u\n", final_result);
unsigned int num5= 251658250;  
unsigned int place = 13;       
unsigned int pattern5 = 27;     
unsigned int final_result5 = insertPattern(num5, place, pattern5);
    printf("Result: %u\n", final_result5);



}