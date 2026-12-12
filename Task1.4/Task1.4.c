/*  Unsigned By Dror hai Yeheskel ID:211898093*/


#include <stdio.h>
#include <stdlib.h>

void main()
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
  int *new_array_odd =(int*) malloc(count * sizeof(int));
  int index_odd = 0;
  for (int i = 0; i<n ; i++)
  {
   if(A[i]%2==0)
   {
    new_array[index]=A[i];
    index++;
   }
   else{
   new_array_odd[index_odd]=A[i];
   index_odd++;}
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
  
       free(new_array_odd);
}