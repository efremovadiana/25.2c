#ifndef DEQUE_H_INCLUDED
#define DEQUE_H_INCLUDED

struct node
{
    int data;
    struct node *next, *prev;
};

struct deque
{
    struct node *front, *back;
};

typedef struct deque deque;

// Базовые операции
deque *deque_init(void);
void deque_free(deque *d);
deque *deque_copy(deque *d);

// Операции добавления/удаления
int deque_push_front(deque *d, int data);
int deque_push_back(deque *d, int data);
int deque_pop_front(deque *d, int *data);
int deque_pop_back(deque *d, int *data);

// Вспомогательные функции
int deque_is_empty(deque *d);
int deque_is_full(deque *d);
void deque_print(deque *d);

// Дополнительные функции для доступа
int *deque_get_front_ptr(deque *d);
const int *deque_get_front_const_ptr(deque *d);
int deque_get_front(deque *d);
int *deque_get_back_ptr(deque *d);
int deque_get_back(deque *d);

#endif // DEQUE_H_INCLUDED
