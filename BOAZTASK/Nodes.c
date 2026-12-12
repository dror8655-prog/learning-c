#include <stdio.h>
#include <stdlib.h>



typedef struct Node {

    int value;
    struct Node * next;

} Node;

Node * CreatNode(int value){
    Node * node;
    node = (Node * )malloc(sizeof(Node));
    node->value=value;
    node->next=NULL;

    return node;
}


Node * AddNode(Node * list, Node * node){
    Node * current=list;

    if(current==NULL){
        list=node;
    }else{

    while (current->next != NULL){
        current=current->next;
    }
    current->next= node;
}
    return list;

}

Node * ReadList(){

    Node * list = NULL;

    while (1){  
        
        printf("Please Enter Value -1 to finish ");
        int i;
        scanf("%d",&i);
         if(i==-1){
            break;
        }else{
            Node * node=CreatNode(i);
            list=AddNode(list,node);
            
            
        }
    }
    return list;
}  
Node * CopyList (Node * list){
    Node * new_list = NULL;
     
     while(list != NULL){
     
    Node *node=CreatNode(list->value);
    new_list=AddNode(new_list,node);
    list=list->next;
      
    }
    return new_list; 
}

void PrintList(const char* message , Node * list){

    printf("%s\n",message);
    printf("This is List Values: ");
    while (list!=NULL){

        printf("%d\t",list->value);
        list=list->next;

    }
    printf("\n");
}
int ListSize(Node * list){

    if(list==NULL)
    return 0;
    else{
        return 1+ListSize(list->next);
    }
}



Node * ReverseList(Node * list){
Node * prev = NULL;
while(list!=NULL){
    if(prev==NULL){
    prev=list;    
    list=list->next;
    prev->next=NULL;
    }else{
        Node * next=list->next;
        list->next=prev;
        prev=list;
        list=next;
    }
    
     

} 

return prev;  
}

int CompareList(Node * list1,Node * list2){


while(1){

    if(list1==NULL && list2==NULL){
        return 1;
    }

    // onlyt one of them null at most
    if (list1==NULL || list2==NULL)
    {
        return 0;
    }
    if (list1->value!=list2->value){
        return 0;
    }
    list1=list1->next;
    list2=list2->next;
    
}

}
    

void main(){


Node * list=NULL;
Node * list_reverse=NULL;
Node * list_copy= NULL;

list = ReadList();
PrintList("This is The First List",list);


list_copy=CopyList(list);
PrintList("This is The Copy List",list_copy);



int size =ListSize(list_copy);


list_reverse= ReverseList(list_copy);
PrintList("This is The Reverse List",list_reverse);
int checker= CompareList(list,list_reverse);

printf("List Size is: %d\n", size);
printf("Is Palindrome %d", checker);
    
}

