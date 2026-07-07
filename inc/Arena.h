//-----------------------------------------------------------------------------
// File: Arena.h
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#pragma once

typedef struct block_s block_t;

static constexpr size_t MAX_ARENA   = 3;
static constexpr size_t ARENA_SIZE  = 64 * 1024;

class CArena
{
    static CArena       s_arenas[ MAX_ARENA ];
    block_t *           m_head;
    block_t *           m_current;
private:
                        CArena( void );
                        ~CArena( void );

    static block_t *    NewBlock( const size_t size );
public:
                        CArena( const CArena * ) = delete;
    CArena *            operator=( CArena * ) = delete;

    static char *       Alloc( const size_t size, const size_t arena );
    static char *       Calloc( const size_t size, const size_t arena, size_t value = 0 );

    static void         Free( const size_t arena );
};

#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE

__inline void* operator new( size_t, void* ptr )
{
    return ptr;
}

#endif
