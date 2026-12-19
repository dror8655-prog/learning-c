/* Task 1: practice with stacks and queues.
 * Build (from algs/):  gcc -Wall -o task1/task1 task1/task1.c stack.c queue.c -I.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "stack.h"
#include "queue.h"

typedef struct StackMin{

    Stack* stack;
    Stack * helper;

}StackMin;  

StackMin* CreatStackMin(){

    StackMin* stack_min =(StackMin*)malloc(sizeof(StackMin));
    stack_min->stack=CreateStack();
    stack_min->helper=CreateStack();
    return stack_min;
}

void PushtoMin(StackMin * sm, int value) {
    
    if(StackIsEmpty(sm->helper)){
         Push(value,sm->helper);
    }else{
        if(value<Top(sm->helper)){
            Push(value,sm->helper);
        }else{
            Push(Top(sm->helper),sm->helper);
        }
    }
    Push(value,sm->stack);
   

}
void PoptoMin(StackMin* stack_min){
    Pop(stack_min->stack);
    Pop(stack_min->helper);
}

int Min(StackMin* stack_min){
    int check =Top(stack_min->helper);
    return check;
    }
  

int PopMin(StackMin* stack_min){
    int min=Top(stack_min->helper);
    Pop(stack_min->helper);

    Stack* temp=CreateStack();
    while(true){
        int value=Pop(stack_min->stack);
        if(value=min){
            break;
        }else{
            Push(value,temp);
        }

    }
    while(!StackIsEmpty(temp)){
        Push(Pop(temp),stack_min->stack);
    }
    
    return min;
    
}

bool MinStackEmpty(StackMin* stack_min){
    return StackIsEmpty(stack_min->stack);
}


int main(void) {
    srand(time(NULL));
    StackMin* stack_min =CreatStackMin();
    
    // fill
    for(int i=0;i<10;i++){
        int x=rand()%(100+1);
        PushtoMin(stack_min, x);
        printf("%d ",x);
    }


    

    while(!MinStackEmpty(stack_min)){
    int min=Min(stack_min);
    int pop_min=PopMin(stack_min);
    printf("this is min value: %d\n",min);
    printf("this is Popmin value: %d\n",pop_min);
    }
    return 0;
}
