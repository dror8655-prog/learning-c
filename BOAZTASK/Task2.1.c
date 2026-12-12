#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

Node *CreateNode(int value) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }

    node->value = value;
    node->next = NULL;
    return node;
}

Node *AddNode(Node *list, Node *node) {
    if (node == NULL) {
        return list;
    }
    if (list == NULL) {
        return node;
    }

    Node *last = list;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = node;
    return list;
}

Node *ReadList(void) {
    Node *list = NULL;
    int value=0;

    while (value != -1) {
        
        printf("Enter Value, Enter -1 to finish\n");
        if(scanf("%d", &value)==1){;
        if(value==-1)break;
        Node *node = CreateNode(value);
        list = AddNode(list, node);
    }
    else{
        printf("Invalid Input! Please Enter a Number\n");
        break;
    }
    }
        return list;
    }
    



void PrintList(Node *list) {
    Node * list_P=list;
    printf("This is the list : ");
    while(list_P!=NULL){
        printf("%d ",list_P->value);
        list_P=list_P->next;
        
    }
    printf("\n");
    
}

void FreeList(Node *list) {
    while (list != NULL) {
        Node *next = list->next;
        free(list);
        list = next;
    }
}

int ListLenght(Node * list){
    Node * lenght;
    lenght=list;
    int i=1;
    while(lenght!=NULL){
        lenght=lenght->next;
        i++;
    }
    printf("\n list lenght is %d\n",i-1);

    return i;
}

void LoopMaker(Node *list,int list_length){
    Node *loop =list;
    int i=0;
    int x=0;
    int y=0;

    if (list == NULL) {
        return;
    }

    

    printf("please enter the index number you want the loop start from\n");
    if (scanf("%d", &i) == 1){

        if (i < 0 ) {
            return; // no loop is createrd
        }
                
                
        // find the node in positon K, if i == 0 first node
        while(x<i){
            loop=loop->next;
            x++;

        }

        
        // find the last node 
        while(list->next != NULL){
            list=list->next;
        }
            
        list->next=loop;
    }
}

int LoopLenght(Node * list , Node * node){
    int i=0;
    node=list;
    Node * head=list;
    while(list->next!=node){
        list = list->next;
        head = head->next;
        if(l)


    }
    
    return i+1;
    }




int main(void) {
    Node *list = ReadList();
    if(list != NULL){
    PrintList(list);
    int list_length=ListLenght(list);
    LoopMaker(list,list_length);
    Node * node;
    int i=LoopLenght(list,node);
    printf("\nThis is the loop lenght %d",i);


    //FreeList(list);
    }else{
        printf("empty");
    
   
    return 0;
}
}

