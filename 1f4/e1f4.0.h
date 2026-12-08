/*
 * e1f4.0.h
 * Copyright (C) 2003, 2004, 2005, 2006, 2007, 2008  Ciprian Niculescu
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef __Mylene1f4_0_H__
#define __Mylene1f4_0_H__

#include <config.h>

#if !defined WORDS_BIGENDIAN
# define WORDS_BIGENDIAN		0
#endif				/* !WORDS_BIGENDIAN */

#define __ENABLE_HEADER_HACK_0__	1
#define __ENABLE_HEADER_HACK_1__	1
#define __ENABLE_HEADER_HACK_2__	1
#define __ENABLE_HEADER_HACK_3__	1

#define __ENABLE_EQUALIZER_0__		1

#if SIZEOF_VOID_P == SIZEOF_LONG
# define integral_q			unsigned long
#else
# define integral_q			unsigned
#endif				/* SIZEOF_VOID_P == SIZEOF_LONG */

#endif				/* __Mylene1f4_0_H__ */
