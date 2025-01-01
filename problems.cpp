#include <iostream>
#include<vector>
#include<string>
#include <algorithm>

using namespace std;
//problem 1. Two Sum
vector<int> twoSum(vector<int>& nums, int target) {
    int temp,i,k;
    vector<int> arr;
    arr.push_back(-1);
    arr.push_back(-1);
    for (i = 0; i < nums.size(); ++i) {
        temp = target - nums[i];
        for (k = i + 1; k < nums.size(); ++k) {
            if (temp == nums[k]) {
                arr[0] = i;
                arr[1] = k;
                return arr;
            }
        }
        
    }
    return {};
}

//problem 3. Longest Substring Without Repeating Characters
int lengthOfLongestSubstring(string s) {
        string temp1 = "";
        int temp2 = 0;
        bool isSame;
        for (int i = 0; i < s.length(); ++i) {
            temp1 = s[i];
            for (int j = i + 1; j < s.length(); ++j) {
                for (int k = 0; k < temp1.length(); ++k) {
                if (temp1[k] != s[j]) {
                isSame = true;
                }
                else {
                    isSame = false;
                    break;
            }
        }
        if (isSame) {
            temp1 += s[j];
        }
        else {                
            
            break;
        }
            
    }
    if (temp2 < temp1.length()) {
        temp2 = temp1.length();
    }
}
return temp2;
    }

//problem 4. Median of Two Sorted Arrays çalışıyor
double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    vector<int> merged;//bize verilen vektörlerin birleştirilmiş hallerini tutuyor
    int indexOfNums1 = 0,indexOfNums2 = 0,temp;
    //indexleri tutan int değişkenler ve karşılaştırmada işimşze yaricak değişken
    //döngü iki vektörden birinin incelencek indexi kalmayınca bitiyor
    while(indexOfNums1 < nums1.size() && indexOfNums2 < nums2.size()){
        if(nums1[indexOfNums1] > nums2[indexOfNums2]){
            temp = nums2[indexOfNums2++];
        }
        else if(nums1[indexOfNums1] < nums2[indexOfNums2]){
            temp = nums1[indexOfNums1++];
        }
        //bu iki if bloğu küçük olanı sayıyı temp değişkenine atıyor
        //elemanı küçük olan vektörün indexi de atamadan sonra bir artırılıyor 
        else{
            temp = nums1[indexOfNums1++];
            indexOfNums2;
        }
        //bu else de elemanlar eşitse diye eşit olunca ikisinşn de indexini artırıyoruz.
        merged.push_back(temp);
        //en son temp değerini de merged'e ekliyoruz.
    }
    if(indexOfNums2 + 1> nums2.size()){
        merged.insert(merged.end(),nums1.begin() + indexOfNums1,nums1.end());
    }
    else if(nums1.size() < indexOfNums1 + 1){
        merged.insert(merged.end(),nums2.begin() + indexOfNums2,nums2.end());
    }
    //bu if else bloğu incelemesi bitmeyen vektörün kalan kısmını merged'e ekliyor.
    //kalan kısmı direk eklememizin sebebi bu kısımdaki elemanların
    // tamamı karşılaştırmadan ötürü zaten merged'den büyük
    if(merged.size() % 2 == 0){//merged çiftse
        return (merged[(merged.size() / 2) - 1] + merged[(merged.size() / 2)]) * 1.0/ 2.0;
    }
    else{//tekse
        return (merged[((merged.size() + 1) / 2) - 1])*1.0;
    }
    //bu blok da medyanı bulmak için
}
// int begin = 0,end = 1;
//     string longest = "",reversed;
//     while(begin < s.length()- 1){
//         reversed = s.substr(begin,end);
//         reverse(reversed.begin(),reversed.end());
//         if(longest.length() < end && s.substr(begin,end) == reversed){
//             longest = s.substr(begin,end);
//         }
//         if(end == s.length() - begin){
//             begin++;
//             end = 1;
//         }
//     }
//     return longest;

/* BAŞARISIZ BİR DENEME*/
// string longestPalindrome(string s) {
//     int startIndex = 0,lengthOfsub = 1;
//     string reversed,longest = "";
//     while (startIndex <s.length())
//     {
//         if(lengthOfsub > (s.length() - startIndex)){
//             lengthOfsub = 1;
//             startIndex++;
//             if(longest.length() > (s.length() - startIndex)){
//                 break;
//             }
//         }
//         reversed = s.substr(startIndex,lengthOfsub);
//         reverse(reversed.begin(),reversed.end());
//         if(reversed == s.substr(startIndex,lengthOfsub) && reversed.length() > longest.length()){
//             longest = reversed;
//             cout<<longest<<endl;
//         }
//         lengthOfsub++;
//     }
//     return longest;
// }

//5. Longest Palindromic Substring 142 caseden 140 tanesini geçti
//time limit exceeded hatası veriyor yani galiba algoritma becerimi geliştirmem gerek
string longestPalindrome(string s) {
    int n = s.length();
    if (n == 0) return "";
    
    // DP tablosu, dp[i][j] true ise, s[i..j] palindromdur
    vector<vector<bool>> dp(n, vector<bool>(n, false));
    string longest = "";
    
    // Tüm tek karakterli dizeler palindromdur
    for (int i = 0; i < n; ++i) {
        dp[i][i] = true;
        longest = s[i];
    }

    // İki karakterli palindromları kontrol et
    for (int i = 0; i < n - 1; ++i) {
        if (s[i] == s[i + 1]) {
            dp[i][i + 1] = true;
            longest = s.substr(i, 2);
        }
    }

    // Daha uzun substringleri kontrol et
    for (int len = 3; len <= n; ++len) {
        for (int i = 0; i <= n - len; ++i) {
            int j = i + len - 1; // Alt stringin bitiş noktası
            if (s[i] == s[j] && dp[i + 1][j - 1]) {
                dp[i][j] = true;
                longest = s.substr(i, len);
            }
        }
    }

    return longest;
}

int main(){
    string a = "abcbcbbb";
    cout<<longestPalindrome(a);
    return 0;
}