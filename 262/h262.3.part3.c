/*
 * h262.3.part3.c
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
#include <h262.3.h>

#if __ENABLE_BLOCK_META_DATA__
# define SCAN_0(c)			(scan_0[(c)] & 255)
# define SCAN_1(c)			(scan_1[(c)] & 255)
#else
# define SCAN_0(c)			(scan_0[(c)])
# define SCAN_1(c)			(scan_1[(c)])
#endif				/* __ENABLE_BLOCK_META_DATA__ */

static const unsigned scan_0[] = {
/* *INDENT-OFF* */
#if __ENABLE_BLOCK_META_DATA__
    0x00010000, 0x00020001, 0x01010008, 0x01010010,
    0x02020009, 0x00040002, 0x00080003, 0x0404000a,
    0x02020011, 0x01010018, 0x01010020, 0x02020019,
    0x04040012, 0x0808000b, 0x00100004, 0x00200005,
    0x1010000c, 0x08080013, 0x0404001a, 0x02020021,
    0x01010028, 0x01010030, 0x02020029, 0x04040022,
    0x0808001b, 0x10100014, 0x2020000d, 0x00400006,
    0x00800007, 0x4040000e, 0x20200015, 0x1010001c,
    0x08080023, 0x0404002a, 0x02020031, 0x01010038,
    0x02020039, 0x04040032, 0x0808002b, 0x10100024,
    0x2020001d, 0x40400016, 0x8080000f, 0x80800017,
    0x4040001e, 0x20200025, 0x1010002c, 0x08080033,
    0x0404003a, 0x0808003b, 0x10100034, 0x2020002d,
    0x40400026, 0x8080001f, 0x80800027, 0x4040002e,
    0x20200035, 0x1010003c, 0x2020003d, 0x40400036,
    0x8080002f, 0x80800037, 0x4040003e, 0x8080003f
#else
    0x00000000, 0x00000001, 0x00000008, 0x00000010,
    0x00000009, 0x00000002, 0x00000003, 0x0000000a,
    0x00000011, 0x00000018, 0x00000020, 0x00000019,
    0x00000012, 0x0000000b, 0x00000004, 0x00000005,
    0x0000000c, 0x00000013, 0x0000001a, 0x00000021,
    0x00000028, 0x00000030, 0x00000029, 0x00000022,
    0x0000001b, 0x00000014, 0x0000000d, 0x00000006,
    0x00000007, 0x0000000e, 0x00000015, 0x0000001c,
    0x00000023, 0x0000002a, 0x00000031, 0x00000038,
    0x00000039, 0x00000032, 0x0000002b, 0x00000024,
    0x0000001d, 0x00000016, 0x0000000f, 0x00000017,
    0x0000001e, 0x00000025, 0x0000002c, 0x00000033,
    0x0000003a, 0x0000003b, 0x00000034, 0x0000002d,
    0x00000026, 0x0000001f, 0x00000027, 0x0000002e,
    0x00000035, 0x0000003c, 0x0000003d, 0x00000036,
    0x0000002f, 0x00000037, 0x0000003e, 0x0000003f
#endif				/* __ENABLE_BLOCK_META_DATA__ */
/* *INDENT-ON* */
}, scan_1[] = {
/* *INDENT-OFF* */
#if __ENABLE_BLOCK_META_DATA__
    0x00010000, 0x01010008, 0x01010010, 0x01010018,
    0x00020001, 0x02020009, 0x00040002, 0x0404000a,
    0x02020011, 0x02020019, 0x01010020, 0x01010028,
    0x01010030, 0x01010038, 0x02020039, 0x02020031,
    0x02020029, 0x02020021, 0x0404001a, 0x04040012,
    0x00080003, 0x0808000b, 0x00100004, 0x1010000c,
    0x08080013, 0x0808001b, 0x04040022, 0x0404002a,
    0x04040032, 0x0404003a, 0x08080023, 0x0808002b,
    0x08080033, 0x0808003b, 0x10100014, 0x1010001c,
    0x00200005, 0x2020000d, 0x00400006, 0x4040000e,
    0x20200015, 0x2020001d, 0x10100024, 0x1010002c,
    0x10100034, 0x1010003c, 0x20200025, 0x2020002d,
    0x20200035, 0x2020003d, 0x40400016, 0x4040001e,
    0x00800007, 0x8080000f, 0x80800017, 0x8080001f,
    0x40400026, 0x4040002e, 0x40400036, 0x4040003e,
    0x80800027, 0x8080002f, 0x80800037, 0x8080003f
#else
    0x00000000, 0x00000008, 0x00000010, 0x00000018,
    0x00000001, 0x00000009, 0x00000002, 0x0000000a,
    0x00000011, 0x00000019, 0x00000020, 0x00000028,
    0x00000030, 0x00000038, 0x00000039, 0x00000031,
    0x00000029, 0x00000021, 0x0000001a, 0x00000012,
    0x00000003, 0x0000000b, 0x00000004, 0x0000000c,
    0x00000013, 0x0000001b, 0x00000022, 0x0000002a,
    0x00000032, 0x0000003a, 0x00000023, 0x0000002b,
    0x00000033, 0x0000003b, 0x00000014, 0x0000001c,
    0x00000005, 0x0000000d, 0x00000006, 0x0000000e,
    0x00000015, 0x0000001d, 0x00000024, 0x0000002c,
    0x00000034, 0x0000003c, 0x00000025, 0x0000002d,
    0x00000035, 0x0000003d, 0x00000016, 0x0000001e,
    0x00000007, 0x0000000f, 0x00000017, 0x0000001f,
    0x00000026, 0x0000002e, 0x00000036, 0x0000003e,
    0x00000027, 0x0000002f, 0x00000037, 0x0000003f
#endif				/* __ENABLE_BLOCK_META_DATA__ */
/* *INDENT-ON* */
};

static void set_inverse_scan(seek_h262_scan_index (*)[64], const unsigned **);

static void
set_inverse_scan(seek_h262_scan_index (*quantiser_matrix)[64],
		 const unsigned **inverse_scans)
{
    seek_h262_scan_index *matrix;
    unsigned i = 16;
    const unsigned *inverse_scan;

    inverse_scan = inverse_scans[0];
    matrix = quantiser_matrix[0];
    for (; i; i--) {
	*matrix++ = (*matrix & 65280) | (*inverse_scan++ & ~65280);
	*matrix++ = (*matrix & 65280) | (*inverse_scan++ & ~65280);
	*matrix++ = (*matrix & 65280) | (*inverse_scan++ & ~65280);
	*matrix++ = (*matrix & 65280) | (*inverse_scan++ & ~65280);
    }
    inverse_scan = inverse_scans[1];
    matrix = quantiser_matrix[1];
    for (i = 16; i; i--) {
	*matrix++ = (*matrix & 65280) | (*inverse_scan++ & ~65280);
	*matrix++ = (*matrix & 65280) | (*inverse_scan++ & ~65280);
	*matrix++ = (*matrix & 65280) | (*inverse_scan++ & ~65280);
	*matrix++ = (*matrix & 65280) | (*inverse_scan++ & ~65280);
    }
}


void
_seek_h262_copy_quantiser(seek_h262_scan_index *major,
			  seek_h262_scan_index *minor)
{
    unsigned i = 64;

    for (; i; i--) {
	*major++ = (*major & ~65280) | (*minor++ & 65280);
	*major++ = (*major & ~65280) | (*minor++ & 65280);
    }
}


void
_seek_h262_dump_quantiser(seek_h262_scan_index *inverse_scan,
			  unsigned char *quantiser_matrix)
{
    unsigned i = 8;

    for (; i; i--) {
	*quantiser_matrix++ = *inverse_scan++ >> 8;
	*quantiser_matrix++ = *inverse_scan++ >> 8;
	*quantiser_matrix++ = *inverse_scan++ >> 8;
	*quantiser_matrix++ = *inverse_scan++ >> 8;
	*quantiser_matrix++ = *inverse_scan++ >> 8;
	*quantiser_matrix++ = *inverse_scan++ >> 8;
	*quantiser_matrix++ = *inverse_scan++ >> 8;
	*quantiser_matrix++ = *inverse_scan++ >> 8;
    }
}


void
_seek_h262_reset_quantiser(seek_h262_scan_index *inverse_scan)
{
    unsigned i = 64;

    for (; i; i--) {
	*inverse_scan++ = (*inverse_scan & ~65280) | 0x1000;
	*inverse_scan++ = (*inverse_scan & ~65280) | 0x1000;
    }
}


void
_seek_h262_set_quantiser(const unsigned char *quantiser_matrix,
			 seek_h262_scan_index *inverse_scan)
{
    unsigned i = 64, matrix[64];

    for (; i; i--) {
	*inverse_scan++ = (*inverse_scan & ~65280) | *quantiser_matrix++ << 8;
    }
    quantiser_matrix -= 64;
    for (; i < 64; i++) {
	matrix[SCAN_0(i)] = quantiser_matrix[i] << 8;
    }
    i = 0;
    for (; i < 64; i++) {
	*inverse_scan++ = (*inverse_scan & ~65280) | matrix[SCAN_1(i)];
    }
}


void
_seek_h262_set_quantiser_matrices
    (struct seek_h262_video *video,
     seek_h262_scan_index *(*quantiser_matrices)[12])
{
    unsigned i = 0, scan;

    scan = video->alternate_scan;
    for (; i < 4; i++) {
	quantiser_matrices[0][i] = video->intra_quantiser_matrix[scan];
	quantiser_matrices[1][i] = video->non_intra_quantiser_matrix[scan];
    }
    switch (video->chroma_format) {
    case H1V1:
	for (; i < 12; i++) {
	    quantiser_matrices[0][i] =
		video->chroma_intra_quantiser_matrix[scan];
	    quantiser_matrices[1][i] =
		video->chroma_non_intra_quantiser_matrix[scan];
	}
	break;
    case H2V1:
	for (; i < 8; i++) {
	    quantiser_matrices[0][i] =
		video->chroma_intra_quantiser_matrix[scan];
	    quantiser_matrices[1][i] =
		video->chroma_non_intra_quantiser_matrix[scan];
	}
	break;
    case H2V2:
	for (; i < 6; i++) {
	    quantiser_matrices[0][i] = video->intra_quantiser_matrix[scan];
	    quantiser_matrices[1][i] = video->non_intra_quantiser_matrix[scan];
	}
    }
}


void
_seek_h262_set_quantisers(struct seek_h262_video *video)
{
    const unsigned *inverse_scans[2];

    inverse_scans[0] = video->inverse_scan_0;
    if (!inverse_scans[0]) {
	inverse_scans[0] = scan_0;
    }
    inverse_scans[1] = video->inverse_scan_1;
    if (!inverse_scans[1]) {
	inverse_scans[1] = scan_1;
    }

    set_inverse_scan(video->chroma_intra_quantiser_matrix, inverse_scans);
    set_inverse_scan(video->chroma_non_intra_quantiser_matrix, inverse_scans);
    set_inverse_scan(video->intra_quantiser_matrix, inverse_scans);
    set_inverse_scan(video->non_intra_quantiser_matrix, inverse_scans);
}
