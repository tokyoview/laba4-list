#include <iostream>
#include "TList.h"
#include "TList.cpp"

int main()
{
  using std::cout, std::endl;

  TListNode<int>* skibidi = new TListNode<int>(3528);

  cout << *skibidi << endl;

  TList<int> aboba(skibidi);

  cout << aboba << endl;

  aboba.AddEnd(11);
  aboba.AddEnd(12);
  aboba.AddEnd(13);
  aboba.AddEnd(14);

  cout << "ok end" << endl;
  cout << aboba << endl;

  aboba.AddBegin(21);
  aboba.AddBegin(22);
  aboba.AddBegin(23);
  aboba.AddBegin(24);

  cout << "ok begin" << endl;
  cout << aboba << endl;

  aboba.DelElem(aboba[11]);

  cout << "ok del" << endl;
  cout << aboba << endl;

  aboba.AddAfter(aboba[22], 1984);

  cout << "ok after" << endl;
  cout << aboba << endl;

  return 0;
}