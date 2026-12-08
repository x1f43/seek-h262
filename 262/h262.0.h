/*
 * h262.0.h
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

#ifndef __SEEK_H262_0_H__
#define __SEEK_H262_0_H__

#include <config.h>

#if !defined WORDS_BIGENDIAN
# define WORDS_BIGENDIAN		0
#endif				/* !WORDS_BIGENDIAN */

#define __Berkeley_FUCK_UP__		1

#define __ENABLE_X00000100___HACK_0__   1
#define __ENABLE_X00000100___HACK_1__   1
#define __ENABLE_X00000100___HACK_2__   0
#define __ENABLE_X000001AF___HACK_0__	1
#define __ENABLE_X000001AF___HACK_3__	1
#define __ENABLE_X000001AF___HACK_x__	1
#define __ENABLE_X000001B2___HACK_0__	1
#define __ENABLE_X000001B3___HACK_0__	1
#define __ENABLE_X000001B3___HACK_1__	1
#define __ENABLE_X000001B5___HACK_0__	1
#define __ENABLE_X000001B5_1_HACK_0__   1
#define __ENABLE_X000001B5_1_HACK_1__   1
#define __ENABLE_X000001B5_1_HACK_2__   1
#define __ENABLE_X000001B5_2_HACK_0__   1
#define __ENABLE_X000001B5_2_HACK_1__   1
#define __ENABLE_X000001B5_3_HACK_0__   1
#define __ENABLE_X000001B5_3_HACK_1__   1
#define __ENABLE_X000001B5_5_HACK_0__   1
#define __ENABLE_X000001B5_5_HACK_1__   1
#define __ENABLE_X000001B5_7_HACK_0__   1
#define __ENABLE_X000001B5_7_HACK_1__   1
#define __ENABLE_X000001B5_8_HACK_0__   1
#define __ENABLE_X000001B5_8_HACK_1__   1
#define __ENABLE_X000001B5_9_HACK_0__   1
#define __ENABLE_X000001B5_9_HACK_1__   1
#define __ENABLE_X000001B5_A_HACK_0__   1
#define __ENABLE_X000001B5_A_HACK_1__   1
#define __ENABLE_X000001B8___HACK_0__	1
#define __ENABLE_X000001BA___HACK_1__	1
#define __ENABLE_X000001BB___HACK_1__	1
#define __ENABLE_X000001BB___HACK_2__	1
#define __ENABLE_X000001BC___HACK_1__	1
#define __ENABLE_X000001BC___HACK_2__	1
#define __ENABLE_X000001BC___HACK_3__	1
#define __ENABLE_X000001BC___HACK_4__	1
#define __ENABLE_X000001FF___HACK_0__	1
#define __ENABLE_X000001FF___HACK_1__	1
#define __ENABLE_X000001FF___HACK_2__	1
#define __ENABLE_X000001S1___HACK_3__	1
#define __ENABLE_X000001S1___HACK_4__	1
#define __ENABLE_X000001S1___HACK_5__	1
#define __ENABLE_X000001S1___HACK_6__	1
#define __ENABLE_X000001S1___HACK_7__	1
#define __ENABLE_X000001S1___HACK_8__	1
#define __ENABLE_X000001S1___HACK_9__	1

#define __ENABLE_BLOCK_META_DATA__	1

#if !defined __SHORT_ENDED_ARITHMETIC__
# define __SHORT_ENDED_ARITHMETIC__	0
#endif				/*__SHORT_ENDED_ARITHMETIC__ */

#define __DISPATCH_RESET__		1

#define __ALIGN_IDCT_BLOCK__		1

#if SIZEOF_LONG == 8
# define unsigned_q			unsigned long
#else
# define unsigned_q			unsigned
#endif				/* SIZEOF_LONG == 8 */

#if SIZEOF_VOID_P == SIZEOF_LONG
# define integral_q			unsigned long
#else
# define integral_q			unsigned
#endif				/* SIZEOF_VOID_P == SIZEOF_LONG */

#endif				/* __SEEK_H262_0_H__ */
