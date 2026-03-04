#include "BiList.h"
#include <iostream>

struct printer
{
  std::ostream* out;

  void operator()(int value)
  {
    (*out) << value << " ";
  }
};

int main()
{
  int arr[] = { 1, 2, 3, 4, 5 };
  std::size_t size = 5;

  BiList< int >* list = fromArray(arr, size);

  printer p{ &std::cout };

  traverse(p, list->next, list);

  std::cout << "\n";

  destroy(list);

  return 0;
}