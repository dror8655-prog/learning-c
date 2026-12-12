#include <stdio.h>
unsigned int pattercheck (unsigned int pattern,unsigned int num)
{
    int JOKER;
    int i=0;
while( i<32)
{

 if(pattern&num==pattern)
{
 JOKER=1;
 break;
}
 else
 JOKER=0;
 num>>=1;
 i++;

}
return JOKER;
}

void main ()
{

unsigned int pattern =3;

unsigned int num = 74;
int result=pattercheck(pattern,num);
if (result==1)
printf("there is a pattern");
else
printf("there is NO  pattern");


}