/* exercise 5*/
#include<stdio.h>
#include<stdlib.h>
void callReference(int *num1, int *num2){
   printf("%d", *num1 + *num2);
}
int main(){
    int num1, num2;
    scanf("%d %d", &num1, &num2);
    callReference(&num1, &num2);
}/* end */

/* exercise 6*/
#include<stdio.h>

int main(){
    int num1, num2;
    scanf("%d %d", &num1, &num2);
    int *ptr1 = &num1;
    int *ptr2 = &num2;
    if(*ptr1 > *ptr2){
        printf("Max number is %d", *ptr1);
    }else{
        printf("Max number is %d", *ptr2);
    }
    return 0;
}/* end */

/* exercise 9*/
#include<stdio.h>
#include<stdlib.h>

int main(){
    int a;
    printf("Enter the number of elements: ");
    scanf("%d", &a);
    int *nums = (int *)malloc(sizeof(int)*a);
    int largest = 0;

    for(int i = 0; i < a; i++){
        printf("Enter the element: ");
        scanf("%d", &nums[i]); 
        if(nums[i] > largest){
            largest = nums[i]; 
        }
    }

    printf("Largest number is %d", largest);
    free(nums);
}/* end */

/* exercise 14*/
#include <stdio.h>
#include <stdlib.h>

int main(){
    int size = 0;
    int temp = 0;

    printf("Input the number of elements to store in the array: ");
    scanf("%d", &size);

    int *nums = (int *)malloc(size * sizeof(int));

    for(int i = 0; i < size; i++){
        printf("Input element %d: ", i+1);
        scanf("%d", &nums[i]);
    }

    for(int j = 0; j < size - 1; j++){
        for(int k = 0; k < size - 1; k++){
            if(nums[k] > nums[k + 1]){
                temp = nums[k];
                nums[k] = nums[k + 1];
                nums[k + 1] = temp;
            }
        }
    }

    for(int m = 0; m < size; m++){
        printf("\nThe elements in the array after sorting: %d", nums[m]);
    }
}/* end */

/* exercise 18*/
#include<stdio.h>
#include<stdlib.h>

typedef struct{
    char *name;
    char *adress;
}People;

int main(){
    People *person = (People *)malloc(sizeof(People));
    person -> name = "John Alter";
    person -> adress = "Court Street";
    
    printf("\n%s from %s", person -> name, person -> adress);
    free(person);
}/* end */

/*exercise 22*/
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(){
    char str[50];
    char reverse[50];
    char *ptr = str;
    char *ptr2 = reverse;

    printf("Enter a string: ");
    scanf("%s", str);

    int len = strlen(str);

    for(int i = len - 1; i >= 0; i--){
        *ptr2 = *(ptr + i);
        ptr2++;
    }
    
    *ptr2 = '\0';
    printf("Reversed string: %s\n", reverse);
}/* end */
