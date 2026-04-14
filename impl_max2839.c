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

#include "impl_max2839.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "trait_max283x.h"

static void setup(trait_max283x_t* const trait)
{
	impl_max2839_t* self = container_of(trait, impl_max2839_t, trait);

	memset(self->registers, 0, IMPL_MAX2839_NUM_REGS * sizeof(uint16_t));
	printf("impl_max2839_setup\n");
}

static uint8_t num_regs(trait_max283x_t* const trait)
{
	(void) trait;

	return IMPL_MAX2839_NUM_REGS;
}

static uint16_t reg_read(trait_max283x_t* const trait, uint8_t r)
{
	impl_max2839_t* self = container_of(trait, impl_max2839_t, trait);

	return self->registers[r];
}

static void reg_write(trait_max283x_t* const trait, uint8_t r, uint16_t v)
{
	impl_max2839_t* self = container_of(trait, impl_max2839_t, trait);

	self->registers[r] = v;
}

static const vtable_max283x_t vtable_max2839 = {
	.setup     = setup,
	.num_regs  = num_regs,
	.reg_read  = reg_read,
	.reg_write = reg_write,
};

trait_max283x_t* impl_max2839_new(impl_max2839_t* const self)
{
	*self = (impl_max2839_t) {
		.trait = { .vtable = &vtable_max2839 },
		.registers = { 0 },
	};

	return &self->trait;
}
