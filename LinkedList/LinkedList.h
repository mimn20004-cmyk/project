// Singly linked list of developer assignments

struct Assignment
{
    int bugId;
    string developer;
};
struct ListNode
{
    Assignment data;
    ListNode *next;
};

class LinkedList
{
private:
    ListNode *head;
    ListNode *tail;
    int count;

    void spaces(int n)
    {
        for (int i = 0; i < n; i++)
            cout << " ";
    }

public:
    // كونستركتور بيتنفذ تلقائي لما الليست تتعمل وبيبدئها فاضية
    LinkedList()
    {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    ~LinkedList()
    // ديستركتور بيتنفذ تلقائي لما الليست تتشال وبيشيل كل العناصر اللي فيها
    {
        while (head != nullptr)
        {
            ListNode *n = head;
            head = head->next;
            delete n;
        }
    }

    void push_back(int bugId, string developer)
    {
        ListNode *n = new ListNode;
        n->data.bugId = bugId;
        n->data.developer = developer;
        n->next = nullptr;
        if (tail == nullptr)
            head = n;
        else
            tail->next = n;
        tail = n;
        count++;
    }

    bool removeByBug(int bugId)
    {
        ListNode *prev = nullptr;
        ListNode *cur = head;
        while (cur != nullptr && cur->data.bugId != bugId)
        {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr)
            return false;
        if (prev == nullptr)
            head = cur->next;
        else
            prev->next = cur->next;
        if (cur == tail)
            tail = prev;
        delete cur;
        count--;
        return true;
    }

    Assignment *search(int bugId)
    {
        for (ListNode *p = head; p != nullptr; p = p->next)
            if (p->data.bugId == bugId)
                return &p->data;
        return nullptr;
    }
    int countFor(string developer)
    {
        int n = 0;
        for (ListNode *p = head; p != nullptr; p = p->next)
            if (p->data.developer == developer)
                n++;
        return n;
    }

    bool isEmpty() { return head == nullptr; }
    int size() { return count; }
    
    void display()
    {
        if (isEmpty())
        {
            cout << "No developer assignments yet.\n";
            return;
        }
        cout << "Developer assignments (oldest first):\n";
        int i = 1;
        for (ListNode *p = head; p != nullptr; p = p->next, i++)
            cout << "  " << i << ". Bug " << p->data.bugId << " -> " << p->data.developer << "\n";
    }

    // one line per developer, printed the first time the name shows up in the list
    void printWorkload()
    {
        if (isEmpty())
        {
            cout << "No developer assignments yet.\n";
            return;
        }
        cout << "Developer";
        spaces(7);
        cout << "Assigned bugs\n";
        cout << string(30, '-') << "\n";
        for (ListNode *p = head; p != nullptr; p = p->next)
        {
            bool seenBefore = false;
            for (ListNode *q = head; q != p; q = q->next)
                if (q->data.developer == p->data.developer)
                    seenBefore = true;
            if (!seenBefore)
            {
                cout << p->data.developer;
                spaces(16 - (int)p->data.developer.size());
                cout << countFor(p->data.developer) << "\n";
            }
        }
    }
};
