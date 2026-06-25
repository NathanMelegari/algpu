/*
 * Copyright (C) Nathan Melegari
 *
 * This software is licensed under GNU AGPLv3
 * See LICENSE for informations
 */

#ifndef ALGPU_H
#define ALGPU_H

#include <stddef.h>
#include <stdint.h>


// Registers address
#define R0 0
#define R1 1
#define R2 2
#define R3 3


// OPCODEs definitions
#define OP_NOP 0x00
#define OP_LOAD 0x01
#define OP_ADD 0x02
#define OP_SUB 0x03
#define OP_MUL 0x04
#define OP_DIV 0x05
#define OP_PRINT 0x06
#define OP_HALT 0xFF


// API main (functions and structs)
typedef struct algpu algpu_t;
algpu_t* algpu_create(void);
void algpu_destroy(algpu_t* cpu);

void algpu_load(algpu_t* cpu, const uint8_t* program, size_t size);
void algpu_run(algpu_t* cpu);


#endif
