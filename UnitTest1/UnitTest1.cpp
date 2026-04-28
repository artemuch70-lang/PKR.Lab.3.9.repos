#include "pch.h"
#include "CppUnitTest.h"
#include "../PKR.Lab.3.9.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace BinaryTreeLabTests
{
    TEST_CLASS(BinaryTreeLabTests)
    {
    public:

        // 1. Тестуємо правильність побудови БДП (менші зліва, більші справа)
        TEST_METHOD(TestInsertBST)
        {
            TreeNode* root = nullptr;
            insertBST(root, 10);
            insertBST(root, 5);
            insertBST(root, 15);

            Assert::IsNotNull(root);
            Assert::AreEqual(10, root->info);           // Корінь

            Assert::IsNotNull(root->left);
            Assert::AreEqual(5, root->left->info);      // Лівий нащадок (менший)

            Assert::IsNotNull(root->right);
            Assert::AreEqual(15, root->right->info);    // Правий нащадок (більший)

            freeTree(root);
        }

        // 2. Тестуємо головну логіку Варіанту 6 (Пошук першого максимуму)
        TEST_METHOD(TestVariant6_FindFirstMaxPreOrder)
        {
            // Створюємо специфічне дерево вручну, щоб зімітувати дублікати:
            //        10
            //       /  \
            //   (А)15   8
            //     /  \
            //    5   15(Б)

            TreeNode* root = new TreeNode{ 10, nullptr, nullptr };
            TreeNode* nodeA = new TreeNode{ 15, nullptr, nullptr }; // Це ПЕРШИЙ максимум (Вузол А)
            TreeNode* node8 = new TreeNode{ 8, nullptr, nullptr };
            TreeNode* node5 = new TreeNode{ 5, nullptr, nullptr };
            TreeNode* nodeB = new TreeNode{ 15, nullptr, nullptr }; // Це ДРУГИЙ максимум (Вузол Б)

            // Зв'язуємо вузли
            root->left = nodeA;
            root->right = node8;
            nodeA->left = node5;
            nodeA->right = nodeB;

            TreeNode* maxNode = nullptr;

            // Дія: шукаємо максимум
            findFirstMaxPreOrder(root, maxNode);

            // Перевірка 1: Чи взагалі знайшлося правильне значення?
            Assert::IsNotNull(maxNode);
            Assert::AreEqual(15, maxNode->info);

            // Перевірка 2 (Найголовніша): Чи це саме Вузол А? 
            // Порівнюємо адреси пам'яті. Вказівник має співпадати з nodeA, і НЕ співпадати з nodeB.
            Assert::IsTrue(maxNode == nodeA);
            Assert::IsFalse(maxNode == nodeB);

            // Очищаємо пам'ять
            freeTree(root);
        }

        // 3. Тестуємо, чи правильно звільняється пам'ять
        TEST_METHOD(TestFreeTree)
        {
            TreeNode* root = nullptr;
            insertBST(root, 100);
            insertBST(root, 50);

            Assert::IsNotNull(root); // До очищення корінь існує

            freeTree(root);

            Assert::IsNull(root);    // Після очищення корінь має стати NULL
        }
    };
}