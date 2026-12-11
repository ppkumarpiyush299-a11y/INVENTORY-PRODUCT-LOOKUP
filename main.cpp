
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

struct Product {
    int id;
    string name;
    double price;
    int stock;
};

// ================= BST NODE =================
struct Node {
    Product data;
    Node* left;
    Node* right;

    Node(Product p) {
        data = p;
        left = right = nullptr;
    }
};

// ================= BST =================
class Inventory {
private:
    Node* root;

    Node* insert(Node* node, Product p) {
        if (node == nullptr)
            return new Node(p);

        if (p.id < node->data.id)
            node->left = insert(node->left, p);
        else if (p.id > node->data.id)
            node->right = insert(node->right, p);

        return node;
    }

    Node* search(Node* node, int id) {
        if (node == nullptr || node->data.id == id)
            return node;

        if (id < node->data.id)
            return search(node->left, id);

        return search(node->right, id);
    }

    Node* minimum(Node* node) {
        while (node && node->left)
            node = node->left;
        return node;
    }

    Node* deleteNode(Node* node, int id) {
        if (!node) return nullptr;

        if (id < node->data.id)
            node->left = deleteNode(node->left, id);
        else if (id > node->data.id)
            node->right = deleteNode(node->right, id);
        else {
            if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = minimum(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data.id);
        }
        return node;
    }

    void inorder(Node* node, vector<Product>& products) {
        if (!node) return;

        inorder(node->left, products);
        products.push_back(node->data);
        inorder(node->right, products);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    Inventory() {
        root = nullptr;
    }

    ~Inventory() {
        destroy(root);
    }

    void add(Product p) {
        if (search(root, p.id)) {
            cout << "\nProduct ID already exists!\n";
            return;
        }

        root = insert(root, p);
        cout << "\nProduct added successfully!\n";
    }

    void display() {
        vector<Product> products;
        inorder(root, products);

        if (products.empty()) {
            cout << "\nInventory is empty!\n";
            return;
        }

        cout << "\nID\tName\t\tPrice\tStock\n";
        cout << "---------------------------------------------\n";

        for (const auto& p : products) {
            cout << p.id << "\t" << p.name << "\t\t"
                 << p.price << "\t" << p.stock << "\n";
        }
    }

    void searchBST(int id) {
        Node* result = search(root, id);

        if (!result) {
            cout << "\nProduct not found!\n";
            return;
        }

        show(result->data);
    }

    void remove(int id) {
        if (!search(root, id)) {
            cout << "\nProduct not found!\n";
            return;
        }

        root = deleteNode(root, id);
        cout << "\nProduct deleted successfully!\n";
    }

    bool update(int id, double price, int stock) {
        Node* result = search(root, id);

        if (!result) return false;

        result->data.price = price;
        result->data.stock = stock;
        return true;
    }

    vector<Product> getProducts() {
        vector<Product> products;
        inorder(root, products);
        return products;
    }

    static void show(Product p) {
        cout << "\nProduct Details\n";
        cout << "ID: " << p.id << "\n";
        cout << "Name: " << p.name << "\n";
        cout << "Price: " << p.price << "\n";
        cout << "Stock: " << p.stock << "\n";
    }
};

// ================= BINARY SEARCH =================
void binarySearchProduct(vector<Product> products, int id) {
    sort(products.begin(), products.end(),
         [](Product a, Product b) {
             return a.id < b.id;
         });

    int low = 0;
    int high = (int)products.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (products[mid].id == id) {
            Inventory::show(products[mid]);
            return;
        }

        if (products[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }

    cout << "\nProduct not found!\n";
}

// ================= HEAP SORT =================
void heapify(vector<Product>& a, int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && a[left].price < a[smallest].price)
        smallest = left;

    if (right < n && a[right].price < a[smallest].price)
        smallest = right;

    if (smallest != i) {
        swap(a[i], a[smallest]);
        heapify(a, n, smallest);
    }
}

void heapSort(vector<Product> products) {
    int n = products.size();

    if (n == 0) {
        cout << "\nInventory is empty!\n";
        return;
    }

    // Build Min Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(products, n, i);

    // Heap Sort
    for (int i = n - 1; i > 0; i--) {
        swap(products[0], products[i]);
        heapify(products, i, 0);
    }

    cout << "\nPRODUCT RANKING (HIGHEST PRICE FIRST)\n";
    cout << "ID\tName\t\tPrice\tStock\n";
    cout << "---------------------------------------------\n";

    for (int i = n - 1; i >= 0; i--) {
        cout << products[i].id << "\t"
             << products[i].name << "\t\t"
             << products[i].price << "\t"
             << products[i].stock << "\n";
    }
}

// ================= MAIN =================
int main() {
    Inventory inv;
    int choice;

    do {
        cout << "\n========================================\n";
        cout << " INVENTORY PRODUCT LOOKUP & RANKING\n";
        cout << "========================================\n";
        cout << "1. Add Product\n";
        cout << "2. Display All Products\n";
        cout << "3. Search Product (BST)\n";
        cout << "4. Search Product (Binary Search)\n";
        cout << "5. Rank Products (Heap Sort)\n";
        cout << "6. Update Product\n";
        cout << "7. Delete Product\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input!\n";
            continue;
        }

        int id, stock;
        double price;
        Product p;

        switch (choice) {
        case 1:
            cout << "Enter Product ID: ";
            cin >> p.id;

            if (cin.fail()) break;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Product Name: ";
            getline(cin, p.name);

            cout << "Enter Price: ";
            cin >> p.price;

            cout << "Enter Stock: ";
            cin >> p.stock;

            if (cin.fail() || p.name.empty() ||
                p.price < 0 || p.stock < 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid product details!\n";
                break;
            }

            inv.add(p);
            break;

        case 2:
            inv.display();
            break;

        case 3:
            cout << "Enter Product ID: ";
            cin >> id;
            if (cin) inv.searchBST(id);
            break;

        case 4:
            cout << "Enter Product ID: ";
            cin >> id;
            if (cin)
                binarySearchProduct(inv.getProducts(), id);
            break;

        case 5:
            heapSort(inv.getProducts());
            break;

        case 6:
            cout << "Enter Product ID: ";
            cin >> id;
            cout << "Enter New Price: ";
            cin >> price;
            cout << "Enter New Stock: ";
            cin >> stock;

            if (cin && price >= 0 && stock >= 0) {
                if (inv.update(id, price, stock))
                    cout << "\nProduct updated successfully!\n";
                else
                    cout << "\nProduct not found!\n";
            } else {
                cout << "\nInvalid details!\n";
            }
            break;

        case 7:
            cout << "Enter Product ID: ";
            cin >> id;
            if (cin) inv.remove(id);
            break;

        case 8:
            cout << "\nThank you for using Inventory System!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 8);

    return 0;
}
