#include <stdio.h>
#include <stdlib.h>
 struct Item
{
  int id ; 
  char * name;
  float cost;  /* data */
};
struct Item * make_item(const char *name)//this function sending back a pointer to the struct & gets a pointer to some char
{
  struct Item * item;
item = (struct item *)malloc(sizeof(struct Item));
if (item == NULL)
   return NULL;

memset(item, 0 , sizeof(struct Item));
item->id = -1;
item->name = NULL;
item->cost = 0.0;   

item->name = (char *)malloc(strlen(name) + 1)
if(item->name==NULL)
{
    free(item)
    return NULL;
}
strcpy(item->name,name);

return item;
}
void main()
{


make_item(struct Item);

}






