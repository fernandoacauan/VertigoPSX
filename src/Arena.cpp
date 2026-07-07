//-----------------------------------------------------------------------------
// File: Arena.cpp
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#include <Arena.h>
#include <string.h>

struct block_s
{
    char *              base;
    char *              available;
    char *              limit;
    struct block_s *    next;
};

union align
{
    char *              p;
    long                i;
    double              d;
    int                 ( *f )( void );
};

static inline size_t RoundUp( const size_t x, const size_t y )
{
    return ( x + (y - 1 ) ) & ~( y - 1 );
}

CArena CArena::s_arenas[ MAX_ARENA ];

CArena::CArena( void )
:
    m_current( nullptr ),
    m_head( nullptr )
{
}

CArena::~CArena( void )
{
    block_t * current = m_head;

    while ( current ) {
        block_t * next = current->next;
        delete[] current->base;
        delete current;
        current = next;
    }

    m_head = m_current = nullptr;
}


void CArena::Free( const size_t arena )
{
    block_t *    target;

    if ( arena >= MAX_ARENA ) {
        return;
    }

    target = s_arenas[ arena ].m_head;

    while ( target ) {
        block_t * next = target->next;
        delete[] target->base;
        delete target;
        target = next;
    }

    s_arenas[ arena ].m_head    = nullptr;
    s_arenas[ arena ].m_current = nullptr;
}

block_t *CArena::NewBlock( const size_t size )
{
    block_t *tmp    = new block_t;

    tmp->available  = ( tmp->base = new char[size] );
    tmp->limit      = tmp->base + size;
    tmp->next       = nullptr;

    return tmp;
}

char *CArena::Alloc( const size_t size, const size_t arena )
{
    size_t      round   = RoundUp( size, sizeof(align) );
    CArena *    target;
    char *      ptr;

    if ( arena >= MAX_ARENA ) {
        return nullptr;
    }

    target = &s_arenas[ arena ];

    if ( !target->m_current || (target->m_current->available + round) > target->m_current->limit ) {
        size_t      blockSize  = ( round > ARENA_SIZE ) ? round : ARENA_SIZE;
        block_t *   block      = NewBlock( blockSize );

        block->next            = target->m_head;
        target->m_head         = block;
        target->m_current      = block;
    }

    ptr                             = target->m_current->available;
    target->m_current->available    += round;

    return ptr;
}

char *CArena::Calloc( const size_t size, const size_t arena, size_t value )
{
    char *ptr = Alloc( size, arena );

    if ( !ptr ) {
        return nullptr;
    }

    memset( ptr, value, size );

    return ptr;
}
