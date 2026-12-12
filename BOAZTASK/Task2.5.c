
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




int GetAT(Node * list ){
    Node * getlist=list;
    int index;
   int list_lenght=ListLenght(list);
    printf("please enter the index you want \n");
    if(scanf("%d",&index)==1){
        if(index<list_lenght-1 && index>1){
            for(int x=1 ;x<index;x++)
            getlist=getlist->next;

        }
        else{
        printf("index out of range");
        return -1;
        }
        


    }else{
        printf("Invalid input please enter a Number");
    }
        return getlist->value;

        FreeList(list);
        }
    
       






int main(void) {
    Node *list = ReadList();
    if(list != NULL){
    PrintList(list);
    int list_length=ListLenght(list);
    
    printf("size %d\n",list_length-1);

        }else{
        printf("empty");
    
}
    
    int x=GetAT(list);
    if(x!=-1)
    printf("\nindex value is: %d",x);
}







