// Binary search tree
struct Node
{
    Bug data;
    Node *left, *right;
    Node(Bug b)
    {
        data = b;
        left = right = NULL;
    }
};
class BST
{
private:
    Node *root;
    int count;
    Node *insertNode(Node *root, Bug b)
    {
        if (root == NULL)
            return new Node(b);
        if (b.id < root->data.id)
            root->left = insertNode(root->left, b);
        else
            root->right = insertNode(root->right, b);
        return root;
    }
    // بنجيب اصغر نود في الشمال
    Node *findMin(Node *curr)
    {
        while (curr->left != NULL)
            curr = curr->left;
        return curr;
    }
    // بنمسح نود من الشجرة ونرجع الجديد بعد المسح
    Node *delNode(Node *root, int x)
    {
        if (root == NULL)
            return root;
        if (root->data.id > x)
            root->left = delNode(root->left, x);
        else if (root->data.id < x)
            root->right = delNode(root->right, x);
        else
        {
            // بنرجع الروت اليمين بعد منمسح النود
            if (root->left == NULL)
            {
                Node *temp = root->right;
                delete root;
                return temp;
            }
            // بنرجع الروت الشمال بعد منمسح النود
            if (root->right == NULL)
            {
                Node *temp = root->left;
                delete root;
                return temp;
            }
            // بنجيب اصغر قيمة من الشجرة اليمين ونحطها مكان النود اللي هتتمسح
            Node *fin = findMin(root->right);
            root->data = fin->data;
            root->right = delNode(root->right, fin->data.id);
        }
        return root;
    }
    Bug *searchNode(Node *root, int key, int &steps)
    {
        if (root == NULL)
            return NULL;
        steps++;
        if (root->data.id == key)
            return &root->data;
        if (key > root->data.id)
            return searchNode(root->right, key, steps);
        else
            return searchNode(root->left, key, steps);
    }
    void inorderTraversal(Node *node)
    {
        // بنطبع من الصغير للكبير (شمال، روت، يمين)
        if (node == NULL)
            return;
        inorderTraversal(node->left);
        cout << node->data.id << " ";
        inorderTraversal(node->right);
    }

    void preorderTraversal(Node *node)
    {
        // بنطبع بترتيب الاضافة (روت، شمال، يمين)
        if (node == NULL)
            return;
        cout << node->data.id << " ";
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }

    void postorderTraversal(Node *node)
    {
        // بنطبع من الاخر للاول (شمال، يمين، روت)
        if (node == NULL)
            return;
        postorderTraversal(node->left);
        postorderTraversal(node->right);
        cout << node->data.id << " ";
    }
    // بنجيب رتفاع الشجرة من الروت
    int getHeight(Node *root)
    {
        if (root == NULL)
            return 0;
        int l = getHeight(root->left);
        int r = getHeight(root->right);
        int bigger;
        if (l > r)
            bigger = l;
        else
            bigger = r;
        return 1 + bigger;
    }
    // بنستدعي البجز من الاصغر للاكبر ونحطهم في مصفوفة
    void fillArray(Node *node, Bug **arr, int &idx)
    {
        if (node == NULL)
            return;
        fillArray(node->left, arr, idx);
        arr[idx++] = &node->data;
        fillArray(node->right, arr, idx);
    }

    void destroy(Node *node)
    {
        if (node == NULL)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST()
    {
        root = NULL;
        count = 0;
    }
    ~BST() { destroy(root); }
    bool insert(Bug b)
    {
        //  بنشوف ال ID موجود قبل كده ولا لا
        if (search(b.id) != NULL)
            return false;
        root = insertNode(root, b);
        count++;
        return true;
    }
    bool remove(int id)
    {
        if (search(id) == NULL)
            return false;
        root = delNode(root, id);
        count--;
        return true;
    }
    Bug *search(int id, int &steps)
    {
        steps = 0;
        return searchNode(root, id, steps);
    }
    // نفس اللي فوقيها بس من غير عداد الخطوات (overloading)
    Bug *search(int id)
    {
        int steps;
        return search(id, steps);
    }
    void printInorder() { inorderTraversal(root); }
    void printPreorder() { preorderTraversal(root); }
    void printPostorder() { postorderTraversal(root); }
    bool isEmpty() { return root == NULL; }
    int size() { return count; }
    int height() { return getHeight(root); }
    // inorder, arr must hold size() items
    int toArray(Bug **arr)
    {
        int idx = 0;
        fillArray(root, arr, idx);
        return idx;
    }
};
