// Merge sort on an array of Bug pointers, highest severity first (stable)
class Sorting
{
private:
    // عاملينها ستاتيك عشان نستدعيها من غير ما نعمل اوبجكت
    static void merge(Bug **arr, Bug **tmp, int lo, int mid, int hi)
    {
        int i = lo, j = mid + 1, k = lo;
        while (i <= mid && j <= hi)
        {
            if (arr[i]->severity >= arr[j]->severity)
                tmp[k++] = arr[i++];
            else
                tmp[k++] = arr[j++];
        }
        while (i <= mid)
            tmp[k++] = arr[i++];
        while (j <= hi)
            tmp[k++] = arr[j++];
        for (k = lo; k <= hi; k++)
            arr[k] = tmp[k];
    }
    static void sortRange(Bug **arr, Bug **tmp, int lo, int hi)
    {
        if (lo >= hi)
            return;
        int mid = (lo + hi) / 2;
        sortRange(arr, tmp, lo, mid);
        sortRange(arr, tmp, mid + 1, hi);
        merge(arr, tmp, lo, mid, hi);
    }

public:
    static void mergeSortBySeverity(Bug **arr, int n)
    {
        if (n < 2)
            return;
        Bug **tmp = new Bug *[n];
        sortRange(arr, tmp, 0, n - 1);
        delete[] tmp;
    }
};