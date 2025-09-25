#include<stdio.h>

void swape(int* a,int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(){
    printf("enter first number and  second");

    int a,b;
    scanf("%d %d",&a,&b);
    swape(&a,&b);
    printf("%d %d",a,b);
}
