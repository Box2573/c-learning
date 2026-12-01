- 可以讓資料型態在使用時再定義，達到同個東西卻可以用不同資料型態去做操作
	-  例如有個比大小的函式，我想讓他不只可以比整數連浮點數都可以，如果不用模板就要寫兩次，模板就可以讓他邏輯一樣但傳入參數不同
- 用template宣告
- typename表示接下來是一個型別參數，也可用class
- T是一個佔位符要取什麼都可以
- 最簡單寫法
```c++
template<typename T>
class Box
{
private:
    T value;

public:
    void setValue(T input)
    {
        value = input;
    }

    T getValue()
    {
        return value;
    }
};
```
- 要用的話只要打上變數型態
```c++
Box<int> intBox;
Box<double> doubleBox;
Box<std::string> stringBox;
```
- 她的template當然不只可以打typename，也可以打上變數型態例如
	- 下面指定也要傳入一個int用來初始化array，並且不指定array型態而是在使用時再決定
```c++
template<typename T, int Capacity>//容量大小的int可改為std::size_t避免不小心輸入負數
class Test
{
	private:
		T arr[Capacity];
};
```
- 使用時用
```c++
Stack<int, 5> stack;
Stack<double, 10> stack2;
```