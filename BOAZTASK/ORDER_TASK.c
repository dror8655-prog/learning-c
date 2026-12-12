#include <stdio.h>
#include <stdlib.h>
#include <string.h>// for memset
#include <time.h>//for clock


#define N 3                /* מספר ההזמנות */
#define MAX_ITEMS 10       /* מספר פריטים מקסימלי בהזמנה */
#define DISCOUNT_FROM 200.0 /* סכום שממנו ניתנת הנחה */
#define DISCOUNT_RATE 0.10  /* הנחה של 10% */





typedef struct item {
    int    code;      /* קוד מוצר */
    int    quantity;  /* כמות */
    double price;     /* מחיר ליחידה */
} item;

typedef struct order {
    int   order_id;   /* מספר הזמנה */
    item *items;      /* מערך דינאמי של פריטים */
    int   n_items;    /* גודל המערך items */
} order;

typedef struct order_summary {
    int    order_id;  /* מספר הזמנה */
    int    units;     /* סך היחידות בהזמנה */
    double total;     /* סכום לתשלום, אחרי הנחה */
} order_summary;

typedef struct  report{
    order_summary *summaries;  /* מערך דינאמי ממוין, בגודל n */
    int     size;
    double  revenue;           /* סך כל הסכומים לתשלום */
    double  threshold;         /* הסף להזמנה גדולה */
    int    *big_ids;           /* מערך דינאמי של מספרי ההזמנות הגדולות */
    int     big_count;
} report;

static order orders[N];
static report rep;
 


void Init_Data(order * orders,report * rep){
    for(int i=0; i<N ; i++){
        orders[i].order_id=0;
        orders[i].n_items=0;
        orders[i].items=NULL;  
    }
        rep->summaries=NULL;
        rep->size=0;
        rep->revenue=0;
        rep->threshold=0;
        rep->big_ids= 0;
        rep->big_count=0;
}

item* Input_Items(int n_items){
        item* items=(item *) malloc(sizeof(item)* n_items);
        for(int i=0;i<n_items; i++){
            printf("Enter code, quantity, price:\n");
            items[i].code=rand()%10+1;
            items[i].quantity=rand()%5+1;
            items[i].price=rand() %(70-20 +1) +20;
            }

    return items;
}
void Read_Data( order * orders ,double * Threshold){
    double Big_order_Threshold =0 ;
    printf("Please Enter Big_Order_Threshold\n"); 
    Big_order_Threshold=rand()%(150-100+1)+100;

    for (int i=0 ;i<N;i++)
    {
        
        printf("Please enter order id and number of items\n");
        int min =100;
        int max =200;
        orders[i].order_id=rand() %(max-min +1) + min ;
        orders[i].n_items=rand()%10+1;
        orders[i].items= Input_Items(orders[i].n_items);
        
    }
    * Threshold = Big_order_Threshold;

}
double Order_Total(const order * _order,int * units){
    int sum=0;
    int _units=0;
    for(int i=0; i<_order->n_items ; i++){
        sum+= _order->items[i].quantity*_order->items[i].price;
        _units+= _order->items[i].quantity;
    }

*units=_units;
return sum;
}

void Order_Summary(const order *_order ,order_summary * summary){
    double total;
    total=Order_Total(_order,&summary->units);
    summary->total=total;
    summary->order_id=_order->order_id;
    
}



void Build_Report(order * orders ,double threshold ,report * rep){
int revenue =0;
order_summary * summaries =(order_summary*)malloc(sizeof(order_summary)*N);
rep->big_ids=(int *)malloc(sizeof(int)*N);
rep->big_count=0;
for (int i =0; i<N; ++i){
    Order_Summary(&orders[i],&summaries[i]);
    
    revenue+= summaries[i].total;
    if(summaries[i].total>=threshold){
        
        rep->big_ids[rep->big_count]=summaries[i].order_id;
        rep->big_count+=1;
    }

}
rep->summaries=summaries;
rep->threshold= threshold;
rep->revenue=revenue;






}

void Print_Rep(report * rep){
   printf("Orders by total\n"); 
   for(int i=0 ; i<N ; i++){
      printf("Order %d: %d Units , %lf\n", rep->summaries[i].order_id ,  rep->summaries[i].units, rep->summaries[i].total ); 
      printf("Total Revenue: %lf\n",rep->revenue);
      printf(" Big Orders (Total > %d): %d %d\n",rep->threshold,rep->big_count,rep->big_ids[i]);


   }
}

void main(){
     
    double threshold =0;
    Init_Data(orders,&rep);
    Read_Data(orders,&threshold);
    Build_Report(orders,threshold,&rep);
    Print_Rep(&rep);
    
}