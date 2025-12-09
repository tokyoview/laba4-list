#pragma once
#include <iostream>

template<typename T>
class TListNode
{
protected:
  TListNode<T>* left;
  TListNode<T>* right;
  T value;

public:
  TListNode();
  TListNode(T val);
  TListNode(const TListNode<T>& other);
  ~TListNode();

  void SetRight(TListNode<T>* newr);
  void SetLeft(TListNode<T>* newl);
  void SetValue(T val);

  TListNode<T>* GetRight();
  TListNode<T>* GetLeft();
  T GetValue();

  template<typename O>
  friend std::ostream& operator<<(std::ostream& os, const TListNode<O>& node);
};

template<typename T>
class TList
{
private:
  TListNode<T>* head;
  int size;

public:
  TList();
  TList(TListNode<T>* head_);
  TList(const TList<T>& other);
  ~TList();

  TListNode<T>* GetHead();
  TListNode<T>* GetEnd();
  int GetSize();

  int ValueCount(T value);
  TListNode<T>* operator[](T index);

  TList<T>& operator=(const TList<T>& other);
  bool operator==(const TList<T>& other);
  bool operator!=(const TList<T>& other);

  void AddAfter(TListNode<T>* base, T value);
  void AddBegin(T value);
  void AddEnd(T value);
  void DelElem(TListNode<T>* elem);

  bool IsFull();
  bool IsEmpty();

  template<typename O>
  friend std::ostream& operator<<(std::ostream& os, const TList<O>& list);
};