/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 * Copyright (c) 2026 clang-retro contributors
 *
 * linea.h: the Line-A graphics calls ($A000 to $A00F).
 *
 * Call linea0() first. It returns the Line-A variables. Most calls take
 * their arguments from these variables (and from the INTIN and PTSIN
 * arrays that they point to), so set them before the call. Line-A
 * changes d0-d2 and a0-a2; the bit block and text calls can change all
 * registers, and these functions tell the compiler so.
 *
 * Line-A works on all TOS versions, but Atari told developers to use the
 * VDI on the TT and the Falcon. Line-A knows only the ST video modes.
 */
#ifndef _LINEA_H
#define _LINEA_H

#ifdef __cplusplus
extern "C" {
#endif

/* The Line-A variables, at the address that linea0() returns. */
typedef struct {
    short v_planes;     /* bit planes of the screen */
    short v_lin_wr;     /* bytes in a screen line */
    short *contrl;      /* the VDI arrays, for the calls that use them */
    short *intin;
    short *ptsin;
    short *intout;
    short *ptsout;
    short fg_bp_1;      /* the colour: one flag for each plane */
    short fg_bp_2;
    short fg_bp_3;
    short fg_bp_4;
    short lstlin;       /* 0: draw the last pixel of a line */
    unsigned short ln_mask; /* the line pattern */
    short wrt_mode;     /* 0 replace, 1 transparent, 2 XOR, 3 reverse transparent */
    short x1, y1, x2, y2;
    short *patptr;      /* the fill pattern */
    short patmsk;       /* lines in the fill pattern, less 1 */
    short multifill;    /* 1: the pattern has one block for each plane */
    short clip;         /* 1: clip to the rectangle below */
    short xmn_clip, ymn_clip, xmx_clip, ymx_clip;
    short xacc_dda;     /* text: set to 0x8000 before a text call */
    short dda_inc;      /* text: the scale step */
    short t_sclsts;     /* text: 0 reduce, 1 enlarge */
    short mono_status;  /* text: 1 if the font is monospaced */
    short sourcex, sourcey; /* text: the character in the font form */
    short destx, desty; /* text: the screen position */
    short delx, dely;   /* text: the character size */
    void *fbase;        /* text: the font form */
    short fwidth;       /* text: bytes in a font form line */
    short style;        /* text: the effects */
    short litemask;     /* text: the light pattern */
    short skewmask;     /* text: the italic pattern */
    short weight;       /* text: the bold width */
    short r_off, l_off; /* text: the italic offsets */
    short scale;        /* text: 1 to scale */
    short chup;         /* text: the rotation, in tenths of a degree */
    short text_fg;      /* text: the colour */
    void *scrtchp;      /* text: the effects buffer */
    short scrpt2;       /* text: the offset of the scale buffer in it */
    short text_bg;      /* text: the background colour */
    short copy_tran;    /* copy raster: 0 opaque, 1 transparent */
    short (*fill_abort)(void); /* seed fill: returns 1 to stop */
} LINEA;

/* A memory form, for linea7(). */
typedef struct {
    short b_wd, b_ht;   /* the block size in pixels */
    short plane_ct;     /* planes to copy */
    short fg_col, bg_col;
    char op_tab[4];     /* the logic operations, by fg and bg bits */
    short s_xmin, s_ymin;
    void *s_form;       /* the source */
    short s_nxwd;       /* bytes to the next word of the same plane */
    short s_nxln;       /* bytes to the next line */
    short s_nxpl;       /* bytes to the next plane */
    short d_xmin, d_ymin;
    void *d_form;       /* the destination */
    short d_nxwd, d_nxln, d_nxpl;
    short *p_addr;      /* the pattern, or 0 */
    short p_nxln, p_nxpl, p_mask;
    char filler[24];    /* work space for Line-A */
} BITBLT;

/* A sprite, for linead(). */
typedef struct {
    short xhot, yhot;   /* the hot spot */
    short form;         /* 1 VDI format, -1 XOR format */
    short bgcol, fgcol;
    short image[32];    /* 16 pairs of mask and data words */
} SDB;

/* The header of a system font. */
typedef struct _fonthdr {
    short font_id;
    short size;
    char facename[32];
    short ade_lo, ade_hi;
    short top, ascent, half, descent, bottom;
    short max_char_width, max_cell_width;
    short left_offset, right_offset;
    short thicken, ul_size;
    short lighten, skew;
    short flags;
    short *hor_table;
    short *off_table;
    void *dat_table;
    short form_width, form_height;
    struct _fonthdr *next_font;
} FONT_HDR;

/* The three results of linea0(). */
typedef struct {
    LINEA *li_a0;       /* the Line-A variables */
    FONT_HDR **li_a1;   /* the three system fonts */
    void **li_a2;       /* the addresses of the 16 Line-A routines */
} LA_INIT;

/* Make the code of one Line-A call with no register arguments. */
#define __LINEA_CALL(op)                                                     \
    __asm__ __volatile__(".short " #op                                       \
                         :                                                   \
                         :                                                   \
                         : "d0", "d1", "d2", "a0", "a1", "a2", "cc", "memory")

/* Initialize Line-A. Returns the address of the Line-A variables. */
static __inline__ LINEA *linea0(void)
{
    register LINEA *__a0 __asm__("a0");
    __asm__ __volatile__(".short 0xa000"
                         : "=r"(__a0)
                         :
                         : "d0", "d1", "d2", "a1", "a2", "cc", "memory");
    return __a0;
}

/* Initialize Line-A. Writes the variables, the font table and the routine
 * table to init. */
static __inline__ void la_init(LA_INIT *init)
{
    register LINEA *__a0 __asm__("a0");
    register FONT_HDR **__a1 __asm__("a1");
    register void **__a2 __asm__("a2");
    __asm__ __volatile__(".short 0xa000"
                         : "=r"(__a0), "=r"(__a1), "=r"(__a2)
                         :
                         : "d0", "d1", "d2", "cc", "memory");
    init->li_a0 = __a0;
    init->li_a1 = __a1;
    init->li_a2 = __a2;
}

/* Put a pixel. Set intin[0] to the colour and ptsin[0], ptsin[1] to x, y. */
static __inline__ void linea1(void) { __LINEA_CALL(0xa001); }

/* Get a pixel. Set ptsin[0], ptsin[1] to x, y. Returns the colour. */
static __inline__ short linea2(void)
{
    register short __d0 __asm__("d0");
    __asm__ __volatile__(".short 0xa002"
                         : "=r"(__d0)
                         :
                         : "d1", "d2", "a0", "a1", "a2", "cc", "memory");
    return __d0;
}

/* Draw a line from x1, y1 to x2, y2, with the colour, ln_mask, wrt_mode
 * and lstlin. */
static __inline__ void linea3(void) { __LINEA_CALL(0xa003); }

/* Draw a horizontal line from x1 to x2 at y1, with the fill pattern. */
static __inline__ void linea4(void) { __LINEA_CALL(0xa004); }

/* Fill the rectangle x1, y1, x2, y2 with the fill pattern. */
static __inline__ void linea5(void) { __LINEA_CALL(0xa005); }

/* Fill one line (y1) of the polygon in ptsin; contrl[1] has the number
 * of points. Call it for each line of the polygon. */
static __inline__ void linea6(void) { __LINEA_CALL(0xa006); }

/* Copy a bit block, as blt tells. */
static __inline__ void linea7(BITBLT *blt)
{
    register BITBLT *__a0 __asm__("a0") = blt;
    __asm__ __volatile__("move.l %%a6,-(%%sp)\n\t"
                         "move.l %0,%%a6\n\t"
                         ".short 0xa007\n\t"
                         "move.l (%%sp)+,%%a6"
                         : "+r"(__a0)
                         :
                         : "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "a1", "a2",
                           "a3", "a4", "a5", "cc", "memory");
}

/* Draw one character, as the text variables tell. */
static __inline__ void linea8(void)
{
    __asm__ __volatile__(".short 0xa008"
                         :
                         :
                         : "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "a0", "a1",
                           "a2", "a3", "a4", "a5", "cc", "memory");
}

/* Show the mouse pointer. Set intin[0] to 0 to show it at once. */
static __inline__ void linea9(void) { __LINEA_CALL(0xa009); }

/* Hide the mouse pointer. */
static __inline__ void lineaa(void) { __LINEA_CALL(0xa00a); }

/* Change the mouse pointer. Set intin to point to a 37-word MFORM. */
static __inline__ void lineab(void) { __LINEA_CALL(0xa00b); }

/* Remove a sprite and restore the screen from save. */
static __inline__ void lineac(void *save)
{
    register void *__a2 __asm__("a2") = save;
    __asm__ __volatile__(".short 0xa00c"
                         : "+r"(__a2)
                         :
                         : "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "a0", "a1",
                           "a3", "a4", "a5", "cc", "memory");
}

/* Draw a sprite at x, y. save gets the screen below it: 10 + 64 bytes
 * for each plane. */
static __inline__ void linead(short x, short y, SDB *sprite, void *save)
{
    register short __d0 __asm__("d0") = x;
    register short __d1 __asm__("d1") = y;
    register SDB *__a0 __asm__("a0") = sprite;
    register void *__a2 __asm__("a2") = save;
    __asm__ __volatile__(".short 0xa00d"
                         : "+r"(__d0), "+r"(__d1), "+r"(__a0), "+r"(__a2)
                         :
                         : "d2", "d3", "d4", "d5", "d6", "d7", "a1", "a3", "a4", "a5",
                           "cc", "memory");
}

/* Copy a raster: as vro_cpyfm() (copy_tran 0) or vrt_cpyfm() (1). Set
 * contrl, intin and ptsin as for those VDI calls. */
static __inline__ void lineae(void)
{
    __asm__ __volatile__(".short 0xa00e"
                         :
                         :
                         : "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "a0", "a1",
                           "a2", "a3", "a4", "a5", "cc", "memory");
}

/* Fill the area around ptsin[0], ptsin[1]. intin[0] is the border colour,
 * or -1 to fill the colour at that point. */
static __inline__ void lineaf(void)
{
    __asm__ __volatile__(".short 0xa00f"
                         :
                         :
                         : "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "a0", "a1",
                           "a2", "a3", "a4", "a5", "cc", "memory");
}

#undef __LINEA_CALL

#ifdef __cplusplus
}
#endif
#endif /* _LINEA_H */
