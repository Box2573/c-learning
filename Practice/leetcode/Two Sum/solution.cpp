#include<iostream>
#include<vector>
#include<unordered_map>

class Solution 
{
    public:
        std::vector<int> twoSum(std::vector<int>& nums, int target)
        {
            std::unordered_map<int, int> numMap;//value, index

            for(int i = 0;  i < nums.size(); i++)
            {
                int diff = target - nums[i];

                if(numMap.contains(diff))//已經在map
                {
                    //回傳答案
                    return {numMap[diff], i};//小的放前面
                }
                else//沒有就紀錄現在這個數字表示已看過
                {
                    numMap[nums[i]] = i;
                }
            }

            return {};
        }
};

