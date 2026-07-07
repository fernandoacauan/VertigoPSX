//-----------------------------------------------------------------------------
// File: Disasm.cpp
//
// Desc:
//
// Copyright (C) Fernando A. All rights reserved.
//-----------------------------------------------------------------------------
#include <Disasm.h>
#include <stdio.h>

#define RS( x )			( ((x) >> 21) & 0x1f )
#define RT( x )			( ((x) >> 16) & 0x1f )
#define RD( x )			( ((x) >> 11) & 0x1f )
#define SHAMT( x )		( ((x) >> 6) & 0x1f )
#define FUNCT( x )		( (x) & 0x3f )
#define IMM( x )		( (x) & 0xffff )
#define IMM_SE( x )		(int32_t)(int16_t)( (x) & 0xffff )
#define TARGET( x )		( (x) & 0x03ffffff )

[[nodiscard]] static constexpr const char * const GetRegister( const uint32_t idx )
{
	if ( idx < 32 ) [[likely]] {
		return s_registerNames[ idx ];
	}

	return "Unknown register";
}

void SysPrintf( const uint32_t pc, const uint32_t opcode )
{
	const char *rs = GetRegister( RS(opcode) );
	const char *rt = GetRegister( RT(opcode) );

	printf( "0x%08X | 0x%08X | ", pc, opcode );

	switch ( (opcode >> 26) & 0x3F ) {
		case 0x00: {
			const char *rd = GetRegister( RD(opcode) );
			switch ( FUNCT(opcode) ) {
				case 0x00: printf( "sll %s, %s, %d\n", rd, rt, SHAMT(opcode) );		break;
				case 0x02: printf( "srl %s, %s, %d\n", rd, rt, SHAMT(opcode) );		break;
				case 0x03: printf( "sra %s, %s, %d\n", rd, rt, SHAMT(opcode) );		break;
				case 0x04: printf( "sllv %s, %s, %s\n", rd, rt, rs );				break;
				case 0x06: printf( "srlv %s, %s, %s\n", rd, rt, rs );				break;
				case 0x07: printf( "srav %s, %s, %s\n", rd, rt, rs );				break;
				case 0x08: printf( "jr %s\n", rs );									break;
				case 0x09: printf( "jalr %s, %s\n", rd, rs );						break;
				case 0x0C: printf( "syscall\n" );									break;
				case 0x0D: printf( "break\n" );										break;
				case 0x10: printf( "mfhi %s\n", rd );								break;
				case 0x11: printf( "mthi %s\n", rs );								break;
				case 0x12: printf( "mflo %s\n", rd );								break;
				case 0x13: printf( "mtlo %s\n", rs );								break;
				case 0x18: printf( "mult %s, %s\n", rs, rt );						break;
				case 0x19: printf( "multu %s, %s\n", rs, rt );						break;
				case 0x1A: printf( "div %s, %s\n", rs, rt );						break;
				case 0x1B: printf( "divu %s, %s\n", rs, rt );						break;
				case 0x20: printf( "add %s, %s, %s\n", rd, rs, rt );				break;
				case 0x21: printf( "addu %s, %s, %s\n", rd, rs, rt );				break;
				case 0x22: printf( "sub %s, %s, %s\n", rd, rs, rt );				break;
				case 0x23: printf( "subu %s, %s, %s\n", rd, rs, rt );				break;
				case 0x24: printf( "and %s, %s, %s\n", rd, rs, rt );				break;
				case 0x25: printf( "or %s, %s, %s\n", rd, rs, rt );					break;
				case 0x26: printf( "xor %s, %s, %s\n", rd, rs, rt );				break;
				case 0x27: printf( "nor %s, %s, %s\n", rd, rs, rt );				break;
				case 0x2A: printf( "slt %s, %s, %s\n", rd, rs, rt );				break;
				case 0x2B: printf( "sltu %s, %s, %s\n", rd, rs, rt );				break;
				default: printf( "special_unk 0x%02X\n", FUNCT(opcode) );			break;
			}
		} break;

		case 0x01: {
			switch ( RT(opcode) ) {
				case 0x00: printf( "bltz %s, 0x%08X\n", rs, pc + 4 + ( IMM_SE( opcode ) << 2) );		break;
				case 0x01: printf( "bgez %s, 0x%08X\n", rs, pc + 4 + ( IMM_SE( opcode ) << 2) );		break;
				case 0x10: printf( "bltzal %s, 0x%08X\n", rs, pc + 4 + ( IMM_SE( opcode ) << 2) );		break;
				case 0x11: printf( "bgezal %s, 0x%08X\n", rs, pc + 4 + ( IMM_SE( opcode ) << 2) );		break;
				default: printf( "regimm_unk 0x%02X\n", RT(opcode) );									break;
			}
		} break;

		case 0x02: printf( "j 0x%08X\n", (pc & 0xF0000000) | (TARGET(opcode) << 2) );					break;
		case 0x03: printf( "jal 0x%08X\n", (pc & 0xF0000000) | (TARGET(opcode) << 2) );					break;
		case 0x04: printf( "beq %s, %s, 0x%08X\n", rs, rt, pc + 4 + ( IMM_SE( opcode ) << 2) );			break;
		case 0x05: printf( "bne %s, %s, 0x%08X\n", rs, rt, pc + 4 + ( IMM_SE( opcode ) << 2) );			break;
		case 0x06: printf( "blez %s, 0x%08X\n", rs, pc + 4 + ( IMM_SE( opcode ) << 2) );				break;
		case 0x07: printf( "bgtz %s, 0x%08X\n", rs, pc + 4 + ( IMM_SE( opcode ) << 2) );				break;
		case 0x08: printf( "addi %s, %s, 0x%X\n", rt, rs, IMM(opcode) );								break;
		case 0x09: printf( "addiu %s, %s, 0x%X\n", rt, rs, IMM(opcode) );								break;
		case 0x0A: printf( "slti %s, %s, 0x%X\n", rt, rs, IMM(opcode) );								break;
		case 0x0B: printf( "sltiu %s, %s, 0x%X\n", rt, rs, IMM(opcode) );								break;
		case 0x0C: printf( "andi %s, %s, 0x%X\n", rt, rs, IMM(opcode) );								break;
		case 0x0D: printf( "ori %s, %s, 0x%X\n", rt, rs, IMM(opcode) );									break;
		case 0x0E: printf( "xori %s, %s, 0x%X\n", rt, rs, IMM(opcode) );								break;
		case 0x0F: printf( "lui %s, 0x%X\n", rt, IMM(opcode) );											break;

		case 0x10: {
			switch ( RS(opcode) ) {
				case 0:  printf( "mfc0 %s, cop0_r%d\n", rt, RD(opcode) );			break;
				case 4:  printf( "mtc0 %s, cop0_r%d\n", rt, RD(opcode) );			break;
				case 16: printf( FUNCT(opcode) == 16 ? "rfe\n" : "cop0_unk\n" );	break;
				default: printf( "cop0_unk\n" );									break;
			}
		} break;

		case 0x11: printf( "cop1 (fpu not impl)\n" );								break;
		case 0x12: printf( "cop2 (gte)\n" );										break;
		case 0x13: printf( "cop3 (unk)\n" );										break;

		case 0x20: printf( "lb %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x21: printf( "lh %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x22: printf( "lwl %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x23: printf( "lw %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x24: printf( "lbu %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x25: printf( "lhu %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x26: printf( "lwr %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x28: printf( "sb %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x29: printf( "sh %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x2A: printf( "swl %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x2B: printf( "sw %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;
		case 0x2E: printf( "swr %s, 0x%X(%s)\n", rt, IMM(opcode), rs );				break;

		case 0x30: printf( "lwc0 cop0_r%d, 0x%X(%s)\n", RT(opcode), IMM(opcode), rs ); break;
		case 0x31: printf( "lwc1 cop1_r%d, 0x%X(%s)\n", RT(opcode), IMM(opcode), rs ); break;
		case 0x32: printf( "lwc2 cop2_r%d, 0x%X(%s)\n", RT(opcode), IMM(opcode), rs ); break;
		case 0x33: printf( "lwc3 cop3_r%d, 0x%X(%s)\n", RT(opcode), IMM(opcode), rs ); break;
		case 0x38: printf( "swc0 cop0_r%d, 0x%X(%s)\n", RT(opcode), IMM(opcode), rs ); break;
		case 0x39: printf( "swc1 cop1_r%d, 0x%X(%s)\n", RT(opcode), IMM(opcode), rs ); break;
		case 0x3A: printf( "swc2 cop2_r%d, 0x%X(%s)\n", RT(opcode), IMM(opcode), rs ); break;
		case 0x3B: printf( "swc3 cop3_r%d, 0x%X(%s)\n", RT(opcode), IMM(opcode), rs ); break;

		default: printf( "unknown opcode 0x%02X\n", (opcode >> 26) & 0x3F );		   break;
	}
}
