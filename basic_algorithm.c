#include<stdio.h>
#include<stdlib.h>

int control(int num1, int num2);

int main(){
    int num1, num2;
    printf("Enter two numbers: ");
    scanf("%d %d", &num1, &num2);
    int result = control(num1, num2);
    printf("Result is: %d\n", result);
}
int control(int num1, int num2){
    if(num1 == 30){
        return 1;
    }
    else if(num2 == 30){
        return 1;
    }
    else if(num1 + num2 == 30){
        return 1;
    }else{
        return 0;
    }
}