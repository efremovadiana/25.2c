#include "deque.h"
#include <stdio.h>
#include <stdlib.h>

deque *deque_init(void)
{
    deque *ret = malloc(sizeof(*ret));
    if (!ret) return NULL;
    ret->front = ret->back = NULL;
    return ret;
}

void deque_free(deque *d)
{
    if (!d) return;

    while (!deque_pop_front(d, NULL));
    free(d);
}

deque *deque_copy(deque *d)
{
    if (!d) return NULL;

    deque *new_d = deque_init();
    if (!new_d) return NULL;

    struct node *current = d->front;
    while (current)
    {
        if (deque_push_back(new_d, current->data))
        {
            deque_free(new_d);
            return NULL;
        }
        current = current->next;
    }
    return new_d;
}

int deque_push_front(deque *d, int data)
{
    if (!d) return 1;

    struct node *n = malloc(sizeof(*n));
    if (!n) return 1;

    n->data = data;
    n->prev = NULL;
    n->next = d->front;

    if (deque_is_empty(d))
    {
        d->back = n;
    }
    else
    {
        d->front->prev = n;
    }
    d->front = n;

    return 0;
}

int deque_push_back(deque *d, int data)
{
    if (!d) return 1;

    struct node *n = malloc(sizeof(*n));
    if (!n) return 1;

    n->data = data;
    n->next = NULL;
    n->prev = d->back;

    if (deque_is_empty(d))
    {
        d->front = n;
    }
    else
    {
        d->back->next = n;
    }
    d->back = n;

    return 0;
}

int deque_pop_front(deque *d, int *data)
{
    if (!d) return 1;

    struct node *n = d->front;
    if (!n) return 1;

    if (data) *data = n->data;

    d->front = n->next;

    if (d->front == NULL)
    {
        d->back = NULL;
    }
    else
    {
        d->front->prev = NULL;
    }

    free(n);
    return 0;
}

int deque_pop_back(deque *d, int *data)
{
    if (!d) return 1;

    struct node *n = d->back;
    if (!n) return 1;

    if (data) *data = n->data;

    d->back = n->prev;

    if (d->back == NULL)
    {
        d->front = NULL;
    }
    else
    {
        d->back->next = NULL;
    }

    free(n);
    return 0;
}

int deque_is_empty(deque *d)
{
    return (d == NULL || d->front == NULL);
}

int deque_is_full(deque *d)
{
    return 0;
}

void deque_print(deque *d)
{
    if (!d || deque_is_empty(d))
    {
        printf("[]");
        return;
    }

    struct node *current = d->front;
    printf("[");
    while (current)
    {
        printf("%d", current->data);
        if (current->next) printf(", ");
        current = current->next;
    }
    printf("]");
}

int *deque_get_front_ptr(deque *d)
{
    if (!d || !d->front) return NULL;
    return &(d->front->data);
}

const int *deque_get_front_const_ptr(deque *d)
{
    if (!d || !d->front) return NULL;
    return &(d->front->data);
}

int deque_get_front(deque *d)
{
    return d->front->data;
}

int *deque_get_back_ptr(deque *d)
{
    if (!d || !d->back) return NULL;
    return &(d->back->data);
}

int deque_get_back(deque *d)
{
    return d->back->data;
}
