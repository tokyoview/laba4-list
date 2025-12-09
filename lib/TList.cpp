#include "TList.h"
#include <iostream>

// TListNode

template<typename T>
TListNode<T>::TListNode()
{
  left = nullptr;
  right = nullptr;
  value = 0;
}

template<typename T>
TListNode<T>::TListNode(T val)
{
  left = nullptr;
  right = nullptr;
  value = val;
}

template<typename T>
TListNode<T>::TListNode(const TListNode<T>& other)
{
  value = other.value;
  left = other.left;
  right = other.right;
}

template<typename T>
TListNode<T>::~TListNode()
{}

template<typename T>
void TListNode<T>::SetRight(TListNode<T>* newr)
{
  right = newr;
}

template<typename T>
void TListNode<T>::SetLeft(TListNode<T>* newl)
{
  left = newl;
}

template<typename T>
void TListNode<T>::SetValue(T val)
{
  value = val;
}

template<typename T>
TListNode<T>* TListNode<T>::GetRight()
{
  return right;
}

template<typename T>
TListNode<T>* TListNode<T>::GetLeft()
{
  return left;
}

template<typename T>
T TListNode<T>::GetValue()
{
  return value;
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const TListNode<T>& node)
{
  os << "Left: " << node.GetLeft() << std::endl;
  os << "Value: " << node.GetValue() << std::endl;
  os << "Right: " << node.GetRight() << std::endl;
  return os;
}

// TList

template<typename T>
TList<T>::TList()
{
  head = nullptr;
  size = 1;
}

template<typename T>
TList<T>::TList(TListNode<T>* head_)
{
  if (head_ == nullptr)
    throw "lol wtf";
  head = head_;
  TListNode<T>* curr = head;
  int cnt = 0;
  while (curr != nullptr)
  {
    cnt++;
    curr = curr->GetRight();
  }
  size = cnt;
}

template<typename T>
TList<T>::TList(const TList<T>& other)
{
  if (head == other.head)
    throw "self";
  head = other.head;
  size = other.size;
}

template<typename T>
TList<T>::~TList()
{
  TListNode<T>* curr = head;
  while (curr != nullptr)
  {
    TListNode<T>* next = curr->GetRight();
    delete curr;
    curr = next;
  }
}

template<typename T>
TListNode<T>* TList<T>::GetHead()
{
  return head;
}

template<typename T>
TListNode<T>* TList<T>::GetEnd()
{
  if (head == nullptr) return nullptr;
  TListNode<T>* curr = head;
  while (curr->GetRight() != nullptr)
    curr = curr->GetRight();
  return curr;
}

template<typename T>
int TList<T>::ValueCount(T value)
{
  TListNode<T>* curr = head;
  int cnt = 0;
  while (curr != nullptr)
  {
    if (curr->GetValue() == value)
      cnt++;
    curr = curr->GetRight();
  }
  return cnt;
}

template<typename T>
TListNode<T>* TList<T>::operator[](T index)
{
  bool flag = false;
  TListNode<T>* curr = head;
  while (curr != nullptr)
  {
    if (curr->GetValue() == index)
    {
      flag = true;
      break;
    }
    curr = curr->GetRight();
  }
  if (flag)
    return curr;
  else
    throw "unable to find";
}

template<typename T>
TList<T>& TList<T>::operator=(const TList<T>& other)
{
  head = other.head;
  size = other.size;
  return *this;
}

template<typename T>
bool TList<T>::operator==(const TList<T>& other)
{
  if ((head != other.head) || (size != other.size))
    return false;
  return true;
}

template<typename T>
bool TList<T>::operator!=(const TList<T>& other)
{
  return !(*this == other);
}

template<typename T>
void TList<T>::AddAfter(TListNode<T>* base, T value)
{
  if (base == head) AddBegin(value);
  if (base == GetEnd()) AddEnd(value);
  TListNode<T>* n = new TListNode<T>(value);
  n->SetRight(base->GetRight());
  n->SetLeft(base);
  base->GetRight()->SetLeft(n);
  base->SetRight(n);
  size++;
}

template<typename T>
void TList<T>::AddBegin(T value)
{
  TListNode<T>* newNode = new TListNode<T>(value);
  newNode->SetRight(head);
  if (head != nullptr)
    head->SetLeft(newNode);
  head = newNode;
  size++;
}

template<typename T>
void TList<T>::AddEnd(T value)
{
  TListNode<T>* newNode = new TListNode<T>(value);

  if (head == nullptr)
  {
    head = newNode;
  }
  else
  {
    TListNode<T>* last = GetEnd();
    last->SetRight(newNode);
    newNode->SetLeft(last);
  }

  //std::cout << "add end done" << std::endl;

  size++;
}

template<typename T>
void TList<T>::DelElem(TListNode<T>* elem)
{
  if (elem == nullptr || head == nullptr) return;
  
  if (elem == head)
  {
    head = head->GetRight();
    if (head != nullptr)
      head->SetLeft(nullptr);
  }
  else
  {
    TListNode<T>* lt = elem->GetLeft();
    TListNode<T>* rt = elem->GetRight();
    if (lt != nullptr)
      lt->SetRight(rt);
    if (rt != nullptr)
      rt->SetLeft(lt);
  }
  
  elem->SetLeft(nullptr);
  elem->SetRight(nullptr);
  delete elem;
  size--;
}

template<typename T>
int TList<T>::GetSize()
{
  return size;
}

template<typename T>
bool TList<T>::IsFull()
{
  return (size > 1);
}

template<typename T>
bool TList<T>::IsEmpty()
{
  return (size == 1);
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const TList<T>& list)
{
  os << "Printing list of size: " << list.GetSize() << std::endl;
  TListNode<T>* curr = list.GetHead();

  while (curr != nullptr)
  {
    os << curr->GetValue() << "<->";
    curr = curr->GetRight();
  }
  os << "-1" << std::endl;

  return os;
}