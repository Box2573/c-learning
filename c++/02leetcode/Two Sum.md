# 輸入題目
## 題目
Given an array of integers `nums` and an integer `target`, return the indices `i` and `j` such that `nums[i] + nums[j] == target` and `i != j`.

You may assume that _every_ input has exactly one pair of indices `i` and `j` that satisfy the condition.

Return the answer with the smaller index first.
ex.
```c++
Input: 
nums = [3,4,5,6], target = 7

Output: [0,1]
```
### 限制
- **Only one valid answer exist** 只會有一組答案

### 題意
 給一個vector nums和一個target，試著找出該nums裡面是否有兩個數加起來=target的並回傳，這兩個數在nums的位置，小的位置再前面，並且不能是重複的

---

## 我的思考
- 最簡單寫法就是兩個for去跑輸出符合的i和j就是暴力破解時間複雜度是O(n²)
---
### 可以優化嗎？
可以利用什麼資訊？
- 我們可以思考如果用target-nums裡的某個數，如果減完的答案在nums裡面有那就是這兩個
	- difference = target - nums[i]
- 但我們怎麼知道減完的difference在nums有存在呢，如果右用個for去檢查那時間還是一樣是O(n²)
	- 也就是我們要去檢查是否曾經出現過這個數
	- 因此我們可以想到用一個set去檢查這個difference是否曾經出現，沒有出現就把他放到set，直到找到某個difference剛好符合 target - nums[i]就是答案
	- 是儲存現在的這個數也就是nums[i]而不是difference，你存difference沒用應為你現在在的位置是nums[i]的位置不是difference那個數的，例如你在nums[3]的地方但可能符合答案的difference在nums[4]的地方那如果你存difference就錯了
	- 但這樣我們還是不知道這個數在nums的位置，所以要有方法一起保存他在nums的index，那什麼可以保存兩個東西，就是map，儲存<值, 在nums的位置>
	- 再來因為我不用管順序所以又可以用undered_map這樣搜尋速度更快
	- 因此寫法是這樣
		- 用for遍歷nums，並且用target去和nums的各各數值相減得到difference
		- 如果nums裡面有這個difference就表示找到答案但我們不希望又用個for去遍歷nums找有沒有該數，所以用undered_map去儲存和辨認是否有該數
		- 再來題目要求輸出答案要位置比較前面的要先(smaller index first)，因此輸出時，i要在後面，可以想像我在undered_map找到相對應的數了那該數應該是之前存到map的因此該數的位置會比現在的index還要前面所以會長這樣{undered_map[difference], i}
```c++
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
```
- 時間
O(n)
- 空間
O(n)
---

## 學到的新知識

- 

