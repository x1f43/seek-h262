/*
 * e1f4.4.11172.c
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

#include <e1f4.1.h>
#include <e1f4.3.h>
#include <e1f4.4.h>
#include <e1f4.a.h>

static void audio_data_1(struct Mylene1f4_audio *);
static void audio_data_5(struct Mylene1f4_audio *);
static void audio_data_9(struct Mylene1f4_audio *);
static void audio_data_d(struct Mylene1f4_audio *);

void (*_Mylene1f4_futile_____audio_data_III[]) (struct Mylene1f4_audio *) =
{
/* *INDENT-OFF* */
    audio_data_1, audio_data_5, audio_data_9, audio_data_d
/* *INDENT-ON* */
};

static void
audio_data_1(struct Mylene1f4_audio *audio)
{
    _Mylene1f4_abort_decoding
	((struct Mylene1f4_whatever *) audio, AUDIO_BAD_IMPLEMENTATION);
}


static void
audio_data_5(struct Mylene1f4_audio *audio)
{
    _Mylene1f4_abort_decoding
	((struct Mylene1f4_whatever *) audio, AUDIO_BAD_IMPLEMENTATION);
}


static void
audio_data_9(struct Mylene1f4_audio *audio)
{
    _Mylene1f4_abort_decoding
	((struct Mylene1f4_whatever *) audio, AUDIO_BAD_IMPLEMENTATION);
}


static void
audio_data_d(struct Mylene1f4_audio *audio)
{
    _Mylene1f4_abort_decoding
	((struct Mylene1f4_whatever *) audio, AUDIO_BAD_IMPLEMENTATION);
}
