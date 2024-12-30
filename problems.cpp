#include <iostream>
#include<vector>

using namespace std;
    // while(indexOfNums1 <= nums1.size() && indexOfNums2 <= nums2.size()){
    //     if(nums1[indexOfNums1] < nums2[indexOfNums2]){
    //         temp = nums1[indexOfNums1++];
    //     }
    //     else{
    //         temp = nums2[indexOfNums2++];
    //     }
    //     merged.push_back(temp);
    // }
    // if(indexOfNums1 > nums1.size()){
    //     merged.insert(merged.begin(),nums2.begin() + indexOfNums2,nums2.end());
    // }
    // else if(indexOfNums2 > nums2.size()){
    //     merged.insert(merged.begin(),nums1.begin() + indexOfNums1,nums1.end());
    // }
    // for(int i:merged){
    //     cout<<i<<"   ";
    // }
    // return (merged.size() % 2 == 0) ? merged[merged.size() / 2]/2 + merged[(merged.size() / 2) + 1]/2:merged[(merged.size()+1) / 2];

double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    vector<int> merged;
    int index1 = 0,index2 = 0,temp;
    while(index1 < nums1.size() && index2 < nums2.size()){
        if(nums1[index1] > nums2[index2]){
            temp = nums2[index2++];
        }
        else if(nums1[index1] < nums2[index2]){
            temp = nums1[index1++];
        }
        else{
            temp = nums1[index1++];
            index2;
        }
        merged.push_back(temp);
    }
    if(index2 + 1> nums2.size()){
        merged.insert(merged.end(),nums1.begin() + index1,nums1.end());
    }
    else if(nums1.size() < index1 + 1){
        merged.insert(merged.end(),nums2.begin() + index2,nums2.end());
    }
    // for(int k:merged){
    //     cout<<k<<"  ";
    // }
    if(merged.size() % 2 == 0){
        //cout<<merged[(merged.size() / 2) - 1]<<endl<<merged[(merged.size() / 2)];
        return (merged[(merged.size() / 2) - 1] + merged[(merged.size() / 2)]) * 1.0/ 2.0;
    }
    else{
        return (merged[((merged.size() + 1) / 2) - 1])*1.0;
    }
}

int main(){
    vector<int> a = {1,2},b = {3,4};
    double x = findMedianSortedArrays(b,a);
    cout<<x;
    // vector<int> a = {1,2,3,4,5,6},b = {4,5,6,7,8,9};
    // a.insert(a.end(),b.begin() + 3,b.end());
    // for (int i : a)
    //     cout << i << " ";

    return 0;
}