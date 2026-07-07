//-----------------------------------------------------------------------------
// File: Bus.h
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#pragma once
#include <stdio.h>
#include <stdint.h>
#include <string.h>


static constexpr size_t IO_BASE             = 0x1f801000;
static constexpr size_t IO_SIZE             = 0x00002000;

static constexpr size_t MB                  = 1024 * 1024;
static constexpr size_t KB                  = 1024;

static constexpr size_t RAM_SIZE            = 2 * MB;
static constexpr size_t BIOS_SIZE           = 512 * KB;
static constexpr size_t SCRATCHPAD_SIZE     = 1 * KB;

static constexpr size_t RAM_START           = 0x00000000;
static constexpr size_t RAM_END             = ( RAM_START + RAM_SIZE - 1 );

static constexpr size_t SCRATCHPAD_START    = 0x1f800000;
static constexpr size_t SCRATCHPAD_END      = ( SCRATCHPAD_START + SCRATCHPAD_SIZE - 1 );

static constexpr size_t BIOS_START          = 0x1fc00000;
static constexpr size_t BIOS_END            = ( BIOS_START + BIOS_SIZE - 1 );


static constexpr uint32_t s_regionMask[ 8 ] = {
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, // KUSEG
    0x7FFFFFFF,                                     // KSEG0
    0x1FFFFFFF,                                     // KSEG1
    0xFFFFFFFF, 0xFFFFFFFF                          // KSEG2
};


class CBus
{
    uint8_t *                   m_ram;
    uint8_t *                   m_bios;

    static uint8_t              s_scratchpad[ 1 * KB ];
private:

    static uint32_t             TranslateAddress( const uint32_t address );

public:
                                CBus( const char *path );

    template< class T > T       Read( const uint32_t address ) const;
    template< class T > void    Write( const uint32_t address, const T value );
};


template< class T > T CBus::Read( const uint32_t address ) const
{
    const uint32_t physicalAddress = TranslateAddress( address );

    if ( (physicalAddress >= RAM_START) && (physicalAddress <= RAM_END) ) {
        return *(T*)( m_ram + physicalAddress );
    }

    if ( (physicalAddress >= BIOS_START ) && (physicalAddress <= BIOS_END) ) {
        return *(T*)( m_bios + (physicalAddress - BIOS_START) );
    }

    if ( physicalAddress >= IO_BASE && physicalAddress < (IO_BASE + IO_SIZE) ) { /* implementar dps os perifericos */ }
   
    return 0;
}


template< class T > void CBus::Write( const uint32_t address, const T value )
{
    const uint32_t physicalAddress = TranslateAddress( address );

    if ( (physicalAddress >= RAM_START) && (physicalAddress <= RAM_END) ) {
        *(T*)( m_ram + physicalAddress ) = value;
        return;
    }

    if ( physicalAddress >= IO_BASE && physicalAddress < (IO_BASE + IO_SIZE) ) { /* implementar dps os perifericos */ return; }
}
