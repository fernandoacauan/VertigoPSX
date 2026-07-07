//-----------------------------------------------------------------------------
// File: Instructions.cpp
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#include <Instructions.h>
#include <R3000A.h>

#define _Rs_    ( (cpu->m_opcode >> 21) & 0x1f )
#define _Rt_    ( (cpu->m_opcode >> 16) & 0x1f )
#define _Rd_    ( (cpu->m_opcode >> 11) & 0x1f )
#define _Imm_   ( cpu->m_opcode & 0xffff )
#define _ImmSe_ (int32_t)(int16_t)( cpu->m_opcode & 0xffff )
#define _Shamt_ ( (cpu->m_opcode >> 6) & 0x1f )

#define OVERFLOW_ADD 0
#define OVERFLOW_SUB 1

static inline bool CheckOverflow( const uint32_t operation, const uint32_t x, const uint32_t y, uint32_t *out ) noexcept
{
    const uint32_t mask     = 0 - operation; // 0 ou 0xFFFF...
    const uint32_t reverseY = y ^ mask; // vai inverter?
    const uint32_t calc     = x + reverseY + operation;

    *out = calc;

    return ( (x ^ calc) & ~(x ^ reverseY) ) & ( 1 << 31 );
}

//-----------------------------------------------------------------------------
// R-Type
//-----------------------------------------------------------------------------

void CInstructions::Add( CR3000A *cpu )
{
    uint32_t res = 0;

    if ( !CheckOverflow(OVERFLOW_ADD, cpu->m_registers.gpr[_Rs_], cpu->m_registers.gpr[_Rt_], &res) ) {
        cpu->m_registers.gpr[ _Rd_ ] = res;
        return;
    }

    cpu->Exception( 0xc );
}

void CInstructions::AddU( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[ _Rs_ ] + cpu->m_registers.gpr[ _Rt_ ];
}

void CInstructions::And( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[ _Rs_ ] & cpu->m_registers.gpr[ _Rt_ ];
}

void CInstructions::Break( CR3000A *cpu )
{
    cpu->Exception( 0x9 );
}

void CInstructions::Div( CR3000A *cpu )
{
    const int32_t num = (int32_t)cpu->m_registers.gpr[ _Rs_ ];
    const int32_t den = (int32_t)cpu->m_registers.gpr[ _Rt_ ];

    if ( !den ) {
        cpu->m_registers.low  = ( num >= 0 ) ? 0xFFFFFFFF : 1;
        cpu->m_registers.high = (uint32_t)num;
        return;
    }

    if ( den == -1 && num == INT32_MIN ) {
        cpu->m_registers.low  = (uint32_t)INT32_MIN;
        cpu->m_registers.high = 0;
        return;
    }

    cpu->m_registers.low  = (uint32_t)( num / den );
    cpu->m_registers.high = (uint32_t)( num % den );
}

void CInstructions::DivU( CR3000A *cpu )
{
    const uint32_t num = cpu->m_registers.gpr[ _Rs_ ];
    const uint32_t den = cpu->m_registers.gpr[ _Rt_ ];

    if ( !den ) {
        cpu->m_registers.low  = 0xFFFFFFFF;
        cpu->m_registers.high = num;
        return;
    }

    cpu->m_registers.low  = num / den;
    cpu->m_registers.high = num % den;
}

void CInstructions::Jalr( CR3000A *cpu )
{
    const uint32_t address = cpu->m_registers.gpr[ _Rs_ ];

    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.nextPC + 4;
    cpu->m_branchTaken           = true;

    if ( address % 4 ) {
        cpu->Exception( 0x4 );
        return;
    }

    cpu->m_registers.nextPC = address;
}

void CInstructions::Jr( CR3000A *cpu )
{
    const uint32_t address = cpu->m_registers.gpr[ _Rs_ ];

    cpu->m_branchTaken = true;

    if ( address % 4 ) {
        cpu->Exception( 0x4 );
        return;
    }

    cpu->m_registers.nextPC = address;
}

void CInstructions::Mfhi( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.high;
}

void CInstructions::Mflo( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.low;
}

void CInstructions::Mthi( CR3000A *cpu )
{
    cpu->m_registers.high = cpu->m_registers.gpr[ _Rs_ ];
}

void CInstructions::Mtlo( CR3000A *cpu )
{
    cpu->m_registers.low = cpu->m_registers.gpr[ _Rs_ ];
}

void CInstructions::Mult( CR3000A *cpu )
{
    const int64_t  a   = (int64_t)(int32_t)cpu->m_registers.gpr[ _Rs_ ];
    const int64_t  b   = (int64_t)(int32_t)cpu->m_registers.gpr[ _Rt_ ];
    const uint64_t res = (uint64_t)( a * b );

    cpu->m_registers.high = (uint32_t)( res >> 32 );
    cpu->m_registers.low  = (uint32_t)res;
}

void CInstructions::MultU( CR3000A *cpu )
{
    const uint64_t res = (uint64_t)cpu->m_registers.gpr[ _Rs_ ] * (uint64_t)cpu->m_registers.gpr[ _Rt_ ];

    cpu->m_registers.high = (uint32_t)( res >> 32 );
    cpu->m_registers.low  = (uint32_t)res;
}

void CInstructions::Nor( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = ~( cpu->m_registers.gpr[_Rs_] | cpu->m_registers.gpr[_Rt_] );
}

void CInstructions::Or( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[_Rs_] | cpu->m_registers.gpr[_Rt_];
}

void CInstructions::Sll( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[ _Rt_ ] << _Shamt_;
}

void CInstructions::Sllv( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[ _Rt_ ] << ( cpu->m_registers.gpr[ _Rs_ ] & 0x1F );
}

void CInstructions::Slt( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = (int32_t)cpu->m_registers.gpr[ _Rs_ ] < (int32_t)cpu->m_registers.gpr[ _Rt_ ] ? 1 : 0;
}

void CInstructions::SltU( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[ _Rs_ ] < cpu->m_registers.gpr[ _Rt_ ] ? 1 : 0;
}

void CInstructions::Sra( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = (int32_t)cpu->m_registers.gpr[ _Rt_ ] >> _Shamt_;
}

void CInstructions::Srav( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = (int32_t)cpu->m_registers.gpr[ _Rt_ ] >> ( cpu->m_registers.gpr[ _Rs_ ] & 0x1F );
}

void CInstructions::Srl( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[ _Rt_ ] >> _Shamt_;
}

void CInstructions::Srlv( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[ _Rt_ ] >> ( cpu->m_registers.gpr[ _Rs_ ] & 0x1F );
}

void CInstructions::Sub( CR3000A *cpu )
{
    uint32_t res = 0;

    if ( !CheckOverflow(OVERFLOW_SUB, cpu->m_registers.gpr[_Rs_], cpu->m_registers.gpr[_Rt_], &res) ) {
        cpu->m_registers.gpr[ _Rd_ ] = res;
        return;
    }

    cpu->Exception( 0xd );
}

void CInstructions::SubU( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[ _Rs_ ] - cpu->m_registers.gpr[ _Rt_ ];
}

void CInstructions::Syscall( CR3000A *cpu )
{
    cpu->Exception( 0x8 );
}

void CInstructions::Special( CR3000A *cpu )
{
    static const InstructionTable specialTable[ 64 ] = {
        Sll,     Illegal, Srl,     Sra,     Sllv,    Illegal, Srlv,    Srav,
        Jr,      Jalr,    Illegal, Illegal, Syscall, Break,   Illegal, Illegal,
        Mfhi,    Mthi,    Mflo,    Mtlo,    Illegal, Illegal, Illegal, Illegal,
        Mult,    MultU,   Div,     DivU,    Illegal, Illegal, Illegal, Illegal,
        Add,     AddU,    Sub,     SubU,    And,     Or,      Xor,     Nor,
        Illegal, Illegal, Slt,     SltU,    Illegal, Illegal, Illegal, Illegal,
        Illegal, Illegal, Illegal, Illegal, Illegal, Illegal, Illegal, Illegal,
        Illegal, Illegal, Illegal, Illegal, Illegal, Illegal, Illegal, Illegal,
    };

    specialTable[ cpu->m_opcode & 0x3f ]( cpu );
}

void CInstructions::Xor( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rd_ ] = cpu->m_registers.gpr[_Rs_] ^ cpu->m_registers.gpr[_Rt_];
}

//-----------------------------------------------------------------------------
// I-Type
//-----------------------------------------------------------------------------

void CInstructions::AddI( CR3000A *cpu )
{
    uint32_t res = 0;

    if ( !CheckOverflow(OVERFLOW_ADD, cpu->m_registers.gpr[_Rs_], (uint32_t)_ImmSe_, &res) ) {
        cpu->m_registers.gpr[ _Rt_ ] = res;
        return;
    }

    cpu->Exception( 0xc );
}

void CInstructions::AddIU( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rt_ ] = cpu->m_registers.gpr[ _Rs_ ] + (uint32_t)_ImmSe_;
}

void CInstructions::AndI( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rt_ ] = cpu->m_registers.gpr[ _Rs_ ] & _Imm_;
}

void CInstructions::BCond( CR3000A *cpu )
{
    const bool isBgez = ( _Rt_ & 0x01 ) != 0;
    const bool isLink = ( _Rt_ & 0x1E ) == 0x10;
    const bool taken  = isBgez ? ( (int32_t)cpu->m_registers.gpr[_Rs_] >= 0 ) : ( (int32_t)cpu->m_registers.gpr[_Rs_] < 0 );

    if ( isLink ) {
        cpu->m_registers.gpr[ 31 ] = cpu->m_registers.nextPC + 4;
    }

    if ( taken ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::Beq( CR3000A *cpu )
{
    if ( cpu->m_registers.gpr[_Rs_] == cpu->m_registers.gpr[_Rt_] ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::Bgez( CR3000A *cpu )
{
    if ( (int32_t)cpu->m_registers.gpr[_Rs_] >= 0 ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::BgezAl( CR3000A *cpu )
{
    cpu->m_registers.gpr[ 31 ] = cpu->m_registers.nextPC + 4;

    if ( (int32_t)cpu->m_registers.gpr[_Rs_] >= 0 ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::Bgtz( CR3000A *cpu )
{
    if ( (int32_t)cpu->m_registers.gpr[_Rs_] > 0 ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::Blez( CR3000A *cpu )
{
    if ( (int32_t)cpu->m_registers.gpr[_Rs_] <= 0 ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::Bltz( CR3000A *cpu )
{
    if ( (int32_t)cpu->m_registers.gpr[_Rs_] < 0 ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::BltzAl( CR3000A *cpu )
{
    cpu->m_registers.gpr[ 31 ] = cpu->m_registers.nextPC + 4;

    if ( (int32_t)cpu->m_registers.gpr[_Rs_] < 0 ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::Bne( CR3000A *cpu )
{
    if ( cpu->m_registers.gpr[_Rs_] != cpu->m_registers.gpr[_Rt_] ) {
        cpu->m_registers.nextPC += ( _ImmSe_ << 2 );
        cpu->m_branchTaken       = true;
    }
}

void CInstructions::Lb( CR3000A *cpu )
{
    uint32_t value = 0;
    uint8_t  byte  = 0;

    if ( !cpu->Load< uint8_t >(cpu->m_registers.gpr[_Rs_] + _ImmSe_, &byte) ) {
        return;
    }

    value = (uint32_t)(int32_t)(int8_t)byte;

    cpu->LoadDelay( _Rt_, value );
}

void CInstructions::Lbu( CR3000A *cpu )
{
    uint8_t value = 0;

    if ( !cpu->Load< uint8_t >(cpu->m_registers.gpr[_Rs_] + _ImmSe_, &value) ) {
        return;
    }

    cpu->LoadDelay( _Rt_, value );
}

void CInstructions::Lh( CR3000A *cpu )
{
    uint16_t value = 0;

    if ( !cpu->Load< uint16_t >(cpu->m_registers.gpr[_Rs_] + _ImmSe_, &value) ) {
        return;
    }

    cpu->LoadDelay( _Rt_, (uint32_t)(int32_t)(int16_t)value );
}

void CInstructions::Lhu( CR3000A *cpu )
{
    uint16_t value = 0;

    if ( !cpu->Load< uint16_t >(cpu->m_registers.gpr[_Rs_] + _ImmSe_, &value) ) {
        return;
    }

    cpu->LoadDelay( _Rt_, value );
}

void CInstructions::Lui( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rt_ ] = ( _Imm_ << 16 );
}

void CInstructions::Lw( CR3000A *cpu )
{
    uint32_t value = 0;

    if ( !cpu->Load< uint32_t >(cpu->m_registers.gpr[_Rs_] + _ImmSe_, &value) ) {
        return;
    }

    cpu->LoadDelay( _Rt_, value );
}

void CInstructions::Lwc0( CR3000A *cpu )
{
    uint32_t value = 0;

    if ( cpu->Load< uint32_t >(cpu->m_registers.gpr[_Rs_] + _ImmSe_, &value) ) {
        cpu->m_registers.cop.full[ _Rt_ ] = value;
    }
}

void CInstructions::Lwc1( CR3000A *cpu )
{
    cpu->Exception( 0xB );
}

void CInstructions::Lwc2( CR3000A *cpu )
{
    uint32_t value = 0;

    if ( cpu->Load< uint32_t >(cpu->m_registers.gpr[_Rs_] + _ImmSe_, &value) ) {
        cpu->m_registers.cop2.data[ _Rt_ ] = value;
    }
}

void CInstructions::Lwc3( CR3000A *cpu )
{
    cpu->Exception( 0xB );
}

void CInstructions::Lwl( CR3000A *cpu )
{
    const uint32_t addrUnaligned = cpu->m_registers.gpr[ _Rs_ ] + _ImmSe_;
    const uint32_t addrAligned   = addrUnaligned & ~0x3;
    uint32_t       mem           = 0;
    uint32_t       value;

    if ( !cpu->Load< uint32_t >(addrAligned, &mem) ) {
        return;
    }

    value = cpu->m_registers.gpr[ _Rt_ ];

    switch ( addrUnaligned & 0x3 ) {
        case 0: value = ( value & 0x00FFFFFF ) | ( mem << 24 ); break;
        case 1: value = ( value & 0x0000FFFF ) | ( mem << 16 ); break;
        case 2: value = ( value & 0x000000FF ) | ( mem << 8  ); break;
        case 3: value = ( value & 0x00000000 ) | ( mem << 0  ); break;
    }

    cpu->LoadDelay( _Rt_, value );
}

void CInstructions::Lwr( CR3000A *cpu )
{
    const uint32_t addrUnaligned = cpu->m_registers.gpr[ _Rs_ ] + _ImmSe_;
    const uint32_t addrAligned   = addrUnaligned & ~0x3;
    uint32_t       mem           = 0;
    uint32_t       value;

    if ( !cpu->Load< uint32_t >(addrAligned, &mem) ) {
        return;
    }

    value = cpu->m_registers.gpr[ _Rt_ ];

    switch ( addrUnaligned & 0x3 ) {
        case 0: value = ( value & 0x00000000 ) | ( mem >> 0  ); break;
        case 1: value = ( value & 0xFF000000 ) | ( mem >> 8  ); break;
        case 2: value = ( value & 0xFFFF0000 ) | ( mem >> 16 ); break;
        case 3: value = ( value & 0xFFFFFF00 ) | ( mem >> 24 ); break;
    }

    cpu->LoadDelay( _Rt_, value );
}

void CInstructions::OrI( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rt_ ] = cpu->m_registers.gpr[ _Rs_ ] | _Imm_;
}

void CInstructions::Sb( CR3000A *cpu )
{
    cpu->Store< uint8_t >( cpu->m_registers.gpr[_Rs_] + _ImmSe_, (uint8_t)cpu->m_registers.gpr[_Rt_] );
}

void CInstructions::Sh( CR3000A *cpu )
{
    cpu->Store< uint16_t >( cpu->m_registers.gpr[_Rs_] + _ImmSe_, (uint16_t)cpu->m_registers.gpr[_Rt_] );
}

void CInstructions::SltI( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rt_ ] = (int32_t)cpu->m_registers.gpr[ _Rs_ ] < _ImmSe_ ? 1 : 0;
}

void CInstructions::SltIU( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rt_ ] = cpu->m_registers.gpr[ _Rs_ ] < (uint32_t)_ImmSe_ ? 1 : 0;
}

void CInstructions::Sw( CR3000A *cpu )
{
    cpu->Store< uint32_t >( cpu->m_registers.gpr[_Rs_] + _ImmSe_, cpu->m_registers.gpr[_Rt_] );
}

void CInstructions::Swc0( CR3000A *cpu )
{
    cpu->Store< uint32_t >( cpu->m_registers.gpr[_Rs_] + _ImmSe_, cpu->m_registers.cop.full[_Rt_] );
}

void CInstructions::Swc1( CR3000A *cpu )
{
    cpu->Exception( 0xB );
}

void CInstructions::Swc2( CR3000A *cpu )
{
    cpu->Store< uint32_t >( cpu->m_registers.gpr[_Rs_] + _ImmSe_, cpu->m_registers.cop2.data[_Rt_] );
}

void CInstructions::Swc3( CR3000A *cpu )
{
    cpu->Exception( 0xB );
}

void CInstructions::Swl( CR3000A *cpu )
{
    const uint32_t addrUnaligned = cpu->m_registers.gpr[ _Rs_ ] + _ImmSe_;
    const uint32_t addrAligned   = addrUnaligned & ~0x3;
    const uint32_t t             = cpu->m_registers.gpr[ _Rt_ ];
    uint32_t       mem           = 0;
    uint32_t       value;

    if ( !cpu->Load< uint32_t >(addrAligned, &mem) ) {
        return;
    }

    switch ( addrUnaligned & 0x3 ) {
        case 0: value = ( mem & 0xFFFFFF00 ) | ( t >> 24 ); break;
        case 1: value = ( mem & 0xFFFF0000 ) | ( t >> 16 ); break;
        case 2: value = ( mem & 0xFF000000 ) | ( t >> 8  ); break;
        case 3: value = ( mem & 0x00000000 ) | ( t >> 0  ); break;
    }

    cpu->Store< uint32_t >( addrAligned, value );
}

void CInstructions::Swr( CR3000A *cpu )
{
    const uint32_t addrUnaligned = cpu->m_registers.gpr[ _Rs_ ] + _ImmSe_;
    const uint32_t addrAligned   = addrUnaligned & ~0x3;
    const uint32_t t             = cpu->m_registers.gpr[ _Rt_ ];
    uint32_t       mem           = 0;
    uint32_t       value;

    if ( !cpu->Load< uint32_t >(addrAligned, &mem) ) {
        return;
    }

    switch ( addrUnaligned & 0x3 ) {
        case 0: value = ( mem & 0x00000000 ) | ( t << 0  ); break;
        case 1: value = ( mem & 0x000000FF ) | ( t << 8  ); break;
        case 2: value = ( mem & 0x0000FFFF ) | ( t << 16 ); break;
        case 3: value = ( mem & 0x00FFFFFF ) | ( t << 24 ); break;
    }

    cpu->Store< uint32_t >( addrAligned, value );
}

void CInstructions::XorI( CR3000A *cpu )
{
    cpu->m_registers.gpr[ _Rt_ ] = cpu->m_registers.gpr[ _Rs_ ] ^ _Imm_;
}

//-----------------------------------------------------------------------------
// J-Type
//-----------------------------------------------------------------------------

void CInstructions::J( CR3000A *cpu )
{
    cpu->m_registers.nextPC = ( cpu->m_registers.pc & 0xF0000000 ) | ( (cpu->m_opcode & 0x03FFFFFF) << 2 );
    cpu->m_branchTaken      = true;
}

void CInstructions::Jal( CR3000A *cpu )
{
    cpu->m_registers.gpr[ 31 ] = cpu->m_registers.nextPC + 4;
    cpu->m_registers.nextPC    = ( cpu->m_registers.pc & 0xF0000000 ) | ( (cpu->m_opcode & 0x03FFFFFF) << 2 );
    cpu->m_branchTaken         = true;
}

//-----------------------------------------------------------------------------
// Coprocessor
//-----------------------------------------------------------------------------

void CInstructions::Cop0( CR3000A *cpu )
{
    if ( cpu->m_opcode & (1u << 25) ) {
        switch ( cpu->m_opcode & 0x3f ) {
            case 0x10: {
                const uint32_t mode = cpu->m_registers.cop.source & 0x3f;
                cpu->m_registers.cop.source = ( cpu->m_registers.cop.source & ~0x3f ) | ( mode >> 2 );
                break;
            }
            default: break;
        }
        return;
    }

    switch ( _Rs_ ) {
        case 0x00: // MFC0
            cpu->LoadDelay( _Rt_, cpu->m_registers.cop.full[ _Rd_ ] );
            break;

        case 0x04: // MTC0
            cpu->m_registers.cop.full[ _Rd_ ] = cpu->m_registers.gpr[ _Rt_ ];
            break;

        default:
            cpu->Exception( 0xA );
            break;
    }
}

void CInstructions::Cop1( CR3000A *cpu )
{
    cpu->Exception( 0xB );
}

void CInstructions::Cop2( CR3000A *cpu )
{
    if ( cpu->m_opcode & (1u << 25) ) {
        return;
    }

    switch ( _Rs_ ) {
        case 0x00: // MFC2
            cpu->LoadDelay( _Rt_, cpu->m_registers.cop2.data[ _Rd_ ] );
            break;

        case 0x02: // CFC2
            cpu->LoadDelay( _Rt_, cpu->m_registers.cop2.control[ _Rd_ ] );
            break;

        case 0x04: // MTC2
            cpu->m_registers.cop2.data[ _Rd_ ] = cpu->m_registers.gpr[ _Rt_ ];
            break;

        case 0x06: // CTC2
            cpu->m_registers.cop2.control[ _Rd_ ] = cpu->m_registers.gpr[ _Rt_ ];
            break;

        default:
            cpu->Exception( 0xA );
            break;
    }
}

void CInstructions::Cop3( CR3000A *cpu )
{
    cpu->Exception( 0xB );
}

//-----------------------------------------------------------------------------
// Illegal
//-----------------------------------------------------------------------------

void CInstructions::Illegal( CR3000A *cpu )
{
    cpu->Exception( 0xA );
}


InstructionTable mainTable[ 64 ] = {
    CInstructions::Special, CInstructions::BCond,   CInstructions::J,       CInstructions::Jal,
    CInstructions::Beq,     CInstructions::Bne,     CInstructions::Blez,    CInstructions::Bgtz,
    CInstructions::AddI,    CInstructions::AddIU,   CInstructions::SltI,   CInstructions::SltIU,
    CInstructions::AndI,    CInstructions::OrI,     CInstructions::XorI,   CInstructions::Lui,
    CInstructions::Cop0,    CInstructions::Cop1,    CInstructions::Cop2,   CInstructions::Cop3,
    CInstructions::Illegal, CInstructions::Illegal, CInstructions::Illegal,CInstructions::Illegal,
    CInstructions::Illegal, CInstructions::Illegal, CInstructions::Illegal,CInstructions::Illegal,
    CInstructions::Illegal, CInstructions::Illegal, CInstructions::Illegal,CInstructions::Illegal,
    CInstructions::Lb,      CInstructions::Lh,      CInstructions::Lwl,    CInstructions::Lw,
    CInstructions::Lbu,     CInstructions::Lhu,     CInstructions::Lwr,    CInstructions::Illegal,
    CInstructions::Sb,      CInstructions::Sh,      CInstructions::Swl,    CInstructions::Sw,
    CInstructions::Illegal, CInstructions::Illegal, CInstructions::Swr,    CInstructions::Illegal,
    CInstructions::Lwc0,    CInstructions::Lwc1,    CInstructions::Lwc2,   CInstructions::Lwc3,
    CInstructions::Illegal, CInstructions::Illegal, CInstructions::Illegal,CInstructions::Illegal,
    CInstructions::Swc0,    CInstructions::Swc1,    CInstructions::Swc2,   CInstructions::Swc3,
    CInstructions::Illegal, CInstructions::Illegal, CInstructions::Illegal,CInstructions::Illegal,
};
