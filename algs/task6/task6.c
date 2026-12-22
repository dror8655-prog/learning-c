/* Task 1: practice with stacks and queues.
 * Build (from algs/):  gcc -Wall -o task1/task1 task1/task1.c stack.c queue.c -I.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "stack.h"
#include "queue.h"

typedef struct MaxQueue{

   Queue* queue;
   Queue* helper;


}MaxQueue;  

MaxQueue* CreateQueueMax(){

    MaxQueue* queue_max =(MaxQueue*)malloc(sizeof(MaxQueue));
    queue_max->queue=CreateQueue();
    queue_max->helper=CreateQueue();
    return queue_max;
}

void EnqueuetoMax(MaxQueue * mq, int value) {
    
    if(QueueIsEmpty(mq->helper)){
         Enqueue(value,mq->helper);
    }else{
        if(value>Front(mq->helper)){
            Enqueue(value,mq->helper);
        }else{
            Enqueue(Front(mq->helper),mq->helper);
        }
    }
    Enqueue(value,mq->queue);
   

}

void DequeuetoMax(MaxQueue* queue_max){
    Dequeue(queue_max->queue);
    Dequeue(queue_max->helper);
}

int Max(MaxQueue* queue_max){
    int check =Front(queue_max->helper);
    return check;
    }



int DequeueMax(MaxQueue* queue_max){
    int max=Front(queue_max->helper);
    Dequeue(queue_max->helper);

    Queue* temp=CreateQueue();
    while(true){
        int value=Dequeue(queue_max->queue);
        if(value=max){
            break;
        }else{
            Enqueue(value,temp);
        }

    }
    while(!QueueIsEmpty(temp)){
        Enqueue(Dequeue(temp),queue_max->queue);
    }
    
    return max;
}


bool MaxQueueEmpty(MaxQueue* queue_max){
    return QueueIsEmpty(queue_max->queue);
}


int main(void) {
    srand(time(NULL));
    MaxQueue* queue_max=CreateQueueMax();
    
    // fill
    for(int i=0;i<10;i++){
        int x=rand()%(100+1);
        EnqueuetoMax(queue_max, x);
        printf("%d ",x);
    }

    printf("\n");
    

    while(!MaxQueueEmpty(queue_max)){
    int max=Max(queue_max);
    int dequeue_max=DequeueMax(queue_max);
    printf("this is max value: %d\n",max);
    printf("this is dequeue_max value: %d\n",dequeue_max);
    }
    return 0;
}
