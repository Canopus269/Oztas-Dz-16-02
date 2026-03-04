#ifndef BILIST_H
#define BILIST_H

#include <cstddef>

template< class T >
struct BiList
{
  T data;
  BiList* next;
  BiList* prev;
};

template< class T >
BiList< T >* makeFake()
{
  BiList< T >* h = new BiList< T >;
  h->next = h;
  h->prev = h;
  return h;
}

template< class T >
BiList< T >* linkAfter(BiList< T >* pos, BiList< T >* node)
{
  node->prev = pos;
  node->next = pos->next;

  pos->next->prev = node;
  pos->next = node;

  return node;
}

template< class T >
BiList< T >* add(BiList< T >* head, const T& value)
{
  BiList< T >* node = new BiList< T >{ value, nullptr, nullptr };
  linkAfter(head, node);
  return head;
}

template< class T >
BiList< T >* insert(BiList< T >* pos, const T& value)
{
  BiList< T >* node = new BiList< T >{ value, nullptr, nullptr };
  linkAfter(pos, node);
  return node;
}

template< class T >
BiList< T >* unlinkNode(BiList< T >* node)
{
  node->prev->next = node->next;
  node->next->prev = node->prev;

  return node;
}

template< class T >
BiList< T >* cut(BiList< T >* head)
{
  BiList< T >* first = head->next;

  if (first == head) {
    return head;
  }

  unlinkNode(first);
  delete first;

  return head;
}

template< class T >
BiList< T >* erase(BiList< T >* pos, BiList< T >* head)
{
  BiList< T >* victim = pos->next;

  if (victim == head) {
    return pos;
  }

  unlinkNode(victim);
  delete victim;

  return pos;
}

template< class T >
BiList< T >* clear(BiList< T >* head)
{
  while (head->next != head) {
    cut(head);
  }

  return head;
}

template< class T, class F >
F traverse(F f, BiList< T >* begin, BiList< T >* end)
{
  for (BiList< T >* p = begin; p != end; p = p->next) {
    f(p->data);
  }

  return f;
}

template< class T >
BiList< T >* fromArray(const T* array, std::size_t size)
{
  BiList< T >* head = makeFake< T >();
  BiList< T >* tail = head;

  for (std::size_t i = 0; i < size; ++i) {
    tail = insert(tail, array[i]);
  }

  return head;
}

template< class T >
void destroy(BiList< T >* head)
{
  clear(head);
  delete head;
}

#endif