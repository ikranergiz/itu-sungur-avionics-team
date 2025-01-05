include<stdio.h>
/* Basic examples - 13 */
int main(){
    int x=0;
    do{
    printf("pozitif 2 basamaklı bir sayı giriniz:");
    scanf("%d" , &x);
     if((x < 10 || x>99)){
        printf("hatalı giriş yaptınız\n");
     }
    }
    while ((x < 10 || x>99) );
    if(x/10 == x % 10){
        printf("the last digits are the same\n");
    }else{
        printf("the last digits are not the same\n");
    }
    return 0;
    }


#include<stdio.h>
/* Basic examples - 14 */
int main(){
    int n=0 , y = 0 ;
    printf("Kaç elemanlı bir dizi girmek istiyorsunuz : ");
    scanf("%d", &n);
    int array[n];
    printf("bir sayı dizisi giriniz:");
    for (int i = 0; i < n; i++){
        scanf("%d", &array[i]);
    }
    for(int i=0 ; i < n-2; i++){
        if(array[i]==1 && array[i+1] == 2 && array[i+2] == 3){
            y =1;
            break;
        }
    }
    if (y == 1){
        printf("dizi ardısık 1,2,3 elemanlarını içeriyor\n");
    }else{
            printf("dizi ardısık 1,2,3 elemanlarını içermiyor\n");
    }    
    return 0;
    }


#include<stdio.h>
/* Basic examples - 15 */
int main(){
    int n=0 , y = 0 ;
    printf("Kaç elemanlı bir dizi girmek istiyorsunuz : ");
    scanf("%d", &n);
    int array[n];
    printf("bir sayı dizisi giriniz:");
    for (int i = 0; i < n; i++){
        scanf("%d", &array[i]);
    }
    for(int i=0 ; i < n-2; i++){
        if(array[i]==5 && array[i+1] == 6){
            y++;
        }
    }
    if(y>0){
        printf("Bu dizide ardışık 5 ve 6 sayıları %d defa var.\n", y);
    }else{
        printf("Bu dizide ardışık 5 ve 6 sayıları yok.\n");
    }
    return 0;
    }


#include<stdio.h>
/* Basic examples - 16 */
int main(){
    int n=0 , y = 0 ;
    printf("Kaç elemanlı bir dizi girmek istiyorsunuz : ");
    scanf("%d", &n);
    int array[n];
    printf("bir sayı dizisi giriniz:");
    for (int i = 0; i < n; i++){
        scanf("%d", &array[i]);
    }
    for(int i=0 ; i < n-2; i++){
        if(array[i]==array[i+1] && array[i+1]== array[i+2] ){
            y=1 ;
            break;
        }
    }
    printf("%d\n",y);
    return 0;
}


#include<stdio.h>
/* Basic examples - 17 */
int main(){
    int number1 , number2 , sum;
    printf("enter two numbers:");
    scanf("%d %d",&number1,&number2);
    sum = number1 + number2;
    if(10 <= sum && sum <= 20){
        printf("30 \n");
    }else{
        printf("%d \n" , sum);
    }
    return 0;
    }


#include<stdio.h>
/* Basic examples - 18 */
int main(){
    int number1 , number2 , sum, difference;
    printf("enter two numbers:");
    scanf("%d %d",&number1,&number2);
    sum = number1 + number2;
    difference = number1 - number2;
    if(sum == 5 || difference == 5 || number1 == 5 || number2 == 5|| difference == -5){
        printf("1\n");
    }else{
        printf("0\n");
    }
    return 0;
    }


#include<stdio.h>
#include<math.h> 
/* Basic examples - 19 */
int main(){
    float  number = 0.0 , remainder = 0.0;
    printf("enter a number:");
    scanf("%f", &number);
    remainder = fmod(number, 13);
    if(remainder == 0|| remainder == 1){
        printf("1\n");
    }else{
        printf("0\n");
    }  
    return 0;
    }


#include<stdio.h>
#include<math.h> 
/* Basic examples - 20 */
int main(){
    float  number = 0.0 , remainder1 = 0.0, remainder = 0.0;
    printf("enter a number:");
    scanf("%f", &number);
    remainder1 = fmod(number, 7);
    remainder = fmod(number, 3);
    if(remainder ==  remainder1){
        printf("0\n");
    }else{
        printf("1\n");
    }  
    return 0;
    }


#include<stdio.h>
#include<math.h> 
/* Basic examples - 21 */
int main(){
    float  number = 0.0 , remainder1 = 0.0;
    printf("enter a number:");
    scanf("%f", &number);
    remainder1 = fmod(number, 10);
    if(remainder1 <= 2){
        printf("1\n");
    }else{
        printf("0\n");
    }  
    return 0;
    }


#include<stdio.h>
#include<math.h> 
/* Basic examples - 22 */
int main(){
    int number =0 , number1 = 0, sum = 0;
    printf("Enter two number: ");
    scanf("%d %d", &number, &number1);
    sum = number + number1 ;
    if(10 <= sum && sum <= 20){
        printf("18");
    }else{
        printf("%d\n" , sum );
    }
    return 0;
    }


#include<stdio.h>
/* Basic examples - 23 */
int main(){
    int number =0 , number1 = 0, number2 = 0;
    printf("Enter three numbers: ");
    scanf("%d %d %d", &number, &number1 , &number2);
    if(number1+number2 == number || number+number1 == number2 || number+number2 == number1){
        printf("1\n");
    }else{
        printf("0\n");
    }
    return 0;
    }


#include<stdio.h>
/* Basic examples - 24 */
int main(){
    int number =0 , number1 = 0, number2 = 0;
    printf("Enter three numbers: ");
    scanf("%d %d %d", &number, &number1 , &number2);
    if(number1>number && number1<number2){
        printf("1\n");
    }else{
        printf("0\n");
    }
    return 0;
    }


#include<stdio.h>
/* Basic examples - 25 */
int main(){
    int n = 0 , x = 0;
    printf("kac sayı girilecek:");
    scanf("%d",&n);
    int array[n], dizi[n];
    printf("sayıları giriniz:");
    for(int i=0;i<n;i++){
        scanf("%d",&array[i]);
    }
    for (int k= 0 ; k < n ; k++){
        dizi[k] = array[k] %10;        
    }
    for(int j=0; j<n; j++){
        if(dizi[j] == dizi[0]){
            x++;
        }
    }
    if( x == n){
        printf("1\n");
    }else{
        printf("0\n");
    }
    return 0;
    }


#include<stdio.h>
/* Basic examples - 26 */
int main(){
    int array[3] , y=0;
    printf("enter three numbers: ");
    for(int i=0; i<3; i++){
        scanf("%d", &array[i]);
    }
    for(int i=0; i<3; i++){
       if(array[i]>=20){
            y++;
       }  
    }
    if(y>=2){
        printf("1\n");
    }
    else{
        printf("0\n");
    }
    return 0;
    }


#include<stdio.h>
/* Basic examples - 27 */
int main(){
    int x=0 , y=0;
    printf("enter two numbers: ");
    scanf("%d %d", &x, &y);
    if(x % 5 == y % 5){
        if(x != y){
            if(x < y){
                printf("%d\n", x);
            }else{
            printf("%d\n" , y);
             }
        }else{
            printf("0\n");
        }
    }else if(x > y){
        printf("%d\n", x);
    }else{
        printf("%d\n", y);
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 28 */
int main(){
    int number1 , number2 ;
    do{
    printf("enter two numbers between 1 and 99:");
    scanf("%d %d" , &number1 , &number2);
    if(number1 <= 10 || number1 >= 99 || number2 <= 10 || number2 >= 99){
        printf("Incorrect entry made!\nPlease ");
    }
    }while(number1 <= 10 || number1 >= 99 || number2 <= 10 || number2 >= 99);
    if(number1 / 10 == number2 / 10 ||number1 / 10 == number2 % 10 || number1 % 10 == number2 / 10 || number1 % 10 == number2 % 10){
      printf("1 \n");  
    }else{
        printf("0 \n");
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 29 */
int main(){
    int number1 , number2 , number3;
    printf("enter three numbers: ");
    scanf("%d %d %d", &number1, &number2, &number3);
    if( number1 == number2){
        printf("%d\n" , number3);
    }else{
        printf("%d\n" , number1 + number2 + number3);
    }   
    return 0;
}


#include<stdio.h>
/* Basic examples - 30 */
int main(){
    int array[3] , sum = 0;
    printf("enter three numbers: ");
    for(int i = 0; i < 3; i++){
        scanf("%d", &array[i]);
    }
    for(int i = 0; i < 3; i++){
       if(array[i] != 13){
        sum += array[i];      
        }
    }
    printf("%d\n", sum);
    return 0;
}


#include<stdio.h>
/* Basic examples - 31 */
int main(){
    int array[3] , sum = 0;
    printf("enter three numbers: ");
    for(int i = 0; i < 3; i++){
        scanf("%d", &array[i]);
    }
    for(int i = 0; i < 3; i++){
       if(array[i] == 13 || array[i] == 17){
        sum += array[i];      
        }else if(10 <= array[i] && array[i] <= 20){
            sum += 0;
        }else{
            sum += array[i];
        }
    }
    printf("%d\n", sum);
    return 0;
}


#include<stdio.h>
/* Basic examples - 32 */
int main(){
    int number1= 0 , number2 = 0 , x=0  , y = 0;
    printf("Enter two numbers:");
    scanf("%d %d",&number1,&number2);
    x = 13 - number1;
    y = 13 - number2;
    if(x < 0 && y < 0){
        printf("0\n");
    }else if(x < 0){
        printf("%d\n",number2);
    }else if(y < 0){
        printf("%d\n",number1);
    }else{
        if(x < y){
            printf("%d\n",number1);
        }else{
            printf("%d\n",number2);
        }
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 33 */
int main(){
    int a , b , c;
    printf("Enter three numbers:");
    scanf("%d %d %d", &a, &b, &c);
    if(a > b && a > c){
       if(b > c){
           if(a -b == b - c){
                printf("1\n");
           }else{
             printf("0\n");
           }
        }else{
            if(a -b == b - c){
                printf("1\n");
            }else{
                printf("0\n");
            }
        }
    }else if(b > a && b > c){
       if(a > c){
           if(a -b == b - c){
                printf("1\n");
           }else{
             printf("0\n");
           }
        }else{
            if(a -b == b - c){
                printf("1\n");
            }else{
                printf("0\n");
            }
        }
    }else if(c > a && c > b){
       if(a > b){
           if(a -b == b - c){
                printf("1\n");
           }else{
             printf("0\n");
           }
        }else{
            if(a -b == b - c){
                printf("1\n");
            }else{
                printf("0\n");
            }
        }
    }
    return 0;
}
    

#include<stdio.h>
/* Basic examples - 34 */
int main(){
    int n;
    printf("dizi kac elamanlı olsun: ");
    scanf("%d", &n);
    int dizi[n];
    printf("dizi elemanlarını giriniz: ");
    for(int i=0; i<n; i++){
        scanf("%d", &dizi[i]);
    }
    if(dizi[0] == dizi[n-1]){
        printf("1\n");
    }else{
        printf("0\n");
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 35 */
int main(){
    int n= 0 , i= 0;
    printf("birinci dizi kac elamanlı olsun: ");
    scanf("%d", &n);
    printf("ikinci dizi kac elamanlı olsun: ");
    scanf("%d", &i);
    int dizi1[n], dizi2[i];
    printf("birinci dizinin elemanlarını giriniz: ");
    for(int k=0; k<n; k++){
        scanf("%d", &dizi1[k]);
    }
    printf("ikinci dizinin elemanlarını giriniz: ");
    for(int j=0; j<i; j++){
        scanf("%d", &dizi2[j]);
    }
    if(dizi1[0] == dizi2[0] || dizi1[n-1] == dizi2[i-1]){
        printf("1\n");
    }else{
        printf("0\n");
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 36 */
int main(){
    int n= 0, sum = 0;
    printf("dizi kac elamanlı olsun: ");
    scanf("%d", &n);
    int dizi[n];
    printf("dizinin elemanlarını giriniz: ");
    for(int k=0; k<n; k++){
        scanf("%d", &dizi[k]);
    }
    for(int i=0; i<n; i++){
        sum += dizi[i];
    }
    printf("dizinin elemanlarının toplamı: %d\n", sum);
    return 0;
}


#include<stdio.h>
/* Basic examples - 37 */
int main(){
    int dizi[4], new_dizi[4];
    printf("dizinin elemanlarını giriniz: ");
    for(int k=0; k<4; k++){
        scanf("%d", &dizi[k]);
    }
    for(int i=0; i < 3; i++){
        new_dizi[i] = dizi[i+1];
    }
    new_dizi[3] = dizi[0];
    printf("Elements in new array are: ");
    for(int j=0; j<4; j++){
        printf("%d ", new_dizi[j]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 38 */
int main(){
    int dizi[5], new_dizi[5];
    printf("dizinin elemanlarını giriniz(5 eleman): ");
    for(int k=0; k<5; k++){
        scanf("%d", &dizi[k]);
    }
    for(int i=0; i < 5; i++){
        new_dizi[i] = dizi[4 - i];
    }
    printf("Elements in new array are: ");
    for(int j=0; j<5; j++){
        printf("%d ", new_dizi[j]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 39 */
int main(){
    int dizi[5] = {10, 20, -30, -40, 3}, dizi2[5] = {10, 20, 30, 40, 30 }, new_dizi[2];
    new_dizi[0] = dizi[2];
    new_dizi[1] = dizi2[2];
    printf("Elements in new array are: ");
    for(int j=0; j<2; j++){
        printf("%d ", new_dizi[j]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 40 */
int main(){
    int dizi[5] = {10, 20, 30, 40, 50} , new_dizi[2];
    new_dizi[0] = dizi[0];
    new_dizi[1] = dizi[4];
    printf("Elements in new array are: ");
    for(int j=0; j<2; j++){
        printf("%d ", new_dizi[j]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 41 */
int main(){
    int dizi[2];
    printf("2 elelmanlı dizinin elelmanlarını giriniz: ");
    scanf("%d %d",&dizi[0],&dizi[1]);
    if(dizi[0] == 15||dizi[1] == 15 || dizi[0] == 20 || dizi[1] == 20){
        printf("1\n");
    }
    else{
        printf("0\n");
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 42 */
int main(){
    int dizi[2];
    printf("2 elelmanlı dizinin elelmanlarını giriniz: ");
    scanf("%d %d",&dizi[0],&dizi[1]);
    if(dizi[0] == 15||dizi[1] == 15 || dizi[0] == 20 || dizi[1] == 20){
        printf("0\n");
    }
    else{
        printf("1\n");
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 43 */
int main(){
    int n= 0 , y = 0 , x= 0 ;
    printf("Bu dizi kaç elemanlı olsun: ");
    scanf("%d",&n);
    int dizi[n];
    printf("Dizinin elemanlarını giriniz: ");
    for(int i = 0; i < n; i++){
        scanf("%d",&dizi[i]);
    }
    for(int i = 0; i < n; i++){
        if(dizi[i]== 10){
            x++;
        }else if(dizi[i]== 20){
            y++;
        }
    }
    if(x ==2 || y == 2){
        printf("1\n");
    }else{
        printf("\n0\n");
    }
    return 0;
}
    

#include<stdio.h>
/* Basic examples - 44 */
int main(){
    int array[3];
    printf("Bu dizinin elemanlarını giriniz: ");
    for(int i=0; i <3 ; i++){
        scanf("%d", &array[i]);
    }
    for(int j=0; j <2 ; j++){
        if(array[j] == 5 && array[j+1] == 7){
           array[j+1] = 1;
        }
    }
    for(int k=0; k <3 ; k++){
        printf("%d ", array[k]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 45 */
int main(){
    int array1[3], array2[3], sum1=0 , sum2=0 , i=0;
    printf("birinci dizinin elemanlarını giriniz: ");
    for(i=0; i <3 ; i++){
        scanf("%d", &array1[i]);
    }
    printf("ikinci dizinin elemanlarını giriniz: ");
    for(int k=0; k <3 ; k++){
        scanf("%d", &array2[k]);
    }
    for(int j=0; j <3 ; j++){
           sum1 += array1[j];
            sum2 += array2[j];  
    }
    if(sum1 > sum2){
        for(i=0; i <3 ; i++){
            printf("%d ", array1[i]);
        }
    }else if(sum1 == sum2){
        printf("iki dizinin toplamları eşit");
    }else{
        for(i=0; i <3 ; i++){
            printf("%d ", array2[i]);
        }
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 46 */
int main(){
    int x = 0, i = 0;
    do{printf("dizi uzunluğunu giriniz (çift bir sayı giriniz): ");
    scanf("%d", &x);
      if(x%2!=0){
        printf("Lütfen çift bir sayı giriniz.\n");
      }
    }while(x%2!=0);
    int array[x], newarray[2];
    printf("dizinin elemanlarını giriniz:");
    for(i=0; i<x; i++){
        scanf("%d" ,&array[i]); 
    }
    newarray[1] = array[x/2];
    newarray[0] = array[x/2-1];
    printf("Yeni dizi: %d %d \n" , newarray[0], newarray[1]);
    return 0;
}


#include<stdio.h>
/* Basic examples - 47 */
int main(){
    int array1[3], array2[3] , newarray[6] , i = 0;
    printf("birinci dizinin elemanlarını giriniz:");
    for(i=0 ; i<3; i++){
        scanf("%d" ,&array1[i]); 
    }
    printf("ikinci dizinin elemanlarını giriniz:");
    for(i=0 ; i<3; i++){
        scanf("%d" ,&array2[i]); 
    }
    for(i=0 ; i < 3 ; i ++){
            newarray[i] = array1[i];
            newarray[i+3] = array2[i];
    }
    printf("yeni dizi:");
    for(i= 0; i < 6 ; i++ ){
         printf(" %d" , newarray[i]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 48 */
int main(){
    int x = 0 ;
    do{
        printf("dizi uzunluğunu giriniz: ");
        scanf("%d", &x);
        if( x < 1 )
            printf("hatalı giriş yaptınız!\nlütfen 1 veya 1 den büyük bir ");
    }while( x < 1 );
    int dizi[x] , yenidizi[x];
    printf("dizinin elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
        scanf("%d", &dizi[i]);
    }
    yenidizi[x-1] = dizi[0];
    yenidizi[0] = dizi[x-1];
    for(int i = 1; i < x-1; i++){
        yenidizi[i] = dizi[i];
    }
    printf("yeni dizi: ");
    for(int i = 0; i < x; i++){
        printf("%d ", yenidizi[i]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 49 */
int main(){
    int x = 0 ;
    do{
        printf("dizi uzunluğunu giriniz: ");
        scanf("%d", &x);
        if( x < 2 )
            printf("hatalı giriş yaptınız!\nLütfen 2 veya 2 den büyük bir ");
    }while( x < 2 );
    int dizi[x] , yenidizi[3];
    printf("dizinin elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
        scanf("%d", &dizi[i]);
    }
    if(x % 2 == 0){
        yenidizi[0] = dizi[x/2 - 1];
        yenidizi[1] = dizi[x/2];
        yenidizi[2] = dizi[x/2 + 1];
    }else{
        yenidizi[0] = dizi[(x-3)/2];
        yenidizi[1] = dizi[(x - 1)/2];
        yenidizi[2] = dizi[(x + 1)/2 ];
    }
    printf("yeni dizi: ");
    for(int i = 0; i < 3; i++){
        printf("%d ", yenidizi[i]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 50 */
int main(){
    int x = 0 ;
    do{
        printf("dizi uzunlugunu giriniz(Tek sayı): ");
        scanf("%d", &x);
        if(x < 2){
            printf("hatalı giriş yaptınız!\nLütfen uzunlugu 2 den daha büyük bir \n");
        }
        else if( x % 2 == 0 ){
            printf("hatalı giriş yaptınız!\nLütfen uzunlugu tek sayılı bir ");
        }       
    }while( x % 2 == 0 || x < 2);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
        scanf("%d", &array[i]);
    }
    if(array[0] > array[(x - 1)/2] && array[0] > array[x - 1])
        printf("%d\n" , array[0]);
    else if(array[(x - 1)/2] > array[0] && array[(x - 1)/2] > array[x - 1])
        printf("%d\n", array[(x - 1)/2]);
    else
        printf("%d\n", array[x - 1]);
    return 0;
}


#include<stdio.h>
/* Basic examples - 51 */
int main(){
    int x = 0 , sum = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
        scanf("%d", &array[i]);
    }
    for(int i = 0; i < x; i++){
       if(array[i] % 2 == 0){
           sum ++;
       }
    }
    printf("%d\n" , sum);
    return 0;
}


#include<stdio.h>
/* Basic examples - 52 */
int main(){
    int x = 0 , sum = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
        scanf("%d", &array[i]);
    }
    for(int i = 0; i < x; i++){
       if(array[i] != 17){
           sum += array[i];
       }
    }
    printf("\n%d\n" , sum);
    return 0;
}


#include<stdio.h>
/* Basic examples - 54 */
int main(){
    int x = 0 , sum = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    if (x == 0) {
        printf("dizi bostur\n");
    }else{
    printf("Dizi elemanlarını giriniz: ");
        for(int i = 0; i < x; i++){
        scanf("%d", &array[i]);
        } 
        for(int i = 0; i < x-1; i++){
         if(array[i]== 5 && array[i+1] == 5){
             sum=1;
         }else{
             sum=0;
         }
        }
    printf("%d\n" , sum);
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 55 */
int main(){
    int x = 0 , sum = 0, y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x; i++){
    if(array[i]== 5){
        sum ++;
    }else if (array[i] == 7){
        y++;
     }
    }
    if(sum >0 && y > 0){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 56 */
int main(){
    int x = 0 , sum = 0 ;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x; i++){
    if(array[i]== 5){
        sum ++;
    }
    }
    if(sum == 3){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 57 */
int main(){
    int x = 0 , sum = 0, y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x; i++){
    if(array[i]== 5){
        sum ++;
    }else if(array[i] == 3){
        y ++;
    }
    }
    if(sum < y){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 58 */
int main(){
    int x = 0 , sum = 0, y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x; i++){
    if(array[i]== 5){
        sum ++;
    }else if(array[i] == 3){
        y ++;
    }
    }
    if(sum > 0 || y > 0){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 59 */
int main(){
    int x = 0 , sum = 0, y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x; i++){
    if(array[i]== 5){
        sum ++;
    }else if(array[i] == 3){
        y ++;
    }
    }
    if(sum > 0 || y > 0){
        printf("0\n");
    }else{
        printf("1\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 60 */
int main(){
    int x = 0 , sum = 0, y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x-1; i++){
    if(array[i]== 3 && array[i+1] == 3){
        sum ++;
    }else if(array[i] == 5 && array[i+1] == 5){
        y ++;
    }
    }
    if(sum > 0 || y > 0){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 61 */
int main(){
    int x = 0 , sum = 0, y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x-1; i++){
    if(array[i]== 5 && array[i+1] == 5){
        sum ++;
    }
    }
    for(int i =  0; i < x-2 ; i++){
        if(array[i] == 5 && array[i+2] == 5){
            y ++;
        }
    }
    if(sum > 0 || y > 0){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 62 */
int main(){
    int x = 0 , sum = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x-1; i++){
    if(array[i]== 3){
        for( int j = i+1; j < x; j++){
            if(array[j] == 5){
                sum++;
            }
        }
    }
    }
    if(sum > 0 ){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 63 */
int main(){
    int x = 0 , sum = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x-1; i++){
    if(array[i] % 2 == 0){
        if(array[i+1] % 2 == 0){
        sum ++;
        }
    }else if(array[i] % 2 != 0){
        if(array[i+1] % 2 != 0){
        sum ++;
        }
    }
    }
    if(sum > 0 ){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 64 */
int main(){
    int x = 0 , sum = 0, y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x-1; i++){
    if(array[i]  == 5){
        if(array[i+1] == 5){
        sum ++;
        }
    }
    for(int j = 0 ; j < x ; j++){
        if(array[j] == 5){
            y++;
        }
    }

    }
    if(sum == 0 && y > 4){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 65 */
int main(){
    int x = 0 , sum = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    for(int i = 0; i < x-1; i++){
    if(array[i]  == 5){
        if(array[i+1] == 5){
        sum ++;
        }
    }
    }
    if(sum > 0){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 66 */
int main(){
    int x = 0 , sum = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    } 
    if(array[0] == array[x-1] ){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    return 0;
}


#include<stdio.h>
/* Basic examples - 67 */
int main(){
    int x = 0 , sum = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    }
    for(int i = 0 ; i < x-2 ; i++){
        if(array[i] < array[i+1] && array[i+1] < array[i+2]){
                sum++;
        }
    }
    if(sum > 0 ){
        printf("1\n");
    }else{
        printf("0\n");
    } 
    
    return 0;
}


#include<stdio.h>
/* Basic examples - 68 */
int main(){
    int x = 0 ;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x] , newarray[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    }
    for(int i = 0 ; i < x-1 ; i++){
        newarray[i] = array[i+1];
    }
    newarray[x-1] = array[0];
    for(int i = 0 ; i < x ; i++){
        printf("%d ", newarray[i]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 69 */
int main(){
    int x = 0 , y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    }
    for(int i = 0 ; i < x ; i++){
       if(array[i] == 5){
           y = i;
           break;
       }
    }
    printf("Yeni dizi: ");
    if(y == 0){
        for(int i = 0 ; i < x ; i++){
            printf("%d ", array[i]);
        }
    }else{
        for(int k = 0 ; k < y ; k++){
            printf("%d ", array[k]);
        }
     }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 70 */
int main(){
    int x = 0 , y = 0;
    printf("dizi uzunlugunu giriniz: ");
    scanf("%d", &x);
    int array[x];
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0; i < x; i++){
    scanf("%d", &array[i]);
    }
    for(int i = 0 ; i < x ; i++){
       if(array[i] == 5){
           y = i;
           break;
       }
    }
    printf("Yeni dizi: ");
    if(y == 0){
        for(int i = 0 ; i < x ; i++){
            printf("%d ", array[i]);
        }
    }else{
        for(int i = y + 1 ; i < x ; i++){
            printf("%d ", array[i]);
        }
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 71 */
int main(){
    int x = 0 , y = 0 , z = 0;
    printf("Dizi uzunlugu giriniz: ");
    scanf("%d" , &x);
    int array[x] ,newarray1[x] ,newarray2[x] ;
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0 ; i < x ; i++){
        scanf("%d" , &array[i]);
    }
    for(int i= 0 ; i < x ; i++){
        if(array[i] == 0 ){
            newarray1[y]= array[i] ;
            y++; 
        }else{
            newarray2[z] = array[i];
            z++;
        }
    }
    printf("yeni dizi : ");
    for(int a = 0; a < y ; a++){
        printf("%d " , newarray1[a] );
    }
    for(int k = 0 ; k < z; k++){
        printf("%d " , newarray2[k]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 72 */
int main(){
    int x = 0 , y = 0 , z = 0;
    printf("Dizi uzunlugu giriniz: ");
    scanf("%d" , &x);
    int array[x] ,newarray1[x] ,newarray2[x] ;
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0 ; i < x ; i++){
        scanf("%d" , &array[i]);
    }
    for(int i= 0 ; i < x ; i++){
        if(array[i] == 5 ){
            array[i] = 0;
        }
    }
    for(int i= 0 ; i < x ; i++){
        if(array[i] == 0 ){
            newarray1[y] = array[i] ;
            y++; 
        }else{
            newarray2[z] = array[i];
            z++;
        }
    }
    printf("yeni dizi : ");
    for(int k = 0 ; k < z; k++){
        printf("%d " , newarray2[k]);
    }
    for(int a = 0; a < y ; a++){
        printf("%d " , newarray1[a] );
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 73 */
int main(){
    int x = 0 , sumeven = 0 , sumodd = 0;
    printf("Dizi uzunlugu giriniz: ");
    scanf("%d" , &x);
    int array[x], arrayeven[x] , arrayodd[x] ;
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0 ; i < x ; i++){
        scanf("%d" , &array[i]);
    }
    for(int i= 0 ; i < x ; i++){
        if(array[i] % 2 == 0){
            arrayeven[sumeven] = array[i];
            sumeven++;   
        }else{
            arrayodd[sumodd] = array[i];
            sumodd++;
        }
    }
    printf("yeni sıralama : ");
    for(int a = 0 ; a < sumeven ; a++ ){
        printf("%d ",arrayeven[a]);
    }
    for(int q = 0 ; q < sumodd ; q++){
        printf("%d " , arrayodd[q]);
    }
    printf("\n");
    return 0;
}


#include<stdio.h>
/* Basic examples - 74 */
int main(){
    int x = 0 , y = 0;
    printf("Dizi uzunlugu giriniz: ");
    scanf("%d" , &x);
    int array[x], arrayeven[x] , arrayodd[x] ;
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0 ; i < x ; i++){
        scanf("%d" , &array[i]);
    }
    for(int i= 0 ; i < (x-1) ; i++){
        if(array[i] < array[i+1] ){
            y++;   
        }
    }
    if(y == (x-1))
        printf("1\n");
    else{
        printf("0\n");
    }
    return 0;
}


#include<stdio.h>
/* Basic examples - 75 */
int main(){
    int x = 0 , y = 0;
    printf("Dizi uzunlugu giriniz: ");
    scanf("%d" , &x);
    int array[x], arrayeven[x] , arrayodd[x] ;
    printf("Dizi elemanlarını giriniz: ");
    for(int i = 0 ; i < x ; i++){
        scanf("%d" , &array[i]);
    }
    for(int i= 0 ; i < (x-1) ; i++){
        if(array[i] == 15 && array[i+1] ==15 ){
            y++; 
            break;  
        }
    }
    if(y > 0)
        printf("1\n");
    else{
        printf("0\n");
    }
    return 0;
}
