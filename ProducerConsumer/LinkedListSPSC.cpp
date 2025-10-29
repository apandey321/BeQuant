#include <mutex>
#include <condition_variable>

template <typename T>
class BlockingQueue {
private:
    struct Node
    {
        T data;
        Node* next;
        Node(const T& val): data(val), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    std::condition_variable cv;
    std::mutex mtx;
public:
    BlockingQueue() {
        head = tail = nullptr;
    }

    ~BlockingQueue() {
        Node* current = head;
        while (current) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void push(const T& val) {
        Node* newNode= new Node(val);
        std::unique_lock<std::mutex> lock(mtx);
        if(tail == nullptr)
        {
            tail = newNode;
            head = newNode;
        }
        else
        {
           tail->next = newNode;
           tail = newNode; 
        }
        cv.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this] { return head != nullptr;});
        Node* oldHead = head;
        head = head->next;
        if(!head)
        {
            tail = nullptr;
        }
        T ret = oldHead->data;
        delete oldHead;
        return ret;
    }
};
