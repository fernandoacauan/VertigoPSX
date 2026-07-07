//-----------------------------------------------------------------------------
// File: R3000A.cpp
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#include <R3000A.h>
#include <Disasm.h>

extern InstructionTable mainTable[ 64 ];


CR3000A::CR3000A( CBus *bus )
:
    m_bus( bus )
{
    memset( &m_registers, 0, sizeof(m_registers) );

    Reset();
}


void CR3000A::Reset( void )
{
    m_registers.pc              = 0xbfc00000;
    m_registers.nextPC          = m_registers.pc + 4;

    m_registers.cop.source      = ( 1 << 22 );

    m_branchTaken               = false;
    m_delaySlot                 = false;

    m_loadReg                   = 0;
    m_loadValue                 = 0;

    m_opcode                    = 0xcdcdcdcd;
}

void CR3000A::LoadDelay( const uint32_t reg, const uint32_t value )
{
    if ( !reg ) {
        return;
    }

    m_loadReg   = reg;
    m_loadValue = value;
}


void CR3000A::Exception( const uint32_t code )
{
    uint32_t mode               = m_registers.cop.source & 0x3f;

    m_registers.cop.source      = ( m_registers.cop.source & ~0x3f ) | ( (mode << 2) & 0x3f );
    m_registers.cop.cause       &= ~0x7C;
    m_registers.cop.cause       |= ( code << 2 ) & 0x7C;


    if ( m_delaySlot ) {
        m_registers.cop.epc     = m_registers.pc - 4;
        m_registers.cop.cause   |= ( 1u << 31 );
    }
    else {
        m_registers.cop.epc     = m_registers.pc;
        m_registers.cop.cause   &= ( 1u << 31 );
    }

    if ( m_registers.cop.source & (1 << 22) ) {
        m_registers.pc          = 0xbfc00180;
        m_registers.nextPC      = 0xbfc00184;
    }
    else {
        m_registers.pc          = 0x80000080;
        m_registers.nextPC      = 0x80000084;
    }


    m_delaySlot                 = false;
    m_branchTaken               = false;
    m_loadReg                   = 0;
}


void CR3000A::Execute( size_t cycles )
{
    uint32_t previousLoadReg    = 0;
    uint32_t previousLoadValue  = 0;

    while ( cycles-- ) {
        m_opcode                = m_bus->Read< uint32_t >( m_registers.pc );

        previousLoadReg         = m_loadReg;
        previousLoadValue       = m_loadValue;


        if ( (m_registers.cop.source & 1) && (m_registers.cop.source & 0x400) ) {
            if ( m_registers.cop.cause & 0x400 ) {
                Exception( 0 );
                continue;
            }
        }


        m_loadReg               = 0;
        m_registers.pc          = m_registers.nextPC;
        m_registers.nextPC      += 4;

        mainTable[ (m_opcode >> 26) & 0x3f ]( this );

        SysPrintf( m_registers.pc, m_opcode );


        if ( previousLoadReg ) {
            if ( m_loadReg != previousLoadReg ) {
                m_registers.gpr[ previousLoadReg ] = previousLoadValue;
            }
        }


        m_registers.gpr[ 0 ]    = 0;
        m_delaySlot             = m_branchTaken;
        m_branchTaken           = false;
    }
}
