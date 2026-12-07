#include<iostream>
#include<vector>


class MinStack
 {
    public:
        MinStack() 
        {
        }
        
        void push(int val)
        {
            //兩種情況
            //一種本來就是空的那就直接放進去並且他就是目前最小值
            if(v_.empty())
            {
                v_.push_back(val);
                mini_.push_back(val);
            }
            //另一種已經有東西，跟mini_的最後一個數比較看誰比較小紀錄再決定執行這次操作後mini_目前最小值
            else
            {
                if(mini_.back() >= val)//表示val比較小，執行此次操作的最小值變成val，
                {   //等於也要就算是等於他還是最小值避免pop掉明明還有一個一樣的樹也是最小值但卻因為pop掉沒了，例如連續插入-2那mini應該要是-2，-2
                    //如果只有紀錄一個-2會導致pop掉就沒了但可能當前最小還是-2從而導致不正確                                  
                    mini_.push_back(val);
                }//如果是val比較大就不記錄下來因為他不是經過這次操作後的最小
                //模擬stack的vector也要push進去
                 v_.push_back(val);
            }
        }
        
        void pop()//題目已經保證不會在空的stack呼叫pop了所以不用檢查了
        {
            //兩種情況
            //如果pop掉的剛好是最小值
            if(top() == mini_.back())
            {
                //把目前的min也pop掉
                mini_.pop_back();
            }

             v_.pop_back();
        }
        
        int top() const
        {
            return v_.back();//題目已經保證不會在空的stack呼叫top了所以不用檢查了
        }
        
        int getMin() const //題目已經保證不會在空的stack呼叫getMin了所以不用檢查了
        {
            return mini_.back();
        }

    private:
        std::vector<int> v_;//模擬stack用
        std::vector<int> mini_;//用來存放每次操作後的最小值
};
