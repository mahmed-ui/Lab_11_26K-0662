#include <stdio.h>
#include <ctype.h>

typedef struct {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

int sameName(char a[], char b[]){
    int i=0;
    while(a[i]!='\0' && b[i]!='\0'){
        if(tolower(a[i]) != tolower(b[i])){
            return 0;
        }
        i++;
    }
    if(a[i]=='\0' && b[i]=='\0'){
        return 1;
    }
    return 0;
}

void printRoster(Character *arr, int n){
    printf("Name\tClass\tHP\tATK\tDEF\tSPD\tPower\n");
    for(int i=0;i<n;i++){
        printf("%s\t%c\t%d\t%d\t%d\t%d\t%.2f\n",arr[i].name, arr[i].classType, arr[i].health, arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c) {
    printf("\n===== %s =====\n", c->name);
    printf("Class : %c\n", c->classType);
    printf("HP    : %d\n", c->health);
    printf("ATK   : %d\n", c->attack);
    printf("DEF   : %d\n", c->defense);
    printf("SPD   : %d\n", c->speed);
    printf("Power : %.2f\n", c->powerScore);
}

int main(){
    Character ch[3];

    for(int i=0;i<3;i++){
        printf("\nEnter details for Character %d:\n",i+1);

        int duplicate;
        do{
            duplicate=0;
            printf("Enter name: "); scanf("%[^\n]",ch[i].name);
            for(int j=0;j<i;j++){
                if(sameName(ch[i].name,ch[j].name)){
                    duplicate=1;
                    printf("That name is already used. Try Again.\n");
                }
            }

        }while(duplicate==1);

        printf("Enter class type (W/M/A): "); scanf(" %c",&ch[i].classType);
        printf("Enter health (100-1000): "); scanf("%d",&ch[i].health);
        printf("Enter attack (10-100): "); scanf("%d",&ch[i].attack);
        printf("Enter defense (10-100): "); scanf("%d",&ch[i].defense);
        printf("Enter speed (10-100): "); scanf("%d",&ch[i].speed);
        printf("Enter power score: "); scanf("%f",&ch[i].powerScore);
    }

    for(int i=0;i<3;i++){
        while(ch[i].health<100 || ch[i].classType>1000){
            printf("Health not in range. Try Again: \n"); scanf("%d",&ch[i].health);
        }
        while(ch[i].attack<10 || ch[i].attack>100){
            printf("Attack not in range. Try Again: \n"); scanf("%d",&ch[i].attack);
        }
        while(ch[i].defense<10 || ch[i].defense>100){
            printf("Defense not in range. Try Again: \n"); scanf("%d",&ch[i].defense);
        }
        while(ch[i].speed<10 || ch[i].speed>100){
            printf("Speed not in range. Try Again: \n"); scanf("%d",&ch[i].speed);
        }

    }

    for(int i=0;i<3;i++){
        ch[i].powerScore=(ch[i].health*0.3)+(ch[i].attack*0.3)+(ch[i].defense*0.2)+(ch[i].speed*0.2);
    }

    int best=0;
    int i=1;
    while(i<3){
        if(ch[i].powerScore>ch[best].powerScore){
            best=j;
        }
        i++;
    }
    printf("\nCharacter %d has highest power score.\n",best+1);
    printf("Chracter name is %29s.\n",ch[best].name);
    printf("Character score is %.2f.\n",ch[best].powerScore);

    int warriors=0,mages=0,archers=0;
    for(int i=0;i<3;i++){
        if(ch[i].name=='W' || ch[i].name=='w'){
            warriors++;
        }
        if(ch[i].name=='M' || ch[i].name=='m'){
            mages++;
        }
        if(ch[i].name=='A' || ch[i].name=='a'){
            archers++;
        }
    }
    printf("Warriors: %d  Mages: %d  Archers: %d\n",warriors,mages,archers);

    for(int i=0;i<3;i++){
        if(ch[i].powerScore>700 && ch[i].attack>80){
            printf("WARNING: Character %d is overpowered.\n",i+1);
        }
    }
    
    printRoster(ch, 3);
    printCharacterCard(&ch[best]);

    return 0;

}