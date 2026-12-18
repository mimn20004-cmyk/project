// Circular array queue of bug IDs waiting for triage
const int QUEUE_CAPACITY = 10;
class Queue
{
private:
    int data[QUEUE_CAPACITY];
    int frontIdx;
    int count;

public:
    Queue()
    {
        frontIdx = 0;
        count = 0;
    }

    bool isEmpty() { return count == 0; }
    bool isFull() { return count == QUEUE_CAPACITY; }
    int size() { return count; }

    // بيتاكد لو الطابور لو مليان قبل ميضيف عناصر جديدة
    void enqueue(int bugId)
    {
        // باقي القسمة على 10 عشان لو وصلنا لنهاية المصفوفة يرجع يعد من اولها
        data[(frontIdx + count) % QUEUE_CAPACITY] = bugId;
        count++;
    }
    // بنطبق fifo اللي بيدخل الاول يخرج الاول
    int dequeue()
    {
        int id = data[frontIdx];
        frontIdx = (frontIdx + 1) % QUEUE_CAPACITY;
        count--;
        return id;
    }
    // بترجع اول عنصر في الطابور من غير ما تشيله
    int front() { return data[frontIdx]; }

    void display()
    {
        if (isEmpty())
        {
            cout << "The triage queue is empty.\n";
            return;
        }
        cout << "Triage queue (front first), " << count << " of " << QUEUE_CAPACITY << " used:\n";
        for (int i = 0; i < count; i++)
            cout << "  " << (i + 1) << ". Bug " << data[(frontIdx + i) % QUEUE_CAPACITY] << "\n";
    }

    // بترتب العنصر في الطابور، أو صفر لو مش موجود
    int positionOf(int bugId)
    {
        for (int i = 0; i < count; i++)
            if (data[(frontIdx + i) % QUEUE_CAPACITY] == bugId)
                return i + 1;
        return 0;
    }
    // بنشيل كل العناصر واحد واحد
    // ونرجّع الباقيين ما عدا المطلوب، فالترتيب ما بيتغيرش
    bool removeById(int bugId)
    {
        int n = count;
        for (int i = 0; i < n; i++)
        {
            int v = dequeue();
            if (v != bugId)
                enqueue(v);
        }
        return count < n;
    }
};