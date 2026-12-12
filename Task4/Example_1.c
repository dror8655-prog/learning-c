#include <stdio.h>

 void passbyvalue(int n)
 {
 n=12;
 }

  void passbyadress(int *m)
 {
 *m=12;
 }



void main()
{

int x = 3;

passbyvalue(x);


passbyadress(&x);

printf("%d",x);

}