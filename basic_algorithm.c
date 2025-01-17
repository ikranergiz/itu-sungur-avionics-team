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
}/* end */

/* exercise 38 */

int main(){

    int arr[] = {10, 20, 30, 40,50};
    int temp = 0;
    int size = sizeof(arr)/sizeof(arr[0]);

    for(int i = 0; i < size/2; i++){
        temp = arr[i];
        arr[i] = arr[size - i - 1];
        arr[size - i - 1] = temp;
    }

    for(int i = 0; i < size; i++){
        printf("%d ", arr[i]);
    }
}/* end */

/* exercise 39 */

int main(){
    int arr1[] = {10, 20, 30, 40, 50};
    int arr2[] = {20, 30, 50, 60, 70};
    
    int middle[] = {arr1[2], arr2[2]};

    for(int i = 0; i < 2; i++){
        printf("%d ", middle[i]);
    } 
}/* end */

/* exercise 40 */

int main(){
    int arr[] = {10, 20, 30, 40,50};
    int size = sizeof(arr)/sizeof(arr[0]);

    printf("Elements of the original array:");
    print_array(arr, size);

    int first_last[] = {arr[0], arr[size-1]};
    int size_new = sizeof(first_last)/sizeof(first_last[0]);
    
    printf("\nElements of the new array:");
    print_array(first_last, size_new);
}

int print_array(int array[], int size){
    for(int i = 0; i < size; i++){
        printf("%d ", array[i]);
    }
}/* end */

/* exercise 43 */

int main(){
    int size = 0;

    int arr1[] = {10, 10};
    size = sizeof(arr1)/sizeof(arr1[0]);
    printf("%d\n", control(arr1, size));

    int arr2[] = {10, 20};
    size = sizeof(arr2)/sizeof(arr2[0]);
    printf("%d\n", control(arr2, size));

    int arr3[] = {10};
    size = sizeof(arr3)/sizeof(arr3[0]);
    printf("%d\n", control(arr3, size));
}

int control(int array[], int size){
    if(size == 2){
        return (array[0] == 10 && array[1] == 10) || (array[0] == 20 && array[1] == 20);
    }
    else{
        return 0;
    }
}/*end */

/* exercise 44 */

int main(){
    int arr[] = {1, 5, 7};
    int size = sizeof(arr)/sizeof(arr[0]);

    for(int i = 0; i < size; i++){
        if(arr[i] == 5 && arr[i + 1] == 7){
            arr[i + 1] = 1;
        }
    }

    for(int i = 0; i < size; i++){
        printf("%d ", arr[i]);
    }
}/* end */

/* exercise 45 */

int main(){
    int sum1 = 0;
    int sum2 = 0;

    int arr[] = {10, 20, 30};
    int size = sizeof(arr)/sizeof(arr[0]);

    int arr2[] = {10, 50, -20};
    int size2 = sizeof(arr2)/sizeof(arr2[0]);

    for(int i = 0; i < size; i++){
        sum1 += arr[i];
        sum2 += arr2[i];
    }

    if(sum1 > sum2){
        for(int i = 0; i < size; i++){
            printf("The array which has the largest sum %d ", arr[i]);
        }
    }
    else if(sum1 < sum2){
        for(int i = 0; i < size2; i++){
            printf("The array which has the largest sum %d ", arr2[i]);
        }
    }
    else{
        printf("The sums are equal\n");
    }
}/* end */

/* exercise 47 */

int main(){
    int arr1[] = {10, 10};
    int arr2[] = {10, 20};

    int size1 = sizeof(arr1)/sizeof(arr1[0]);
    int size2 = sizeof(arr2)/sizeof(arr2[0]);

    int *ptr = (int *)malloc((size1 + size2) * sizeof(int));

    for(int i = 0; i < size1; i++){
        ptr[i] = arr1[i];
    }

    for(int i = 0; i < size2; i++){
        ptr[size1 + i] = arr2[i];
    }

    printf("Combined array: ");

    for(int i = 0; i < size1 + size2; i++){
        printf("%d ", ptr[i]);
    }

    free(ptr);
}/* end */

/* exercise 48 */

int main(){
    int array[] = {1, 3, 5, 7, 9, 11, 13};
    int size = sizeof(array)/sizeof(array[0]);

    int temp = array[0];
    array[0] = array[size - 1];
    array[size - 1] = temp;

    printf("Swapped array: ");
    for(int i = 0; i < size; i++){
        printf("%d ", array[i]);
    }
}/* end */

/* exercise 50 */

int main(){
    int array[] = {10, 20, 30, 10, 50, 60, 10};
    int size = sizeof(array) / sizeof(array[0]);
    
    int first = array[0];
    int last = array[size - 1];
    int middle = array[size / 2];
    int max = first;

    if(middle > max){
        max = middle;
    }

    if(last > max){
        max = last;
    }

    printf("Maximum element first, middle, last: %d\n", max);
}/* end */

/* exercise 51 */

int main(){
    int array[] = {30, 20, 15, 25, 10};
    int size = sizeof(array) / sizeof(array[0]);
    int count = 0;

    for(int i = 0; i < size; i++){
        if(array[i] % 2 == 0){
            count++;
        }
    }

    printf("The number of even elements in the array: %d\n", count);
}/*end */

/* exercise 54 */

int main(){
    int array[] = {1, 2, 3, 4, 5, 7, 8, 6, 5, 8, 7};
    int size = sizeof(array) / sizeof(array[0]);
    control(array, size);
}

int control(int array[], int size){
    int count = 0;

    for(int i = 0; i < size; i++){
        if(array[i] == 5){
            count++;
        }
    }

    if(count > 1){
        printf("Array of integers contains 5 next to a 5 somewhere");
    }
    else if(count == 1){
        printf("Array of integers contains 5 only once");
    }
    else{
        printf("Array of integers does not contain 5");
    }
}/* end */

/* exercise 55 */

int main(){
    int array[] = {1, 2, 3, 4, 5, 7, 8, 6, 8,};
    int size = sizeof(array) / sizeof(array[0]);
    int count = 0;
    
    for(int i = 0; i < size; i++){
        if(array[i] == 5 || array[i] == 7){
            count++;
        }
    }
    if(count > 0){
        printf("There are 5's or 7's in the array\n");
    }
    else{
        printf("There are no 5's or 7's in the array\n");
    }
}/* end */

/* exercise 56 */

int main(){
    int array[] = {1, 2, 5, 4, 5, 7, 8, 6, 5};
    int size = sizeof(array) / sizeof(array[0]);
    int sum = 0;

    for(int i = 0; i < size; i++){
        if(array[i] == 5){
            sum += array[i];
        }
    }

    if(sum == 15){
        printf("True\n");
    }
    else{
        printf("False\n");
    }
}/* end */

/* exercise 57 */

int main(){
    int array[] = {1, 3, 5, 4, 5, 7, 8, 6, 5};
    int size = sizeof(array) / sizeof(array[0]);
    int count1 = 0;
    int count2 = 0;

    for(int i = 0; i < size; i++){
        if(array[i] == 3){
            count1++;
        }
        if(array[i] == 5){
            count2++;
        }
    }

    if(count1 > count2){
        printf("3 is more than 5\n");
    }
    else if(count1 < count2){
        printf("5 is more than 3\n");
    }
    else{
        printf("3 and 5 are equal\n");
    }
}/* end */

/* exercise 60*/

int main(){
    int array1[] = {1, 5, 5, 5, 1};
    int size1 = sizeof(array1)/sizeof(array1[0]);
    printf("%d\n", control(array1, size1));

    int array2[] = {2, 7, 8, 10};
    int size2 = sizeof(array2)/sizeof(array2[0]);
    printf("%d\n", control(array2, size2));

    int array3[] = {3, 3, 3, 5, 5, 5};
    int size3 = sizeof(array3)/sizeof(array3[0]);
    printf("%d\n", control(array3, size3));
}

int control(int array[], int size){
    int cont_five = 0;
    int cont_three = 0;

    for(int i = 0; i < size - 1; i++){
        if(array[i] == 5 && array[i+1] == 5){
            cont_five = 1;
            break;
        }
        else{
            cont_five = 0;
        }
        if(array[i] == 3 && array[i+1] == 3){
            cont_three = 1;
            break;
        }
        else{
            cont_three = 0;
        }
    }

    return cont_five || cont_three;
}/* end */

/* exercise 61 */

int main(){
    int array1[] = {3, 6, 5, 5, 9};
    int size1 = sizeof(array1)/sizeof(array1[0]);
    printf("%d\n", control(array1, size1));

    int array2[] = {2, 7, 8, 10};
    int size2 = sizeof(array2)/sizeof(array2[0]);
    printf("%d\n", control(array2, size2));

    int array3[] = {3, 5, 8, 5};
    int size3 = sizeof(array3)/sizeof(array3[0]);
    printf("%d\n", control(array3, size3));
}

int control(int array[], int size){
    int cont_five = 0;

    for(int i = 0; i < size - 1; i++){
        if(array[i] == 5 && array[i+1] == 5){
            cont_five = 1;
            break;
        }
        if(i + 2 < size && array[i] == 5 && array[i + 2] == 5)
        {
            cont_five = 1;
            break;
        }
    }
    
    return cont_five;
}/* end */

/* exercise 63 */

int main(){
    int array1[] = {3, 6, 14, 23, 9};
    int size1 = sizeof(array1)/sizeof(array1[0]);
    printf("%d\n", control(array1, size1));

    int array2[] = {2, 7, 8, 10};
    int size2 = sizeof(array2)/sizeof(array2[0]);
    printf("%d\n", control(array2, size2));

    int array3[] = {3, 8, 7, 6};
    int size3 = sizeof(array3)/sizeof(array3[0]);
    printf("%d\n", control(array3, size3));
}

int control(int array[], int size){
    int cont1 = 0;
    int cont2 = 0;

    for(int i = 0; i < size - 1; i++){
        if(array[i] % 2 == 0 && array[i+1] % 2 == 0){
            cont1 = 1;
            break;
        }
        if(array[i] % 2 != 0 && array[i+1] % 2 != 0){
            cont2 = 1;
            break;
        } 
    }
    return cont1 || cont2;
}/* end */

/* exercise 64*/

int main(){
    int array1[] = {5, 2, 5, 4, 5, 4, 5, 8, 9, 5};
    int size1 = sizeof(array1)/sizeof(array1[0]);
    int count = 0;

    for(int i = 0; i < size1; i++){
        if(i + 1 < size1 && array1[i] == 5 && array1[i + 1] == 5){
            break;
        }
        if(array1[i] == 5){
            count++;
        }
    }

    if(count == 5)
        printf("True\n");
    else
        printf("False\n");
}/* end */

/* exercise 65 */
/* Actually I was able to solve this problem specific extent */

int main(){
    int array1[] = {5, 2, 5, 4, 5};
    int size1 = sizeof(array1)/sizeof(array1[0]);
    printf("%d\n", control(array1, size1));

    int array2[] = {3, 2, 7, 8, 5, 5, 5};
    int size2 = sizeof(array2)/sizeof(array2[0]);
    printf("%d\n", control(array2, size2));

    int array3[] = {5, 5, 8, 3, 7, 4, 9};
    int size3 = sizeof(array3)/sizeof(array3[0]);
    printf("%d\n", control(array3, size3));

}

int control(int array[], int size){
    int flag = 0;

    for(int i = 0; i < size; i++){
        if(array[i] == 5){
            if((i > 0 && array[i-1] == 5) || (i < size - 1 && array[i+1] == 5)){
                flag = 1;
            }
            else if(i == size - 1){
                return 0;
            }
            else{
                return 0;
            }
        }
    }

    return flag;
}

/* exercise 66 */

int main(){
    int array1[] = {7, 4, 5, 5, 5, 8, 9};
    int size1 = sizeof(array1)/sizeof(array1[0]);
    printf("%d\n", same_element(array1, size1, 3));
    
    int array2[] = {3, 5, 5, 3, 5};
    int size2 = sizeof(array2)/sizeof(array2[0]);
    printf("%d\n", same_element(array2, size2, 2));

    int array3[] = {2, 4, 9, 7, 1, 2, 4, 9};
    int size3 = sizeof(array3)/sizeof(array3[0]);
    printf("%d\n", same_element(array3, size3, 3));
}

int same_element(int array[], int size, int length){

    for(int i = 0; i < length; i++){
        if(array[i] == array[size + i - length]){
            return 1;
        }
        else{
            return 0;
        }
    }
}/* end */

/* exercise 68 is same with the exercise 37*/

/* exercise 69 */

int main(){
    int array[] = {1, 2, 3, 7, 5, 9, 7};
    int size = sizeof(array) / sizeof(array[0]);
    int unique = 0;

    for(int i = 0; i < size; i++){
        if(array[i] == 5){
            unique = i;
            break;
        }
    }

    int *ptr = (int *)malloc(sizeof(int) * unique);

    for(int i = 0; i < unique; i++){
        ptr[i] = array[i];
        printf("%d ", ptr[i]);
    }

}/* end */

/* exercise 70 */

int main(){
    int array[] = {1, 5, 9, 3, 6, 7};
    int size = sizeof(array) / sizeof(array[0]);
    int unique = 0;

    for(int i = 0; i < size; i++){
        if(array[i] == 5){
            unique = size - 1 - i;
            break;
        }
    }

    int *ptr = (int *)malloc(sizeof(int) * unique);

    for(int i = 0; i < unique; i++){
        ptr[i] = array[size - unique + i];
        printf("%d ", ptr[i]);
    }
}/* end */

/* exercise 71 */

int main(){
    int array[] = {1, 5, 0, 3, 0, 7, 8, 0, 6};
    int size = sizeof(array) / sizeof(array[0]);
    int pre = 0;

    for(int i = 0; i < size; i++){
        if(array[i] == 0){
            array[i] = array[pre];
            array[pre] = 0;
            pre++;
        }
    }

    for(int i = 0; i < size; i++){
        printf("%d ", array[i]);
    }
}/* end */

/* exercise 73 */

int main(){
    int array[] = {1, 2, 5, 3, 5, 4, 6, 9, 11};
    int size = sizeof(array) / sizeof(array[0]);
    int pre = 0;
    int temp = 0;

    for(int i = 0; i < size; i++){
        if(array[i] % 2 == 0){
            temp = array[i];
            array[i] = array[pre];
            array[pre] = temp;
            pre++;
        }
    }

    for(int i = 0; i < size; i++){
        printf("%d ", array[i]);
    }
}/* end */

/* exercise 74 */

int main(){
    int array[] = {1, 2, 6, 9, 11, 12};
    int size = sizeof(array) / sizeof(array[0]);
    int count = 0;
    
    for(int i = 0; i < size - 1; i++){
        if(array[i + 1] - array[i] >= 0){
            count++;
        }
    }

    if(count == size - 1){
        printf("True\n");
    }
    else{
        printf("False\n");
    }
}/* end */

/* exercise 75 */

int main(){
    int array1[] = {5, 5, 1, 15, 15};
    int size1 = sizeof(array1) / sizeof(array1[0]);
    printf("%d\n", control(array1, size1));

    int array2[] = {15, 2, 3, 4, 15};
    int size2 = sizeof(array2)/sizeof(array2[0]);
    printf("%d\n", control(array2, size2));

    int array3[] = {3, 3, 15, 15, 5, 5};
    int size3 = sizeof(array3)/sizeof(array3[0]);
    printf("%d\n", control(array3, size3));
}

int control(int array[], int size){
    for(int i = 0; i < size; i++){
        if(array[i] == 15){
            if((i > 0 && array[i - 1] == 15) || (i < size - 1 && array[i + 1] == 15)){
                return 1;
            }
            else if(i == size - 1){
                return 0;
            }
            else{
                return 0;
            }
        }
        
    }
}/* end */