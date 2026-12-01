#include<iostream>
#include<cstddef>//用來給size_t做比較
#include <stdexcept>//例外處理

template<typename T, std::size_t arrSize>//用array的stack
class StackArr
{
    private:
        T arr[arrSize];
        std::size_t size = 0;
  
    public:
        void pop()//刪除最上面一個
        {
            if(empty()) 
            {
                std::cout << "stack目前沒東西!\n";
            }
            else
            {
                //array大小固定無法刪除元素，但我們可以用size
                //例如目前有5個元素好了，size = 5今天想刪掉最後一個我們把size - 1變4之後輸出arr內容支要書出到第4個即可
                size -= 1;
            }
        }

        void push(T value)//插在最上面
        {
            if(full())
            {
                std::cout << "stack滿了!\n";
            }
            else
            {
                arr[size] = value;
                size += 1;
            }
        }

        bool empty() const//是否空的
        {
            return size == 0;
        }

        bool full() const//是否滿了
        {
           return size == arrSize;
        }

        T top() const//取得最上面一個
        {
            if(empty())
            {
                 throw std::runtime_error("Stack is empty!");//因為沒東西沒辦法回傳T只好丟出例外
            }
            //throw丟出例外後就會停止執行因此不用寫else
                return arr[size -1];//我們的size是從1開始有東西但arr是從0開始有東西因此最後一個是size-1
        }

        std::size_t getSize() const//取得目前有幾個元素
        {
            return size;
        }
};

template<typename T>//用singly linked list的stack
struct StackNode//這是節點
{
    T data;
    StackNode *next;
};

template<typename T>
class StackSll//這是stack
{
    private:
        std::size_t size = 0;
        StackNode<T> *head = nullptr;//把要的形態傳給node

    public:
        ~StackSll()
        {
             StackNode<T> *temp = head;

             while (head != nullptr)
             {
                head = temp -> next;
                delete temp;
                temp = head;
             }
             
        }

        bool empty() const
        {
            return head == nullptr;
            //應該也可以用size來判斷  return size == 0;
            //但head是串列特性所以這裡用head判斷
        }

        std::size_t getSize() const
        {
            return size;
        }

        void push(T value)
        {
            if(empty())
            {
                //都沒東西直接插入
                head = new StackNode<T>{value, nullptr};
            }
            else
            {
                //已經有東西
                StackNode<T> *temp = new StackNode<T>{value, head};//新增並把next指向原本的head
                //更新head
                head = temp;
            }

            size += 1;
        }

        void pop()
        {
            if(empty())
            {
                std::cout << "stack目前沒東西!\n";
            }
            else
            {
                StackNode<T> *temp = head;
                head = temp -> next;
                delete temp;
                size -= 1;
            }
        }

        T top() const
        {
            if(empty())
            {
                throw std::runtime_error("目前沒東西\n");
            }

            return head -> data;
        }
};



int main()
{
    #pragma region 使用array的stack
    StackArr<int ,3> stackArr;

    stackArr.pop();//預期應該輸出沒東西
    stackArr.push(1);
    stackArr.push(2);
    stackArr.push(3);
    stackArr.push(4);//預期輸出滿了
    std::cout << stackArr.top() << "\n";//預期輸出3
    stackArr.pop();
    std::cout << stackArr.top() << "\n";//預期輸出2
    std::cout << "目前有: " << stackArr.getSize() << "\n";//預期輸出2
    #pragma endregion

    std::cout << "-------------Singly Linked List-----------------\n";
    StackSll<int> StackSll;
    StackSll.pop();//預期應該輸出沒東西
    StackSll.push(20);
    StackSll.push(30);
    StackSll.push(40);
    std::cout << StackSll.top() << "\n";//預期輸出40
    StackSll.pop();
    std::cout << StackSll.top() << "\n";//預期輸出30
    std::cout << "目前有: " << StackSll.getSize() << "\n";//預期輸出2

    return 0;
}