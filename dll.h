#if !defined(_DLINKED_LIST_H__)
#define _DLINKED_LIST_H__

#include <stdio.h>
#include <stdbool.h>

typedef struct dll_node dll_node_t;

/// @brief Double Linked List
struct dll_node
{
    void *data;         // Data
    dll_node_t *left;   // Left
    dll_node_t *right;  // Right
};

/// @brief DLL
typedef struct dll
{
    size_t count, data_size;
    dll_node_t *head;
    dll_node_t *tail;
    int (*cmp)(void* a, void* b);           // -1 = lt; 0 = eq; 1 = gt
    bool (*match)(void* data, void* key);
    void (*release)(void* ptr);
    struct
    {
        dll_node_t *curr_node;
    } iter_state;
} dll_t;

dll_t * dll_create(const size_t data_size, int (*cmp)(void* a, void* b), bool (*match)(void* data, void* key), void (*release)(void* ptr) );
void dll_init(dll_t*, const size_t data_size, int (*cmp)(void* a, void* b), bool (*match)(void* data, void* key), void (*release)(void* ptr));
size_t dll_get_count( dll_t *);
int dll_append(dll_t*, void*);
int dll_prepend(dll_t*, void*);
int dll_insert(dll_t*, void*);
bool dll_erase(dll_t*, void*);
void* dll_find(dll_t*, void*);
void dll_iterator_reset(dll_t*);
void* dll_iterator_curr(dll_t*);
void* dll_iterator_next(dll_t*);
void* dll_iterator_prev(dll_t*);
void dll_release(dll_t*);


#endif // _DLINKED_LIST_H__
