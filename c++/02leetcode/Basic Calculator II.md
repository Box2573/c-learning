# 輸入題目
## 題目
You are given a string `s` which represents an expression, evaluate this expression and return its value.

The integer division should truncate toward zero.

You may assume that the given expression is always valid. All intermediate results will be in the range of `[-(2^31), (2^31)-1]`.
### 限制
- You are not allowed to use any built-in function which evaluates strings as mathematical expressions, such as `eval()`.
- `1 <= s.length <= 300,000`
- `s` consists of integers and operators `('+', '-', '*', '/')` separated by some number of spaces.
- `s` represents a **valid expression**.
- All the integers in the expression are non-negative integers in the range `[0, (2^31) - 1]`.
- The answer is **guaranteed** to fit in a **32-bit integer**.

### 題意
給你一個字串s他是一個算式例如8+5-3試著算出她的答案並返回

---

## 我的思考
想法：
- 字串要處理，字串是由char組起來的，而且數字不一定是一位數可能是很多位例如300，因此讀數字時也要注意，要怎麼知道得到的數字是什麼，數字的ASCII是連續的可以用這個算當前數字和0的距離，就可以得到數字
- 先設想有什麼條件在根據條件去寫判斷力如要先乘除後加減
- 加法有結合律所以可以從後面算回來因此可以試著把減號變成+負數
- 目前採用兩個stack一個放數字，一個放運算元
- 還要注意可能會有空白的問題

code:
```c++ {fold}
class Solution 
{
public:
    int calculate(std::string s) 
    {
        std::stack<int> numbers;
        std::stack<char> operators;
        
        int i{0};
        bool isNegative{false};
        
        while(i < s.size())
        {
            int num{0};//用來計算數值是多少
            int iTimes{i};

            //四種情況

            //1.字串中的空白直接跳過不理他處理下次迴圈
            if(s[i] == ' ')
            {
                i++;//跳過這次迴圈
                continue;//執行下次迴圈
            }

            //2.是數字開始往後找有沒有更多數字可以合成一個值例如200
            while (i < s.size() && s[i] >= '0' && s[i] <= '9')//因為往後找所以要避免i超過字串本身
            {                                               //要限制是數字因此在0~9間
                num = num * 10 + (s[i] - '0');//計算數值*10是因為進位用200來看第一次0 * 10 + 2 = 2
                                            //第2次 2 * 10 + 0 = 20可以發現這樣算後他會進一個位數以此類推第三次就會得到200
                                            //s[i] - '0'是因為數值用字元表示ASCII碼通常是連續的例如假設0是50好了那1就是51，
                                            //因此用某個數字的ASCII碼去撿掉數字的開頭0就是在算跟0的距離，例如我要得到數字型態的1用51-50 = 1
                                            //同理要從數字推回字元就只要加上0，英文字母也可以這樣算
                i++;//跳到下一個位置直到不是數字，這樣外面迴圈就不會把檢查過的在檢查一次
            }
            //檢查這次要存的數值是不是應該為負
            if(isNegative)
            {
                numbers.push(-1 * num);
                isNegative = false;
            }
            else if(i > iTimes)//要處理跳出迴圈的另一種情況，例如當前不是數字他也不會進迴圈處理
            {//如果i比原始的i大那可以視為他有讀取數字並把i++了
                numbers.push(num);//跳出算數值的迴圈應該表示得到完整數值了直接push
            }

            //3.檢查是否碰到字串的尾端了，不要進入第4種情況直接跳出迴圈避免後面判斷運算符號還是在執行s[i]可能會超出範圍
            //例如目前假設為3+2*2共5個東西，納在上面讀數字時假設讀到了y最後一個2此時i=4但在那個讀數字迴圈還會有個i++導致i變成5
            //如果下面檢查運算元再執行s[i]會導致錯誤因此要跳出迴圈
            if(i == s.size())
            {
                break;
            }

            
            //4.是運算元就做計算
            //比較運算子前先確定不是空白避免空白被丟進order導致錯誤
            if(s[i] == ' ')
            {
                i++;//跳過這次迴圈
                continue;//執行下次迴圈
            }

            //五種情況

            //3.1 operators是空的直接丟但要避免如果低一個遇到的是-號直接被丟進去的情況
            if(operators.empty() && s[i] != '-')
            {
                operators.push(s[i]);
                i++;
            }
            //3.2減號變成+負數處理，這樣可以很好的處理減法問題，都變加號可以從後面算回來因為加法有結合律
            //                                              例如3-5-5如果從後面算回來答案會是錯的但如果是3+(-5)+(-5)從後面算回來就可以
            //                                                      就像是把要檢的東西先累積起來一次減
            else if(s[i] == '-')//-先判斷避免第一個遇到-但operators又是空的導致要用operators.top()時因為是empty而報錯
            {
                if(operators.empty())
                {
                    operators.push('+');
                }
                //判斷前一運算元的優先度再決定要不要直接push
                else if((order(operators.top()) > order(s[i])))
                {
                    int b = numbers.top();//先把最後的樹拿出來
                    numbers.pop();
                    int a = numbers.top();//再拿倒數第2個數這樣算才不會錯例如8/2但除的順序是2再來才是8但要m嘔8/2才對
                    numbers.pop();
                    numbers.push(calc(a, b, operators.top()));
                    operators.pop();
                    operators.push('+');//把之前的乘或除丟掉換現在這個
                }
                else
                {
                    operators.push('+');
                }

                isNegative = true;//用來給下次讀到的數值變成負的
                i ++;
            }
            //3.3 當前運算元比operators的.top優先度高直接丟
            else if(order(operators.top()) < order(s[i]))
            {
                operators.push(s[i]);
                i++;
            }
            //3.4層級一樣並且是乘除已經在operators的就先計算
            else if(order(operators.top()) == order(s[i]) && (s[i] == '*' || s[i] == '/'))
            {
                int b = numbers.top();//先把最後的樹拿出來
                numbers.pop();
                int a = numbers.top();//再拿倒數第2個數這樣算才不會錯例如8/2但除的順序是2再來才是8但要m嘔8/2才對
                numbers.pop();
                numbers.push(calc(a, b, operators.top()));
                operators.pop();
                operators.push(s[i]);//把之前的乘或除丟掉換現在這個
                i++;
            }
            //3.5現在的運算元層級比operators.top的還低先把operators.top的計算掉再儲存現在的
            else if((operators.top()) > order(s[i]))
            {
                int b = numbers.top();//先把最後的樹拿出來
                numbers.pop();
                int a = numbers.top();//再拿倒數第2個數這樣算才不會錯例如8/2但除的順序是2再來才是8但要m嘔8/2才對
                numbers.pop();
                numbers.push(calc(a, b, operators.top()));
                operators.pop();
                operators.push(s[i]);//把之前的乘或除丟掉換現在這個

                i++;
            }

            //最後一樣直接丟到operators
            else
            {
                operators.push(s[i]);
                i++;
            }
        }
        
        //跑玩第一個迴圈那應該整個字串都被拆完了，最後剩下計算
        while (!operators.empty())
        {
            int b = numbers.top();
            numbers.pop();
            int a = numbers.top();
            numbers.pop();

            numbers.push(calc(a, b, operators.top()));
            operators.pop();
        }
        
        return numbers.top();
    }

    int order(char c)
    {
        if(c == '+' || c == '-') return 1;

        return 2;//乘除
    }

    int calc( int a, int b,  char op)
    {
        switch (op)
        {
            case '+':
                return a + b;
            case '*':
                return a * b;
            case '/':
                return a / b;
            default:
                return 0;
        }
    }
};
```

- 時間
o(n)雖然看起來是兩個迴圈，但兩個迴圈都只要跑完stack或是string所以最多要跑完字串因此是n
- 空間
O(n)根據字串長度決定
---

### 可以優化嗎？
可以利用什麼資訊？
- 時間

- 空間

---

## 學到的新知識
- 可以設定中斷點用vscode的debugger並把要觀察的變數等資訊打上去救可以知道自己的思考可能有什麼問題

## 之後可以做
- [ ] 之後可以試著優化這題，甚至只採用一個stack #todo/optional