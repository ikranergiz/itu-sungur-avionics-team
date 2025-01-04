/*basic algorithm exercise 3*/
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
}/* end */

/* exercise 5 */
#include<stdio.h>

int main(){
    int num = 0;

    printf("Enter a number: ");
    scanf("%d", &num);

    if(num % 3 == 0 || num % 7 == 0){
        printf("The number is divisible by 3 or 7\n");
    }else{
        printf("The number is not divisible by 3 or 7\n");
    }
}/* end */

/* exercise 6 */
#include<stdio.h>

int main(){
    int num1, num2;

    printf("Enter first temperature: ");
    scanf("%d", &num1);
    printf("Enter second temperature: ");
    scanf("%d", &num2);

    if(num1 < 0 && num2 > 100)
        printf("The temperatures are in the range\n");
    else if(num1 > 100 && num2 < 0)
        printf("The temperatures are in the range\n");
    else
        printf("The temperatures are not in the range\n");
}/* end */

/* exercise 10 */
#include<stdio.h>
#include<stdlib.h>

int main(){
    int num1, num2;
    printf("Enter two temperature value: ");
    scanf("%d %d", &num1, &num2);

    int diff1 = abs(num1 - 100);
    int diff2 = abs(num2 - 100);

    if(diff1 < diff2){
        printf("%d is closer to 100\n", num1);
    }else if(diff2 < diff1)
        printf("%d is closer to 100\n", num2);
    else
        printf("Both numbers are equidistant from 100\n");
}/* end */

/* exercise 12 */
#include<stdio.h>

int control(int num1, int num2){
    if((20 <= num1 && num1 <= 30) || (20 <= num2 && num2 <= 30))
        return num1 < num2 ? num2 : num1;
    else
        return 0;
}

int main(){
    int num1,num2;
    printf("Enter two numbers: ");
    scanf("%d %d", &num1, &num2);

    int result = control(num1, num2);
    if(result == 0)
        printf("The numbers are not in the range\n");
    else
        printf("The greater number is: %d\n", result);
}/* end */

/* exercise 16 */
#include<stdio.h>

int main(){
    int arr[] = {2, 1, 7, 4, 1, 5, 8, 1};
    int size = sizeof(arr)/sizeof(arr[0]);
    int count = 0;

    for(int i = 0; i < size - 1; i++){
        for(int j = i + 1; j < size; j++){
            if(arr[i] == arr[j]){
                count++;
            }
        }
        if(count == 2){
            break;
        }
    }
    
    if(count == 2){
        printf("Array has triples\n");
    }else{
        printf("Array does not have triples\n");
    }
}/* end */

/* exercise 19 */
#include<stdio.h>

int main(){
    int num1;
    printf("Enter a positive number: ");
    scanf("%d", &num1);

    if(num1 % 13 == 0 || num1 % 13 == 1)
        printf("true\n");
    else
        printf("false\n");
}/* end */

/* exercise 23 */
#include<stdio.h>

int main(){
    int num1, num2, num3;
    printf("Enter three numbers: ");
    scanf("%d %d %d", &num1, &num2, &num3);
    if(num1 + num2 == num3 || num1 + num3 == num2 || num2 + num3 == num1)
        printf("true\n");
    else
        printf("false\n");
}/* end */

/* exercise 24*/
#include<stdio.h>

int main(){
    int x, y, z;
    printf("Enter three numbers: ");
    scanf("%d %d %d", &x, &y, &z);
    
    if(y > x && z > y)
        printf("True\n");
    else
        printf("False\n");
}/* end */

/*exercise 25*/
#include<stdio.h>

int main(){
    int num1, num2;
    printf("Enter two numbers: ");
    scanf("%d %d", &num1, &num2);

    if(num1 % 10 == num2 % 10)
        printf("true\n");
    else
        printf("false\n");
}/* end */

/* exercise 27 */
#include<stdio.h>

int main(){
    int num1, num2;
    printf("Enter two numbers: ");
    scanf("%d %d", &num1, &num2);

    if(num1 == num2)
        printf("0\n");
    else if(num1 % 5 == num2 % 5){
        if(num1 > num2)
            printf("%d\n", num2);
        else
            printf("%d\n", num1);
    }
    else if(num1 > num2)
        printf("%d", num1);
    else if(num2 > num1)
        printf("%d", num2);
}/* end */

/* exercise 28*/
#include<stdio.h>

int main(){
    int num1, num2;

    printf("Enter two numbers: ");
    scanf("%d %d", &num1, &num2);

    if(num1 % 10 == num2 % 10 || num1 % 10 == num2 / 10 || num1 / 10 == num2 % 10 || num1 / 10 == num2 / 10){
        printf("True\n");
    }else
        printf("false\n");
}/* end */

/* exercise 29 */
#include<stdio.h>

int main(){
    int num1, num2, num3;
    printf("Enter three numbers: ");
    scanf("%d %d %d", &num1, &num2, &num3);

    if(num1 == num2 || num2 == num3 || num1 == num3)
        printf("num3\n");
    else
        printf("%d\n", num1 + num2 + num3);
}/* end */

/* exercise 33*/
#include<stdio.h>

int main(){
    int small, medium, large;
    printf("Enter three integers given order (small, medium, large): ");
    scanf("%d %d %d", &small, &medium, &large);

    if(medium - small == large - medium)
        printf("True\n");
    else
        printf("False\n");
}/* end */

/* exercise 34*/
#include<stdio.h>

int main(){
    int nums[] = {1, 2, 8, 4, 1};
    int size = sizeof(nums)/sizeof(nums[0]);
    if(nums[0] == nums[size-1])
        printf("True\n");
    else
        printf("False\n");
}/* end */

/* exercise 35*/
#include<stdio.h>

int main(){
    int arr1[] = {1, 2, 5, 7, 8};
    int arr2[] = {1, 0, 6, 7, 8};
    int size1 = sizeof(arr1)/sizeof(arr1[0]);
    int size2 = sizeof(arr2)/sizeof(arr2[0]);

    if(arr1[0] == arr2[0] || arr1[size1-1] == arr2[size2-1])
        printf("True\n");
    else
        printf("False\n");
}/* end */

/* exercise 36 */
#include<stdio.h>
#include<stdlib.h>

int main(){
    int size = 0;
    int sum = 0;

    printf("Input the number of elements to store in the array: ");
    scanf("%d", &size);

    int *nums = (int *)malloc(size * sizeof(int));

    for(int i = 0; i < size; i++){
        printf("Input element %d: ", i+1);
        scanf("%d", &nums[i]);
    }

    for(int j = 0; j < size; j++){
        sum += nums[j];
    }

    printf("The sum of the elements in the array is: %d", sum);
}/* end */

/* exercise 37*/
#include<stdio.h>

int main(){
    int arr[5] = {1, 2, 3, 4, 5};
    int temp = 0;
    int size = sizeof(arr)/sizeof(arr[0]);

    for (int i = 0; i < size - 1; i++)
    {
        if(i == 0){
            temp = arr[i];
        }
        arr[i] = arr[i+1];
    }

    arr[size-1] = temp;
    
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
}