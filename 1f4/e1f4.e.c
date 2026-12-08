/*
 * e1f4.e.c
 * Copyright (C) 2003, 2004  Ciprian Niculescu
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

#include <e1f4.0.h>
#include <e1f4.1.h>
#include <e1f4.3.h>
#include <e1f4.4.h>

Mylene1f4_real _Mylene1f4_table_3_B_1___[27][64];
unsigned *_Mylene1f4_table_3_B_4___[9];

Mylene1f4_real _Mylene1f4_decwin[544];

static void fill_table(unsigned, unsigned char *, unsigned *);
static void init_decwin(int);

static const Mylene1f4_real table_3_B_1___[] = {
/* *INDENT-OFF* */
    2,                 1.58740105196820,  1.25992104989487,  1,
     .79370052598410,   .62996052494744,   .5,                .39685026299205,
     .31498026247372,   .25,               .19842513149602,   .15749013123686,
     .125,              .09921256574801,   .07874506561843,   .0625,
     .04960628287401,   .03937253280921,   .03125,            .0248031414370,
     .01968626640461,   .015625,           .01240157071850,   .0098431332023,
     .0078125,          .00620078535925,   .00492156660115,   .00390625,
     .00310039267963,   .00246078330058,   .001953125,        .00155019633981,
     .00123039165029,   .0009765625,       .00077509816991,   .00061519582514,
     .00048828125,      .00038754908495,   .00030759791257,   .000244140625,
     .00019377454248,   .00015379895629,   .0001220703125,    .00009688727124,
     .00007689947814,   .00006103515625,   .00004844363562,   .00003844973907,
     .00003051757813,   .00002422181781,   .00001922486954,   .00001525878906,
     .00001211090890,   .00000961243477,   .00000762939453,   .00000605545445,
     .00000480621738,   .00000381469727,   .00000302772723,   .00000240310869,
     .00000190734863,   .00000151386361,   .00000120155435,  0
/* *INDENT-ON* */
}, table_3_B_4__0[] = {
/* *INDENT-OFF* */
    0,                 -.66666666666667,   .66666666666667,  1.14285714285714,
    1.06666666666666,  1.03225806451613,  1.01587301587302,  1.00787401574803,
    1.00392156862745,  1.00195694716243,  1.00097751710655,  1.00048851978505,
    1.00024420024420,  1.00012208521548,  1.00006103888177,  1.00003051850948,
    1.00001525902190,  -.8,               -.4,                .4,
     .8,               -.88888888888889,  -.44444444444444,  -.22222222222222,
     .22222222222222,   .44444444444444,   .88888888888889
/* *INDENT-ON* */
};
static const int intwinbase[] = {
/* *INDENT-OFF* */
    0,                -1,                -1,                -1,
   -1,                -1,                -1,                -2,
   -2,                -2,                -2,                -3,
   -3,                -4,                -4,                -5,
   -5,                -6,                -7,                -7,
   -8,                -9,               -10,               -11,
  -13,               -14,               -16,               -17,
  -19,               -21,               -24,               -26,
  -29,               -31,               -35,               -38,
  -41,               -45,               -49,               -53,
  -58,               -63,               -68,               -73,
  -79,               -85,               -91,               -97,
 -104,              -111,              -117,              -125,
 -132,              -139,              -147,              -154,
 -161,              -169,              -176,              -183,
 -190,              -196,              -202,              -208,
 -213,              -218,              -222,              -225,
 -227,              -228,              -228,              -227,
 -224,              -221,              -215,              -208,
 -200,              -189,              -177,              -163,
 -146,              -127,              -106,               -83,
  -57,               -29,                 2,                36,
   72,               111,               153,               197,
  244,               294,               347,               401,
  459,               519,               581,               645,
  711,               779,               848,               919,
  991,              1064,              1137,              1210,
 1283,              1356,              1428,              1498,
 1567,              1634,              1698,              1759,
 1817,              1870,              1919,              1962,
 2001,              2032,              2057,              2075,
 2085,              2087,              2080,              2063,
 2037,              2000,              1952,              1893,
 1822,              1739,              1644,              1535,
 1414,              1280,              1131,               970,
  794,               605,               402,               185,
  -45,              -288,              -545,              -814,
-1095,             -1388,             -1692,             -2006,
-2330,             -2663,             -3004,             -3351,
-3705,             -4063,             -4425,             -4788,
-5153,             -5517,             -5879,             -6237,
-6589,             -6935,             -7271,             -7597,
-7910,             -8209,             -8491,             -8755,
-8998,             -9219,             -9416,             -9585,
-9727,             -9838,             -9916,             -9959,
-9966,             -9935,             -9863,             -9750,
-9592,             -9389,             -9139,             -8840,
-8492,             -8092,             -7640,             -7134,
-6574,             -5959,             -5288,             -4561,
-3776,             -2935,             -2037,             -1082,
  -70,               998,              2122,              3300,
 4533,              5818,              7154,              8540,
 9975,             11455,             12980,             14548,
16155,             17799,             19478,             21189,
22929,             24694,             26482,             28289,
30112,             31947,             33791,             35640,
37489,             39336,             41176,             43006,
44821,             46617,             48390,             50137,
51853,             53534,             55178,             56778,
58333,             59838,             61289,             62684,
64019,             65290,             66494,             67629,
68692,             69679,             70590,             71420,
72169,             72835,             73415,             73908,
74313,             74630,             74856,             74992,
75038
/* *INDENT-ON* */
};
static unsigned table_3_B_4__2[96], table_3_B_4__3[384], table_3_B_4__4[3072];
static const unsigned table_3_B_4__1[] = {
/* *INDENT-OFF* */
    1,                 1,                 1,                 4,
    8,                16,                32,                64,
  128,               256,               512,              1024,
 2048,              4096,              8192,             16384,
32768,                 1,                 1,                 1,
    1,                 1,                 1,                 1,
    1,                 1,                 1
/* *INDENT-ON* */
};

static void
fill_table(unsigned length, unsigned char *base, unsigned *table)
{
    unsigned i = 0, j, k;

    for (; i < length; i++) {
	for (j = 0; j < length; j++) {
	    for (k = 0; k < length; k++) {
		*table++ = base[k] << 6;
		*table++ = base[j] << 6;
		*table++ = base[i] << 6;
	    }
	}
    }
}


static void
init_decwin(int scale)
{
    Mylene1f4_real *table;
    unsigned i = 0, j = 0;

    table = _Mylene1f4_decwin;

    for (; i < 256; i++, j++, table += 32) {
	if (table < _Mylene1f4_decwin + 512 + 16) {
	    table[0] = table[16] =
		(Mylene1f4_real) intwinbase[j] / 65536 * scale;
	}
	if ((i & 31) == 31) {
	    table -= 1023;
	}
	if ((i & 63) == 63) {
	    scale = -scale;
	}
    }

    for (; i < 512; i++, j--, table += 32) {
	if (table < _Mylene1f4_decwin + 512 + 16) {
	    table[0] = table[16] =
		(Mylene1f4_real) intwinbase[j] / 65535 * scale;
	}
	if ((i & 31) == 31) {
	    table -= 1023;
	}
	if ((i & 63) == 63) {
	    scale = -scale;
	}
    }
}


void
Mylene1f4_init_tables(void)
{
    int i = 0, j;

    for (; i < 27; i++) {
	for (j = 0; j < 63; j++) {
	    _Mylene1f4_table_3_B_1___[i][j] =
		table_3_B_4__0[i] * table_3_B_1___[j] / table_3_B_4__1[i];
	}
    }

    _Mylene1f4_table_3_B_4___[2] = table_3_B_4__2;
    _Mylene1f4_table_3_B_4___[4] = table_3_B_4__3;
    _Mylene1f4_table_3_B_4___[8] = table_3_B_4__4;
    fill_table(3, (unsigned char *) "\1\0\2", table_3_B_4__2);
    fill_table(5, (unsigned char *) "\21\22\0\23\24", table_3_B_4__3);
    fill_table(9, (unsigned char *) "\25\1\26\27\0\30\31\2\32", table_3_B_4__4);

    init_decwin(-32767);

    _Mylene1f4_init_AnnexB();
}
