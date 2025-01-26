#include <stdio.h>

int C1(){
    int a;
    int b;
    scanf("%d%d", &a, &b); 
    return (a == b) ? (a + b) * 3 : (a + b);
}

int main() {
    int result = S1();
    printf("Result: %d\n", result);
    return 0;
}   


int C2(){
    int a;
    scanf("%d", &a);
    if(a < 51){
        return (51-a);
    }
    
    else{
        return (a-51)*3;
    }    
}

int C3(){
    int a;
    int b;
    bool e;
    scanf("%d%d", &a, &b);
    if(a == 30 || b == 30 || a + b == 30){
        bool e = true;
        return e;
    }
    else{
        bool e = false;
        return e;
    }
}


int C4() {
     bool e;
	 int a = 0;
	 scanf("%d", &a);
	 if (abs(a - 100) <= 10 || abs(a - 200) <= 10) {
	     e = true;
		 return e;
	 }
	 else {
	     e = false;
		 return e;
	 }
 }
 
 
int C5() {
     bool e;
	 int a = 0;
	 scanf_s("%d", &a);
	 if (a % 3 == 0 || a % 7 == 0) {
	     e = true;
		 return e;
	 }
	 else {
	     e = false;
		 return e;
	 }
 }
 
 
int C6(){
     int a;
     int b;
     scanf("%d%d", &a, &a);
     if(a < 0 && b>100 || b < 0 && a >100){
         bool e = true;
         return e;
     }
     else{
         bool e = false;
         return e;
     }
 }
 
 
int C7(){
	 int a = 0;
	 int b = 0;
	 scanf_s("%d%d", &a, &b);
	 if(a >= 100 && a <= 200 || b >= 100 && b <= 200){
	     bool e = true;
	     return e;
	 }
	 else{
	     bool e = false;
	     return e;
	 }
 }
 
 
int C8(){
     int a;
     int b;
     int c;
     scanf("%d%d%d", &a, &b, &c);
     if(a > 20 && a < 50 || b > 20 && b < 50 || c > 20 && c < 50 ){
         bool e = true;
         return e;
     }
     else{
         bool e = false;
         return e;
     }
 }
 
 
int C10(){
     int a;
     int b;
     scanf("%d%d"; &a, &b);
     int mutlak_a = abs(a - 100);
     int mutlak_b = abs(b - 100);
     if (mutlak_a < mutlak_b){
         return mutlak_a;
     }
     else if(mutlak_b < mutlak_a){
         return mutlak_b;
     }
     else{
         return 0;
     }
 }
 
 
int C11(){
     int a;
     int b;
     scanf("%d%d"; &a, &b);
     if(x >= 40 && x <= 50 && y >= 40 && y <= 50) || (x >= 50 && x <= 60 && y >= 50 && y <= 60){
         bool e = true;
         return e;
     }
     else{
         bool e = false;
         return e;
     }
 }
 
 
int C12(){
     int x = 0;
	 int y = 0;
	 scanf_s("%d%d", &x, &y);
     if (x >= 20 && x <= 30 || y >= 20 && y <= 30) {
		 if (x >= y) { 
			 return x;
		 }
		 else {
			 return y; 
		 }
	 }
	 else{
	     return 0;
	 }
 }
 
 
int C13() {
	 int x = 0;
	 int y = 0;
	 x >= 0;
	 y >= 0;
	 scanf_s("%d%d", &x, &y);
	 return (x % 10 == y % 10) ? 1 : 0;
 }
 
 
int C14(){
     int nums[];
     int size = sizeof(nums) / sizeof(nums[0]);
     for(int i = 0; i < size -1; i++){
         if (nums[i] == 1 && nums[i + 1] == 2 && nums[i + 2] == 3) {
			 return 1;
		 }
		 else{
		     return 0;
		 }
     }
 }
 
 
int C15() {
     int nums[];
     int size = sizeof(nums) / sizeof(nums[0]);
	 int counter = 0;
	 for (int i = 0; i < size - 1; i++) {
		 if (nums[i] == 5 && (nums[i + 1] == 5 || nums[i + 1] == 6)) {
			 counter++;
		 }
	 }
	 return counter;
 }
 
 
int C16() {
     int nums[];
     int size = sizeof(nums) / sizeof(nums[0]);
	 for (int i = 0; i < size - 1; i++) {
		 if (nums[i] == nums[i + 1] && nums[i + 2] == nums[i]) {
			 return 1;
		 }
	 }
	 return 0;
 }


int C17() {
	 int a = 0;
	 int b = 0;
	 scanf_s("%d%d", &a, &b);
	 return (a + b >= 10 && a + b <= 20) ? 30 : a + b;
 }
 
 
int C18() {
	 int x = 0;
	 int y = 0;
	 scanf("%d%d", &x, &y);
	 return x == 5 || y == 5 || x+y == 5|| abs(x-y) == 5;
 }
 
 
int C19() {
	 int a = 0;
	 scanf_s("%d", &a);
	 return (a%13==0||a%13==1)?1:0;
 }
 
 
int C20(){
     int a = 0;
	 scanf("%d", &a);
	 return (num % 3 == 0 || num % 7 == 0) && !(num % 3 == 0 && num % 7 == 0) ? 1 : 0 ;
 }
 
int C21() {
	 int a = 0;
	 scanf("%d", &a);
	 return (a % 10 <= 2 || a % 10 >= 8) ? 1 : 0;
 }


int C22() {
	 int x = 0;
	 int y = 0;
	 scanf("%d%d", &x, &y);
	 return (x >= 10 && x <= 20) || (y >= 10 && y <= 20) ? 18 : x + y;
 }
 
 
int C23(){
     int a;
     int b;
     int c;
     scanf("%d%d%d", &a, &b, &c);
     if(num1 + num2 == num3 || num1 + num3 == num2 || num2 + num3 == num1){
         bool e = true;
         return e;
     }
     else{
         bool e = false;
         return e;
     }
 }
 
 
int C24(){
     int x;
     int y;
     int z;
     scanf("%d%d%d", &x, &y, &z);
     if(y > x && z > y){
         bool e = true;
         return e;
     }
     else{
         bool e = false;
         return e;
     }
 }
 
 int C25(){
     int a;
     int b;
     int c;
     scanf("%d%d%d", &a, &b, &c);
     return (a % 10 == b % 10 == c % 10) ? 1 : 0;
 }

// 26. Check three integers
bool check_three_integers(int a, int b, int c) {
    return (a >= 20 && a < b) || (b >= 20 && b < c) || (c >= 20 && c < a);
}

// 27. Find the larger of two integers with specific conditions
int larger_or_smaller_by_mod(int a, int b) {
    if (a == b) return 0;
    if (a % 5 == b % 5) return (a < b) ? a : b;
    return (a > b) ? a : b;
}

// 28. Check if a digit appears in both numbers
bool digit_in_both_numbers(int a, int b) {
    int a_units = a % 10, a_tens = a / 10;
    int b_units = b % 10, b_tens = b / 10;
    return (a_units == b_units || a_units == b_tens || a_tens == b_units || a_tens == b_tens);
}

// 29. Compute sum with conditions
int sum_with_condition(int a, int b, int c) {
    if (a == b) return c;
    if (a == c) return b;
    if (b == c) return a;
    return a + b + c;
}

// 30. Compute sum excluding 13
int sum_excluding_13(int a, int b, int c) {
    int sum = 0;
    if (a != 13) sum += a; else return sum;
    if (b != 13) sum += b; else return sum;
    if (c != 13) sum += c;
    return sum;
}

// 31. Compute sum with range exceptions
int sum_with_exceptions(int a, int b, int c) {
    int sum = 0;
    if (a < 10 || a > 20 || a == 13 || a == 17) sum += a;
    if (b < 10 || b > 20 || b == 13 || b == 17) sum += b;
    if (c < 10 || c > 20 || c == 13 || c == 17) sum += c;
    return sum;
}

// 32. Nearest to 13 without crossing over
int nearest_to_13(int a, int b) {
    if (a > 13 && b > 13) return 0;
    if (a > 13) return b;
    if (b > 13) return a;
    return (13 - a < 13 - b) ? a : b;
}

// 33. Check differences
bool check_differences(int small, int medium, int large) {
    return (medium - small == large - medium);
}

// 34. Check if first and last array elements are equal
bool first_last_equal(int arr[], int length) {
    return arr[0] == arr[length - 1];
}

// 35. Check if arrays share the same first or last element
bool same_first_or_last(int arr1[], int length1, int arr2[], int length2) {
    return arr1[0] == arr2[0] || arr1[length1 - 1] == arr2[length2 - 1];
}

// 36. Sum of array elements
int sum_of_array(int arr[], int length) {
    int sum = 0;
    for (int i = 0; i < length; i++) {
        sum += arr[i];
    }
    return sum;
}

// 37. Rotate array left
void rotate_left(int arr[], int length) {
    int first = arr[0];
    for (int i = 0; i < length - 1; i++) {
        arr[i] = arr[i + 1];
    }
    arr[length - 1] = first;
}

// 38. Reverse array
void reverse_array(int arr[], int length) {
    for (int i = 0; i < length / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[length - i - 1];
        arr[length - i - 1] = temp;
    }
}

// 39. New array from middle elements
void middle_elements(int arr1[], int arr2[], int result[]) {
    result[0] = arr1[2];
    result[1] = arr2[2];
}

// 40. First and last elements of array
void first_and_last_elements(int arr[], int length, int result[]) {
    result[0] = arr[0];
    result[1] = arr[length - 1];
}

// 41. Check if array of length 2 contains 15 or 20
bool contains_15_or_20(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == 15 || arr[i] == 20) {
            return true;
        }
    }
    return false;
}

// 42. Check if array of length 2 does NOT contain 15 or 20
bool does_not_contain_15_or_20(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == 15 || arr[i] == 20) {
            return false;
        }
    }
    return true;
}

// 43. Check if array contains 10 or 20 twice
bool contains_10_or_20_twice(int arr[], int size) {
    int count_10 = 0, count_20 = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == 10) count_10++;
        if (arr[i] == 20) count_20++;
    }
    return count_10 == 2 || count_20 == 2;
}

// 44. Replace 7 with 1 if preceded by 5 in an array of length 3
void replace_7_after_5(int arr[], int size, int result[]) {
    for (int i = 0; i < size; i++) {
        result[i] = arr[i];
        if (i > 0 && arr[i - 1] == 5 && arr[i] == 7) {
            result[i] = 1;
        }
    }
}

// 45. Find the array with the largest sum
int find_largest_sum_array(int arr1[], int arr2[], int size) {
    int sum1 = 0, sum2 = 0;
    for (int i = 0; i < size; i++) {
        sum1 += arr1[i];
        sum2 += arr2[i];
    }
    return (sum1 >= sum2) ? 1 : 2; // Return 1 if arr1 has largest sum, otherwise 2
}

// 46. Create a new array with two middle elements from an even-length array
void middle_elements(int arr[], int size, int result[]) {
    result[0] = arr[size / 2 - 1];
    result[1] = arr[size / 2];
}

// 47. Combine two arrays of length 3 into one
void combine_arrays(int arr1[], int arr2[], int size, int result[]) {
    for (int i = 0; i < size; i++) {
        result[i] = arr1[i];
        result[size + i] = arr2[i];
    }
}

// 48. Swap first and last elements of an array
void swap_first_last(int arr[], int size, int result[]) {
    for (int i = 0; i < size; i++) {
        result[i] = arr[i];
    }
    result[0] = arr[size - 1];
    result[size - 1] = arr[0];
}

// 49. Middle elements from the array
void middle_elements(int arr[], int size, int result[]) {
    result[0] = arr[size / 2 - 1];
    result[1] = arr[size / 2];
    result[2] = arr[size / 2 + 1];
}

// 50. Largest among first, middle, last
int largest_of_three(int arr[], int size) {
    int first = arr[0];
    int middle = arr[size / 2];
    int last = arr[size - 1];
    if (first >= middle && first >= last) return first;
    if (middle >= first && middle >= last) return middle;
    return last;
}

// 51. Count even elements
int count_even(int arr[], int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) count++;
    }
    return count;
}

// 52. Sum except 17
int sum_except_17(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] != 17) sum += arr[i];
    }
    return sum;
}

// 53. Sum except sequences starting with 5 followed by 6
int sum_except_56(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == 5 && i + 1 < size && arr[i + 1] == 6) {
            i++; // Skip next element
        } else {
            sum += arr[i];
        }
    }
    return sum;
}

// 54. Contains 5 next to 5
bool contains_5_next_to_5(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] == 5 && arr[i + 1] == 5) return true;
    }
    return false;
}

// 55. Contains 5's and 7's
bool contains_5_and_7(int arr[], int size) {
    bool has5 = false, has7 = false;
    for (int i = 0; i < size; i++) {
        if (arr[i] == 5) has5 = true;
        if (arr[i] == 7) has7 = true;
    }
    return has5 && has7;
}

// 56. Sum of 5's is exactly 15
bool sum_of_5_is_15(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == 5) sum += arr[i];
    }
    return sum == 15;
}

// 57. Count 3's greater than 5's
bool count_3_greater_than_5(int arr[], int size) {
    int count3 = 0, count5 = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == 3) count3++;
        if (arr[i] == 5) count5++;
    }
    return count3 > count5;
}

// 58. Contains 3 or 5
bool contains_3_or_5(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == 3 || arr[i] == 5) return true;
    }
    return false;
}

// 59. Contains no 3 or 5
bool contains_no_3_or_5(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == 3 || arr[i] == 5) return false;
    }
    return true;
}

// 60. Contains adjacent 3's or 5's
bool contains_adjacent_3_or_5(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if ((arr[i] == 3 && arr[i + 1] == 3) || (arr[i] == 5 && arr[i + 1] == 5)) {
            return true;
        }
    }
    return false;
}

// 61. Two 5's next to each other or separated by one element
bool contains_5_pair(int arr[], int size) {
    for (int i = 0; i < size - 2; i++) {
        if (arr[i] == 5 && (arr[i + 1] == 5 || arr[i + 2] == 5)) return true;
    }
    return false;
}

// 62. 3 followed by 5
bool contains_3_then_5(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] == 3) {
            for (int j = i + 1; j < size; j++) {
                if (arr[j] == 5) return true;
            }
        }
    }
    return false;
}

// 63. Two consecutive evens or odds
bool contains_two_consecutive_evens_or_odds(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if ((arr[i] % 2 == 0 && arr[i + 1] % 2 == 0) || 
            (arr[i] % 2 != 0 && arr[i + 1] % 2 != 0)) {
            return true;
        }
    }
    return false;
}

// 64. Five 5's with no adjacent
bool five_5s_no_adjacent(int arr[], int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == 5) {
            count++;
            if (i + 1 < size && arr[i + 1] == 5) return false;
        }
    }
    return count == 5;
}

// 65. Every 5 is next to another 5
bool every_5_next_to_another_5(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == 5) {
            if ((i > 0 && arr[i - 1] == 5) || (i < size - 1 && arr[i + 1] == 5)) {
                continue;
            }
            return false;
        }
    }
    return true;
}

// 66. Same elements at start and end
bool same_elements_at_start_and_end(int arr[], int size) {
    int n = arr[0];
    for (int i = 0; i < size / 2; i++) {
        if (arr[i] != arr[size - i - 1]) {
            return false;
        }
    }
    return true;
}

// 67. Three increasing adjacent numbers
bool contains_three_increasing_adjacent(int arr[], int size) {
    for (int i = 0; i < size - 2; i++) {
        if (arr[i] + 1 == arr[i + 1] && arr[i + 1] + 1 == arr[i + 2]) {
            return true;
        }
    }
    return false;
}

// 68. Shift left
void shift_left(int arr[], int size, int result[]) {
    for (int i = 0; i < size - 1; i++) {
        result[i] = arr[i + 1];
    }
    result[size - 1] = arr[0];
}

// 69. Elements before 5
void elements_before_5(int arr[], int size, int result[], int *new_size) {
    int i;
    for (i = 0; i < size && arr[i] != 5; i++) {
        result[i] = arr[i];
    }
    *new_size = i;
}

// 70. Elements after 5
void elements_after_5(int arr[], int size, int result[], int *new_size) {
    int i, j = 0;
    for (i = 0; i < size; i++) {
        if (arr[i] == 5) {
            break;
        }
    }
    for (int k = i + 1; k < size; k++) {
        result[j++] = arr[k];
    }
    *new_size = j;
}

// 71. Shift zeros to the left
void shift_zeros_to_left(int arr[], int size, int result[]) {
    int j = size - 1;
    for (int i = size - 1; i >= 0; i--) {
        if (arr[i] != 0) {
            result[j--] = arr[i];
        }
    }
    while (j >= 0) {
        result[j--] = 0;
    }
}

// 72. Replace 5 with 0 and shift zeros to right
void replace_5_with_0_shift_right(int arr[], int size, int result[]) {
    int temp[size], j = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == 5) {
            temp[j++] = 0;
        } else {
            temp[j++] = arr[i];
        }
    }
    int zero_count = 0, k = 0;
    for (int i = 0; i < size; i++) {
        if (temp[i] == 0) {
            zero_count++;
        } else {
            result[k++] = temp[i];
        }
    }
    while (zero_count-- > 0) {
        result[k++] = 0;
    }
}

// 73. Shift even numbers before odd
void shift_even_before_odd(int arr[], int size, int result[]) {
    int even_idx = 0, odd_idx = size - 1, temp[size];
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            temp[even_idx++] = arr[i];
        } else {
            temp[odd_idx--] = arr[i];
        }
    }
    for (int i = 0; i < size; i++) {
        result[i] = i < even_idx ? temp[i] : temp[size - i + even_idx - 1];
    }
}

// 74. Each element greater or equal to the previous one
bool is_non_decreasing(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        if (arr[i] < arr[i - 1]) return false;
    }
    return true;
}

// 75. Two 15's next to each other
bool two_15s_next_to_each_other(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] == 15 && arr[i + 1] == 15) {
            return true;
        }
    }
    return false;
}

int main() {
    // Test cases for functions can be added here.
    return 0;
}
