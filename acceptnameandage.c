#include <stdio.h>

int main() {
    char name[60];
    int age;
    printf("\n\tEnter name : ");
    fgets(name, sizeof(name), stdin);
    
    printf("\tEnter age : ");
    scanf("%d",&age);

    printf("name : %sage : %d\n",name, age);

    return 0;
}
