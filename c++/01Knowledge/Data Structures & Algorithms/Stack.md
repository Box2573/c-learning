- 是一種操作資料的規則
- 為**後進先出(LIFO)**，就是一碟盤子從最後放的也是最上面的先拿，插入也是在最上面
- 為一種`Abstract Data Type（ADT，抽象資料型態）`也就是
	- 他是描述可以執行哪些操作
	- 遵守什麼規則
	- 就是操作資料的規則
	- 不規定要用什麼方法儲存資料
- 因此實現方法有很多種可以用
	- array
	- vector
	- linked list等
- 通常會實作的方法
	- pop刪除最上面一個
	- top取得最後加入的元素
	- empty看看是不是空的，因為空的沒東西可以刪除(pop)也沒辦法取出(top)
	- size取得目前有幾個元素
	- push插入元素在頂端
	- full判斷是否滿了滿了沒辦法push通t;只有固定大小例如用array會需要用到
	- create通常不用自己寫通常會把初始化放在建構子
		- 把東西push到一個空的stack嚴格來說算是讓stack開始有東西不算是建立
		- int data[];這樣算是初始化陣列
		- stack因為有empty等需要知道目前有多少元素的函式因此通常還是會初始化一個存放數量的變數
## array實作
- array實作
	- pop、top、empty、size、push、full
	- 且採用[[Template模板|Template模板]]，並且傳入array大小
```c++ {fold}
#include<iostream>
#include<cstddef>//用來給size_t做比較
#include <stdexcept>//例外處理

template<typename T, std::size_t arrSize>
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


int main()
{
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

    return 0;
}
```

## Singly linked list 實作
- 我們只用一個head即可，head就是指向top
- 為什麼不用tail，用tail的話因為我們是單向鍊結串列，不知道前一個是誰，如果用pop還要從頭遍歷這樣pop的O會變成O(n)，如果讓head就是最上面的元素，在pop時只要把head給到head->next
- 鍊結串列沒有容量問題因此不用做full
- pop掉的元素可以直接delete因為沒人指向他我們遍歷也不知道他在哪
```c++ {fold}
#include<iostream>
#include <stdexcept>//例外處理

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
```
## 比較
- 時間複雜度

| 操作      | Array Stack | Linked List Stack                 |
| ------- | ----------- | --------------------------------- |
| Push    | O(1)        | O(1)                              |
| Pop     | O(1)        | 如果讓head指向top為O(1)<br>不然要遍歷會變成O(n) |
| Top     | O(1)        | O(1)                              |
| Empty   | O(1)        | O(1)                              |
| Full    | O(1)        | 不用                                |
| GetSize | O(1)        | O(1)                              |
## c++本身的stack
- c++本身有提供stack但
	- 他不是一個實際儲存資料的容器
	- 比較像是提供一個使用者介面並提供我們實作過的pop等方法，stack就是一種adapter(把底層的實作包裝成pop等方法提供給使用者例如雖然操作用push但實際上他是使用容器內的.pushback方法)，類似[[adapter pattern]]
	- 他也有用模板因此在使用時才可以指定型態，甚至是容器類型
		- 容器要符合[[SequenceContainer]]規範並且要同時滿足stack這個adapter要求的規範
			- 預設容器是deque

## 可以練習的題目
- [ ] Decode String #todo/optional 
- [ ] Asteroid Collision #todo/optional 
- [ ] Fibonacci Number #todo/optional 
- [ ] Word Search #todo/optional 
- [ ] Generate Parentheses #todo/optional 
- [ ] N-Queens #todo/optional 

## 之後可以做
- [ ] 未來可能可以自己做一個容器讓stack可以用 #todo/idea