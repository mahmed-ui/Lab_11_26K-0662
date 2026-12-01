#include <stdio.h>
#include <ctype.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d){
    if(d->isOn==1){
        d->isOn=0;
        d->level=0;
    }else{
        d->isOn=1;
        d->level=3;
    }
}

void setLevel(Device *d, int newLevel){
    if(newLevel<0 || newLevel>5){
        printf("Rejected. Level must be between 0-5.\n");
        return;
    }
    if(d->isOn==0){
        printf("Rejected. Device is OFF, turn it ON first.\n");
        return;
    }
    d->level=newLevel;
}

void updateHours(Device *d, float hours){
    if(d->isOn==1){
        d->hoursUsed+=hours;
    }
}

float calculatePowerUsage(Device *d, float hours){
    if(d->isOn==1){
        return (d->powerRating)*(hours)*(d->level/5.0);
    }else{
        return 0;
    }
}

void printDeviceStatus(Device *d){
    printf("%s ",d->deviceName);
    if(tolower(d->deviceType)=='l'){
        printf("[Light] :");
    }else if(tolower(d->deviceType)=='f'){
        printf("[Fan] :");
    }else{
        printf("[AC] :");
    }
    if(d->isOn==1){
        printf(" ON");
    }else{
        printf(" OFF");
    }
    printf(" (Level %d) :",d->level);
    printf(" %.0fW :",d->powerRating);
    printf(" %.1f hrs\n",d->hoursUsed);
}

void masterOff(Device *devices, int n){
    for(int i=0;i<n;i++){
        (devices+i)->isOn=0;
        (devices+i)->level=0;
    }
}

int main(){
    int n;
    printf("Enter number of devices: "); scanf("%d",&n);
    Device devices[n];

    for(int i=0;i<n;i++){
        printf("\n----DEVICE %d----\n",i+1);
        printf("Enter device name: "); scanf(" %[^\n]",devices[i].deviceName);
        printf("Enter device type (L=Light/F=Fan/C=AC): "); scanf(" %c",&devices[i].deviceType);
        printf("Enter power rating: "); scanf("%f",&devices[i].powerRating);
        printf("Enter device status (1=ON/0=OFF): "); scanf("%d",&devices[i].isOn);
        if(devices[i].isOn==1){
            printf("Enter level (0-5): "); scanf("%d",&devices[i].level);
        }else{
            devices[i].level=0;
        }
        printf("Enter hours used: "); scanf("%f",&devices[i].hoursUsed);
    }

    int onDevices=0;
    float max=0.0;
    Device *maxDevice=NULL;
    float totalPower=0.0;
    for(int i=0;i<n;i++){
        Device *ptr=&devices[i];
        if(ptr->isOn==1){
            onDevices+=1;
        }
        float usage=calculatePowerUsage(ptr,ptr->hoursUsed);
        if(usage>max){
            max=usage;
            maxDevice=ptr;
        }
        totalPower+=usage;
    }

    printf("\n=== Device status ===\n");
    for(int i=0;i<n;i++){
        printDeviceStatus(&devices[i]);
    }

    printf("\nDevices ON: %d\n",onDevices);
    if(maxDevice!=NULL){
        printf("Most power used: %s (%.2f Wh)\n",maxDevice->deviceName,max);
    }else{
        printf("No device is using power.\n");
    }
    printf("Total power consumption: %.2f Wh\n",totalPower);

    Device *mostUsed=&devices[0];
    for(int i=1;i<n;i++){
        if(devices[i].hoursUsed>mostUsed->hoursUsed){
            mostUsed=&devices[i];
        }
    }
    printf("\nMost used: %s (%.1f hrs)\n",mostUsed->deviceName,mostUsed->hoursUsed);
    if(mostUsed->hoursUsed>8.0){
        printf("WARNING: %s has been used for more than 8 hours!\n",mostUsed->deviceName);
    }

    float kWh=totalPower/1000.0;
    printf("\nDaily energy cost: Rs. %.2f\n",kWh*15);


    masterOff(devices,n);
    printf("\n=== After master off ===\n");
    for(int i=0;i<n;i++){
        printDeviceStatus(&devices[i]);
    }

    return 0;
}