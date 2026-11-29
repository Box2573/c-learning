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