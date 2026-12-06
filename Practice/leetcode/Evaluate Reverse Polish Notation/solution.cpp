#include<iostream>
#include<vector>
#include<vector>
#include<stack>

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

int main()
{
    Solution s;

    std::vector<std::string> v1 = {"2", "1", "+", "3", "*"};
    std::vector<std::string> v2 = {"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"};

    std::cout << "v1: " << s.evalRPN(v1) << "\n";
    std::cout << "v2: " << s.evalRPN(v2) << "\n";
}
