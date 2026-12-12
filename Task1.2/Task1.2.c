/*  Unsigned By Dror hai Yeheskel ID:211898093*/

#include <stdio.h>

void main()
{
    int num;
    int prime = 1; 

    printf("please enter your number: ");
    scanf("%d", &num);

    if (num <= 1)
    {
        prime = 0;
    }
    else
    {
        
        for (int i = 2; i * i <= num; i++)
        {
            if (num % i == 0)
            {
                prime = 0;
                break;        
            }
        }
    }

    
    if (prime == 1)
    {
        printf("your number is Prime number\n");
    }
    else
    {
        printf("your number is NOT Prime number\n");
    }


    printf("This is all prime number between 0 to 100 \n");
for (int x = 2 ; x<100;x++)
{
    int prime = 1;
  for (int i = 2; i * i <= num; i++)
  {
    if (num % i == 0)
            {
                prime = 0;
                break;        
            }
  }
  if (prime ==1)
  printf("%d\n",x);
}

}