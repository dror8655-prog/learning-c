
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

int * CreatArray(int list_length, Node * list){
    int x=list_length-1;
    int *values = (int *)malloc(x * sizeof(int));
    if (values==NULL){
        printf("malloc error");
    }

    else{

    
    for(int i =0;i<x;i++){
        values[i]=list->value;
        list=list->next;

    }
}


    return values;
}

Node * CreatNewList(int list_lenght,int * Array){

    Node * new_list =NULL;
    int length =0;
    for(int i=0;i<list_lenght-1;i++){
           Node *node = CreateNode(Array[i]);
        new_list = AddNode(new_list, node);

    }

    return new_list;

}


int main(void) {
    Node *list = ReadList();
    Node * new_list;
    if(list != NULL){
    PrintList(list);
    int list_length=ListLenght(list);
    int * values= CreatArray(list_length,list);
    printf("This is the list Array:  ");
    for(int i=0; i<list_length-1;i++){
        printf("%d  ",values[i]);
        
    }
    printf("size %d",list_length-1);
    new_list = CreatNewList(list_length,values);
    printf("\nThis is the new list:  ");
    if(list_length!=0){
    for(int i=0; i<list_length-1;i++){
        printf("%d  ",new_list->value);
        new_list=new_list->next;
        
    }
    }else{
        printf("\n empty");
    } 


    }else{
        printf("empty");
    
}
    FreeList(list);
    FreeList(new_list);
return 0;
}

