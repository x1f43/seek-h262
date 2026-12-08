#ifndef __SEEK_IDCT_1_H__
#define __SEEK_IDCT_1_H__

#include <h262.h>

extern void mpeg3video_idct_conversion_0(struct seek_h262_block_type *,
					 unsigned, unsigned, unsigned);
extern void mpeg3video_idct_conversion_1(struct seek_h262_block_type *,
					 unsigned, unsigned, unsigned);
extern void mpeg3video_idct_conversion_3(void *);

#endif				/* __SEEK_IDCT_1_H__ */
