#include<stdio.h>
/* basic examples - 1 */
int main(){
    int x , y ;
    printf("iki sayı giriniz : ");
    scanf("%d %d" , &x , &y );
    if(x == y ){
        printf("bu iki sayı aynı olduğu için sonuç : %d \n" , 6*x );
    }
    else{
        printf("bu iki sayının toplamı: %d \n" ,( x + y));
    }
  return 0;
}


#include <stdio.h>
/* basic examples - 2*/
int main(){
    int x ;
    printf("bir sayı giriniz : ");
    scanf("%d" ,&x );
    if (x > 51){
        printf("farkın 3 katı : %d \n" , (x - 51) * 3);
    }
    else{
        printf("girilen sayı 51'den küçüktür.\n");
    }
}


#include <stdio.h>
/* basic examples - 3*/
int main(){
    int x , y;
    printf("iki sayı giriniz : ");
    scanf("%d %d" ,&x ,&y);
    if(x == 30){
        printf("True\n");
    }
    else if (y == 30){
        printf("True\n");
    }
    else if((x + y ) == 30){
        printf("True\n");
    }
    else{
        printf("False\n");
    }
}


#include <stdio.h>
/* basic examples - 4 */
int main() {
    int x;
    printf("Bir sayı gir: ");
    scanf("%d", &x);

    if (x == 90 || x == 110 || x == 190 || x == 210) {
        printf("True\n");
    } else {
        printf("False\n");
    }
    return 0;
}


#include <stdio.h>
/* basic examples - 5 */
int main(){
    int x ;
    printf("bir sayı giriniz : ");
    scanf("%d" , &x);
    if( x < 0){
        printf("lütfen pozitif bir sayı giriniz.\n");
    }
    else if( (x%3 == 0) || (x%7 == 0)){
        printf("True\n");
    }
    else{
        printf("False\n");
    }
}


#include<stdio.h>
/* basic examples - 6*/
int main(){
    int x ,y ;
    printf("iki sıcaklık degeri giriniz : ");
    scanf("%d %d" ,&x ,&y);
    if ((x < 0) || (y > 100)){
        printf("True\n");
    }
    else if ((y < 0) || (x > 100)){
        printf("True\n");
    }
    else {
        printf("False\n");
    }
}


#include<stdio.h>
/* basic examples - 7*/
int main(){
    int x ;
    printf("Bir sayı giriniz: ");
    scanf("%d" , &x);
    if((x > 99) && (x<201)){
        printf(" %d istenilen aralıkta bulunur.\n" , x);
    }
    else{
        printf("%d istenilen aralıkta bulunmuyor.\n" , x);
    }
}


#include<stdio.h>
/* basic examples - 8 */
int main(){
    int x=0 ,y=0, z=0;
    printf("3 sayı giriniz: ");
    scanf("%d %d %d" , &x , &y, &z);
    if((20 < x  && x< 50 ) || (20 < y && y < 50) || (20 < z && z < 50)){
        printf("True\n");
    }else{
        printf("False\n");
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 10 */
int main(){
    int x = 0 , y= 0;
    printf("enter two numbers:");
    scanf("%d %d" , &x ,&y );
    if(x == y){
        printf("0");
    }
    else if((100  - x ) < (100 - y)){
        printf("the number closest to a hundred: %d" , x);
    }
    else{
        printf("the number closest from a hundred : %d" , y);
    }
    return 0;
}


#include<stdio.h>
/*Basic examples - 11*/

int main(){
    int x=0 , y=0 ;
    printf("enter two number:");
    scanf("%d %d ", &x  , &y);
    if ( 40<= x && x <= 50 && 40 <= y && y <= 50){
        printf("these numbers are both in the range  40 to 50 inclusive");
    }
    else if(50 <= x && x <= 60 && 50 <= y && y <= 60){
        printf("these numbers are both in the range 50 to 60 inclusive");
    }
    else{
        printf("these numbers are not both in the range 40 to 60 inclusive ");
    }
    return 0;
}

#include<stdio.h>
/* Basic examples - 12 */
int main(){
    int x=0 , y=0 ;
    printf("enter two numbers: ");
    scanf("%d %d" , &x , &y);
    if((20 < x && x<30) || 20 <y && y <30){
        if(x>y){
            printf("the largest number is %d" , x);
        }
        else{
            printf("the largest number is %d" , y);
        }
    }
    else{
        printf("the numbers are not in the range");
    }
     return 0;  
}


