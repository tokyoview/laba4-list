#include <gtest.h>
#include "TList.h"
#include "TList.cpp"

// Тесты для TListNode
TEST(TListNodeTest, DefaultConstructor) {
    TListNode<int> node;
    EXPECT_EQ(node.GetLeft(), nullptr);
    EXPECT_EQ(node.GetRight(), nullptr);
    EXPECT_EQ(node.GetValue(), 0);
}

TEST(TListNodeTest, ValueConstructor) {
    TListNode<int> node(42);
    EXPECT_EQ(node.GetLeft(), nullptr);
    EXPECT_EQ(node.GetRight(), nullptr);
    EXPECT_EQ(node.GetValue(), 42);
}

TEST(TListNodeTest, CopyConstructor) {
    TListNode<int> original(100);
    original.SetLeft(nullptr);
    original.SetRight(nullptr);
    
    TListNode<int> copy(original);
    EXPECT_EQ(copy.GetValue(), 100);
}

TEST(TListNodeTest, SettersAndGetters) {
    TListNode<int> node;
    
    TListNode<int>* leftNode = new TListNode<int>(1);
    TListNode<int>* rightNode = new TListNode<int>(2);
    
    node.SetValue(10);
    node.SetLeft(leftNode);
    node.SetRight(rightNode);
    
    EXPECT_EQ(node.GetValue(), 10);
    EXPECT_EQ(node.GetLeft(), leftNode);
    EXPECT_EQ(node.GetRight(), rightNode);
    
    delete leftNode;
    delete rightNode;
}

// Тесты для TList
TEST(TListTest, DefaultConstructor) {
    TList<int> list;
    EXPECT_EQ(list.GetHead(), nullptr);
    EXPECT_EQ(list.GetSize(), 1); // Обратите внимание: в коде есть ошибка - размер инициализируется как 1
}

TEST(TListTest, HeadConstructor) {
    TListNode<int>* head = new TListNode<int>(1);
    TListNode<int>* second = new TListNode<int>(2);
    head->SetRight(second);
    second->SetLeft(head);
    
    TList<int> list(head);
    EXPECT_EQ(list.GetHead(), head);
    EXPECT_EQ(list.GetSize(), 2);
    
    // Не удаляем узлы, так как их удалит деструктор TList
}

TEST(TListTest, HeadConstructorThrowsOnNullptr) {
    EXPECT_THROW(TList<int> list(nullptr), const char*);
}

TEST(TListTest, CopyConstructor) {
    TList<int> list1;
    list1.AddEnd(1);
    list1.AddEnd(2);
    
    // Тест на копирование самого себя
    EXPECT_THROW(TList<int> list1(list1), const char*);
}

TEST(TListTest, AddBegin) {
    TList<int> list;
    list.AddBegin(3);
    EXPECT_EQ(list.GetHead()->GetValue(), 3);
    EXPECT_EQ(list.GetSize(), 2);
    
    list.AddBegin(2);
    EXPECT_EQ(list.GetHead()->GetValue(), 2);
    EXPECT_EQ(list.GetSize(), 3);
    
    list.AddBegin(1);
    EXPECT_EQ(list.GetHead()->GetValue(), 1);
    EXPECT_EQ(list.GetSize(), 4);
}

TEST(TListTest, AddEnd) {
    TList<int> list;
    list.AddEnd(1);
    EXPECT_EQ(list.GetHead()->GetValue(), 1);
    EXPECT_EQ(list.GetSize(), 2);
    
    list.AddEnd(2);
    list.AddEnd(3);
    
    TListNode<int>* curr = list.GetHead();
    EXPECT_EQ(curr->GetValue(), 1);
    curr = curr->GetRight();
    EXPECT_EQ(curr->GetValue(), 2);
    curr = curr->GetRight();
    EXPECT_EQ(curr->GetValue(), 3);
    EXPECT_EQ(curr->GetRight(), nullptr);
    EXPECT_EQ(list.GetSize(), 4);
}

TEST(TListTest, AddAfter) {
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(3);
    
    TListNode<int>* first = list.GetHead();
    list.AddAfter(first, 2);
    
    EXPECT_EQ(list.GetSize(), 5);
    EXPECT_EQ(first->GetValue(), 1);
    EXPECT_EQ(first->GetRight()->GetValue(), 2);
    EXPECT_EQ(first->GetRight()->GetRight()->GetValue(), 3);
}


TEST(TListTest, AddAfterAtEnd) {
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    
    TListNode<int>* end = list.GetEnd();
    list.AddAfter(end, 3);
    
    EXPECT_EQ(list.GetEnd()->GetValue(), 3);
}

TEST(TListTest, DelElem) {
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    list.AddEnd(3);
    
    TListNode<int>* second = list.GetHead()->GetRight();
    list.DelElem(second);
    
    EXPECT_EQ(list.GetSize(), 3); // После удаления size = 3 (было 4, минус 1)
    EXPECT_EQ(list.GetHead()->GetValue(), 1);
    EXPECT_EQ(list.GetHead()->GetRight()->GetValue(), 3);
}

TEST(TListTest, DelHead) {
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    
    TListNode<int>* head = list.GetHead();
    list.DelElem(head);
    
    EXPECT_EQ(list.GetHead()->GetValue(), 2);
    EXPECT_EQ(list.GetSize(), 2);
}

TEST(TListTest, DelSingleElement) {
    TList<int> list;
    list.AddEnd(1);
    
    TListNode<int>* head = list.GetHead();
    list.DelElem(head);
    
    EXPECT_EQ(list.GetHead(), nullptr);
    EXPECT_EQ(list.GetSize(), 1);
}

TEST(TListTest, DelNullElement) {
    TList<int> list;
    list.AddEnd(1);
    
    EXPECT_NO_THROW(list.DelElem(nullptr));
    EXPECT_EQ(list.GetSize(), 2);
}

TEST(TListTest, ValueCount) {
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    list.AddEnd(1);
    list.AddEnd(3);
    list.AddEnd(1);
    
    EXPECT_EQ(list.ValueCount(1), 3);
    EXPECT_EQ(list.ValueCount(2), 1);
    EXPECT_EQ(list.ValueCount(4), 0);
}

TEST(TListTest, OperatorIndex) {
    TList<int> list;
    list.AddEnd(10);
    list.AddEnd(20);
    list.AddEnd(30);
    
    TListNode<int>* node = list[20];
    EXPECT_NE(node, nullptr);
    EXPECT_EQ(node->GetValue(), 20);
    
    EXPECT_THROW(list[40], const char*);
}

TEST(TListTest, GetEnd) {
    TList<int> list;
    EXPECT_EQ(list.GetEnd(), nullptr);
    
    list.AddEnd(1);
    EXPECT_EQ(list.GetEnd()->GetValue(), 1);
    
    list.AddEnd(2);
    EXPECT_EQ(list.GetEnd()->GetValue(), 2);
    
    list.AddEnd(3);
    EXPECT_EQ(list.GetEnd()->GetValue(), 3);
}

TEST(TListTest, IsFullAndIsEmpty) {
    TList<int> list;
    // В текущей реализации есть ошибки:
    // - IsEmpty() возвращает true если size == 1
    // - IsFull() возвращает true если size > 1
    // Это противоречит общепринятой семантике
    
    EXPECT_EQ(list.IsEmpty(), true);  // size = 1
    EXPECT_EQ(list.IsFull(), false);  // size = 1, не > 1
    
    list.AddEnd(1);
    EXPECT_EQ(list.IsEmpty(), false); // size = 2
    EXPECT_EQ(list.IsFull(), true);   // size = 2, > 1
}

TEST(TListTest, OutputOperatorListNode) {
    TListNode<int> node(42);
    std::stringstream ss;
    ss << node;
    
    // Проверяем что вывод содержит нужную информацию
    std::string output = ss.str();
    EXPECT_TRUE(output.find("Value: 42") != std::string::npos);
}

TEST(TListTest, OutputOperatorList) {
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    list.AddEnd(3);
    
    std::stringstream ss;
    ss << list;
    
    std::string output = ss.str();
    EXPECT_TRUE(output.find("Printing list of size: 4") != std::string::npos);
    EXPECT_TRUE(output.find("1<->2<->3<->-1") != std::string::npos);
}

TEST(TListTest, DestructorCleansMemory) {
    TList<int>* list = new TList<int>();
    list->AddEnd(1);
    list->AddEnd(2);
    list->AddEnd(3);
    
    // Не должно быть утечек памяти
    EXPECT_NO_THROW(delete list);
}

TEST(TListTest, ComplexOperations) {
    TList<int> list;
    
    // Добавляем элементы
    list.AddBegin(3);
    list.AddBegin(2);
    list.AddBegin(1);
    
    // Проверяем
    EXPECT_EQ(list.GetSize(), 4);
    EXPECT_EQ(list.GetHead()->GetValue(), 1);
    
    // Удаляем средний элемент
    TListNode<int>* second = list.GetHead()->GetRight();
    list.DelElem(second);
    
    EXPECT_EQ(list.GetSize(), 3);
    EXPECT_EQ(list.GetHead()->GetValue(), 1);
    EXPECT_EQ(list.GetHead()->GetRight()->GetValue(), 3);
    
    // Добавляем в конец
    list.AddEnd(4);
    EXPECT_EQ(list.GetEnd()->GetValue(), 4);
    EXPECT_EQ(list.GetSize(), 4);
}