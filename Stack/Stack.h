// Stack of status changes, used for undo
#include <iostream>
using namespace std;
struct StatusChange
{
    int bugId;
    int oldStatus;
    int newStatus;
};
struct StackNode
{
    StatusChange data;
    StackNode *next;
};

class Stack
{
private:
    StackNode *topNode;
    int count;

public:
    Stack()
    {
        topNode = nullptr;
        count = 0;
    }

    ~Stack()
    {
        while (!isEmpty())
            pop();
    }
    // add a change on top
    void push(StatusChange c)
    {
        StackNode *newNode = new StackNode;
        newNode->data = c;
        newNode->next = topNode;
        topNode = newNode;
        count++;
    }
    // remove the top change and return it (check isEmpty() before calling)
    StatusChange pop()
    {
        StackNode *oldTop = topNode;
        StatusChange result = oldTop->data;
        topNode = oldTop->next;
        delete oldTop;
        count--;
        return result;
    }
    // بنستخدمها في ال undo list (ctrl+z)
    StatusChange peek()
    {
        return topNode->data;
    }
    bool isEmpty()
    {
        return topNode == nullptr;
    }
    int size()
    {
        return count;
    }

    void display()
    {
        if (topNode == nullptr)
        {
            cout << "No status changes recorded.\n";
            return;
        }
        cout << "Recent status changes (newest first):\n";
        int i = 1;
        for (StackNode *current = topNode; current != nullptr; current = current->next, i++)
        {
            cout << "  " << i << ". Bug " << current->data.bugId << ": "
                 << statusName(current->data.oldStatus) << " -> "
                 << statusName(current->data.newStatus) << "\n";
        }
    }

    // لوعندي اتنين متشابهين في استاك وعايز امسحهم فبعمل استاك فاضي جديد وامسحهم من الاستاك الاصلي واحط الباقيين في الاستاك الجديد وبعدين ارجع احطهم في الاستاك الاصلي
    // وبحط temp في الاستاك الاصلي عشان يبقي الاستاك الاصلي زي ما كان قبل ما امسح
    int removeByBug(int bugId)
    {
        Stack temp;
        int removed = 0;
        while (!isEmpty())
        {
            StatusChange c = pop();
            if (c.bugId == bugId)
                removed++;
            else
                temp.push(c);
        }
        while (!temp.isEmpty())
        {
            push(temp.pop());
        }
        return removed;
    }

    int countForBug(int bugId)
    {
        int n = 0;
        for (StackNode *current = topNode; current != nullptr; current = current->next)
        {
            if (current->data.bugId == bugId)
                n++;
        }
        return n;
    }
};