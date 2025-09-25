#include<stdio.h>

struct info{
    int roll;
    char name[50];
    float cgpa;
}typedef info;


int main(){
    info s1;
    printf("Enter roll number: ");
    scanf("%d",&s1.roll);
    printf("Enter name: ");
    scanf("%s",&s1.name);
    printf("Enter cgpa: ");
    scanf("%f",&s1.cgpa);
    printf("Roll number: %d\n",s1.roll);
    printf("Name: %s\n",s1.name);
    printf("CGPA: %f\n",s1.cgpa);
    return 0;
}
