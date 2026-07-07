//-----------------------------------------------------------------------------
// File: R3000A.h
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#pragma once
#include <Bus.h>

class CR3000A;

typedef struct gteRegs_s
{
    uint32_t                    data[ 32 ];
    uint32_t                    control[ 32 ];
} gteRegs_t;


typedef union copRegs_u
{
    uint32_t                    full[ 32 ];

    struct
    {
        uint32_t                r0;
        uint32_t                r1;
        uint32_t                r2;
        uint32_t                bpc;
        uint32_t                r4;
        uint32_t                bda;
        uint32_t                jumpdest;
        uint32_t                dcic;
        uint32_t                badvaddr;
        uint32_t                bdam;
        uint32_t                r10;
        uint32_t                bpcm;
        uint32_t                source;
        uint32_t                cause;
        uint32_t                epc;
        uint32_t                prid;
        uint32_t                reserved[ 16 ];
    };
} copRegs_t;


typedef struct registers_s
{
    gteRegs_t                   cop2;
    copRegs_t                   cop;
    uint32_t                    gpr[ 32 ];
    uint32_t                    pc;
    uint32_t                    nextPC;
    uint32_t                    high;
    uint32_t                    low;
} registers_t;

typedef void                    ( *InstructionTable )( CR3000A * );


class CR3000A
{
    CBus *                      m_bus;
    registers_t                 m_registers;

    uint32_t                    m_loadReg;
    uint32_t                    m_loadValue;
    uint32_t                    m_opcode;

    bool                        m_branchTaken;
    bool                        m_delaySlot;

    friend class                CInstructions;
private:

    void                        LoadDelay( const uint32_t reg, const uint32_t value );

public:
                                CR3000A( CBus *bus );
                                ~CR3000A( void ) = delete;

    void                        Reset( void );

    void                        Execute( size_t cycles );
    void                        Exception( const uint32_t code );

    template< class T > void    Store( const uint32_t address, const T value );
    template< class T > bool    Load( const uint32_t address, T *value );
};

template< class T > void CR3000A::Store( const uint32_t address, const T value )
{
    if ( address % sizeof(T) ) {
        Exception( 0x5 );
        return;
    }

    if ( m_registers.cop.source & 0x10000 ) {
        return;
    }

    m_bus->Write< T >( address, value );
}

template< class T > bool CR3000A::Load( const uint32_t address, T *value )
{
    if ( !value ) {
        return false;
    }

    if ( address % sizeof(T) ) {
        Exception( 0x4 );
        return false;
    }

    if ( m_registers.cop.source & 0x10000 ) {
        *value = 0;
        return true;
    }

    *value = m_bus->Read< T >( address );
    return true;
}
