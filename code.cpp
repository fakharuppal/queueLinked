#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

// screen passing
void screenPass()
{
    cout << "\n\033[1mPlease Press Enter to continue\033[0m\n";
    cin.ignore();
    cin.ignore();
}
// clear screen
void clearScrren()
{
    system("clear");
}

class Node
{
public:
    string address, site;
    Node *nxt;
    // cons
    Node(string addr, string web)
    {
        address=addr;
        site= web;
        nxt= nullptr;
    }
};
//manual firewall gateway
class FireWall
{
public:
    Node *front;
    Node *rear;
    // constructor
    FireWall()
    {
        rear = front = nullptr;
    }
    //is empty
    bool isempty(){
        return front ==nullptr;
    }
    // addRequest
    void addRequest(string addr, string site)
    {
        Node *newQueuery = new Node(addr, site);
        if (isempty())
        {
            front = rear = newQueuery;
            return;
        }
        rear->nxt = newQueuery;
        rear = newQueuery;
    }
    // dequeue 
    void sendAllPacket()
    {
        if (isempty())
        {
            cout << "queue is empty" << endl;
            return;
        }
        Node *temp = front;         //temp Node
        Node*delNode;               //deleting NOde
        int numb=1;
        cout << "\033[1;3;32mPacket sending: \033[0m\n\n";
        while(temp!=nullptr){
            delNode=temp;
            cout << "\033[1;31m" << numb << ".\033[35m \033[33mFrom\033[0m " << temp->address << " | \033[36mTo site:\033[0m " << temp->site << endl;
            temp = temp->nxt;
            delete delNode;
            this_thread::sleep_for(chrono::milliseconds(800));
            numb++;
        }
        cout<<"\n   -----All Packets Sent----- \n";
        front=nullptr;
    }
    //dequeue (Delete) by ip address
    void removeByIp(string add)
    {
        if (isempty())
        {
            cout << "\n\033[3;34mQueue is empty\n\033[0m" << endl;
            return;
        }
        if (front->address == add)
        {
            Node *delNode = front;
            front = front->nxt;

            if (front == nullptr)
                rear = nullptr;

            delete delNode;
            cout << "\n\033[3;34mQuery deleted successfully\n\033[0m";
            return;
        }

        Node *temp = front;

        while (temp->nxt != nullptr && temp->nxt->address != add)
        {
            temp = temp->nxt;
        }
        if (temp->nxt == nullptr)
        {
            cout << "\n\033[3;34mError: IP address not found\n\033[0m";
            return;
        }
        // Delete node
        Node *delNode = temp->nxt;
        temp->nxt = delNode->nxt;

        if (delNode == rear)
        {
            rear = temp;
        }
        delete delNode;
        cout << "Query deleted successfully\n";
    }
    // display
    void viewAllQueuery()
    {
        if (isempty())
        {
            cout << "\n\033[3;34mQueue is empty\033[0m\n";
            return;
        }
        int numb=1;
        Node *temp = front;
        cout << "\n\033[1;3;32mAll Queueries: \033[0m\n\n";
        while (temp != nullptr)
        {
            cout << "\033[1;31m" << numb << ".\033[35m \033[33mFrom\033[0m " << temp->address << " | \033[36mTo site:\033[0m " << temp->site << endl;
            temp = temp->nxt;
            numb++;
        }
    }
};
//main menu
void mainMenu(FireWall* requests){
    int usrInp;
    string add, site;
    do{
        clearScrren();
        cout << "-------  Manual controlling Firewall  --------\n\n";
        cout << "1. Send Request\n2. Display All queueries\n3. Delete queuery by IP Address\n4. Send all packets\n5. Exit\n\nSelect option: ";
        try
        {
            cin >> usrInp;
            if (cin.fail() || usrInp < 1 || usrInp > 5)
            {
                throw "please type correct option";
            }
    }
    catch (const char *error)
    {
        cout << "\n\033[1;31m" << error << "\033[0m\n\n";
        cin.clear();
        cin.ignore(1000,'\n');
        screenPass();
    }
    // conditions
    if (usrInp == 1)
    {
        cout << "\033[36mEnter ip address: \033[0m";
        cin >>add;
        cout << "\033[36mEnter site address: \033[0m";
        cin>>site;
        requests->addRequest(add,site);
    }
    else if (usrInp == 2)
    {
        requests->viewAllQueuery();
        screenPass();
    }
    else if (usrInp == 3)
    {
        cout<<"Enter Ip address: ";
        cin>>add;
        requests->removeByIp(add);
        screenPass();
    }
    else if (usrInp == 4)
    {
        requests->sendAllPacket();
        screenPass();
    }
    else if (usrInp == 5) return;
    }while(true);
}
//main menu
int main()
{
    FireWall q;
    mainMenu(&q);
    return 0;
}

