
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



Node * CreatRemoveList(void){
    Node * remove_list = NULL;
    int value=0;

    while (value != -1) {
        
        printf("Enter Value to remove, Enter -1 to finish\n");
        if(scanf("%d", &value)==1){;
        if(value==-1)break;
        Node *node = CreateNode(value);
        remove_list = AddNode(remove_list , node);
    }
    else{
        printf("Invalid Input! Please Enter a Number\n");
        break;
    }
    }
        return remove_list;
}

Node * RemoveAll(Node * list , int remove_value){
    int value= remove_value;
    Node *remove_all_list = NULL;
    Node * node=NULL;
    
    while(list !=NULL){
        if(list->value !=remove_value){
        node=CreateNode(list->value);
        remove_all_list=AddNode(remove_all_list,node);}
       

        list=list->next;
        
    }
    
      return remove_all_list;
    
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
    Node *remove_list=CreatRemoveList();
    
        if(remove_list != NULL){
    PrintList(remove_list);
    int remove_list_length=ListLenght(remove_list);
    
    printf("size %d\n",remove_list_length-1);

        }else{
        printf("empty");
    
}
    Node *remove_all_list=NULL;
    remove_all_list=list;  
    while(remove_list != NULL)
    {
          
    remove_all_list = RemoveAll(remove_all_list,remove_list->value);
    remove_list=remove_list->next;
    }
    if(remove_all_list!=NULL)
    PrintList(remove_all_list);
    else
    printf("empty");
    FreeList(list);
    FreeList(remove_list); 
    FreeList(remove_all_list);
    
    return 0;
}







