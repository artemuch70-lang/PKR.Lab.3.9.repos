// PKR.Lab.3.9.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

using namespace std;

// Структура вузла бінарного дерева
struct TreeNode {
    int info;
    TreeNode* left;
    TreeNode* right;
};

void freeTree(TreeNode*& root) {
    if (root != nullptr) {
        freeTree(root->left);
        freeTree(root->right);
        delete root;
        root = nullptr;
    }
}


void printTree(TreeNode* root, int space, TreeNode* currentHighlight) {
    if (root == nullptr) return;

    space += 5;

    printTree(root->right, space, currentHighlight);

    cout << endl;
    for (int i = 5; i < space; i++) cout << " ";

    if (root == currentHighlight) {
        cout << "[" << root->info << "]\n";
    }
    else {
        cout << root->info << "\n";
    }

    printTree(root->left, space, currentHighlight);
}

int countNodes(TreeNode* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void insertBST(TreeNode*& root, int value) {
    if (root == nullptr) {
        root = new TreeNode;
        root->info = value;
        root->left = nullptr;
        root->right = nullptr;
        return;
    }
    if (value < root->info) {
        insertBST(root->left, value);
    }
    else if (value > root->info) {
        insertBST(root->right, value);
    }
}

void createBST(TreeNode*& root, int count) {
    freeTree(root);
    cout << "Введiть " << count << " значень:\n";
    for (int i = 0; i < count; i++) {
        int val;
        cin >> val;
        insertBST(root, val);
    }
}

TreeNode* buildRegularTree(int count) {
    if (count == 0) return nullptr;

    TreeNode* tmp = new TreeNode;
    cout << "Введiть значення вузла: ";
    cin >> tmp->info;

    int nl = count / 2;
    int nr = count - nl - 1;

    tmp->left = buildRegularTree(nl);
    tmp->right = buildRegularTree(nr);

    return tmp;
}

void createRegularTree(TreeNode*& root, int count) {
    freeTree(root);
    root = buildRegularTree(count);
}

void storeInorder(TreeNode* root, int* arr, int& index) {
    if (root == nullptr) return;
    storeInorder(root->left, arr, index);
    arr[index++] = root->info;
    storeInorder(root->right, arr, index);
}


TreeNode* buildBalancedBST(int* arr, int start, int end) {
    if (start > end) return nullptr;

    int mid = (start + end) / 2;
    TreeNode* root = new TreeNode;
    root->info = arr[mid];
    root->left = buildBalancedBST(arr, start, mid - 1);
    root->right = buildBalancedBST(arr, mid + 1, end);

    return root;
}

void balanceBST(TreeNode*& root) {
    int n = countNodes(root);
    if (n <= 2) return;

    int* arr = new int[n];
    int idx = 0;
    storeInorder(root, arr, idx);

    freeTree(root);
    root = buildBalancedBST(arr, 0, n - 1); 

    delete[] arr;
}


void deleteNodeBST(TreeNode*& root, int value) {
    if (root == nullptr) return;

    if (value < root->info) {
        deleteNodeBST(root->left, value);
    }
    else if (value > root->info) {
        deleteNodeBST(root->right, value);
    }
    else {

        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            root = temp;
        }
        else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            root = temp;
        }
        else {
            TreeNode* minRight = root->right;
            while (minRight->left != nullptr) {
                minRight = minRight->left;
            }
            root->info = minRight->info;
            deleteNodeBST(root->right, minRight->info);
        }
    }
}


void deleteBranch(TreeNode*& root, int value) {
    if (root == nullptr) return;

    if (value < root->info) {
        deleteBranch(root->left, value);
    }
    else if (value > root->info) {
        deleteBranch(root->right, value);
    }
    else {
        freeTree(root);
    }
}


void findFirstMaxPreOrder(TreeNode* root, TreeNode*& maxNode) {
    if (root == nullptr) return;
    if (maxNode == nullptr || root->info > maxNode->info) {
        maxNode = root;
    }

    findFirstMaxPreOrder(root->left, maxNode);

    findFirstMaxPreOrder(root->right, maxNode);
}

void processVariant(TreeNode* root) {
    if (root == nullptr) {
        cout << "Дерево порожнє! Спочатку створiть його.\n";
        return;
    }

    TreeNode* maxNode = nullptr;

    findFirstMaxPreOrder(root, maxNode);
    cout << "\n--- РЕЗУЛЬТАТ ВИКОНАННЯ ВАРІАНТУ 6 ---\n";
    cout << "Максимальне значення: " << maxNode->info << "\n";
    cout << "Дерево з видiленим ПЕРШИМ знайденим максимумом (префiксний обхiд):\n";

    printTree(root, 0, maxNode);

    cout << "----------------------------------------\n";
}


void showMenu() {
    cout << "\n================= МЕНЮ =================\n";
    cout << "1. Створити звичайне бiнарне дерево\n";
    cout << "2. Створити бiнарне дерево пошуку (БДП)\n";
    cout << "3. Вивести дерево на екран\n";
    cout << "4. Додати елемент у БДП\n";
    cout << "5. Збалансувати БДП\n";
    cout << "6. Видалити вузол з БДП (без нащадкiв, 1 або 2 нащадки)\n";
    cout << "7. Видалити цiлу гiлку з дерева\n";
    cout << "8. Виконати завдання Варіанту 6\n";
    cout << "0. Вийти\n";
    cout << "========================================\n";
    cout << "Ваш вибiр: ";
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    TreeNode* root = nullptr;
    int choice, count, value;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Введiть кiлькiсть елементiв: ";
            cin >> count;
            createRegularTree(root, count);
            break;
        case 2:
            cout << "Введiть кiлькiсть елементiв: ";
            cin >> count;
            createBST(root, count);
            break;
        case 3:
            cout << "\nДЕРЕВО:\n";
            // Передаємо root і як старт, і як поточний для підсвітки (для прикладу підсвітимо корінь)
            printTree(root, 0, root);
            break;
        case 4:
            cout << "Введiть значення для додавання: ";
            cin >> value;
            insertBST(root, value);
            break;
        case 5:
            balanceBST(root);
            cout << "Дерево збалансовано!\n";
            break;
        case 6:
            cout << "Введiть значення вузла для видалення: ";
            cin >> value;
            deleteNodeBST(root, value);
            break;
        case 7:
            cout << "Введiть значення вузла, гiлку якого треба видалити: ";
            cin >> value;
            deleteBranch(root, value);
            break;
        case 8:
            processVariant(root);
            break;
        case 0:
            cout << "Вихiд...\n";
            freeTree(root);
            break;
        default:
            cout << "Помилка! Неправильний вибiр.\n";
        }
    } while (choice != 0);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
