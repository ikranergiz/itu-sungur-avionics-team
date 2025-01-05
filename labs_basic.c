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