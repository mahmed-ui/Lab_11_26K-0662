#include <stdio.h>
#include <ctype.h>

struct Address   { char street[40]; char city[30]; char postalCode[10]; };
struct TimeStamp { int hour; int minute; int second; };
struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void readOrder(struct PizzaOrder *o){
    printf("Order ID: ");          scanf("%d", &o->orderID);
    printf("Customer name: ");     scanf(" %[^\n]", o->customerName);
    printf("Street: ");            scanf(" %[^\n]", o->address.street);
    printf("City: ");              scanf(" %[^\n]", o->address.city);
    printf("Postal code: ");       scanf(" %s", o->address.postalCode);
    printf("Order time (h m s): "); scanf("%d %d %d", &o->orderTime.hour,&o->orderTime.minute, &o->orderTime.second);
    printf("Pizza size (S/M/L): "); scanf(" %c", &o->pizzaSize);
    printf("Price: ");             scanf("%f", &o->price);
}

int main(){
    struct PizzaOrder o1,o2;
    printf("-----Order #1-----\n"); readOrder(&o1);
    printf("-----Order #2-----\n"); readOrder(&o2);

    int i=0;
    char *c1=o1.address.city, *c2=o2.address.city;
    for(i=0;c1[i]!='\0' && c2[i]!='\0';i++){
        if(tolower(c1[i]) != tolower(c2[i])){
            break;
        }
    }
    char x=tolower(c1[i]), y=tolower(c2[i]);
    if(x<y){
        printf("\n%s comes first alphabetically.\n",c1);
    }else if(y<x){
        printf("\n%s comes first alphabetically. \n",c2);
    }else{
        printf("\nBoth cities are the same.\n");
    }

    struct PizzaOrder *orders[2]={&o1,&o2};
    for(int k=0;k<2;k++){
        int j=0, valid=1;
        while(orders[k]->address.postalCode[j]!='\0'){
            if(!isdigit((unsigned char)orders[k]->address.postalCode[j])){
                valid=0;
                break;
            }
            j++;
        }
        if(!valid) {
            printf("Order %d postal code: Invalid\n",k+1);
        }
    }
}