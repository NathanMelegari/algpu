/*
 * Copyright (C) Nathan Melegari
 * 
 * This software is licensed under GNU AGPLv3
 * See LICENSE for informations
 */

#include "../include/algpu/algpu.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct algpu {

	uint8_t reg[4];
	uint8_t memory[256];
	uint16_t pc;
	_Bool halted;
};

algpu_t* algpu_create(void) {
	algpu_t* cpu = calloc(1, sizeof(algpu_t));

	cpu->pc = 0;
	cpu->halted = 0;

	return cpu;
}
void algpu_destroy(algpu_t *cpu) {
	free(cpu);
}

void algpu_load(algpu_t *cpu, const uint8_t *program, size_t size) {
	if(!cpu || !program) return;

	size_t max_size = size < 256 ? size : 256;

	memcpy(cpu->memory, program, max_size);
	cpu->pc = 0;
	cpu->halted = 0;
}


// Static step function to read the bytecode
static void step(algpu_t* cpu) {
	if(!cpu || cpu->halted) return;

	uint8_t op = cpu->memory[cpu->pc++];
	uint8_t reg, reg2, addr, value;

	switch(op) {
		case OP_NOP:
			break;

		case OP_LOAD:
			reg = cpu->memory[cpu->pc++];
			value = cpu->memory[cpu->pc++];

			if(reg <= 3) {
				cpu->reg[reg] = value;
			}
			break;

		case OP_ADD:
			reg = cpu->memory[cpu->pc++];
			reg2 = cpu->memory[cpu->pc++];

			if(reg <= 3 && reg2 <= 3) {
				cpu->reg[reg] += cpu->reg[reg2];
			}
			break;

		case OP_SUB:
			reg = cpu->memory[cpu->pc++];
			reg2 = cpu->memory[cpu->pc++];

			if(reg <= 3 && reg2 <= 3) {
				cpu->reg[reg] -= cpu->reg[reg2];
			}
			break;

		case OP_MUL:
			reg = cpu->memory[cpu->pc++];
			reg2 = cpu->memory[cpu->pc++];

			if(reg <= 3 && reg2 <= 3) {
				cpu->reg[reg] *= cpu->reg[reg2];
			}
			break;

		case OP_DIV:
			reg = cpu->memory[cpu->pc++];
			reg2 = cpu->memory[cpu->pc++];

			if(reg <= 3 && reg2 <= 3) {
				if(cpu->reg[reg2] != 0) {
					cpu->reg[reg] /= cpu->reg[reg2];
				} else {
					printf("Can't division per zero.\n");
					cpu->halted = 1;
				}
			}
			break;

		case OP_PRINT:
			reg = cpu->memory[cpu->pc++];

			if(reg <= 3) {
				printf("%d\n", cpu->reg[reg]);
			}
			break;

		case OP_HALT:
			cpu->halted = 1;
			break;

		default:
			printf("Opcode 0x%02X can't be recognized in position %d.\n", op, cpu->pc - 1);
			break;
	}
}

void algpu_run(algpu_t *cpu) {
	if(!cpu) return;

	cpu->halted = 0;
	while(!cpu->halted) {
		step(cpu);
	}
}
