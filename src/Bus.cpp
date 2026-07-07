//-----------------------------------------------------------------------------
// File: Bus.cpp
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#include <Bus.h>
#include <Arena.h>

uint8_t CBus::s_scratchpad[ 1 * KB ];

static bool ReadBIOS( const char *path, uint8_t *out )
{
    FILE *  file;
    size_t  size;

    file = fopen( path, "rb" );

    if ( !file ) {
        printf( "Bios file not found. Exiting..." );
        return false;
    }

    fseek( file, 0, SEEK_END );

    size = ftell( file );

    rewind( file );

    fread( out, sizeof(uint8_t), size, file );

    fclose( file );

    return true;
}


CBus::CBus( const char *path )
{
    memset( s_scratchpad, 0, sizeof(s_scratchpad) );

    m_ram = (uint8_t *)CArena::Calloc( RAM_SIZE, 0 ); // dps trocar o 0 por uma constante tipo ARENA_CORE (ou separar cada periferico em sua arena)
    m_bios = (uint8_t *)CArena::Calloc( BIOS_SIZE, 0 );

    if ( !ReadBIOS(path, m_bios) ) {
        printf( "[BUS] Erro ao abrir a bios." );
        return;
    }
}

uint32_t CBus::TranslateAddress( const uint32_t address )
{
    return address & s_regionMask[ address >> 29 ];
}
