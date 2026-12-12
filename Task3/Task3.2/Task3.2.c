#include <stdio.h>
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
void main()
{

unsigned num = 663;

int result = lenghcheck(num);

printf( "the num lenght is: %d", result );




}