//-----------------------------------------------------------------------------
// File: Instructions.h
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#pragma once


class CR3000A;


class CInstructions
{
public:
	//-----------------------------------------------------------------------------
	// R-Type
	//-----------------------------------------------------------------------------
	static void		Add( CR3000A *cpu );
	static void		AddU( CR3000A *cpu );
	static void		And( CR3000A *cpu );
	static void		Break( CR3000A *cpu );
	static void		Div( CR3000A *cpu );
	static void		DivU( CR3000A *cpu );
	static void		Jalr( CR3000A *cpu );
	static void		Jr( CR3000A *cpu );
	static void		Mfhi( CR3000A *cpu );
	static void		Mflo( CR3000A *cpu );
	static void		Mthi( CR3000A *cpu );
	static void		Mtlo( CR3000A *cpu );
	static void		Mult( CR3000A *cpu );
	static void		MultU( CR3000A *cpu );
	static void		Nor( CR3000A *cpu );
	static void		Or( CR3000A *cpu );
	static void		Sll( CR3000A *cpu );
	static void		Sllv( CR3000A *cpu );
	static void		Slt( CR3000A *cpu );
	static void		SltU( CR3000A *cpu );
	static void		Sra( CR3000A *cpu );
	static void		Srav( CR3000A *cpu );
	static void		Srl( CR3000A *cpu );
	static void		Srlv( CR3000A *cpu );
	static void		Sub( CR3000A *cpu );
	static void		SubU( CR3000A *cpu );
	static void		Syscall( CR3000A *cpu );
	static void		Special( CR3000A *cpu );
	static void		Xor( CR3000A *cpu );

	//-----------------------------------------------------------------------------
	// I-Type
	//-----------------------------------------------------------------------------
	static void		AddI( CR3000A *cpu );
	static void		AddIU( CR3000A *cpu );
	static void		AndI( CR3000A *cpu );
	static void		BCond( CR3000A *cpu );
	static void		Beq( CR3000A *cpu );
	static void		Bgez( CR3000A *cpu );
	static void		BgezAl( CR3000A *cpu );
	static void		Bgtz( CR3000A *cpu );
	static void		Blez( CR3000A *cpu );
	static void		Bltz( CR3000A *cpu );
	static void		BltzAl( CR3000A *cpu );
	static void		Bne( CR3000A *cpu );
	static void		Lb( CR3000A *cpu );
	static void		Lbu( CR3000A *cpu );
	static void		Lh( CR3000A *cpu );
	static void		Lhu( CR3000A *cpu );
	static void		Lui( CR3000A *cpu );
	static void		Lw( CR3000A *cpu );
	static void		Lwc0( CR3000A *cpu );
	static void		Lwc1( CR3000A *cpu );
	static void		Lwc2( CR3000A *cpu );
	static void		Lwc3( CR3000A *cpu );
	static void		Lwl( CR3000A *cpu );
	static void		Lwr( CR3000A *cpu );
	static void		OrI( CR3000A *cpu );
	static void		Sb( CR3000A *cpu );
	static void		Sh( CR3000A *cpu );
	static void		SltI( CR3000A *cpu );
	static void		SltIU( CR3000A *cpu );
	static void		Sw( CR3000A *cpu );
	static void		Swc0( CR3000A *cpu );
	static void		Swc1( CR3000A *cpu );
	static void		Swc2( CR3000A *cpu );
	static void		Swc3( CR3000A *cpu );
	static void		Swl( CR3000A *cpu );
	static void		Swr( CR3000A *cpu );
	static void		XorI( CR3000A *cpu );

	//-----------------------------------------------------------------------------
	// J-Type
	//-----------------------------------------------------------------------------
	static void		J( CR3000A *cpu );
	static void		Jal( CR3000A *cpu );

	//-----------------------------------------------------------------------------
	// Coprocessor
	//-----------------------------------------------------------------------------
	static void		Cop0( CR3000A *cpu );
	static void		Cop1( CR3000A *cpu );
	static void		Cop2( CR3000A *cpu );
	static void		Cop3( CR3000A *cpu );

	//-----------------------------------------------------------------------------
	// Illegal
	//-----------------------------------------------------------------------------
	static void		Illegal( CR3000A *cpu );
};

