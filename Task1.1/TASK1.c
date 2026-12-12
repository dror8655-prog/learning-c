/* Unsigned By Dror hai Yeheskel ID:211898093*/

#include <stdio.h>
#include <stdlib.h>

void task1();
void task2();
void task3();
void task4();

void main()
{
    task1();
    task2();
    task3();
    task4();
}

void task1()
{
    int day;
    int month;
    int year;

    printf ("please enter day");
    scanf ("%d",&day);
    printf ("please enter month");
    scanf ("%d",&month);
    printf ("please enter year");
    scanf ("%d",&year);

           if (day == 31 && month == 12)
           {
           year++ ; 
           day = 1;
           month =1 ;
           printf ("this is tomorrows date: %d/%d/%d\n",day , month , year);

           } 
           else if (day == 31 && month< 12)
           {
           day = 1;
           month = month +1 ;
           printf ("this is tomorrows date: %d/%d/%d\n",day , month , year);
           }
           else
           {
            day++ ;
           printf ("this is tomorrows date: %d/%d/%d\n",day , month , year);
           }
}

void task2()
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
    for (int x = 2 ; x <= 100; x++)
    {
        int current_prime = 1;
        for (int i = 2; i * i <= x; i++)
        {
            if (x % i == 0)
            {
                current_prime = 0;
                break;        
            }
        }
        if (current_prime == 1)
            printf("%d ", x);
    }
    printf("\n");
}

void task3()
{
    int n = 10;
    int array[10] = {50,60,60,72,81,81,81,81,93,93};
    
    printf("this is original array \n");
    for(int i=0;i<n;i++)
    {
        printf("%d ",array[i]);
    }
 
    int count = 0;
    for (int i = 0; i<n ; i++)
    {
       if(i == n - 1 || array[i] != array[i+1])
       count++;
    }
    
    int *new_array =(int*) malloc(count * sizeof(int));
    int index = 0;
    
    for (int i = 0; i<n ; i++)
    {
       if(i == n - 1 || array[i] != array[i+1])
       {
        new_array[index]=array[i];
        index++;
       }
    }
    
    printf("\nthis is new array\n");
    for(int i = 0; i < count; i++)
    {
        printf("%d ", new_array[i]);
    }
    printf("\n");
 
    free(new_array);
}

void task4()
{
    int n = 10;
    int A[10] = {6,14,17,19,44,21,81,58,93,35};
    
    printf("this is original array \n");
    for(int i=0;i<n;i++)
    {
        printf("%d ", A[i]);
    }
 
    int count = 0;
    int oddcount = 0;
    
    for (int i = 0; i<n ; i++)
    {
       if(A[i]%2==0 )
       count++;
       else
       oddcount++;
    }
    
    int *new_array =(int*) malloc(count * sizeof(int));
    int index = 0;
    int *new_array_odd =(int*) malloc(oddcount * sizeof(int));
    int index_odd = 0;
    
    for (int i = 0; i<n ; i++)
    {
       if(A[i]%2==0)
       {
        new_array[index]=A[i];
        index++;
       }
       else
       {
        new_array_odd[index_odd]=A[i];
        index_odd++;
       }
    }
    
    printf("\nthis is new array\n");
    for(int i = 0; i < count; i++)
    {
        printf("%d ", new_array[i]);
    }
    
    free(new_array);
    
    printf("\nthis is new array odd\n");
    for(int i = 0; i < oddcount; i++)
    {
        printf("%d ", new_array_odd[i]);
    }
    printf("\n");
 
    free(new_array_odd);
}