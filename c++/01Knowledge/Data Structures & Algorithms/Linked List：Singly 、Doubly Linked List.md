- 他把每筆資料都包成一個node=一個node有data和指向下/上一個的node指標
- 她的特點
	- 記憶體空間不連續
	- 不用事先定義大小
	- 插入刪除中間資料時只要移動該筆資料的上/下一個指向其他node的指標即可，不用像array還要搬動其他筆資料
	- 但只在已經知道位置時，修改才會比較快(插入與刪除已知位置的元素很方便)
		- 在中間刪除、增加資料可以分兩個階段
			- 尋找階段:從 Head 開始走訪，找到目標位置，通常是`O(n)`
			- 修改階段:找到位置後，修改指標即可，通常是`O(1)`不像陣列要搬動其他資料
			- 從兩階段可以看出來優是在修改不是在找，因此速度快的前提建立在已經找到要的資料
	- 隨機存取不會比較快，畢竟他要從head開始往後找
- 似乎很少看到他
	- 因為有[[Vector]]她記憶體連續(這樣找資料可能比不連續的Linked List快)，又可以不用事先定義大小
	- Linked List每個詰點都要自己一行行手動建立
	- Linked List每筆資料的大小都比較大畢竟他包含data和指向其他資料的指標
	- 大部分時候，我們不需要頻繁在中間插入或刪除
		- 通常是遍歷、新增資料到最後面、頻繁讀取
- Linked List適合
	- 要大量在中間插入、刪除情境
		- 例如播放清單建立

#  Singly Linked List
- 單向的，顧名思義她的node只存一個指向下一個node的指標
- 最後一筆資料指向null
- 在c++中`forward_list`是Singly Linked List的應用
## Singly Linked List 練習
- 製作一個簡單的任務管理系統
- 可以新增任務、完成任務、刪除任務，以及查看目前所有任務
- 每個node要存的資料有
	-` int id`任務編號
	- `string title`任務名稱
	- `bool completed`任務是否完成
	- `* next `指向下個任務
- 需實作的功能
	- `addTask()`在尾端新增任務
	- `displayTasks()`顯示所有任務
	- `findTask()`根據 ID 搜尋任務
	- `completeTask(id)`將指定任務標記為完成
	- `insertTaskAfter(id)`在指定任務後面插入新任務
	- `deleteTask(id)`刪除指定任務
- 挑戰
	- 試著把node封裝在class，盡量不在main新增或直接操作node
### 直接在main操作做node寫法
```c++ {fold}
#include<iostream>
#include<string>
#include <format>

struct Tasks
{
    int id;
    std::string title;
    bool completed;

    Tasks *next;
};

int main()
{
    //create
    Tasks *head = new Tasks{0, "Learn Pointer", false, nullptr};
    Tasks *second= new Tasks{1, "Practice Linked List", false, nullptr};
    Tasks *third = new Tasks{2, "Review Big-O", false, nullptr};

    head->next = second;
    second->next = third;

    //output
    Tasks *curTask = head;
    Tasks *nextTask = head;
    while (curTask != nullptr)
    {
        std::cout<< std::format
        (
            "id: {}  task name: {}\n", curTask->id, curTask -> title
        );

        nextTask = curTask -> next;
        delete(curTask);
        curTask = nextTask;
    }
    
}
```
### 嘗試封裝並提供對外操作
- 我採用了一個什麼資料都不裝的head這種做法叫dummy head，好處是
	- 不用檢查我現在要刪除的是不是head，因為我們要維護一個head這樣才可以遍歷，如果刪除head，就要把head->next變head
	- 因此是**讓資料結構的操作更簡單**
```c++ {fold}
#include<iostream>
#include<string>
#include <format>

struct Tasks
{
    int id;
    std::string title;
    bool completed;

    Tasks *next;
};

class TasksList
{
    /*
        TODO
        addTask()在尾端新增任務 [x]
        displayTasks()顯示所有任務[x]
        findTask()根據 ID 搜尋任務[x]
        completeTask(id)更改指定任務的completed[x]
        insertTaskAfter(id)在指定任務後面插入新任務[x]
        deleteTask(id)刪除指定任務[x]
    */
    private:
        Tasks *head = new Tasks{0, "This is head", false, nullptr};//我想保留一個head永遠的head
        Tasks *tail;//用來在尾端新增節點    
        int nextId = 0;

    public:
        TasksList()
        {
            tail = head;//初始化tail指向head
        }
        ~TasksList()
        {
            Tasks *next = head -> next;
            while (next != nullptr)
            {
                Tasks *temp = next -> next;
                delete next;     
                next = temp;
            }
            delete head;
        }

        void addTasks(std::string titleNam)
        {
            //新增任務, id採自動增加
            tail -> next = new Tasks{nextId++, titleNam, false, nullptr};
            //把當前任務變成新增的那個
            tail = tail->next;
        }

        void displayTasks()
        {
            Tasks *next = head -> next;
    
            while (next != nullptr)
            {
                std::cout << std::format(
                    "id: {}, task name: {}, completed: {}\n", next -> id, next -> title, next -> completed
                );

                next = next -> next;        
            }
        }

        void findTask(int id)
        {
            Tasks *next = head -> next;

            while (next != nullptr)
            {
                if(next -> id == id)
                {
                   std::cout << std::format(
                    "已找到任務: id: {}, task name: {}, completed: {}\n", next -> id, next -> title, next -> completed
                    );

                    return;
                }
                else
                {
                    next = next -> next;
                }
            }
            
            std::cout << "該任務不存在\n";

        }

        void completeTask(int id)
        {
            Tasks *next = head -> next;

            while (next != nullptr)
            {
                if(next -> id == id)
                {
                    next -> completed = !(next -> completed);

                   std::cout << std::format(
                     "已把任務{} 狀態改為{}", next -> title, next -> completed ? "true" : "false"
                    );

                    return;
                }
                else
                {
                    next = next -> next;
                }
            }   

            std::cout << "該任務不存在\n";
        }

        void insertTaskAfter(int id, std::string titleNam)
        {
            Tasks *next = head -> next;

            while (next != nullptr)
            {
                if(next -> id == id)
                {
                    Tasks *temp = next;
                    next -> next = new Tasks{nextId++, titleNam, false, temp -> next};
                     //處理要插入的地方剛好是尾端，要更新tail
                    if(next == tail)
                    {
                        tail = next -> next;
                    }
                    return;
                }
                else
                {
                    next = next -> next;
                }
            }

            std::cout << "該任務不存在\n";
        }

        void deletetask(int id)
        {
            Tasks *next = head -> next;
            Tasks *previous = head;

            while (next != nullptr)
            {
                if(next -> id == id)
                {
                    previous -> next = next -> next;
                     //處理要插入的地方剛好是尾端，要更新tail
                    if(next == tail)
                    {
                        tail = previous;
                    }

                    std::cout << std::format
                    (
                        "已刪除{}", next -> title
                    );
                    delete next;
                    return;
                }
                else
                {
                    previous = next;
                    next = next -> next;
                }
            }

            std::cout << "該任務不存在\n";
        }
};

int main()
{
    TasksList tasksList;

    int caseId;
    

    while(true)
    {
        std::cout << std::format(
            "\n輸入要執行的行為\n"
            "0.新增任務\n"
            "1.顯示所有任務\n"
            "2.透過id找任務\n"
            "3.更改任務狀態\n"
            "4.插入任務\n"
            "5.刪除指定任務\n"
            "6.退出\n"
        );

        std::cin >> caseId;

        switch (caseId)
        {
            case 0://新增節點
            {
                //輸入任務
                //先不做輸入驗證假設我是使用者知道正確格式畢竟這不是練習目的
                std::string titleNam;
                std::cout << "輸入任務名稱: ";
                std::cin >> titleNam;
                tasksList.addTasks(titleNam);
                break;
            }
            case 1://顯示所有任務
                 tasksList.displayTasks();
                 break;
            case 2: //find task by id
            {//如果要在switch使用宣告變數要加上{}限制她的生命週期在這個{}內，避免沒進到該case但switch結束後還是呼叫了該變數的解構子
                int id;
                std::cout << "輸入任務id: ";
                std::cin >> id;
                tasksList.findTask(id);
                break;
            }
            case 3: //completeTask
            {
                int id;
                std::cout << "輸入任務id: ";
                std::cin >> id;
                tasksList.completeTask(id);
                break;
            }
            case 4: //insert
            {
                int id;
                std::cout << "輸入任務id: ";
                std::cin >> id;
                std::string titleNam;
                std::cout << "輸入任務名稱: ";
                std::cin >> titleNam;
                tasksList.insertTaskAfter(id, titleNam);
                break;
            }
            case 5: //delete
            {
                int id;
                std::cout << "輸入任務id: ";
                std::cin >> id;
                tasksList.deletetask(id);
                break;
            }
            case 6://end
                return 0;
        }
    }

}
```

# Doubly Linked List
- 就是節點多維護了一個用來指向上一個節點的previous
- 適合需要頻繁中間插入刪除
- 一樣可以維護一個dummy tail
- 在c++中`list`是Doubly Linked List的應用
## 練習題
- 假設有3個瀏覽紀錄
	- 目前在github
	- 可以實現
	- `goBack()`：回到上一個網站。
	- `goForward()`：前往下一個網站。
	-  `displayCurrent()`：顯示目前所在網站
- 以練習為目的不在寫成龐大系統
- 因為數據都是自己打的就不額外寫dummy node
```
Google ⇄ YouTube ⇄ GitHub
```

```c++ {fold}
#include<iostream>
#include<string>
#include<format>

struct  Node
{
    std::string url;

    Node *next;
    Node *previous;
};

class Website
{
    /*TODO
    goBack()：回到上一個網站。
    goForward()：前往下一個網站。
    displayCurrent()：顯示目前所在網站   
    */
   private:
    Node *head = new Node{"google", nullptr, nullptr};
    Node *second = new Node{"youtube", nullptr, nullptr};
    Node *tail = new Node{"github", nullptr, nullptr};
    Node *cur;

    public:
        Website()
        {
            head->next = second;
            second->previous = head;
            second->next = tail;
            tail->previous = second;

            cur = tail;
        }
        ~Website()
        {
            cur = head;

            while (cur != nullptr)
            {
                Node *temp = cur;
                cur = cur -> next;
                delete temp;
            }
            
        }

        void goBack()
        {
            if(cur -> previous != nullptr)
            {
                cur = cur -> previous;
            }
        }

        void goForward()
        {
            if(cur -> next != nullptr)
            {
                cur = cur->next;
            }
        }

        void displayCurrent()
        {
            std::cout << std::format
            (
                "目前網站: {}\n", cur -> url
            );
        }
};


int main()
{

    Website web;

    web.displayCurrent();
    web.goBack();
    web.goBack();
    web.displayCurrent();
    web.goForward();
    web.displayCurrent();

    return 0;
}
```

#  Circular Singly Linked List
- 環狀應該就沒有tail
- 遍歷要注意無線迴圈
- 也可以做成雙向的一樣多存一個previous
- 遍歷刪除也要注意
## 練習題 
- 輪流執行工作，有三個工作輪流切換
- `nextWorker()`：切換到下一位 Worker。
- `displayCurrent()`：顯示目前輪到誰。
- `displayWorkers()`：遍歷並顯示所有 Worker，但只能顯示一圈。
- 因為不會有tail指向null，因此要考慮到怎麼停止遍歷避免無線迴圈
	- 我想可以把最開始變歷的點存下來看看是不是變歷一圈了
```c++ {fold}
#include<iostream>
#include<format>

struct Worker
{
    std::string name;

    Worker *next;
};

class Works
{
    /*TODO
    nextWorker()：切換到下一位 Worker。
    displayCurrent()：顯示目前輪到誰。
    displayWorkers()：遍歷並顯示所有 Worker，但只能顯示一圈。
    */
    private:
        Worker *head = new Worker{"Work A", nullptr};
        Worker *second = new Worker{"Work B", nullptr};
        Worker *third = new Worker{"Work C", nullptr};
        Worker *cur;
    
    public:
        Works()
        {
            head -> next = second;
            second -> next = third;
            third -> next = head;
            cur = second;
        }

        ~Works()
        {
            Worker *start = cur;
            cur = cur -> next;

            while (cur != start)
            {
                 Worker *t = cur;
                 cur = cur -> next;
                 delete t;
            }
            
            delete start;
        }
        
        void nextWork()
        {
            cur = cur -> next;
        }

        void displayCurrent()
        {
            std::cout << std::format
            (
                "當前工作: {}\n", cur -> name
            );
        }

        void displayWorkers()
        {
            Worker *start = cur;
            Worker * current = cur;
            
            do
            {
                std::cout << current -> name << "\n";   
                current = current -> next;
                
            } while (current != start);
        }
};



int main()
{
    Works works;
    works.displayCurrent();
    works.nextWork();
    works.displayCurrent();
    works.displayWorkers();

    return 0;
}
```

# 問題與討論
| 操作         | Array           | Singly Linked List                          | Doubly Linked List          | Circular Singly Linked List                 |
| ---------- | --------------- | ------------------------------------------- | --------------------------- | ------------------------------------------- |
| 隨機存取（依索引）  | O(1)            | O(n)                                        | O(n)                        | O(n)                                        |
| 搜尋（依值）     | O(n)            | O(n)                                        | O(n)                        | O(n)                                        |
| 從頭部遍歷      | O(n)            | O(n)                                        | O(n)                        | O(n)                                        |
| 從尾部遍歷      | O(n)，用for迴圈倒著回來 | 不行，尾部指向null                                 | O(n)，有保存previous            | 不行，沒有紀錄previous                             |
| 頭部插入       | O(n)            | O(1)                                        | O(1)                        | O(1)                                        |
| 尾部插入       | O(1)            | 如果有保存tail就是O(1)，不然是O(n)                     | 如果有保存tail就是O(1)，不然是O(n)     | 如果有保存tail就是O(1)，不然是O(n)                     |
| 中間插入（已知位置） | O(n)            | 要看知道知道前個節點位置，知道就是O(1)，不知道又要從頭遍歷就是O(n)       | O(1)                        | 要看知道知道前個節點位置，知道就是O(1)，不知道又要從頭遍歷就是O(n)       |
| 頭部刪除       | O(n)            | O(1)                                        | O(1)                        | O(1)                                        |
| 尾部刪除       | O(1)            | 要看知道知道前個節點位置，知道且有tail就是O(1)，不知道又要從頭遍歷就是O(n) | 有保存tail就是O(1),不然要找到尾端會變O(n) | 要看知道知道前個節點位置，知道且有tail就是O(1)，不知道又要從頭遍歷就是O(n) |
| 中間刪除（已知節點） | O(n)            | 知道上個節點是誰就是O(1)不然是O(n)                       | O(1)                        | 知道上個節點是誰就是O(1)不然是O(n)                       |
- 這裡的array是普通的array大小固定，這裡的插入等操作是假設該array還有空間
	- 但還有dynamic array常見的是vector
- 雖然串列插入節點要經過更改上個節點的next和插入節點的next看起來是兩步驟但
	- Big-O 不在乎固定做了幾個步驟，而是看步驟數量會不會隨著資料量 `n` 增加
	- 因此就算金梯0插入10萬個節點還是只要這兩個步驟所以是O(1)不隨著資料增加而增加

## 額外思考題
- 為什麼 Array 可以 O(1) 隨機存取？
	- 因為他記憶體連續，每個點都連在一起可以很好的知道在哪
- 為什麼 Linked List 不適合隨機存取？
	- 他是分散記憶體空間必須靠每個節點來知道上/下個節點在哪
- 為什麼 Singly Linked List 刪除尾端節點通常是 O(n)？
	- 如果有保存tail應該可以達到O(1)
- 為什麼 Doubly Linked List 可以 O(1) 刪除已知節點？
	- 指到節點縮花時間是O(n)，那已經知道位置了就f可以直接做插入
- Circular Linked List 與 Singly Linked List 的主要時間複雜度差異在哪裡？
	- 通;持沒有差別，但遍歷時兩者有差

