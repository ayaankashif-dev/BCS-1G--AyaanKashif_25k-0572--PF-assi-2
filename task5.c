#include<stdio.h>
#include<string.h>

void displayMenu() {
    printf("\n ==========MESSAGE ENCODING/DECODING========== \n");
    printf("1. Encode Message \n");
    printf("2. Decode Message \n");
    printf("3. Exit \n");
    printf("Enter your choice from 1 to 3 : ");
}


void swap_char(char *a, char *b){
    char variable=*a;
    *a=*b;
    *b=variable;
    return ;
}

void Encoding(){

    char msg[100];
    printf("Enter the msg: ");
  if (fgets(msg, 100, stdin) == NULL) {
        printf("ERROR: Failed to read msg.\n");
        return;
    }
    msg[strcspn(msg, "\n")] = '\0';

    int size=strlen(msg);

     int i=0;
    int j=size-1;

    while(i<=j){

        swap_char(&msg[i],&msg[j]);
        i++;
        j--;
    }

    int mask_2=(1<<1);
    int mask_5=(1<<4);

    for(int i=0;i<size;i++){
        msg[i] = msg[i] ^ mask_2;
        msg[i] = msg[i] ^ mask_5;
    }

    printf("Your Encoded Message is: %s",msg);
    
}

void Decoding(){


    char msg[100];
    printf("Enter the msg: ");
    if (fgets(msg, 100, stdin) != NULL) {
        msg[strcspn(msg, "\n")] = '\0';
    }
    int size=strlen(msg);
     int mask_2=(1<<1);
    int mask_5=(1<<4);

    for(int i=0;i<size;i++){
        msg[i] = msg[i] ^ mask_2;
        msg[i] = msg[i] ^ mask_5;
    }
    
    
    
    int i=0;
    int j=size-1;

    while(i<=j){

        swap_char(&msg[i],&msg[j]);
        i++;
        j--;
    }

   

    printf("Your Decoded Message is: %s",msg);
    
}


int main(){
  
    int choice =-1;
    
    do{
        displayMenu();

        scanf("%d",&choice);

        while (getchar() != '\n');

        switch(choice){
            case 1:
            Encoding();
            break;
            case 2:
            Decoding();
            break;
            case 3:
            printf("Program Exited,Goodbye \n");
            break;
            default:
            printf("Enter value from 1 to 3: ");
            break;
        }
    }while(choice!=3);

   return 0;

}