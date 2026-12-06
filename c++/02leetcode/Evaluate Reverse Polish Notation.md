# 輸入題目

## 題目
You are given an array of strings `tokens` that represents a **valid** arithmetic expression in [Reverse Polish Notation](https://en.wikipedia.org/wiki/Reverse_Polish_notation).

Return the integer that represents the evaluation of the expression.

- The operands may be integers or the results of other operations.
- The operators include `'+'`, `'-'`, `'*'`, and `'/'`.
- Assume that division between integers always truncates toward zero.
### 限制
- `1 <= tokens.length <= 10000`.
- tokens[i] is `"+"`, `"-"`, `"*"`, or `"/"`, or a string representing an integer in the range `[-200, 200]`
### 題意
- 就是他們把加減乘除運算子放在數字後面叫做後綴表示法，也叫做逆波蘭表示法
- 給一個tokens是字串裡面會有數字和運算元試著算出答案

---

## 我的思考
想法：
- 這題其實就跟看看是不是一對括號的解法類似只是變成看到加減乘除再去做pop
- 但要注意計算順序
	- 例如雖然是23+好了但不應該是3+2而是2+3
code:
```c++
class Solution
{
public:
    int evalRPN(std::vector<std::string>& tokens)
     {
        std::stack<int> s;

        for(std::string str : tokens)
        {
            //判斷是否是+-*/g次的話開始運算
            if(str == "+" || str == "-" || str == "*" || str == "/")
            {
                //運算時例如雖然是23+好了但不應該是3+2而是2+3，尤其是遇到減號更要注意順序
                //先檢查是否為空
                if(s.empty()) return 0;

                //因為順序問題先把最上面一個存下來
                int temp = s.top();
                //在pop掉這樣才會得到真正要在前面做運算的數
                s.pop();

                //開始運算
                int res = {};
                if(str == "+")
                {
                    res = s.top() + temp;
                }
                else if(str == "-")
                {
                    res = s.top() - temp;
                }
                else if(str == "*")
                {
                    res = s.top() * temp;
                }
                else
                {
                    res = s.top() / temp;
                }

                //把現在的top pop掉並且把當前計算結果放進去跟下一次做運算
                s.pop();
                s.push(res);
            }
            else//是數字那就直接push進去
            {
                s.push(std::stoi(str));
            }
        }

        return s.top();
    }
};
```
- 時間
- O(n)畢竟他要全部跑一次

- 空間
O(n)隨著vector增加而增加
---


---

## 學到的新知識

- 

