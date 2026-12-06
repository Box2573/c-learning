# 輸入題目

## 題目
Given two integer arrays `pushed` and `popped` each with distinct values, return `true` _if this could have been the result of a sequence of push and pop operations on an initially empty stack, or_ `false` _otherwise._
### 限制
- `1 <= pushed.length <= 1000`
- `0 <= pushed[i] <= 1000`
- All the elements of `pushed` are **unique**.
- `popped.length == pushed.length`
- `popped` is a permutation of `pushed`.

### 題意
有兩個vector，pushed和popped，如果pushed可以組合出poped這種情況就return true
ex.
```
vector<int> pushed = {1, 2, 3, 4, 5};
vector<int> popped = {4, 5, 3, 2, 1};

Output: true
Explanation: We might do the following sequence:
push(1), push(2), push(3), push(4),
pop() -> 4,
push(5),
pop() -> 5, pop() -> 3, pop() -> 2, pop() -> 1
```

---

## 我的思考
- 這個一樣是stack
- 那一開始我們應該還是需要遍歷pushed
- 但poped的位置可能要先固定要跟stack最上面的比較完才可以往下所以額外用個j去控制
- 用while去檢查條件是否符合，為什麼是while畢竟他有可能符合條件就一直pop，用if的話她只檢查一次這樣又會導致檢查完一次之後出去繼續push東西進fg域那明明順序是對的但就因為只檢查一次導致順序錯了
- 之後只要檢查stack是不是空了就知道這個順序組合可不可能了

---

## 我的答案
```c++
class Solution {
public:
    bool validateStackSequences(std::vector<int>& pushed, std::vector<int>& popped) 
    {
        std::stack<int> s;
        int j = 0;//用來控制popped到哪裡了

        for(int num : pushed)//這次應該不需要用到i，因此我直接從vector裡面拿東西出來
        {
            //放進stack
            s.push(num);

            //檢查top是否是popped[j]要的是的話就可以把他pop掉，那有可能可以連續pop所以用個迴圈
            //還要記得確認stack是不是真的有東西
            while (!s.empty() && s.top() == popped[j])
            {
                s.pop();
                j ++;//換下一個
            }
        }

        //當for跑完stack有東西表示他無法達到popped要的順序反之亦然
        return s.empty();
    }
};
```
- 時間
O(n)因為他需要遍歷，雖然看起來有兩個迴圈但push和pop都只會執行一次最壞的情況例如
從頭到尾都被push進stack在pop出來還是只要n次不會變n的平方
例如
```c++
pushed = {1, 2, 3, 4, 5};
popped = {5, 4, 3, 2, 1};
```
- 這樣for迴圈要跑5次push進stack
- while雖然最後也要執行pop5次，但for迴圈在跑前面4次時while一次都沒執行
- 因此應該最多個5次不會超過所以是O(n)+O(n)=O(n)

- 空間
O(n)隨著vector空間增加
---

## 學到的新知識

- 

