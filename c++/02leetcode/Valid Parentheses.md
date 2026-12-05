# 輸入題目

## 題目
You are given a string `s` consisting of the following characters: `'('`, `')'`, `'{'`, `'}'`, `'['` and `']'`.

The input string `s` is valid if and only if:

1. Every open bracket is closed by the same type of close bracket.
2. Open brackets are closed in the correct order.
3. Every close bracket has a corresponding open bracket of the same type.

Return `true` if `s` is a valid string, and `false` otherwise.
### 限制
- `1 <= s.length <= 1000`

### 題意
給一個字串，由括號組成，判斷所有括號是否是成對的

---

## 我的思考
- 括號匹配一定是最前面的匹配最後面的
	- 因此最裡面的括號一定是要最先被比較的
![[Pasted image 20261205165328.png|400]]
- 那至於何時比較可以在遇到右括號時開始跟前一個比較，畢竟可以想成我遇到右括號那前面可能有相應的左括號
- 再加上最裡面的要先比較也就是最後出現的左括號會最先被拿來比較，那這樣不就是一種後進先出可以想到可能是一種stack
- 那我覺得其實vector甚至是string都有提供stack的操作例如push_back()，所以不一定要用stack
---
### 答案
```c++
#include<iostream>
#include<string>
#include<stack>
#include<format>

class Solution
{
    public:
        bool isValid(std::string s)
        {
            std::stack<char> stack;//宣告在函式裡讓他函式結束會被刪掉
            //避免宣告在class裡面會一直保留

            for(char c : s)
            {
                //檢查是否是左括號們
                if(c == '(' || c == '[' || c == '{')
                {
                    //左括號push到stack
                    stack.push(c);
                }
                //遇到右括號開始跟top比較
                //需考慮情況空字串""、只有一個括號"["
                //pop前應該先檢查是否是空的才不會有問題，那既然檢查了是不是空的空字串問題就被排除了
                else
                {
                   if(stack.empty()) return false;

                   switch (c)
                   {
                    case ']':
                        if(stack.top() != '[') return false;
                        break;
                    case ')':
                        if(stack.top() != '(') return false;
                        break;
                    case '}':
                        if(stack.top() != '{') return false;
                        break;
                    default:
                        return false;
                        break;
                   }

                   //如果成功從switch break那應該是一對的括號因此換下一個比較
                   stack.pop();
                }
            }

            //最後檢查stack是否真的空了，避免括號是奇數個，並且又是左括號被push進去
            return stack.empty();
        }
};

int main()
{
    Solution s;
    std::string str;
    std::cin >> str;
    std::cout << std::format
    (
        "{}", s.isValid(str) ? "true" : "false"
    );

    return 0;
}
```

### 空間複雜度
- O(n)，因為他會隨著string s的長度越長就需要更多空間
### 時間複雜度
- O(n)因為他需要把string s的內容都跑一次，有多少跑多少次
---

## 學到的新知識

- 

