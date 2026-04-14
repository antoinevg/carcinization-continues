/*
 * Copyright 2025-2026 Great Scott Gadgets <info@greatscottgadgets.com>
 *
 * This file is part of HackRF.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; see the file COPYING.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street,
 * Boston, MA 02110-1301, USA.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

typedef struct {
	const struct _vtable_max283x_t* vtable;
} trait_max283x_t;

typedef struct _vtable_max283x_t {
	void (*setup) (trait_max283x_t* const trait);
	uint8_t (*num_regs) (trait_max283x_t* const trait);
	uint16_t (*reg_read) (trait_max283x_t* const trait, uint8_t r);
	void (*reg_write) (trait_max283x_t* const trait, uint8_t r, uint16_t v);
} vtable_max283x_t;

static inline void trait_max283x_setup(trait_max283x_t* const trait) {
	trait->vtable->setup(trait);
}

static inline uint8_t trait_max283x_num_regs(trait_max283x_t* const trait) {
	return trait->vtable->num_regs(trait);
}

static inline uint16_t trait_max283x_reg_read(trait_max283x_t* const trait, uint8_t r) {
	return trait->vtable->reg_read(trait, r);
}

static inline void trait_max283x_reg_write(trait_max283x_t* const trait, uint8_t r, uint16_t v) {
	trait->vtable->reg_write(trait, r, v);
}
