//-----------------------------------------------------------------------------
// File: Interrupt.h
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#pragma once
#include <stdint.h>
#include <stdio.h>

typedef enum irq_e : uint16_t
{
    VBLANK      = 0,
    GPU         = 1,
    CDROM       = 2,
    DMA         = 3,
    TIMER0      = 4,
    TIMER1      = 5,
    TIMER2      = 6,
    CONTROLLER  = 7,
    SIO         = 8,
    SPU         = 9,
    LIGHTPEN    = 10
} irq_t;

union IRQ
{
    uint16_t word;

    struct
    {
        uint16_t vblank     : 1;
        uint16_t gpu        : 1;
        uint16_t cdrom      : 1;
        uint16_t dma        : 1;
        uint16_t timer0     : 1;
        uint16_t timer1     : 1;
        uint16_t timer2     : 1;
        uint16_t controller : 1;
        uint16_t sio        : 1;
        uint16_t spu        : 1;
        uint16_t lightPen   : 1;
    };
};

class CInterrupt
{
    IRQ                         m_status;
    IRQ                         m_mask;
public:
                                CInterrupt( void );

    void                        Assert( const irq_t irq );
    bool                        IsPending( void ) const;

    void                        WriteStatus( const uint16_t value );
    void                        WriteMask( const uint16_t value );

    template< class T > T       Read( const uint32_t offset ) const;
    template< class T > void    Write( const uint32_t offset, const T value );
};

template< class T > T CInterrupt::Read( const uint32_t offset ) const
{
    switch ( offset ) {
        case 0: return m_status.word;
        case 4: return m_mask.word;
        default: printf( "[Interrupt]: Unknown Read %x", offset ); return 0;
    }
}

template< class T > void CInterrupt::Write( const uint32_t offset, const T value )
{
    switch ( offset ) {
        case 0: WriteStatus( value ); break;
        case 4: WriteMask( value ); break;
        default: printf( "[Interrupt]: Unknown Write %x", offset ); break;
    }
}
