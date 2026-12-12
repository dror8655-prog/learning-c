/*  Unsigned By Dror hai Yeheskel ID:211898093*/

#include <stdio.h>
#include <stdlib.h>

void main()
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
   if(array[i]!= array[i+1])
   count++;
  }
  int *new_array =(int*) malloc(count * sizeof(int));
  int index = 0;
  for (int i = 0; i<n ; i++)
  {
   if(array[i]!= array[i+1])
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
  
       free(new_array);
}