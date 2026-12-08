/*
 * h262.d.c
 * Copyright (C) 2003, 2004, 2005  Ciprian Niculescu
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

#include <h262.0.h>
#include <h262.2.h>

unsigned char _seek_h262_B_1_01[4096],  _seek_h262_B_2_01[1024],
    _seek_h262_B_3_01[1024], _seek_h262_B_4_01[1024], _seek_h262_B_5_01[1024],
    _seek_h262_B_6_01[1024], _seek_h262_B_7_01[1024], _seek_h262_B_8_01[1024],
    _seek_h262_B_9_01[1024], _seek_h262_B_a_01[2048],
    _seek_h262_B_a_01_1[2048], _seek_h262_B_a_01_2[2048],
    _seek_h262_B_a_01_3[2048], _seek_h262_B_e_012_0[2048],
    _seek_h262_B_e_012_1[4096], _seek_h262_B_f_012_0[2048],
    _seek_h262_B_f_012_1[4096];

static void inIt_table(unsigned short *, unsigned, const unsigned *,
		       const unsigned short *, unsigned);
static void init_motion(unsigned char *, unsigned);
static void init_table(unsigned char *, unsigned, const unsigned *,
		       const unsigned char *, unsigned);
static void shift_table(unsigned char *, unsigned, const unsigned *,
			const unsigned char *, unsigned, unsigned);

static const unsigned b_1_0_0[] = {
/* *INDENT-OFF* */
    0x00018, 0x00019, 0x0001a, 0x0001b, 0x0001c, 0x0001d, 0x0001e, 0x0001f,
    0x00020, 0x00021, 0x00022, 0x00023, 0x00024, 0x00026, 0x00028, 0x0002a,
    0x0002c, 0x0002e, 0x00030, 0x00038, 0x00040, 0x00048, 0x00050, 0x00058,
    0x00060, 0x00070, 0x00080, 0x000c0, 0x00100, 0x00180, 0x00200, 0x00300,
    0x00400, 0x00800
/* *INDENT-ON* */
}, b_1_1_0[] = {
/* *INDENT-OFF* */
    0x00024, 0x00030, 0x00060, 0x00080, 0x00100, 0x00200, 0x00400, 0x00800
/* *INDENT-ON* */
}, b_2_0_0[] = {
/* *INDENT-OFF* */
    0x00100, 0x00200
/* *INDENT-ON* */
}, b_2_1_0[] = {
/* *INDENT-OFF* */
    0x00100, 0x00200
/* *INDENT-ON* */
}, b_3_0_0[] = {
/* *INDENT-OFF* */
    0x00010, 0x00020, 0x00030, 0x00040, 0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_3_1_0[] = {
/* *INDENT-OFF* */
    0x00010, 0x00040, 0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_4_0_0[] = {
/* *INDENT-OFF* */
    0x00010, 0x00018, 0x00020, 0x00030, 0x00040, 0x00060, 0x00080, 0x000c0,
    0x00100, 0x00180, 0x00200
/* *INDENT-ON* */
}, b_4_1_0[] = {
/* *INDENT-OFF* */
    0x00020, 0x00040, 0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_5_0_0[] = {
/* *INDENT-OFF* */
    0x00040, 0x00060, 0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_5_1_0[] = {
/* *INDENT-OFF* */
    0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_6_0_0[] = {
/* *INDENT-OFF* */
    0x0000c, 0x00010, 0x00014, 0x00018, 0x0001c, 0x00020, 0x00028, 0x00030,
    0x00038, 0x00040, 0x00060, 0x00080, 0x000c0, 0x00100, 0x00180, 0x00200
/* *INDENT-ON* */
}, b_6_1_0[] = {
/* *INDENT-OFF* */
    0x00020, 0x00040, 0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_7_0_0[] = {
/* *INDENT-OFF* */
    0x0000a, 0x0000c, 0x0000d, 0x0000e, 0x0000f, 0x00010, 0x00014, 0x00018,
    0x0001c, 0x00020, 0x00028, 0x00030, 0x00038, 0x00040, 0x00060, 0x00080,
    0x000c0, 0x00100, 0x00180, 0x00200
/* *INDENT-ON* */
}, b_7_1_0[] = {
/* *INDENT-OFF* */
    0x0000c, 0x00010, 0x00020, 0x00040, 0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_8_0_0[] = {
/* *INDENT-OFF* */
    0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_8_1_0[] = {
/* *INDENT-OFF* */
    0x00080, 0x00100, 0x00200
/* *INDENT-ON* */
}, b_9_0_0[] = {
/* *INDENT-OFF* */
    0x00002, 0x00003, 0x00004, 0x00005, 0x00006, 0x00007, 0x00008, 0x0000a,
    0x0000c, 0x0000e, 0x00010, 0x00012, 0x00014, 0x00016, 0x00018, 0x0001a,
    0x0001c, 0x0001e, 0x00020, 0x00022, 0x00024, 0x00026, 0x00028, 0x0002a,
    0x0002c, 0x0002e, 0x00030, 0x00032, 0x00034, 0x00036, 0x00038, 0x0003a,
    0x0003c, 0x0003e, 0x00040, 0x00044, 0x00048, 0x0004c, 0x00050, 0x00054,
    0x00058, 0x0005c, 0x00060, 0x00068, 0x00070, 0x00078, 0x00080, 0x00090,
    0x000a0, 0x000b0, 0x000c0, 0x000d0, 0x000e0, 0x000f0, 0x00100, 0x00110,
    0x00120, 0x00130, 0x00140, 0x00160, 0x00180, 0x001a0, 0x001c0, 0x00200
/* *INDENT-ON* */
#if 0
}, b_9_1_0[] = {
/* *INDENT-OFF* */
    0x00008, 0x00040, 0x00060, 0x00080, 0x00140, 0x001c0, 0x00200
/* *INDENT-ON* */
#endif				/* 0 */
}, b_a_0_0[] = {
/* *INDENT-OFF* */
    0x00019, 0x0001a, 0x0001b, 0x0001c, 0x0001d, 0x0001e, 0x0001f, 0x00020,
    0x00021, 0x00022, 0x00023, 0x00024, 0x00026, 0x00028, 0x0002a, 0x0002c,
    0x0002e, 0x00030, 0x00038, 0x00040, 0x00048, 0x00050, 0x00058, 0x00060,
    0x00070, 0x00080, 0x000c0, 0x00100, 0x00180, 0x00200, 0x00300, 0x00400,
    0x00800
/* *INDENT-ON* */
}, b_a_1_0[] = {
/* *INDENT-OFF* */
    0x00024, 0x00030, 0x00060, 0x00080, 0x00100, 0x00200, 0x00400, 0x00800
/* *INDENT-ON* */
#if 0
}, b_b_0_0[] = {
/* *INDENT-OFF* */
    0x00002, 0x00003, 0x00004
/* *INDENT-ON* */
}, b_b_1_0[] = {
/* *INDENT-OFF* */
    0x00002, 0x00004
/* *INDENT-ON* */
#endif				/* 0 */
#if 0
}, b_c_0_0[] = {
/* *INDENT-OFF* */
    0x00080, 0x00100, 0x00140, 0x00180, 0x001c0, 0x001e0, 0x001f0, 0x001f8,
    0x001fc, 0x001fe, 0x001ff, 0x00200
/* *INDENT-ON* */
}, b_c_1_0[] = {
/* *INDENT-OFF* */
    0x00080, 0x00100, 0x00140, 0x00180, 0x001c0, 0x001e0, 0x001f0, 0x001f8,
    0x001fc, 0x001fe, 0x001ff, 0x00200
/* *INDENT-ON* */
}, b_d_0_0[] = {
/* *INDENT-OFF* */
    0x00100, 0x00200, 0x00300, 0x00380, 0x003c0, 0x003e0, 0x003f0, 0x003f8,
    0x003fc, 0x003fe, 0x003ff, 0x00400
/* *INDENT-ON* */
}, b_d_1_0[] = {
/* *INDENT-OFF* */
    0x00100, 0x00200, 0x00300, 0x00380, 0x003c0, 0x003e0, 0x003f0, 0x003f8,
    0x003fc, 0x003fe, 0x003ff, 0x00400
/* *INDENT-ON* */
#endif				/* 0 */
}, b_e_x_0[] = {
/* *INDENT-OFF* */
    0x00010, 0x00011, 0x00012, 0x00013, 0x00014, 0x00015, 0x00016, 0x00017,
    0x00018, 0x00019, 0x0001a, 0x0001b, 0x0001c, 0x0001d, 0x0001e, 0x0001f,
    0x00020, 0x00022, 0x00024, 0x00026, 0x00028, 0x0002a, 0x0002c, 0x0002e,
    0x00030, 0x00032, 0x00034, 0x00036, 0x00038, 0x0003a, 0x0003c, 0x0003e,
    0x00040, 0x00044, 0x00048, 0x0004c, 0x00050, 0x00054, 0x00058, 0x0005c,
    0x00060, 0x00064, 0x00068, 0x0006c, 0x00070, 0x00074, 0x00078, 0x0007c,
    0x00080, 0x00088, 0x00090, 0x00098, 0x000a0, 0x000a8, 0x000b0, 0x000b8,
    0x000c0, 0x000c8, 0x000d0, 0x000d8, 0x000e0, 0x000e8, 0x000f0, 0x000f8,
    0x00100, 0x00110, 0x00120, 0x00130, 0x00140, 0x00150, 0x00160, 0x00170,
    0x00180, 0x00190, 0x001a0, 0x001b0, 0x001c0, 0x001d0, 0x001e0, 0x001f0,
    0x00200, 0x00240, 0x00280, 0x002c0, 0x00300, 0x00340, 0x00380, 0x003c0,
    0x00400, 0x00800, 0x00a00, 0x00c00, 0x00e00, 0x01000, 0x01400, 0x01800,
    0x01c00, 0x02000, 0x02100, 0x02200, 0x02300, 0x02400, 0x02500, 0x02600,
    0x02700, 0x02800, 0x03000, 0x03800, 0x04000, 0x05000, 0x06000, 0x08000,
    0x0c000, 0x10000
/* *INDENT-ON* */
}, b_e_2_0[] = {
/* *INDENT-OFF* */
    0x00020, 0x00040, 0x00080, 0x00100, 0x00200, 0x00400, 0x00800, 0x01000,
    0x02000, 0x02800, 0x04000, 0x06000, 0x08000, 0x0c000, 0x10000
/* *INDENT-ON* */
}, b_f_x_0[] = {
/* *INDENT-OFF* */
    0x00010, 0x00011, 0x00012, 0x00013, 0x00014, 0x00015, 0x00016, 0x00017,
    0x00018, 0x00019, 0x0001a, 0x0001b, 0x0001c, 0x0001d, 0x0001e, 0x0001f,
    0x00020, 0x00022, 0x00024, 0x00026, 0x00028, 0x0002a, 0x0002c, 0x0002e,
    0x00030, 0x00032, 0x00034, 0x00036, 0x00038, 0x0003a, 0x0003c, 0x0003e,
    0x00040, 0x00044, 0x00048, 0x0004c, 0x00050, 0x00054, 0x00058, 0x0005c,
    0x00060, 0x00064, 0x00068, 0x0006c, 0x00070, 0x00074, 0x00078, 0x0007c,
    0x00080, 0x00088, 0x00090, 0x00098, 0x000a0, 0x000a8, 0x000b0, 0x000d8,
    0x000e0, 0x000e8, 0x000f0, 0x000f8, 0x00110, 0x00120, 0x00150, 0x00160,
    0x00170, 0x00190, 0x001a0, 0x001c0, 0x001e0, 0x001f0, 0x00200, 0x00280,
    0x00300, 0x00340, 0x00380, 0x00400, 0x00800, 0x00a00, 0x00c00, 0x00e00,
    0x01000, 0x01400, 0x01800, 0x01c00, 0x02000, 0x02100, 0x02200, 0x02300,
    0x02400, 0x02500, 0x02600, 0x02700, 0x02800, 0x03000, 0x03800, 0x04000,
    0x06000, 0x07000, 0x08000, 0x0c000, 0x0e000, 0x0e800, 0x0f000, 0x0f200,
    0x0f400, 0x0f600, 0x0f800, 0x0fa00, 0x0fb00, 0x0fc00, 0x0fd00, 0x0fe00,
    0x0ff00, 0x10000
/* *INDENT-ON* */
}, b_f_2_0[] = {
/* *INDENT-OFF* */
    0x00020, 0x00040, 0x00080, 0x00110, 0x00200, 0x00300, 0x00380, 0x00400,
    0x00800, 0x01000, 0x02000, 0x02800, 0x04000, 0x06000, 0x07000, 0x08000,
    0x0c000, 0x0e000, 0x0f000, 0x0fa00, 0x10000
/* *INDENT-ON* */
};
static const unsigned char b_1_0_1[] = {
/* *INDENT-OFF* */
         33,      33,      32,      31,      30,      29,      28,      27,
         26,      25,      24,      23,      22,      21,      20,      19,
         18,      17,      16,      15,      14,      13,      12,      11,
         10,       9,       8,       7,       6,       5,       4,       3,
          2,       1
/* *INDENT-ON* */
}, b_1_1_1[] = {
/* *INDENT-OFF* */
         11,      10,       8,       7,       5,       4,       3,       1
/* *INDENT-ON* */
}, b_2_0_1[] = {
/* *INDENT-OFF* */
        136,       8
/* *INDENT-ON* */
}, b_2_1_1[] = {
/* *INDENT-OFF* */
          2,       1
/* *INDENT-ON* */
}, b_3_0_1[] = {
/* *INDENT-OFF* */
        136,     144,     208,       8,      64,      16,      80
/* *INDENT-ON* */
}, b_3_1_1[] = {
/* *INDENT-OFF* */
          6,       5,       3,       2,       1
/* *INDENT-ON* */
}, b_4_0_1[] = {
/* *INDENT-OFF* */
        136,     176,     208,     240,       8,      64,      80,      32,
         48,      96,     112
/* *INDENT-ON* */
}, b_4_1_1[] = {
/* *INDENT-OFF* */
          6,       5,       4,       3,       2
/* *INDENT-ON* */
}, b_5_0_1[] = {
/* *INDENT-OFF* */
          3,     136,       8,     147,      19
/* *INDENT-ON* */
}, b_5_1_1[] = {
/* *INDENT-OFF* */
          4,       2,       1
/* *INDENT-ON* */
}, b_6_0_1[] = {
/* *INDENT-OFF* */
        147,       3,      16,      19,     136,       8,     144,     149,
          5,      21,      64,      69,     208,      85,      80,     213
/* *INDENT-ON* */
}, b_6_1_1[] = {
/* *INDENT-OFF* */
          7,     6,     4,     3,     2
/* *INDENT-ON* */
}, b_7_0_1[] = {
/* *INDENT-OFF* */
        136,     213,     181,     147,       3,      19,     208,     176,
          8,     240,      69,      85,      37,      53,      64,      80,
         32,      48,      96,     112
/* *INDENT-ON* */
}, b_7_1_1[] = {
/* *INDENT-OFF* */
          8,       9,       7,       6,       4,       3,       2
/* *INDENT-ON* */
}, b_8_0_1[] = {
/* *INDENT-OFF* */
          0,     144,      16
/* *INDENT-ON* */
}, b_8_1_1[] = {
/* *INDENT-OFF* */
          3,       2,       1
/* *INDENT-ON* */
#if 0
}, b_9_0_1[] = {
/* *INDENT-OFF* */
          0,      39,      27,      59,      55,      47,      31,      58,
         54,      46,      30,      57,      53,      45,      29,      38, 
         26,      37,      25,      43,      23,      51,      15,      42,
         22,      50,      14,      41,      21,      49,      13,      35,
         19,      11,       7,      34,      18,      10,       6,      33,
         17,       9,       5,      63,       3,      36,      24,      62,
          2,      61,       1,      56,      52,      44,      28,      40,
         20,      48,      12,      32,      16,       8,       4,      60
/* *INDENT-ON* */
}, b_9_1_1[] = {
/* *INDENT-OFF* */
          9,       8,       7,       6,       5,       4,       3
/* *INDENT-ON* */
#endif				/* 0 */
}, b_a_0_1[] = {  
/* *INDENT-OFF* */
         16,     240,      15,     241,      14,     242,      13,     243,
         12,     244,      11,     245,      10,     246,       9,     247, 
          8,     248,       7,     249,       6,     250,       5,     251,
          4,     252,       3,     253,       2,     254,       1,     255,
          0
/* *INDENT-ON* */
}, b_a_1_1[] = {
/* *INDENT-OFF* */
         11,      10,       8,       7,       5,       4,       3,       1
/* *INDENT-ON* */
#if 0
}, b_b_0_1[] = {
/* *INDENT-OFF* */
          0,       1,     255
/* *INDENT-ON* */
}, b_b_1_1[] = {
/* *INDENT-OFF* */
          1,       2
/* *INDENT-ON* */
#endif				/* 0 */
#if 0
}, b_c_0_1[] = {
/* *INDENT-OFF* */
          1,       2,       0,       3,       4,       5,       6,       7,
          8,       9,      10,      11
/* *INDENT-ON* */
}, b_c_1_1[] = {
/* *INDENT-OFF* */
          3,       4,       3,       6,       7,       9,      11,      13,
         15,      17,      19,      20
/* *INDENT-ON* */
}, b_d_0_1[] = {
/* *INDENT-OFF* */
          0,       1,       2,       3,       4,       5,       6,       7,
          8,       9,      10,      11
/* *INDENT-ON* */
}, b_d_1_1[] = {
/* *INDENT-OFF* */
          2,       3,       4,       6,       8,      10,      12,      14,
         16,      18,      20,      21
/* *INDENT-ON* */
#endif				/* 0 */
}, b_e_0_1[] = {
/* *INDENT-OFF* */
        127,       2,       2,       2,       2,       7,      17,      16,
         15,      14,      13,      12,      32,      31,      30,      29,
         28,       1,       1,       1,       1,       1,       1,       1,
	  1,       1,       2,       2,       2,       2,       2,       2,
	  2,       1,       1,       1,       1,       1,       1,       1,
	  1,       1,       1,       1,       1,       1,       1,       1,
	  1,      11,      10,       6,       4,       3,       2,       2,
	  1,       1,       1,       1,      27,      26,      25,      24,
	 23,       1,       9,       5,       1,       3,       8,      22,
	 21,       1,      20,      19,       2,       4,       1,       7,
	 18,      17,       6,       1,       3,       2,      16,      15,
	  5,  Escape,       3,      10,       1,       9,       8,       7,
	  2,       6,      14,       1,      13,      12,       4,       2,
	  1,      11,       1,       5,       4,       1,       3,       2,
End_of_Block,
          1
/* *INDENT-ON* */
}, b_e_1_1[] = {
/* *INDENT-OFF* */
          0,      36,      34,      32,      30,       6,       4,       4,
	  4,       4,       4,       4,       2,       2,       2,       2,
	  2,      80,      78,      76,      74,      72,      70,      68,
	 66,      64,      28,      26,      24,      22,      20,      18,
	 16,      62,      60,      58,      56,      54,      52,      50,
	 48,      46,      44,      42,      40,      38,      36,      34,
	 32,       4,       4,       6,       8,      10,      14,      12,
	 30,      28,      26,      24,       2,       2,       2,       2,
	  2,      22,       4,       6,      20,       8,       4,       2,
	  2,      18,       2,       2,      10,       6,      16,       4,
	  2,       2,       4,      14,       6,       8,       2,       2,
	  4,  Escape,       4,       2,       8,       2,       2,       2,
	  4,       2,       2,      12,       2,       2,       4,       6,
	 10,       2,       6,       2,       2,       4,       2,       2,
End_of_Block,
          2
/* *INDENT-ON* */
}, b_e_2_1[] = {
/* *INDENT-OFF* */
         17,      16,      15,      14,      13,      11,       6,       8,
          7,       9,       6,       5,       4,       2,       3
/* *INDENT-ON* */
}, b_f_0_1[] = {
/* *INDENT-OFF* */
        127,       2,       2,       2,       2,       7,      17,      16,
	 15,      14,      13,      12,      32,      31,      30,      29,
	 28,       1,       1,       1,       1,       1,       1,       1,
	  1,       1,       2,       2,       2,       2,       2,       2,
	  2,       1,       1,       1,       1,       1,       1,       1,
	  1,       1,       1,       1,       1,       1,       1,       1,
	  1,      11,      10,       6,       4,       3,       2,       2,
	 27,      26,      25,      24,      23,       9,       5,       8,
	 22,      21,      20,      19,       4,       7,      18,       6,
	 15,       3,      17,      16,  Escape,       8,       9,       7,
	  3,       1,       1,       5,       6,       2,      12,       1,
	  1,      14,      13,       4,       2,       3,       2,       4,
	  2, End_of_Block,
                   1,       1,       1,       1,       1,      10,       2,
         11,       1,       1,       1,       1,       3,       5,       1,
          1
/* *INDENT-ON* */
}, b_f_1_1[] = {
/* *INDENT-OFF* */
          0,      36,      34,      32,      30,       6,       4,       4,
	  4,       4,       4,       4,       2,       2,       2,       2,
	  2,      80,      78,      76,      74,      72,      70,      68,
	 66,      64,      28,      26,      24,      22,      20,      18,
	 16,      62,      60,      58,      56,      54,      52,      50,
	 48,      46,      44,      42,      40,      38,      36,      34,
	 32,       4,       4,       6,       8,      10,      14,      12,
	  2,       2,       2,       2,       2,       4,       6,       4,
	  2,       2,       2,       2,       6,       4,       2,       4,
	  2,       8,       2,       2,  Escape,       2,       2,       2,
	  4,      14,      12,       2,       2,      10,       2,      22,
	 20,       2,       2,       4,       8,       2,       4,       2,
	  2, End_of_Block,
                   6,       2,       4,       8,      10,       2,       6,
          2,      16,      18,      24,      26,       6,       4,      28,
         30
/* *INDENT-ON* */
}, b_f_2_1[] = {
/* *INDENT-OFF* */
         17,      16,      15,      14,      13,      10,      11,      10,
          6,       8,       7,       9,       6,       4,       4,       5,
          3,       4,       6,       8,       9
/* *INDENT-ON* */
};
static const unsigned short b_9_s_1[] = {
/* *INDENT-OFF* */
    0x00009, 0x05419, 0x05149, 0x05159, 0x05459, 0x05519, 0x05549, 0x01158,
    0x01458, 0x01518, 0x01548, 0x04158, 0x04458, 0x04518, 0x04548, 0x01418,
    0x01148, 0x04418, 0x04148, 0x05118, 0x05448, 0x05058, 0x05508, 0x01118,
    0x01448, 0x01058, 0x01508, 0x04118, 0x04448, 0x04058, 0x04508, 0x05018,
    0x05048, 0x05108, 0x05408, 0x01017, 0x01047, 0x01107, 0x01407, 0x04017,
    0x04047, 0x04107, 0x04407, 0x05556, 0x05006, 0x00416, 0x00146, 0x01555,
    0x01005, 0x04555, 0x04005, 0x00155, 0x00455, 0x00515, 0x00545, 0x00115,
    0x00445, 0x00055, 0x00505, 0x00014, 0x00044, 0x00104, 0x00404, 0x00553
/* *INDENT-ON* */
};

static void
inIt_table(unsigned short *B_x_x, unsigned b_x_x_0_size,
	   const unsigned *b_x_x_0, const unsigned short *b_x_x_1,
	   unsigned offset)
{
    unsigned i = 0, j = 0, max, value;

    for (; i < b_x_x_0_size; i++) {
	max = b_x_x_0[i];
	value = b_x_x_1[i];
	for (; j < max; j++) {
	    *B_x_x = value;
	    B_x_x += offset;
	}
    }
}


static void
init_motion(unsigned char *B_a_x, unsigned residual)
{
    unsigned limit = 0;

    {
	unsigned i = 0, j = 0, max, value;
	unsigned char *B_x_x;

#if WORDS_BIGENDIAN
	B_x_x = B_a_x + 1;
#else
	B_x_x = B_a_x + 0;
#endif				/* WORDS_BIGENDIAN */

	for (; i < 0007; i++) {
	    max = b_a_1_0[i];
	    value = b_a_1_1[i];
	    if (value + residual < 12) {
		value += residual;
	    } else {
		limit = max;
	    }
	    for (; j < max; j++) {
		*B_x_x = value;
		B_x_x += 2;
	    }
	}
    }

    if (limit) {
	limit++;
    } else {
	limit = 65536;
    }

    {
	unsigned i = 0, j = 0, max;
	unsigned char *B_x_x;

#if WORDS_BIGENDIAN
	B_x_x = B_a_x + 0;
#else
	B_x_x = B_a_x + 1;
#endif				/* WORDS_BIGENDIAN */

	for (; i < 0040; i++) {
	    max = b_a_0_0[i];
	    if (max < limit) {
		unsigned value;

		value = b_a_0_1[i];
		for (; j < max; j++) {
		    *B_x_x = value;
		    B_x_x += 2;
		}
	    } else {
		int motion, sign, value;
		unsigned k, partition, partitions;

		partition = max;
		if (i) {
		    partition -= b_a_0_0[i - 1];
		}
		partitions = 1 << residual;
		partition >>= residual;
		value = ((char *) b_a_0_1)[i];
		for (j = 0; j < partitions; j++) {
		    sign = value >> 31;
		    motion = (value ^ sign) - sign;
		    motion <<= residual;
		    motion -= partitions - j - 1;
		    motion = (motion ^ sign) - sign;
		    for (k = 0; k < partition; k++) {
			*B_x_x = motion;
			B_x_x += 2;
		    }
		}
	    }
	}
    }
}


static void
init_table(unsigned char *B_x_x, unsigned b_x_x_0_size,
	   const unsigned *b_x_x_0, const unsigned char *b_x_x_1,
	   unsigned offset)
{
    unsigned i = 0, j = 0, max, value;

    for (; i < b_x_x_0_size; i++) {
	max = b_x_x_0[i];
	value = b_x_x_1[i];
	for (; j < max; j++) {
	    *B_x_x = value;
	    B_x_x += offset;
	}
    }
}


static void
shift_table(unsigned char *B_x_x, unsigned b_x_x_0_size,
	    const unsigned *b_x_x_0, const unsigned char *b_x_x_1,
	    unsigned offset, unsigned shift)
{
    unsigned i = 0, j = 0, max, value;

    for (; i < b_x_x_0_size; i++) {
	max = b_x_x_0[i] >> shift;
	value = b_x_x_1[i];
	for (; j < max; j++) {
	    *B_x_x = value;
	    B_x_x += offset;
	}
    }
}


void
_seek_h262_init_AnnexB(void)
{
#if WORDS_BIGENDIAN
    init_table(_seek_h262_B_1_01, 0010, b_1_1_0, b_1_1_1, 2);
    init_table(&_seek_h262_B_1_01[1], 0042, b_1_0_0, b_1_0_1, 2);
#else
    init_table(_seek_h262_B_1_01, 0042, b_1_0_0, b_1_0_1, 2);
    init_table(&_seek_h262_B_1_01[1], 0010, b_1_1_0, b_1_1_1, 2);
#endif				/* WORDS_BIGENDIAN */
#if WORDS_BIGENDIAN
    init_table(_seek_h262_B_2_01, 0002, b_2_1_0, b_2_1_1, 2);
    init_table(&_seek_h262_B_2_01[1], 0002, b_2_0_0, b_2_0_1, 2);
#else
    init_table(_seek_h262_B_2_01, 0002, b_2_0_0, b_2_0_1, 2);
    init_table(&_seek_h262_B_2_01[1], 0002, b_2_1_0, b_2_1_1, 2);
#endif				/* WORDS_BIGENDIAN */
#if WORDS_BIGENDIAN
    init_table(_seek_h262_B_3_01, 0005, b_3_1_0, b_3_1_1, 2);
    init_table(&_seek_h262_B_3_01[1], 0007, b_3_0_0, b_3_0_1, 2);
#else
    init_table(_seek_h262_B_3_01, 0007, b_3_0_0, b_3_0_1, 2);
    init_table(&_seek_h262_B_3_01[1], 0005, b_3_1_0, b_3_1_1, 2);
#endif				/* WORDS_BIGENDIAN */
#if WORDS_BIGENDIAN
    init_table(_seek_h262_B_4_01, 0005, b_4_1_0, b_4_1_1, 2);
    init_table(&_seek_h262_B_4_01[1], 0013, b_4_0_0, b_4_0_1, 2);
#else
    init_table(_seek_h262_B_4_01, 0013, b_4_0_0, b_4_0_1, 2);
    init_table(&_seek_h262_B_4_01[1], 0005, b_4_1_0, b_4_1_1, 2);
#endif				/* WORDS_BIGENDIAN */
#if WORDS_BIGENDIAN
    init_table(_seek_h262_B_5_01, 0003, b_5_1_0, b_5_1_1, 2);
    init_table(&_seek_h262_B_5_01[1], 0005, b_5_0_0, b_5_0_1, 2);
#else
    init_table(_seek_h262_B_5_01, 0005, b_5_0_0, b_5_0_1, 2);
    init_table(&_seek_h262_B_5_01[1], 0003, b_5_1_0, b_5_1_1, 2);
#endif				/* WORDS_BIGENDIAN */
#if WORDS_BIGENDIAN
    init_table(_seek_h262_B_6_01, 0005, b_6_1_0, b_6_1_1, 2);
    init_table(&_seek_h262_B_6_01[1], 0020, b_6_0_0, b_6_0_1, 2);
#else
    init_table(_seek_h262_B_6_01, 0020, b_6_0_0, b_6_0_1, 2);
    init_table(&_seek_h262_B_6_01[1], 0005, b_6_1_0, b_6_1_1, 2);
#endif				/* WORDS_BIGENDIAN */
#if WORDS_BIGENDIAN
    init_table(_seek_h262_B_7_01, 0007, b_7_1_0, b_7_1_1, 2);
    init_table(&_seek_h262_B_7_01[1], 0024, b_7_0_0, b_7_0_1, 2);
#else
    init_table(_seek_h262_B_7_01, 0024, b_7_0_0, b_7_0_1, 2);
    init_table(&_seek_h262_B_7_01[1], 0007, b_7_1_0, b_7_1_1, 2);
#endif				/* WORDS_BIGENDIAN */
#if WORDS_BIGENDIAN
    init_table(_seek_h262_B_8_01, 0003, b_8_1_0, b_8_1_1, 2);
    init_table(&_seek_h262_B_8_01[1], 0003, b_8_0_0, b_8_0_1, 2);
#else
    init_table(_seek_h262_B_8_01, 0003, b_8_0_0, b_8_0_1, 2);
    init_table(&_seek_h262_B_8_01[1], 0003, b_8_1_0, b_8_1_1, 2);
#endif				/* WORDS_BIGENDIAN */
    inIt_table
	((unsigned short *) _seek_h262_B_9_01, 0100, b_9_0_0, b_9_s_1, 1);
#if 0
# if WORDS_BIGENDIAN
    init_table(_seek_h262_B_9_01, 0007, b_9_1_0, b_9_1_1, 2);
    init_table(&_seek_h262_B_9_01[1], 0100, b_9_0_0, b_9_0_1, 2);
# else
    init_table(_seek_h262_B_9_01, 0100, b_9_0_0, b_9_0_1, 2);
    init_table(&_seek_h262_B_9_01[1], 0007, b_9_1_0, b_9_1_1, 2);
# endif				/* WORDS_BIGENDIAN */
#endif				/* 0 */
    init_motion(_seek_h262_B_a_01, 128);
    init_motion(_seek_h262_B_a_01_1, 1);
    init_motion(_seek_h262_B_a_01_2, 2);
    init_motion(_seek_h262_B_a_01_3, 3);
#if 0
# if WORDS_BIGENDIAN
    init_table(_seek_h262_B_c_01, 0014, b_c_1_0, b_c_1_1, 2);
    init_table(&_seek_h262_B_c_01[1], 0014, b_c_0_0, b_c_0_1, 2);
# else
    init_table(_seek_h262_B_c_01, 0014, b_c_0_0, b_c_0_1, 2);
    init_table(&_seek_h262_B_c_01[1], 0014, b_c_1_0, b_c_1_1, 2);
# endif				/* WORDS_BIGENDIAN */
#endif				/* 0 */
#if 0
# if WORDS_BIGENDIAN
    init_table(_seek_h262_B_d_01, 0014, b_d_1_0, b_d_1_1, 2);
    init_table(&_seek_h262_B_d_01[1], 0014, b_d_0_0, b_d_0_1, 2);
# else
    init_table(_seek_h262_B_d_01, 0014, b_d_0_0, b_d_0_1, 2);
    init_table(&_seek_h262_B_d_01[1], 0014, b_d_1_0, b_d_1_1, 2);
# endif				/* WORDS_BIGENDIAN */
#endif				/* 0 */
#if WORDS_BIGENDIAN
    {
	unsigned b_x_x_0;
	unsigned char b_x_x_1 = 0;

	b_x_x_0 = 0x200;
	init_table(_seek_h262_B_e_012_0, 0001, &b_x_x_0, &b_x_x_1, 4);
	init_table(_seek_h262_B_f_012_0, 0001, &b_x_x_0, &b_x_x_1, 4);
	b_x_x_0 = 0x400;
	init_table(_seek_h262_B_e_012_1, 0001, &b_x_x_0, &b_x_x_1, 4);
	init_table(_seek_h262_B_f_012_1, 0001, &b_x_x_0, &b_x_x_1, 4);
    }
    init_table(&_seek_h262_B_e_012_0[3], 0121, b_e_x_0, b_e_0_1, 4);
    init_table(&_seek_h262_B_e_012_0[2], 0121, b_e_x_0, b_e_1_1, 4);
    init_table(&_seek_h262_B_e_012_0[1], 0005, b_e_2_0, b_e_2_1, 4);
    shift_table
	(&_seek_h262_B_e_012_1[3], 0041, &b_e_x_0[0121], &b_e_0_1[0121], 4, 6);
    shift_table
	(&_seek_h262_B_e_012_1[2], 0041, &b_e_x_0[0121], &b_e_1_1[0121], 4, 6);
    shift_table
	(&_seek_h262_B_e_012_1[1], 0012, &b_e_2_0[0005], &b_e_2_1[0005], 4, 6);
    init_table(&_seek_h262_B_f_012_0[3], 0107, b_f_x_0, b_f_0_1, 4);
    init_table(&_seek_h262_B_f_012_0[2], 0107, b_f_x_0, b_f_1_1, 4);
    init_table(&_seek_h262_B_f_012_0[1], 0005, b_f_2_0, b_f_2_1, 4);
    shift_table
	(&_seek_h262_B_f_012_1[3], 0053, &b_f_x_0[0107], &b_f_0_1[0107], 4, 6);
    shift_table
	(&_seek_h262_B_f_012_1[2], 0053, &b_f_x_0[0107], &b_f_1_1[0107], 4, 6);
    shift_table
	(&_seek_h262_B_f_012_1[1], 0020, &b_f_2_0[0005], &b_f_2_1[0005], 4, 6);
#else
    {
	unsigned b_x_x_0;
	unsigned char b_x_x_1 = 0;

	b_x_x_0 = 0x200;
	init_table(&_seek_h262_B_e_012_0[3], 0001, &b_x_x_0, &b_x_x_1, 4);
	init_table(&_seek_h262_B_f_012_0[3], 0001, &b_x_x_0, &b_x_x_1, 4);
	b_x_x_0 = 0x400;
	init_table(&_seek_h262_B_e_012_1[3], 0001, &b_x_x_0, &b_x_x_1, 4);
	init_table(&_seek_h262_B_f_012_1[3], 0001, &b_x_x_0, &b_x_x_1, 4);
    }
    init_table(_seek_h262_B_e_012_0, 0121, b_e_x_0, b_e_0_1, 4);
    init_table(&_seek_h262_B_e_012_0[1], 0121, b_e_x_0, b_e_1_1, 4);
    init_table(&_seek_h262_B_e_012_0[2], 0005, b_e_2_0, b_e_2_1, 4);
    shift_table
	(_seek_h262_B_e_012_1, 0041, &b_e_x_0[0121], &b_e_0_1[0121], 4, 6);
    shift_table
	(&_seek_h262_B_e_012_1[1], 0041, &b_e_x_0[0121], &b_e_1_1[0121], 4, 6);
    shift_table
	(&_seek_h262_B_e_012_1[2], 0012, &b_e_2_0[0005], &b_e_2_1[0005], 4, 6);
    init_table(_seek_h262_B_f_012_0, 0107, b_f_x_0, b_f_0_1, 4);
    init_table(&_seek_h262_B_f_012_0[1], 0107, b_f_x_0, b_f_1_1, 4);
    init_table(&_seek_h262_B_f_012_0[2], 0005, b_f_2_0, b_f_2_1, 4);
    shift_table
	(_seek_h262_B_f_012_1, 0053, &b_f_x_0[0107], &b_f_0_1[0107], 4, 6);
    shift_table
	(&_seek_h262_B_f_012_1[1], 0053, &b_f_x_0[0107], &b_f_1_1[0107], 4, 6);
    shift_table
	(&_seek_h262_B_f_012_1[2], 0020, &b_f_2_0[0005], &b_f_2_1[0005], 4, 6);
#endif				/* WORDS_BIGENDIAN */
}
