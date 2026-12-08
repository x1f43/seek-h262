/*
 * e1f4.8.c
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

#include <e1f4.3.h>

#define NEW_DCT9

#define CA_0				((Mylene1f4_real) -.51449575542753)
#define CA_1				((Mylene1f4_real) -.47173196856497)
#define CA_2				((Mylene1f4_real) -.31337745420390)
#define CA_3				((Mylene1f4_real) -.18191319961098)
#define CA_4				((Mylene1f4_real) -.09457419252642)
#define CA_5				((Mylene1f4_real) -.04096558288530)
#define CA_6				((Mylene1f4_real) -.01419856857247)
#define CA_7				((Mylene1f4_real) -.00369997467376)

#if !defined NEW_DCT9
#else
# define COS18_0			((Mylene1f4_real)  .98480775301221)
# define COS18_1			((Mylene1f4_real) -.34202014332567)
# define COS18_2			((Mylene1f4_real) -.64278760968654)
#endif				/* !NEW_DCT9 */

#define COS6_1				((Mylene1f4_real)  .86602540378444)
#define COS6_2				((Mylene1f4_real)  .5)

#if !defined NEW_DCT9
# define COS9_0				((Mylene1f4_real) 1)
# define COS9_1				((Mylene1f4_real)  .98480775301221)
# define COS9_2				((Mylene1f4_real)  .93969262078591)
# define COS9_3				((Mylene1f4_real)  .86602540378444)
# define COS9_4				((Mylene1f4_real)  .76604444311898)
# define COS9_5				((Mylene1f4_real)  .64278760968654)
# define COS9_6				((Mylene1f4_real)  .5)
# define COS9_7				((Mylene1f4_real)  .34202014332567)
# define COS9_8				((Mylene1f4_real)  .17364817766693)
#else
# define COS9_0				((Mylene1f4_real)  .93969262078591)
# define COS9_1				((Mylene1f4_real) -.17364817766693)
# define COS9_2				((Mylene1f4_real) -.76604444311898)
#endif				/* !NEW_DCT9 */

#define CS_0				((Mylene1f4_real)  .85749292571254)
#define CS_1				((Mylene1f4_real)  .88174199731771)
#define CS_2				((Mylene1f4_real)  .94962864910273)
#define CS_3				((Mylene1f4_real)  .98331459249179)
#define CS_4				((Mylene1f4_real)  .99551781606759)
#define CS_5				((Mylene1f4_real)  .99916055817815)
#define CS_6				((Mylene1f4_real)  .99989919524445)
#define CS_7				((Mylene1f4_real)  .99999315507028)

#define INSANE_0			((Mylene1f4_real) \
					   5444729655758428.)
#define INSANE_1			((Mylene1f4_real) \
					   7700010522628563.)
#define INSANE_2			((Mylene1f4_real) \
					  -5444729655758427.)
#define INSANE_3			((Mylene1f4_real) \
					  -7700010522628561.)

#define TFCOS36_0			((Mylene1f4_real)  .50190991877167)
#define TFCOS36_1			((Mylene1f4_real)  .51763809020504)
#define TFCOS36_2			((Mylene1f4_real)  .55168895948125)
#define TFCOS36_3			((Mylene1f4_real)  .61038729438073)
#define TFCOS36_4			((Mylene1f4_real)  .70710678118655)
#define TFCOS36_5			((Mylene1f4_real)  .87172339781055)
#define TFCOS36_6			((Mylene1f4_real) 1.18310079157625)
#define TFCOS36_7			((Mylene1f4_real) 1.93185165257814)
#define TFCOS36_8			((Mylene1f4_real) 5.73685662283493)

typedef Mylene1f4_real broken_window[36];

extern const unsigned _Mylene1f4_table_3_B_8x_0[][25],
    _Mylene1f4_table_3_B_8x_1[][22], _Mylene1f4_table_3_B_8x_2[][14],
    _Mylene1f4_table_3_B_8x_3[][13];

const Mylene1f4_real _Mylene1f4_break_0[] = {
/* *INDENT-OFF* */
  -36.99318111495705,-33.74199169845321,-30.56735094036984,-27.47314182127996,
  -24.46378099626247,-21.54434690031883,-18.72075440746713,-16,
  -13.39051827940672,-10.90272355699284, -8.54987973338348, -6.34960420787280,
   -4.32674871092222, -2.51984209978975, -1,                 0,
    1,                 2.51984209978975,  4.32674871092222,  6.34960420787280,
    8.54987973338348, 10.90272355699284, 13.39051827940672, 16,
   18.72075440746713, 21.54434690031883, 24.46378099626247, 27.47314182127996,
   30.56735094036984, 33.74199169845321, 36.99318111495705
/* *INDENT-ON* */
};

static const Mylene1f4_real pow1_1_1[] = {
/* *INDENT-OFF* */
    1,			.84089641525371,  1,		      .70710678118655,
    1,			.59460355750136,  1,		      .5,
    1,			.42044820762686,  1,		      .35355339059327,
    1,			.29730177875068,  1,		      .25
/* *INDENT-ON* */
}, pow1_1_2[] = {
/* *INDENT-OFF* */
    1,			.70710678118655,  1,		      .5,
    1,			.35355339059327,  1,		      .25,
    1,			.17677669529664,  1,		      .125,
    1,			.08838834764832,  1,		      .0625
/* *INDENT-ON* */
}, pow1_2_1[] = {
/* *INDENT-OFF* */
    1.41421356237310,  1.18920711500272,  1.41421356237310,  1,
    1.41421356237310,	.84089641525371,  1.41421356237310,   .70710678118655,
    1.41421356237310,	.59460355750136,  1.41421356237310,   .5,
    1.41421356237310,	.42044820762686,  1.41421356237310,   .35355339059327
/* *INDENT-ON* */
}, pow1_2_2[] = {
/* *INDENT-OFF* */
    1.41421356237310,  1,		  1.41421356237310,   .70710678118655,
    1.41421356237310,	.5,		  1.41421356237310,   .35355339059327,
    1.41421356237310,	.25,		  1.41421356237310,   .17677669529664,
    1.41421356237310,	.125,		  1.41421356237310,   .08838834764832
/* *INDENT-ON* */
}, pow2_1_1[] = {
/* *INDENT-OFF* */
    1,		       1,		   .84089641525371,  1,
     .70710678118655,  1,		   .59460355750136,  1,
     .5,	       1,		   .42044820762686,  1,
     .35355339059327,  1,		   .29730177875068,  1
/* *INDENT-ON* */
}, pow2_1_2[] = {
/* *INDENT-OFF* */
    1,		       1,		   .70710678118655,  1,
     .5,	       1,		   .35355339059327,  1,
     .25,	       1,		   .17677669529664,  1,
     .125,	       1,		   .08838834764832,  1
/* *INDENT-ON* */
}, pow2_2_1[] = {
/* *INDENT-OFF* */
    1.41421356237310,  1.41421356237310,  1.18920711500272,  1.41421356237310,
    1,		       1.41421356237310,   .84089641525371,  1.41421356237310,
     .70710678118655,  1.41421356237310,   .59460355750136,  1.41421356237310,
     .5,	       1.41421356237310,   .42044820762686,  1.41421356237310
/* *INDENT-ON* */
}, pow2_2_2[] = {
/* *INDENT-OFF* */
    1.41421356237310,  1.41421356237310,  1,                 1.41421356237310,
     .70710678118655,  1.41421356237310,   .5,               1.41421356237310,
     .35355339059327,  1.41421356237310,   .25,              1.41421356237310,
     .17677669529664,  1.41421356237310,   .125,             1.41421356237310
/* *INDENT-ON* */
}, tan1_1_X[] = {
/* *INDENT-OFF* */
    0,			.21132486540519,   .36602540378444,   .5,
     .63397459621556,	.78867513459481,  1,		     1.36602540378444,
    2.36602540378444,  INSANE_0,	 -1.36602540378444,  -.36602540378444,
    0,			.21132486540519,   .36602540378444,   .5
/* *INDENT-ON* */
}, tan1_2_X[] = {
/* *INDENT-OFF* */
    0,			.29885849072268,   .51763809020504,   .70710678118655,
     .89657547216805,  1.11535507165041,  1.41421356237310,  1.93185165257814,
    3.34606521495123,  INSANE_1,	 -1.93185165257814,  -.51763809020504,
    0,			.29885849072268,   .51763809020504,   .70710678118655
/* *INDENT-ON* */
}, tan2_1_X[] = {
/* *INDENT-OFF* */
    1,			.78867513459481,   .63397459621556,   .5,
     .36602540378444,	.21132486540519,  0,		     -.36602540378444,
   -1.36602540378444,  INSANE_2,	  2.36602540378444,  1.36602540378444,
    1,			.78867513459481,   .63397459621556,   .5
/* *INDENT-ON* */
}, tan2_2_X[] = {
/* *INDENT-OFF* */
    1.41421356237310,  1.11535507165041,   .89657547216805,   .70710678118655,
     .51763809020504,	.29885849072268,  0,		     -.51763809020504,
   -1.93185165257813, INSANE_3,		  3.34606521495123,  1.93185165257814,
    1.41421356237310,  1.11535507165041,   .89657547216805,   .70710678118655
/* *INDENT-ON* */
}, *const tea3_3_X[3][2][2] = {
/* *INDENT-ON* */
    {		{	tan1_1_X,	tan2_1_X	},
		{	tan1_2_X,	tan2_2_X	}	},
    {		{	pow1_1_1,	pow2_1_1	},
		{	pow1_2_1,	pow2_2_1	}	},
    {		{	pow1_1_2,	pow2_1_2	},
		{	pow1_2_2,	pow2_2_2	}	}
/* *INDENT-ON* */
}, tfcos12[] = {
/* *INDENT-OFF* */
     .51763809020504,	.70710678118655,  1.93185165257814
/* *INDENT-ON* */
}, window_0[] = {
/* *INDENT-OFF* */
     .03228243014303,	.10720635868192,   .20141426736197,   .32561635366646,
     .5,		.76777470537024,  1.24122289485436,  2.33195123007350,
    7.74415057640799, -8.45125735759456, -3.03905801126005, -1.94832967604091,
   -1.47488148655679, -1.20710678118655, -1.03272313485301,  -.90852104854852,
    -.81431313986847,  -.73938921132958,  -.67752538407345,  -.62484444888696,
    -.57879174134790,  -.53760163634698,  -.5,		     -.46502834645139,
    -.43193429024712,  -.40009957749537,  -.36898986499508,  -.33811691619147,
    -.30700720369118,  -.27517249093943,  -.24207843473516,  -.20710678118655,
    -.16950514483956,  -.12831503983864,  -.08226233229959,  -.02958139711310,
     .03228243014303,	.10720635868192,   .20141426736197,   .32561635366646,
     .5,		.76777470537024,  1.24122289485436,  2.33195123007350,
    7.74415057640799, -8.45125735759456, -3.03905801126005, -1.94832967604091,
   -1.47488148655679, -1.20710678118655, -1.03272313485301,  -.90852104854852,
    -.81431313986847,  -.73938921132958,  -.67817085245463,  -.63023620700513,
    -.59284452371708,  -.56369097343317,  -.54119610014620,  -.52426456257041,
    -.50775833053879,  -.46592582628907,  -.39705457812390,  -.30467069349507,
    -.19299279630882,  -.06684765238624,  0,		     0,
    0,		       0,		  0,		     0,
     .10720635868192,	.5,		  2.33195123007350, -3.03905801126005,
   -1.20710678118655,  -.81431313986847,  -.62484444888696,  -.5,
    -.40009957749537,  -.30700720369118,  -.20710678118655,  -.08226233229959,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		   .30153027406845,  1.46592582628907,
    6.97810613328901, -9.09404496728110, -3.53905801126005, -2.29034981936658,
   -1.66275476171152, -1.30656296487638, -1.08284028510010,  -.93057949835179,
    -.82133981585229,  -.74009361646113,  -.67752538407345,  -.62484444888696,
    -.57879174134790,  -.53760163634698,  -.5,		     -.46502834645139,
    -.43193429024712,  -.40009957749537,  -.36898986499508,  -.33811691619147,
    -.30700720369118,  -.27517249093943,  -.24207843473516,  -.20710678118655,
    -.16950514483956,  -.12831503983864,  -.08226233229959,  -.02958139711310
/* *INDENT-ON* */
}, window_1[] = {
/* *INDENT-OFF* */
     .03228243014303,  -.10720635868192,   .20141426736197,  -.32561635366646,
     .5,	       -.76777470537024,  1.24122289485436, -2.33195123007350,
    7.74415057640799,  8.45125735759456, -3.03905801126005,  1.94832967604091,
   -1.47488148655679,  1.20710678118655, -1.03272313485301,   .90852104854852,
    -.81431313986847,	.73938921132958,  -.67752538407345,   .62484444888696,
    -.57879174134790,	.53760163634698,  -.5,		      .46502834645139,
    -.43193429024712,	.40009957749537,  -.36898986499508,   .33811691619147,
    -.30700720369118,	.27517249093943,  -.24207843473516,   .20710678118655,
    -.16950514483956,	.12831503983864,  -.08226233229959,   .02958139711310,
     .03228243014303,  -.10720635868192,   .20141426736197,  -.32561635366646,
     .5,	       -.76777470537024,  1.24122289485436, -2.33195123007350,
    7.74415057640799,  8.45125735759456, -3.03905801126005,  1.94832967604091,
   -1.47488148655679,  1.20710678118655, -1.03272313485301,   .90852104854852,
    -.81431313986847,	.73938921132958,  -.67817085245463,   .63023620700513,
    -.59284452371708,	.56369097343317,  -.54119610014620,   .52426456257041,
    -.50775833053879,	.46592582628907,  -.39705457812390,   .30467069349507,
    -.19299279630882,	.06684765238624,  0,		     0,
    0,		       0,		  0,		     0,
     .10720635868192,  -.5,		  2.33195123007350,  3.03905801126005,
   -1.20710678118655,	.81431313986847,  -.62484444888696,   .5,
    -.40009957749537,	.30700720369118,  -.20710678118655,   .08226233229959,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		  0,		     0,
    0,		       0,		   .30153027406845, -1.46592582628907,
    6.97810613328901,  9.09404496728110, -3.53905801126005,  2.29034981936658,
   -1.66275476171152,  1.30656296487638, -1.08284028510010,   .93057949835179,
    -.82133981585229,	.74009361646113,  -.67752538407345,   .62484444888696,
    -.57879174134790,	.53760163634698,  -.5,		      .46502834645139,
    -.43193429024712,	.40009957749537,  -.36898986499508,   .33811691619147,
    -.30700720369118,	.27517249093943,  -.24207843473516,   .20710678118655,
    -.16950514483956,	.12831503983864,  -.08226233229959,   .02958139711310
/* *INDENT-ON* */
};

static void
dct12(Mylene1f4_real * in, Mylene1f4_real * rawout1, Mylene1f4_real * rawout2,
      register Mylene1f4_real * wi, register Mylene1f4_real * ts)
{
#define DCT12_PART1 \
    {									      \
	in5 = in[0xf];							      \
	in5 += (in4 = in[0xc]);						      \
	in4 += (in3 = in[0x9]);						      \
	in3 += (in2 = in[0x6]);						      \
	in2 += (in1 = in[0x3]);						      \
	in1 += (in0 = in[0x0]);						      \
									      \
	in5 += in3;							      \
	in3 += in1;							      \
									      \
	in2 *= COS6_1;							      \
	in3 *= COS6_1;							      \
    }
#define DCT12_PART2 \
    {									      \
	in0 += in4 * COS6_2;						      \
									      \
	in4 = in0 + in2;						      \
	in0 -= in2;							      \
									      \
	in1 += in5 * COS6_2;						      \
									      \
	in5 = (in1 + in3) * tfcos12[0];					      \
	in1 = (in1 - in3) * tfcos12[2];					      \
									      \
	in3 = in4 + in5;						      \
	in4 -= in5;							      \
									      \
	in2 = in0 + in1;						      \
	in0 -= in1;							      \
    }

    {
	Mylene1f4_real in0, in1, in2, in3, in4, in5;
	register Mylene1f4_real *out1;

	out1 = rawout1;

	ts[0000] = out1[0];
	ts[0040] = out1[1];
	ts[0100] = out1[2];
	ts[0140] = out1[3];
	ts[0200] = out1[4];
	ts[0240] = out1[5];

	DCT12_PART1;

	{
	    Mylene1f4_real ff0, ff1;

	    ff1 = (in0 - in4);

	    {
		Mylene1f4_real ff2;

		ff2 = (in1 - in5) * tfcos12[1];

		ff0 = ff1 + ff2;
		ff1 -= ff2;
	    }
	    {
		ts[512] = out1[020] + ff0 * wi[012];
		ts[416] = out1[015] + ff0 * wi[007];
		ts[224] = out1[007] + ff1 * wi[001];
		ts[320] = out1[012] + ff1 * wi[004];
	    }
	}

	DCT12_PART2;

	{
	    {
		ts[544] = out1[021] + in2 * wi[013];
		ts[384] = out1[014] + in2 * wi[006];
		ts[448] = out1[016] + in3 * wi[010];
		ts[480] = out1[017] + in3 * wi[011];

		ts[192] = out1[006] + in0 * wi[000];
		ts[352] = out1[013] + in0 * wi[005];
		ts[256] = out1[010] + in4 * wi[002];
		ts[288] = out1[011] + in4 * wi[003];
	    }
	}
    }

    in++;

    {
	Mylene1f4_real in0, in1, in2, in3, in4, in5;
	register Mylene1f4_real *out2;

	out2 = rawout2;

	DCT12_PART1;

	{
	    Mylene1f4_real ff0, ff1;

	    ff1 = (in0 - in4);

	    {
		Mylene1f4_real ff2;

		ff2 = (in1 - in5) * tfcos12[1];

		ff0 = ff1 + ff2;
		ff1 -= ff2;
	    }
	    {
		out2[4] = ff0 * wi[012];
		out2[1] = ff0 * wi[007];
		ts[416] += ff1 * wi[01];
		ts[512] += ff1 * wi[04];
	    }
	}

	DCT12_PART2;

	{
	    {
		out2[5] = in2 * wi[013];
		out2[0] = in2 * wi[006];
		out2[2] = in3 * wi[010];
		out2[3] = in3 * wi[011];

		ts[384] += in0 * wi[00];
		ts[544] += in0 * wi[05];
		ts[448] += in4 * wi[02];
		ts[480] += in4 * wi[03];
	    }
	}
    }

    in++;

    {
	Mylene1f4_real in0, in1, in2, in3, in4, in5;
	register Mylene1f4_real *out2;

	out2 = rawout2;

	out2[12] = out2[13] = out2[14] = out2[15] = out2[16] = out2[17] = 0;

	DCT12_PART1;

	{
	    Mylene1f4_real ff0, ff1;

	    ff1 = (in0 - in4);

	    {
		Mylene1f4_real ff2;

		ff2 = (in1 - in5) * tfcos12[1];

		ff0 = ff1 + ff2;
		ff1 -= ff2;
	    }
	    {
		out2[012] = ff0 * wi[012];
		out2[007] = ff0 * wi[007];
		out2[001] += ff1 * wi[01];
		out2[004] += ff1 * wi[04];
	    }
	}

	DCT12_PART2;

	{
	    {
		out2[013] = in2 * wi[013];
		out2[006] = in2 * wi[006];
		out2[010] = in3 * wi[010];
		out2[011] = in3 * wi[011];

		out2[00] += in0 * wi[000];
		out2[05] += in0 * wi[005];
		out2[02] += in4 * wi[002];
		out2[03] += in4 * wi[003];
	    }
	}
    }

#undef DCT12_PART2
#undef DCT12_PART1
}


static void
dct36(Mylene1f4_real * inbuf, Mylene1f4_real * o1, Mylene1f4_real * o2,
      const Mylene1f4_real * wintab, Mylene1f4_real * tsbuf)
{
#if defined NEW_DCT9
    Mylene1f4_real x24[18];
#endif				/* NEW_DCT9 */

    {
	register Mylene1f4_real *in;

	in = inbuf;

	in[021] += in[020];
	in[020] += in[017];
	in[017] += in[016];
	in[016] += in[015];
	in[015] += in[014];
	in[014] += in[013];
	in[013] += in[012];
	in[012] += in[011];
	in[011] += in[010];
	in[010] += in[007];
	in[007] += in[006];
	in[006] += in[005];
	in[005] += in[004];
	in[004] += in[003];
	in[003] += in[002];
	in[002] += in[001];
	in[001] += in[000];

	in[021] += in[017];
	in[017] += in[015];
	in[015] += in[013];
	in[013] += in[011];
	in[011] += in[007];
	in[007] += in[005];
	in[005] += in[003];
	in[003] += in[001];

#if defined NEW_DCT9
# if 1
	{
	    Mylene1f4_real t3;

	    {
		Mylene1f4_real t0, t1, t2;

		t0 = COS6_2 * (in[010] + in[020] - in[004]);
		t1 = COS6_2 * in[014];

		t3 = in[000];
		t2 = t3 - t1 - t1;
		x24[0x01] = x24[0x07] = t2 - t0;
		x24[0x04] = t2 + t0 + t0;
		t3 += t1;

		t2 = COS6_1 * (in[012] + in[016] - in[002]);
		x24[0x01] -= t2;
		x24[0x07] += t2;
	    }
	    {
		Mylene1f4_real t0, t1, t2;

		t0 = COS9_0 * (in[004] + in[010]);
		t1 = COS9_1 * (in[010] - in[020]);
		t2 = COS9_2 * (in[004] + in[020]);

		x24[0x02] = x24[0x06] = t3 - t0 - t2;
		x24[0x00] = x24[0x08] = t3 + t0 + t1;
		x24[0x03] = x24[0x05] = t3 - t1 + t2;
	    }
	}
	{
	    Mylene1f4_real t1, t2, t3;

	    t1 = COS18_0 * (in[002] + in[012]);
	    t2 = COS18_1 * (in[012] - in[016]);
	    t3 = COS6_1 * in[006];

	    {
		Mylene1f4_real t0;

		t0 = t1 + t2 + t3;

		x24[0x00] += t0;
		x24[0x08] -= t0;
	    }

	    t2 -= t3;
	    t1 -= t3;

	    t3 = COS18_2 * (in[002] + in[016]);

	    t1 += t3;
	    x24[0x03] += t1;
	    x24[0x05] -= t1;

	    t2 -= t3;
	    x24[0x02] += t2;
	    x24[0x06] -= t2;
	}
# else
	{
	    Mylene1f4_real t0, t1, t2, t3, t4, t5, t6, t7;

	    t1 = COS6_2 * in[014];
	    t2 = COS6_2 * (in[010] + in[020] - in[004]);

	    t3 = in[000] + t1;
	    t4 = in[000] - t1 - t1;
	    t5 = t4 - t2;
	    x24[0x04] = t4 + t2 + t2;

	    t0 = COS9_0 * (in[004] + in[010]);
	    t1 = COS9_1 * (in[010] - in[020]);

	    t2 = COS9_2 * (in[004] + in[020]);

	    t6 = t3 - t0 - t2;
	    t0 += t3 + t1;
	    t3 += t2 - t1;

	    t2 = COS18_0 * (in[002] + in[012]);
	    t4 = COS18_1 * (in[012] - in[016]);
	    t7 = COS6_1 * in[006];

	    t1 = t2 + t4 + t7;
	    x24[0x00] = t0 + t1;
	    x24[0x08] = t0 - t1;
	    t1 = COS18_2 * (in[002] + in[016]);
	    t2 += t1 - t7;

	    x24[0x03] = t3 + t2;
	    t0 = COS6_1 * (in[012] + in[016] - in[002]);
	    x24[0x05] = t3 - t2;

	    t4 -= t1 + t7;

	    x24[0x01] = t5 - t0;
	    x24[0x07] = t5 + t0;
	    x24[0x02] = t6 + t4;
	    x24[0x06] = t6 - t4;
	}
# endif

	{
	    Mylene1f4_real t0, t1, t2, t3, t4, t5, t6, t7;

	    t1 = COS6_2 * in[015];
	    t2 = COS6_2 * (in[011] + in[021] - in[005]);

	    t3 = in[001] + t1;
	    t4 = in[001] - t1 - t1;
	    t5 = t4 - t2;

	    t0 = COS9_0 * (in[005] + in[011]);
	    t1 = COS9_1 * (in[011] - in[021]);

	    x24[0x0d] = (t4 + t2 + t2) * TFCOS36_4;
	    t2 = COS9_2 * (in[005] + in[021]);

	    t6 = t3 - t0 - t2;
	    t0 += t3 + t1;
	    t3 += t2 - t1;

	    t2 = COS18_0 * (in[003] + in[013]);
	    t4 = COS18_1 * (in[013] - in[017]);
	    t7 = COS6_1 * in[007];

	    t1 = t2 + t4 + t7;
	    x24[0x11] = (t0 + t1) * TFCOS36_0;
	    x24[0x09] = (t0 - t1) * TFCOS36_8;
	    t1 = COS18_2 * (in[003] + in[017]);
	    t2 += t1 - t7;

	    x24[0x0e] = (t3 + t2) * TFCOS36_3;
	    t0 = COS6_1 * (in[013] + in[017] - in[003]);
	    x24[0x0c] = (t3 - t2) * TFCOS36_5;

	    t4 -= t1 + t7;

	    x24[0x10] = (t5 - t0) * TFCOS36_1;
	    x24[0x0a] = (t5 + t0) * TFCOS36_7;
	    x24[0x0f] = (t6 + t4) * TFCOS36_2;
	    x24[0x0b] = (t6 - t4) * TFCOS36_6;
	}

# define MACRO(v) \
    {									      \
	Mylene1f4_real tvx;						      \
									      \
	tvx = x24[(v)] + x24[17 - (v)];					      \
	out2[9 + (v)] = tvx * w[27 + (v)];				      \
	out2[8 - (v)] = tvx * w[26 - (v)];				      \
	tvx = x24[(v)] - x24[17 - (v)];					      \
	ts[32 *(8 - (v))] = out1[8 - (v)] + tvx * w[8 - (v)];		      \
	ts[32 *(9 + (v))] = out1[9 + (v)] + tvx * w[9 + (v)];		      \
    }
	{
	    register Mylene1f4_real *out2, *out1, *ts;
	    register const Mylene1f4_real *w;

	    out2 = o2;
	    w = wintab;
	    out1 = o1;
	    ts = tsbuf;

	    MACRO(0);
	    MACRO(1);
	    MACRO(2);
	    MACRO(3);
	    MACRO(4);
	    MACRO(5);
	    MACRO(6);
	    MACRO(7);
	    MACRO(8);
	}
# undef MACRO
#else
# define MACRO0(v) \
    {									      \
	Mylene1f4_real tvx;						      \
									      \
	out2[9 + (v)] = (tvx = sum0 + sum1) * w[27 + (v)];		      \
	out2[8 - (v)] = tvx * w[26 - (v)];				      \
	sum0 -= sum1;							      \
	ts[32 * (8 - (v))] = out1[8 - (v)] + sum0 * w[8 - (v)];		      \
	ts[32 * (9 + (v))] = out1[9 + (v)] + sum0 * w[9 + (v)];		      \
    }
# define MACRO1(v) \
    {									      \
	Mylene1f4_real sum0, sum1;					      \
									      \
	sum0 = s1a + s2a;						      \
	sum1 = (s1b + s2b) * TFCOS36_##v;				      \
	MACRO0(v);							      \
    }
# define MACRO2(v) \
    {									      \
	Mylene1f4_real sum0, sum1;					      \
									      \
	sum0 = s2a - s1a;						      \
	sum1 = (s2b - s1b) * TFCOS36_##v;				      \
	MACRO0(v);							      \
    }
	{
# define C_1				COS9_1
# define C_2				COS9_2
# define C_3				COS9_3
# define C_4				COS9_4
# define C_5				COS9_5
# define C_6				COS9_6
# define C_7				COS9_7
# define C_8				COS9_8

	    Mylene1f4_real ta33, ta66, tb33, tb66;
	    register Mylene1f4_real *out2, *out1, *ts;
	    register const Mylene1f4_real *w;

	    out2 = o2;
	    w = wintab;
	    out1 = o1;
	    ts = tsbuf;

	    ta33 = in[0x06] * C_3;
	    ta66 = in[0x0c] * C_6 + in[0x00];
	    tb33 = in[0x07] * C_3;
	    tb66 = in[0x0d] * C_6 + in[0x01];

	    {
		Mylene1f4_real s1a, s2a, s1b, s2b;

		s1a = in[0x02] * C_1 + ta33 + in[0x0a] * C_5 + in[0x0e] * C_7;
		s1b = in[0x03] * C_1 + tb33 + in[0x0b] * C_5 + in[0x0f] * C_7;
		s2a = in[0x04] * C_2 + in[0x08] * C_4 + ta66 + in[0x10] * C_8;
		s2b = in[0x05] * C_2 + in[0x09] * C_4 + tb66 + in[0x11] * C_8;

		MACRO1(0);
		MACRO2(8);
	    }
	    {
		Mylene1f4_real s1a, s2a, s1b, s2b;

		s1a = (in[0x02] - in[0x0a] - in[0x0e]) * C_3;
		s1b = (in[0x03] - in[0x0b] - in[0x0f]) * C_3;
		s2a = (in[0x04] - in[0x08] - in[0x10]) * C_6 - in[0x0c]
		    + in[0x00];
		s2b = (in[0x05] - in[0x09] - in[0x11]) * C_6 - in[0x0d]
		    + in[0x01];

		MACRO1(1);
		MACRO2(7);
	    }
	    {
		Mylene1f4_real s1a, s2a, s1b, s2b;

		s1a = in[0x02] * C_5 - ta33 - in[0x0a] * C_7 + in[0x0e] * C_1;
		s1b = in[0x03] * C_5 - tb33 - in[0x0b] * C_7 + in[0x0f] * C_1;
		s2a = in[0x10] * C_4 - in[0x04] * C_8 - in[0x08] * C_2 + ta66;
		s2b = in[0x11] * C_4 - in[0x05] * C_8 - in[0x09] * C_2 + tb66;

		MACRO1(2);
		MACRO2(6);
	    }
	    {
		Mylene1f4_real s1a, s2a, s1b, s2b;

		s1a = in[0x02] * C_7 - ta33 + in[0x0a] * C_1 - in[0x0e] * C_5;
		s1b = in[0x03] * C_7 - tb33 + in[0x0b] * C_1 - in[0x0f] * C_5;
		s2a = in[0x08] * C_8 - in[0x04] * C_4 + ta66 - in[0x10] * C_2;
		s2b = in[0x09] * C_8 - in[0x05] * C_4 + tb66 - in[0x11] * C_2;

		MACRO1(3);
		MACRO2(5);
	    }
	    {
		Mylene1f4_real sum0, sum1;

		sum0 = (in[0x00] - in[0x04] + in[0x08] - in[0x0c] + in[0x10]);
		sum1 = (in[0x01] - in[0x05] + in[0x09] - in[0x0d] + in[0x11])
		    * TFCOS36_4;

		MACRO0(4);
	    }

# undef C_8
# undef C_7
# undef C_6
# undef C_5
# undef C_4
# undef C_3
# undef C_2
# undef C_1
	}
# undef MACRO0
# undef MACRO1
# undef MACRO2
#endif				/* NEW_DCT9 */
    }
}


void
_Mylene1f4_do_time(struct Mylene1f4_audio *audio, Mylene1f4_real * yii,
		   Mylene1f4_real * yiou, unsigned channel,
		   struct Mylene1f4_granule *granule)
{
    Mylene1f4_real *hybrid_out, *wrapped_0, *wrapped_1;
    unsigned block_type, sb;

#if __ENABLE_EQUALIZER_0__
    if (1) {
	void (*equalize_0) (void *, Mylene1f4_real *);

	equalize_0 = audio->x_equalize_0;
	if (equalize_0) {
	    equalize_0(audio->x_equalizer_0, yii);
	}
    }
#endif				/* __ENABLE_EQUALIZER_0__ */

    if (granule->block_type == 2) {
	if (!granule->switch_point) {
	    sb = 0;
	} else {
	    sb = 1;
	}
    } else {
	sb = granule->maxb - 1;
    }

    {
	Mylene1f4_real *xr1;

	xr1 = yii + 18;

	for (; sb; sb--) {
	    Mylene1f4_real *xr2;

	    xr2 = xr1;

	    {
		Mylene1f4_real bu, bd;

		bu = *--xr2;
		bd = *xr1;
		*xr2 = bu * CS_0 - bd * CA_0;
		*xr1++ = bd * CS_0 + bu * CA_0;
		bu = *--xr2;
		bd = *xr1;
		*xr2 = bu * CS_1 - bd * CA_1;
		*xr1++ = bd * CS_1 + bu * CA_1;
		bu = *--xr2;
		bd = *xr1;
		*xr2 = bu * CS_2 - bd * CA_2;
		*xr1++ = bd * CS_2 + bu * CA_2;
		bu = *--xr2;
		bd = *xr1;
		*xr2 = bu * CS_3 - bd * CA_3;
		*xr1++ = bd * CS_3 + bu * CA_3;
		bu = *--xr2;
		bd = *xr1;
		*xr2 = bu * CS_4 - bd * CA_4;
		*xr1++ = bd * CS_4 + bu * CA_4;
		bu = *--xr2;
		bd = *xr1;
		*xr2 = bu * CS_5 - bd * CA_5;
		*xr1++ = bd * CS_5 + bu * CA_5;
		bu = *--xr2;
		bd = *xr1;
		*xr2 = bu * CS_6 - bd * CA_6;
		*xr1++ = bd * CS_6 + bu * CA_6;
		bu = *--xr2;
		bd = *xr1;
		*xr2 = bu * CS_7 - bd * CA_7;
		*xr1++ = bd * CS_7 + bu * CA_7;
	    }

	    xr1 += 10;
	}
    }

    {
	unsigned selector, *wrapped_X;

	wrapped_X = audio->wrapped_0;
	selector = wrapped_X[channel];
	wrapped_0 = ((Mylene1f4_real (*)[2][576]) audio->transform_buffer)
	    [selector][channel];
	selector ^= 1;
	wrapped_1 = ((Mylene1f4_real (*)[2][576]) audio->transform_buffer)
	    [selector][channel];
	wrapped_X[channel] = selector;
    }

    hybrid_out = yiou;

    if (granule->switch_point) {
	dct36(yii, wrapped_0, wrapped_1, window_0, hybrid_out);
	dct36(yii + 18, wrapped_0 + 18, wrapped_1 + 18, window_1,
	      hybrid_out + 1);
	wrapped_0 += 36;
	wrapped_1 += 36;
	sb = 2;
	hybrid_out += 2;
	yii += 36;
    }

    block_type = granule->block_type;
    if (block_type == 2) {
	for (; sb < granule->maxb;
	     hybrid_out += 2, sb += 2, wrapped_0 += 36, wrapped_1 += 36,
	     yii += 36) {
	    dct12(yii, wrapped_0, wrapped_1, (Mylene1f4_real *) window_0 + 72,
		  hybrid_out);
	    dct12(yii + 18, wrapped_0 + 18, wrapped_1 + 18,
		  (Mylene1f4_real *) window_1 + 72, hybrid_out + 1);
	}
    } else {
	Mylene1f4_real *f1st_window, *f2nd_window;

	f1st_window = ((broken_window *) (void *) window_0)[block_type];
	f2nd_window = ((broken_window *) (void *) window_1)[block_type];
	for (; sb < granule->maxb;
	     hybrid_out += 2, sb += 2, wrapped_0 += 36, wrapped_1 += 36,
	     yii += 36) {
	    dct36(yii, wrapped_0, wrapped_1, f1st_window, hybrid_out);
	    dct36(yii + 18, wrapped_0 + 18, wrapped_1 + 18, f2nd_window,
		  hybrid_out + 1);
	}
    }

    for (; sb < 32; sb++, hybrid_out++) {
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	*wrapped_1++ = 0;
	hybrid_out[00000] = *wrapped_0++;
	hybrid_out[00040] = *wrapped_0++;
	hybrid_out[00100] = *wrapped_0++;
	hybrid_out[00140] = *wrapped_0++;
	hybrid_out[00200] = *wrapped_0++;
	hybrid_out[00240] = *wrapped_0++;
	hybrid_out[00300] = *wrapped_0++;
	hybrid_out[00340] = *wrapped_0++;
	hybrid_out[00400] = *wrapped_0++;
	hybrid_out[00440] = *wrapped_0++;
	hybrid_out[00500] = *wrapped_0++;
	hybrid_out[00540] = *wrapped_0++;
	hybrid_out[00600] = *wrapped_0++;
	hybrid_out[00640] = *wrapped_0++;
	hybrid_out[00700] = *wrapped_0++;
	hybrid_out[00740] = *wrapped_0++;
	hybrid_out[01000] = *wrapped_0++;
	hybrid_out[01040] = *wrapped_0++;
    }
}


void
_Mylene1f4_intensity_stereo(Mylene1f4_real * xr_buf, unsigned *scalefac,
			    struct Mylene1f4_granule *granule, unsigned sfreq,
			    unsigned ms_stereo, unsigned lsf)
{
    const Mylene1f4_real *tab1, *tab2;

    {
	const Mylene1f4_real *const *tea3;

	ms_stereo = ms_stereo ? 1 : 0;

	tea3 = tea3_3_X[lsf + (granule->scalefac_compress & lsf)][ms_stereo];
	tab1 = tea3[0];
	tab2 = tea3[1];
    }

    if (granule->block_type == 2) {
	unsigned do_l = 0, lwin;

	if (granule->switch_point) {
	    do_l = 1;
	}

	for (lwin = 0; lwin < 3; lwin++) {
	    Mylene1f4_real(*xr)[576];
	    unsigned is_possb, sfb;

	    sfb = granule->maxband[lwin];
	    xr = (Mylene1f4_real(*)[576]) xr_buf;
	    if (3 < sfb) {
		do_l = 0;
	    }

	    for (; sfb < 12; sfb++) {
		is_possb = scalefac[sfb * 3 + lwin - granule->switch_point];
		if (is_possb != 7) {
		    Mylene1f4_real t1, t2;
		    unsigned idx, sb;

		    sb = _Mylene1f4_table_3_B_8x_3[sfreq][sfb];
		    idx = _Mylene1f4_table_3_B_8x_2[sfreq][sfb] + lwin;
		    t1 = tab1[is_possb];
		    t2 = tab2[is_possb];
		    for (; sb; sb--, idx += 3) {
			Mylene1f4_real v;

			v = xr[0][idx];
			xr[0][idx] = v * t1;
			xr[1][idx] = v * t2;
		    }
		}
	    }
	}

	if (do_l) {
	    Mylene1f4_real *xr;
	    unsigned is_possb, sfb;

	    sfb = granule->maxbandl;
	    xr = xr_buf + _Mylene1f4_table_3_B_8x_0[sfreq][sfb];

	    for (; sfb < 8; sfb++) {
		unsigned sb;

		sb = _Mylene1f4_table_3_B_8x_1[sfreq][sfb];
		is_possb = scalefac[sfb];
		if (is_possb != 7) {
		    Mylene1f4_real t1, t2;

		    t1 = tab1[is_possb];
		    t2 = tab2[is_possb];
		    for (; sb; sb--) {
			Mylene1f4_real v;

			v = *xr;
			*xr++ = v * t1;
			xr[575] = v * t2;
			v = *xr;
			*xr++ = v * t1;
			xr[575] = v * t2;
		    }
		} else {
		    xr += sb << 1;
		}
	    }
	}
    } else {
	Mylene1f4_real *xr;
	unsigned is_possb, sfb;

	sfb = granule->maxbandl;
	xr = xr_buf + _Mylene1f4_table_3_B_8x_0[sfreq][sfb];
	for (; sfb < 21; sfb++) {
	    unsigned sb;

	    sb = _Mylene1f4_table_3_B_8x_1[sfreq][sfb];
	    is_possb = scalefac[sfb];
	    if (is_possb != 7) {
		Mylene1f4_real t1, t2;

		t1 = tab1[is_possb];
		t2 = tab2[is_possb];
		for (; sb; sb--) {
		    Mylene1f4_real v;

		    v = *xr;
		    *xr++ = v * t1;
		    xr[575] = v * t2;
		    v = *xr;
		    *xr++ = v * t1;
		    xr[575] = v * t2;
		}
	    } else {
		xr += sb << 1;
	    }
	}
    }
}


void
_Mylene1f4_ms_stereo(Mylene1f4_real * breed_in,
		     struct Mylene1f4_granule *granule)
{
    Mylene1f4_real x, y, *yii;
    unsigned i;

    yii = breed_in;
    i = granule[0].maxb < granule[1].maxb ? granule[1].maxb : granule[0].maxb;
    for (i *= 3; i; i--) {
	x = *yii;
	y = yii[576];
	yii[576] = x - y;
	*yii++ = x + y;
	x = *yii;
	y = yii[576];
	yii[576] = x - y;
	*yii++ = x + y;
	x = *yii;
	y = yii[576];
	yii[576] = x - y;
	*yii++ = x + y;
	x = *yii;
	y = yii[576];
	yii[576] = x - y;
	*yii++ = x + y;
	x = *yii;
	y = yii[576];
	yii[576] = x - y;
	*yii++ = x + y;
	x = *yii;
	y = yii[576];
	yii[576] = x - y;
	*yii++ = x + y;
    }
}
