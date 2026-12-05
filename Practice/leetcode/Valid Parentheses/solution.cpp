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