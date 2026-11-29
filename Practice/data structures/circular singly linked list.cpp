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