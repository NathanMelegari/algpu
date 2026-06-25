#include "../include/algpu/algpu.h"

#include <stdint.h>

static uint8_t sum[] = {
	OP_LOAD, R0, 1,
	OP_LOAD, R1, 1,

	OP_ADD, R0, R1,
	OP_PRINT, R0,	//The result should be 2

	OP_HALT
};

static uint8_t sub[] = {
	OP_LOAD, R0, 10,
	OP_LOAD, R1, 3,

	OP_SUB, R0, R1,
	OP_PRINT, R0,	// The result should be 7
	
	OP_HALT
};

static uint8_t mul[] = {
	OP_LOAD, R2, 9,
	OP_LOAD, R3, 3,

	OP_MUL, R2, R3,
	OP_PRINT, R2,	//The result should be 27

	OP_HALT
};

static uint8_t div[] = {
	OP_LOAD, R1, 24,
	OP_LOAD, R2, 2,

	OP_DIV, R1, R2,
	OP_PRINT, R1,	//The result should be 12

	OP_HALT
};

int main() {

	algpu_t* cpu_aritmetic_example = algpu_create();

	// Sum program
	algpu_load(cpu_aritmetic_example, sum, sizeof(sum));
	algpu_run(cpu_aritmetic_example);

	// Subtration program
	algpu_load(cpu_aritmetic_example, sub, sizeof(sub));
	algpu_run(cpu_aritmetic_example);

	// Multiplication program
	algpu_load(cpu_aritmetic_example, mul, sizeof(mul));
	algpu_run(cpu_aritmetic_example);

	// Division program
	algpu_load(cpu_aritmetic_example, div, sizeof(div));
	algpu_run(cpu_aritmetic_example);

	algpu_destroy(cpu_aritmetic_example);
	return 0;
}
