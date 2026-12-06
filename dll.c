#include "dll.h"
#include <stdlib.h>
#include <memory.h>
#include <assert.h>

static dll_node_t *dll_node_create( void* data);
static void dll_node_init( dll_node_t*, void* data);
static void dll_node_detach(dll_node_t*);
static void dll_node_attach_left(dll_node_t*, dll_node_t*);
static void dll_node_attach_right(dll_node_t*, dll_node_t*);
static void dll_node_release(dll_node_t*);

#define DLL_DATA_INIT(free_fn, size, mData, data)   \
    do                                      \
    {                                       \
        if((free_fn))                         \
        {                                   \
            m_data = calloc(1, (size));   \
            memcpy( (m_data), (data), (size) );   \
        }                                   \
        else                                \
        {                                   \
            (m_data) = (data);                  \
        }                                   \
    }                                       \
    while(0)

static dll_node_t *dll_node_create( void* data)
{
    dll_node_t* node = calloc(1, sizeof(dll_node_t));
    dll_node_init(node, data);
    return node;
}

static void dll_node_init( dll_node_t* node, void* data)
{
    node->data = data;
    node->left = node->right = NULL;
}

static void dll_node_detach(dll_node_t* node)
{
    dll_node_t* l = node->left;
    dll_node_t* r = node->right;

    node->left = node->right = NULL;
    
    if( l ) l->right = r;
    if( r ) r->left = l;
}

static void dll_node_attach_left(dll_node_t* node, dll_node_t* left)
{
    dll_node_t *lr = left->right;
    left->right = node;
    node->left = left;
    
    if( lr )
    {
        lr->left = node;
        lr->right = node->right;
        node->right = lr;
    }
}

static void dll_node_attach_right(dll_node_t* node, dll_node_t* right)
{
    dll_node_t *rl = right->left;
    right->left = node;
    node->right = right;
    
    if( rl )
    {
        rl->right = node;
        rl->left = node->right;
        node->left = rl;
    }
}

static void dll_node_release(dll_node_t* node)
{
    if( node )
    {
        dll_node_detach(node);
        node->data = NULL;
        free(node);
    }
}


dll_t * dll_create(const size_t data_size, int (*cmp)(void* a, void* b), bool (*match)(void* data, void* key), void (*release)(void* ptr) )
{
    dll_t* list = calloc(1, sizeof(dll_t));
    dll_init(list, data_size, cmp, match, release);
    return list;
}

void dll_init(dll_t* list, const size_t data_size, int (*cmp)(void* a, void* b), bool (*match)(void* data, void* key), void (*release)(void* ptr))
{
    list->count = 0;
    list->data_size = data_size;
    list->head = list->tail = NULL;
    list->cmp = cmp;
    list->match = match;
    list->release = release;
    list->iter_state.curr_node = NULL;
}

size_t dll_get_count( dll_t * list)
{
    return list->count;
}

int dll_append(dll_t* list, void* data)
{
    void* m_data;

    // initialize the data object for insertion to list
    DLL_DATA_INIT(list->release, list->data_size, m_data, data );

    if( list->tail == NULL )
    {
        assert(list->count == 0);
        list->head = list->tail = dll_node_create(m_data);
    }
    else
    {
        dll_node_t *node = dll_node_create(m_data);
        dll_node_attach_right( list->tail, node );
        list->tail = node;
    }

    list->count++;

    return 0;
}

int dll_prepend(dll_t* list, void* data)
{
    void* m_data;

    // initialize the data object for insertion to list
    DLL_DATA_INIT(list->release, list->data_size, m_data, data );

    if( list->head == NULL )
    {
        assert(list->count == 0);
        list->head = list->tail = dll_node_create(m_data);
    }
    else
    {
        dll_node_t *node = dll_node_create(m_data);
        dll_node_attach_left( list->head, node );
        list->head = node;
    }

    list->count++;

    return 0;
}

int dll_insert(dll_t* list, void* data)
{
    void* m_data;

    // initialize the data object for insertion to list
    DLL_DATA_INIT(list->release, list->data_size, m_data, data );

    if( list->tail == NULL )
    {
        assert(list->count == 0);
        list->head = list->tail = dll_node_create(m_data);
    }
    else
    {
        dll_node_t *node = dll_node_create(m_data);
        dll_node_t *curr = list->head;

        while( curr )
        {
            switch( list->cmp( curr->data, m_data ) )
            {
                case -1:
                    dll_node_attach_left( curr, node );
                    curr = NULL;
                break;
                    
                case 0:
                case 1:
                    dll_node_attach_right( curr, node );
                    curr = NULL;
                break;

                default:
                    assert(0);
                break;
            }

            if( curr ) curr = curr->right;
        }

        if( !curr )
        {
            // insert at end of list
            dll_node_attach_right( list->tail, node );
            list->tail = node;
        }
    }

    list->count++;

    return 0;
}

bool dll_erase(dll_t* list, void* key)
{
    void* data;
    bool res = false;
    dll_node_t *curr = list->head;

    while( curr )
    {
        if( list->match( curr->data, key ) == 0 )
        {
            res = true;
            data = curr->data;

            // update head and tail pointers
            if( curr == list->head ) list->head = list->head->right;
            if( curr == list->tail ) list->tail = list->tail->left;

            // release node
            dll_node_release(curr);

            // release data
            if( data && list->release )
            {
                list->release(data);
            }

            list->count--;

            break;
        }
    }

    return res;
}

void* dll_find(dll_t* list, void* key )
{
    void* data = NULL;
    dll_node_t *curr = list->head;

    while( curr )
    {
        if( list->match( curr->data, key ) == 0 )
        {
            data = curr->data;
            break;
        }
    }

    return data;
}

void dll_iterator_reset(dll_t* list)
{
    list->iter_state.curr_node = list->head;
}

void* dll_iterator_curr(dll_t* list)
{
    return list->iter_state.curr_node ? list->iter_state.curr_node->data : NULL;
}

void* dll_iterator_next(dll_t* list)
{
    if( list->iter_state.curr_node )
    {
        list->iter_state.curr_node = list->iter_state.curr_node->right;
    }

    return list->iter_state.curr_node;
}

void* dll_iterator_prev(dll_t* list)
{
    if( list->iter_state.curr_node )
    {
        list->iter_state.curr_node = list->iter_state.curr_node->left;
    }
    
    return list->iter_state.curr_node;
}


void dll_release(dll_t* list)
{
    void* data;
    
    if( list )
    {
        dll_node_t *curr = list->head;
        dll_node_t *right;
    
        while( curr )
        {
            data = curr->data;
            right = curr->right;
    
            dll_node_release(curr);
    
            // release data
            if( data && list->release )
            {
                list->release(data);
            }
            
            curr = right;
    
        }
    
        list->count = 0;
        list->head = list->tail = NULL;

        free( list );
    }
}
