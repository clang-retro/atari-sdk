#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
"""Measure how much of the Atari TOS API the SDK has.

The reference is the C API of Atari TOS 4.04 (the last TOS from Atari),
with the AES 4.1 of MultiTOS and the GEM VDI of the Atari developer kit.
The tables below list each function of that API by its usual C name, as
the public descriptions of TOS give it (for example the Atari Compendium).
They do not include MiNT, MagiC, NVDI or SpeedoGDOS extensions.

A function counts as present when the SDK headers declare it and, for the
areas with a library, the library defines it. The completeness is the
number of present functions divided by the number of reference functions,
over all areas.

    python3 tools/completeness.py           # print the table
    python3 tools/completeness.py --markdown
    python3 tools/completeness.py --check   # README.md must agree
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# GEMDOS (trap #1) of TOS 1.0 to 4.04.
GEMDOS = """
Pterm0 Cconin Cconout Cauxin Cauxout Cprnout Crawio Crawcin Cnecin Cconws
Cconrs Cconis Dsetdrv Cconos Cprnos Cauxis Cauxos Maddalt Srealloc Dgetdrv
Fsetdta Super Tgetdate Tsetdate Tgettime Tsettime Fgetdta Sversion Ptermres
Dfree Dcreate Ddelete Dsetpath Fcreate Fopen Fclose Fread Fwrite Fdelete
Fseek Fattrib Mxalloc Fdup Fforce Dgetpath Malloc Mfree Mshrink Pexec Pterm
Fsfirst Fsnext Frename Fdatime
"""

# BIOS (trap #13).
BIOS = """
Getmpb Bconstat Bconin Bconout Rwabs Setexc Tickcal Getbpb Bcostat Mediach
Drvmap Kbshift
"""

# XBIOS (trap #14): ST, STe, TT and Falcon calls, with the Falcon DSP and
# sound calls.
XBIOS = """
Initmous Ssbrk Physbase Logbase Getrez Setscreen Setpalette Setcolor Floprd
Flopwr Flopfmt Midiws Mfpint Iorec Rsconf Keytbl Random Protobt Flopver
Scrdmp Cursconf Settime Gettime Bioskeys Ikbdws Jdisint Jenabint Giaccess
Offgibit Ongibit Xbtimer Dosound Setprt Kbdvbase Kbrate Prtblk Vsync Supexec
Puntaes Floprate DMAread DMAwrite Bconmap NVMaccess Blitmode
EsetShift EgetShift EsetBank EsetColor EsetPalette EgetPalette EsetGray
EsetSmear
VsetMode VgetMonitor VsetSync VgetSize VsetRGB VgetRGB VsetMask
Dsp_DoBlock Dsp_BlkHandShake Dsp_BlkUnpacked Dsp_InStream Dsp_OutStream
Dsp_IOStream Dsp_RemoveInterrupts Dsp_GetWordSize Dsp_Lock Dsp_Unlock
Dsp_Available Dsp_Reserve Dsp_LoadProg Dsp_ExecProg Dsp_ExecBoot
Dsp_LodToBinary Dsp_TriggerHC Dsp_RequestUniqueAbility Dsp_GetProgAbility
Dsp_FlushSubroutines Dsp_LoadSubroutine Dsp_InqSubrAbility Dsp_RunSubroutine
Dsp_Hf0 Dsp_Hf1 Dsp_Hf2 Dsp_Hf3 Dsp_BlkWords Dsp_BlkBytes Dsp_HStat
Dsp_SetVectors Dsp_MultBlocks
Locksnd Unlocksnd Soundcmd Setbuffer Setmode Settracks Setmontracks
Setinterrupt Buffoper Dsptristate Gpio Devconnect Sndstatus Buffptr
"""

# Line-A ($Axxx opcodes), with the names of the Atari developer kit.
LINEA = """
linea0 linea1 linea2 linea3 linea4 linea5 linea6 linea7 linea8 linea9
lineaa lineab lineac linead lineae lineaf
"""

# AES 4.1 (MultiTOS).
AES = """
appl_init appl_read appl_write appl_find appl_tplay appl_trecord appl_search
appl_exit appl_getinfo
evnt_keybd evnt_button evnt_mouse evnt_mesag evnt_timer evnt_multi
evnt_dclick
menu_bar menu_icheck menu_ienable menu_tnormal menu_text menu_register
menu_popup menu_attach menu_istart menu_settings
objc_add objc_delete objc_draw objc_find objc_offset objc_order objc_edit
objc_change objc_sysvar
form_do form_dial form_alert form_error form_center form_keybd form_button
graf_rubberbox graf_dragbox graf_movebox graf_growbox graf_shrinkbox
graf_watchbox graf_slidebox graf_handle graf_mouse graf_mkstate
scrp_read scrp_write
fsel_input fsel_exinput
wind_create wind_open wind_close wind_delete wind_get wind_set wind_find
wind_update wind_calc wind_new
rsrc_load rsrc_free rsrc_gaddr rsrc_saddr rsrc_obfix rsrc_rcfix
shel_read shel_write shel_get shel_put shel_find shel_envrn
"""

# GEM VDI, with GDOS, metafile and printer escapes.
VDI = """
v_opnwk v_clswk v_opnvwk v_clsvwk v_clrwk v_updwk vst_load_fonts
vst_unload_fonts vs_clip
v_pline v_pmarker v_gtext v_fillarea v_cellarray v_contourfill vr_recfl
v_bar v_arc v_pieslice v_circle v_ellipse v_ellarc v_ellpie v_rbox v_rfbox
v_justified
vswr_mode vs_color vsl_type vsl_udsty vsl_width vsl_color vsl_ends vsm_type
vsm_height vsm_color vst_height vst_point vst_rotation vst_font vst_color
vst_effects vst_alignment vsf_interior vsf_style vsf_color vsf_perimeter
vsf_udpat
vro_cpyfm vrt_cpyfm vr_trnfm v_get_pixel
vsin_mode vrq_locator vsm_locator vrq_valuator vsm_valuator vrq_choice
vsm_choice vrq_string vsm_string vsc_form vex_timv v_show_c v_hide_c
vq_mouse vex_butv vex_motv vex_curv vq_key_s
vq_extnd vq_color vql_attributes vqm_attributes vqf_attributes
vqt_attributes vqt_extent vqt_width vqin_mode vqt_name vq_cellarray
vqt_fontinfo
vq_chcells v_exit_cur v_enter_cur v_curup v_curdown v_curright v_curleft
v_curhome v_eeos v_eeol v_curaddress v_curtext v_rvon v_rvoff
vq_curaddress vq_tabstatus v_hardcopy v_dspcur v_rmcur v_form_adv
v_output_window v_clear_disp_list v_bit_image vq_scan v_alpha_text
vs_palette v_meta_extents v_write_meta vm_filename v_fontinit
"""

# name, reference, headers, library sources (None: the header is enough,
# as the calls are macros).
AREAS = [
    ('GEMDOS', GEMDOS, ['include/osbind.h'], None),
    ('BIOS', BIOS, ['include/osbind.h'], None),
    ('XBIOS', XBIOS, ['include/osbind.h'], None),
    ('Line-A', LINEA, ['include/linea.h'], None),
    ('AES', AES, ['include/aes.h'], ['gem/aes.c']),
    ('VDI', VDI, ['include/vdi.h'], ['gem/vdi.c']),
]


def read(paths):
    """Return the text of the files, with the C comments removed."""
    text = ''
    for p in paths:
        for f in glob.glob(os.path.join(HERE, p)):
            with open(f) as fh:
                text += fh.read() + '\n'
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    return re.sub(r'//[^\n]*', ' ', text)


def declared(name, text):
    """Return True if the text has a macro, a prototype or an inline
    function for name."""
    macro = re.search(r'^\s*#\s*define\s+%s\(' % re.escape(name), text, re.M)
    proto = re.search(r'^[^#\n]*\b%s\s*\([^;{]*\)\s*[;{]' % re.escape(name),
                      text, re.M)
    return bool(macro or proto)


def defined(name, text):
    """Return True if the text has a function definition for name."""
    return bool(re.search(r'\b%s\s*\([^;{]*\)\s*\{' % re.escape(name),
                          text, re.S))


def measure():
    """Return a list of (area, present, total, missing names)."""
    rows = []
    for area, ref, headers, sources in AREAS:
        names = ref.split()
        assert len(names) == len(set(names)), area
        htext = read(headers)
        stext = read(sources) if sources else None
        missing = [n for n in names
                   if not declared(n, htext)
                   or (stext is not None and not defined(n, stext))]
        rows.append((area, len(names) - len(missing), len(names), missing))
    return rows


def total(rows):
    """Return the whole percentage, rounded down."""
    have = sum(r[1] for r in rows)
    want = sum(r[2] for r in rows)
    return have, want, have * 100 // want


def main():
    """Print the table, or check README.md against it."""
    rows = measure()
    have, want, pct = total(rows)
    if '--check' in sys.argv:
        with open(os.path.join(HERE, 'README.md')) as fh:
            readme = fh.read()
        m = re.search(r'Completeness: (\d+)%', readme)
        if not m or int(m.group(1)) != pct:
            sys.exit('README.md must say "Completeness: %d%%"' % pct)
        print('Completeness: %d%% (%d of %d)' % (pct, have, want))
        return
    if '--markdown' in sys.argv:
        print('| Area | Present | Reference | Percent |')
        print('|------|--------:|----------:|--------:|')
        for area, h, w, _ in rows:
            print('| %s | %d | %d | %d%% |' % (area, h, w, h * 100 // w))
        print('| **All** | **%d** | **%d** | **%d%%** |' % (have, want, pct))
        for area, _, _, missing in rows:
            if missing:
                print('\n%s: %s' % (area, ', '.join(
                    '`%s`' % n for n in missing)))
        return
    for area, h, w, missing in rows:
        print('%-7s %3d / %3d  %3d%%' % (area, h, w, h * 100 // w))
    print('%-7s %3d / %3d  %3d%%' % ('All', have, want, pct))


if __name__ == '__main__':
    main()
