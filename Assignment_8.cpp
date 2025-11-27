struct Node {
    int key;
    Node *left, *right;
    Node(int k): key(k), left(nullptr), right(nullptr) {}
};

//////Q1
void preorder(Node* root, vector<int> &out) {
    if (!root) return;
    out.push_back(root->key);
    preorder(root->left, out);
    preorder(root->right, out);
}
void inorder(Node* root, vector<int> &out) {
    if (!root) return;
    inorder(root->left, out);
    out.push_back(root->key);
    inorder(root->right, out);
}
void postorder(Node* root, vector<int> &out) {
    if (!root) return;
    postorder(root->left, out);
    postorder(root->right, out);
    out.push_back(root->key);
}

/////Q2
//Recursive
Node* bst_search_recursive(Node* root, int key) {
    if (!root) return nullptr;
    if (root->key == key) return root;
    if (key < root->key) return bst_search_recursive(root->left, key);
    return bst_search_recursive(root->right, key);
}
//Non recursive
Node* bst_search_iterative(Node* root, int key) {
    Node* cur = root;
    while (cur) {
        if (cur->key == key) return cur;
        if (key < cur->key) cur = cur->left;
        else cur = cur->right;
    }
    return nullptr;
}

// (b) Maximum element 
Node* bst_max(Node* root) {
    if (!root) return nullptr;
    Node* cur = root;
    while (cur->right) cur = cur->right;
    return cur;
}
// (c) Minimum element
Node* bst_min(Node* root) {
    if (!root) return nullptr;
    Node* cur = root;
    while (cur->left) cur = cur->left;
    return cur;
}

// (d) In-order successor of a node with given key

Node* inorder_successor(Node* root, int key) {
    
    Node* target = bst_search_iterative(root, key);
    if (!target) return nullptr;
    
    if (target->right) return bst_min(target->right);
    Node* succ = nullptr;
    Node* ancestor = root;
    while (ancestor && ancestor != target) {
        if (target->key < ancestor->key) {
            succ = ancestor;
            ancestor = ancestor->left;
        } else {
            ancestor = ancestor->right;
        }
    }
    return succ;
}

// (e) In-order predecessor of a node with given key
Node* inorder_predecessor(Node* root, int key) {
    Node* target = bst_search_iterative(root, key);
    if (!target) return nullptr;
    if (target->left) return bst_max(target->left);
    Node* pred = nullptr;
    Node* ancestor = root;
    while (ancestor && ancestor != target) {
        if (target->key > ancestor->key) {
            pred = ancestor;
            ancestor = ancestor->right;
        } else {
            ancestor = ancestor->left;
        }
    }
    return pred;
}

//Q3

// (a) Insertion
Node* bst_insert(Node* root, int key) {
    if (!root) return new Node(key);
    Node* cur = root;
    Node* parent = nullptr;
    while (cur) {
        parent = cur;
        if (key == cur->key) return root; 
        if (key < cur->key) cur = cur->left;
        else cur = cur->right;
    }
    if (key < parent->key) parent->left = new Node(key);
    else parent->right = new Node(key);
    return root;
}

//(b)deletion
Node* bst_delete(Node* root, int key) {
    if (!root) return nullptr;
    if (key < root->key) {
        root->left = bst_delete(root->left, key);
    } else if (key > root->key) {
        root->right = bst_delete(root->right, key);
    } else {
       
        if (!root->left) {
            Node* r = root->right;
            delete root;
            return r;
        } else if (!root->right) {
            Node* l = root->left;
            delete root;
            return l;
        } else {
            
            Node* succ = bst_min(root->right);
            root->key = succ->key;
            root->right = bst_delete(root->right, succ->key);
        }
    }
    return root;
}

// (c) Maximum depth (height)
int max_depth(Node* root) {
    if (!root) return 0;
    return 1 + max(max_depth(root->left), max_depth(root->right));
}
// (d) Minimum depth (shortest root-to-leaf)
int min_depth(Node* root) {
    if (!root) return 0;
    if (!root->left) return 1 + min_depth(root->right);
    if (!root->right) return 1 + min_depth(root->left);
    return 1 + min(min_depth(root->left), min_depth(root->right));
}

//Q4
bool is_bst_util(Node* root, long long minv, long long maxv) {
    if (!root) return true;
    if (root->key <= minv || root->key >= maxv) return false;
    return is_bst_util(root->left, minv, root->key) &&
           is_bst_util(root->right, root->key, maxv);
}
bool is_bst(Node* root) {
    return is_bst_util(root, LLONG_MIN, LLONG_MAX);
}

//Q5 Heapsort
void heapify_max(int a[], int n, int i) {
    int largest = i;
    int l = 2*i + 1, r = 2*i + 2;
    if (l < n && a[l] > a[largest]) largest = l;
    if (r < n && a[r] > a[largest]) largest = r;
    if (largest != i) {
        swap(a[i], a[largest]);
        heapify_max(a, n, largest);
    }
}

void heapsort_increasing(int a[]) {
    int n = (int)a.size();
    
    for (int i = n/2 - 1; i >= 0; --i) heapify_max(a, n, i);
    
    for (int i = n-1; i > 0; --i) {
        swap(a[0], a[i]);         
        heapify_max(a, i, 0);    
    }
}

void heapify_min(int a[], int n, int i) {
    int smallest = i;
    int l = 2*i + 1, r = 2*i + 2;
    if (l < n && a[l] < a[smallest]) smallest = l;
    if (r < n && a[r] < a[smallest]) smallest = r;
    if (smallest != i) {
        swap(a[i], a[smallest]);
        heapify_min(a, n, smallest);
    }
}

void heapsort_decreasing(int a[]) {
    int n = (int)a.size();
   
    for (int i = n/2 - 1; i >= 0; --i) {
        heapify_min(a, n, i);
    }
    for (int i = n-1; i > 0; --i) {
        swap(a[0], a[i]);         
        heapify_min(a, i, 0);
    }
}
//Q6
class PriorityQueue {
public:
    int heap[100];
    int size;

    PriorityQueue() {
        size = 0;
    }

    
    void heapify(int i) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        
        if (left < size && heap[left] > heap[largest])
            largest = left;

        
        if (right < size && heap[right] > heap[largest])
            largest = right;

        
        if (largest != i) {
            swap(heap[i], heap[largest]);
            heapify(largest);
        }
    }

   
    void insert(int val) {
        heap[size] = val;
        int i = size;
        size++;

        
        while (i != 0 && heap[(i - 1) / 2] < heap[i]) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    
    int deleteMax() {
        if (size <= 0) {
            cout << "Priority Queue Empty!\n";
            return -1;
        }

        int maxVal = heap[0];
        heap[0] = heap[size - 1];
        size--;

        heapify(0);
        return maxVal;
    }

    
    void buildHeap(int arr[], int n) {
        size = n;
        for (int i = 0; i < n; i++)
            heap[i] = arr[i];

        
        for (int i = (size / 2) - 1; i >= 0; i--)
            heapify(i);
    }

    
    void display() {
        for (int i = 0; i < size; i++)
            cout << heap[i] << " ";
        cout << endl;
    }
};
    