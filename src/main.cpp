//-----------------------------------------------------------------------------
// File: main.cpp
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <Arena.h>
#include <R3000A.h>


//-----------------------------------------------------------------------------
// Static variables
//-----------------------------------------------------------------------------

static constexpr size_t CPU_CLOCK_HZ          = 33868800;
static constexpr size_t CYCLES_PER_FRAME_NTSC = (CPU_CLOCK_HZ / 60);
static constexpr size_t CYCLES_PER_FRAME_PAL  = (CPU_CLOCK_HZ / 50);

//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Name: main()
// Desc: Entry point.
//-----------------------------------------------------------------------------
int main( int argc, char **argv )
{
    CR3000A *   cpu;
    CBus *      bus;
    uint32_t    frameCycles = 0;

    if ( argc < 2 ) {
        printf( "Usage: VertigoPSX <bios path>" ); // no futuro mudar pra <bios> <game>
        return 1;
    }

    bus = new ( CArena::Alloc(sizeof(CBus), 0) ) CBus( argv[1] );
    cpu = new ( CArena::Alloc(sizeof(CR3000A), 0) ) CR3000A( bus );

    while ( frameCycles < CYCLES_PER_FRAME_NTSC ) {
        static uint32_t stepCycles = 300;

        cpu->Execute( stepCycles );

        ++frameCycles;
    }

    CArena::Free( 0 );

    return 0;
}
