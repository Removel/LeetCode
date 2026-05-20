#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <set>
using namespace std;



class Solution {
public:
//方法一：时间复杂度：O(n)
    int longestConsecutive1(vector<int>& nums) {
        unordered_map <int,int> record;
        int size=nums.size();
        for(int i=0;i<size;++i){
            int head=record.find(nums[i]-1)==record.end()?0:record[nums[i]-1];
            int tail=record.find(nums[i]+1)==record.end()?0:record[nums[i]+1];
            if(record.find(nums[i])==record.end()){
            record[nums[i]]=head+tail+1;
            record[nums[i]-head]=record[nums[i]];
            record[nums[i]+tail]=record[nums[i]];    
            }
        }
        int max=0;
        for(auto i=record.begin();i!=record.end();++i){
            if(max<i->second)max=i->second;
        }
        return max;
    }
// 方法一的另一种写法：
    int longestConsecutive(vector<int>& nums) {
        // 使用set去重
        unordered_set<int> rec;
        for(auto num: nums){
            rec.insert(num);
        }
        // 记录全局最长连续序列长度
        int globalSize=0;
        // 遍历set，如果当前数字的前一个数字不存在，说明当前数字可能是一个连续序列的起点
        // 从当前数字开始，向后查找连续的数字，直到找不到为止，记录当前连续序列的长度，并更新全局最长长度
        for(auto num:rec){
            if(!rec.count(num-1)){
                int currentSize = 1;
                int currentNum = num;
                while(rec.count(currentNum+1)){
                    currentNum ++;
                    currentSize++;
                }
                globalSize = max(globalSize,currentSize);
            }
        }
        // 返回全局最长连续序列长度
        return globalSize;
    }

//方法二：时间复杂度：O(nlogn),不推荐使用，因为是暴力解法，在n<=10的时候会比上面的快
//但是在力扣上时间更快???    
int longestConsecutive2(vector<int>& nums) {
    if(nums.size()==0)return 0;
    sort(nums.begin(),nums.end());
    auto last = unique(nums.begin(), nums.end());
    nums.erase(last, nums.end());
    // for(int i=0;i<nums.size();++i){
    //     cout<<nums[i]<<" ";
    // }
    // cout<<endl;
    int maxlength=1;
    int nowsize=1;
    for(int i=0;i<nums.size()-1;++i){
       if(nums[i]==nums[i+1]-1){
            nowsize++; 
            maxlength=max(nowsize,maxlength);
        }else {
           
            nowsize=1;
        }
    }
    return maxlength;
    }
};
