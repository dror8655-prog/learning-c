#include <stdio.h>
#include <stdlib.h>



typedef struct Node {

    int value;
    struct Node * next;
    struct Node * prev;

} Node;

Node * CreatNode(int value){
    Node * node;
    node = (Node * )malloc(sizeof(Node));
    node->value=value;
    node->next=NULL;
    node->prev = NULL;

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
    node->prev=current;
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
        Node *node = CreatNode(value);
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
        node=CreatNode(list->value);
        remove_all_list=AddNode(remove_all_list,node);}
       

        list=list->next;
        
    }
    
      return remove_all_list;
    
        }
    void PrintList_1(Node *list) {
    Node * list_P=list;
    printf("This is the list : ");
    while(list_P!=NULL){
        printf("%d ",list_P->value);
        list_P=list_P->next;
        
    }
    printf("\n");
    
}

Node * MakeZeros(Node * list){

    Node * thelist=list;

    while(list!=NULL){

        if(list->value%3==0){
            Node * new_zero =CreatNode(0);
            new_zero->next=list;
            Node * saved_prev =list->prev;
            Node * saved_next= list->next;
            list->prev=new_zero;
            if(saved_prev==NULL){
                new_zero->prev=NULL;
                thelist=new_zero;
            }else{
                new_zero->prev=saved_prev;
                saved_prev->next=new_zero;
            }
            list=saved_next;
        }else{
            list=list->next;
                
            }
       
        

    }

    printf("this is list after zeros\n");
    return thelist;
}

void main(){


Node * list_1=NULL;
Node * list_reverse=NULL;
Node * list_copy= NULL;

list_1 = ReadList();
PrintList("This is The First List",list_1);


list_copy=CopyList(list_1);
PrintList("This is The Copy List",list_copy);



int size =ListSize(list_copy);


list_reverse= ReverseList(list_copy);
PrintList("This is The Reverse List",list_reverse);
int checker= CompareList(list_1,list_reverse);

printf("List Size is: %d\n", size);
printf("Is Palindrome %d\n", checker);
    Node *list = ReadList();
    if(list != NULL){
    PrintList_1(list);
    int list_length=ListLenght(list);
    
    printf("size %d\n",list_length-1);

        }else{
        printf("empty");
    
}
    Node *remove_list=CreatRemoveList();
    
        if(remove_list != NULL){
    PrintList_1(remove_list);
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
    PrintList_1(remove_all_list);
    else
    printf("empty");

    remove_all_list=MakeZeros(remove_all_list);
    PrintList_1(remove_all_list);
    FreeList(list);
    FreeList(remove_list); 
    FreeList(remove_all_list);
    
}

