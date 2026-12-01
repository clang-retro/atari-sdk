# Completeness

The SDK has 69% of the Atari TOS C API. This page tells how we measure
this number and gives the result for each area.

## Reference

The reference is the C API of Atari TOS 4.04, the last TOS from Atari.
It has these areas:

- GEMDOS (`trap #1`), BIOS (`trap #13`) and XBIOS (`trap #14`). The XBIOS
  includes the TT and Falcon video calls and the Falcon DSP and sound
  calls.
- Line-A (the `$Axxx` opcodes).
- The GEM AES 4.1 of MultiTOS.
- The GEM VDI, with the GDOS, metafile and printer escapes.

Each function of the reference has one entry, with its usual C name. The
public descriptions of TOS (for example the Atari Compendium) give these
names. The reference does not include MiNT, MagiC, NVDI or SpeedoGDOS
extensions. It does not include the C library, because picolibc supplies
the ISO C functions.

## Method

1. `tools/completeness.py` has the list of reference functions for each
   area.
2. For each function, the script finds a macro or a prototype in the
   SDK header for that area. For the AES and the VDI, the script also
   finds the function definition in `gem/aes.c` or `gem/vdi.c`.
3. A function is present only if all of these items are found.
4. The completeness is the number of present functions divided by the
   number of reference functions, over all areas. The script rounds the
   result down to a whole percent. Each function has the same weight.

Use these commands to get the result:

    python3 tools/completeness.py
    python3 tools/completeness.py --markdown

The CI runs `python3 tools/completeness.py --check`. This command
fails if the number in `README.md` is not the same as the result. When
you add a function, run the script and change `README.md` and this page.

## Result

| Area | Present | Reference | Percent |
|------|--------:|----------:|--------:|
| GEMDOS | 54 | 54 | 100% |
| BIOS | 12 | 12 | 100% |
| XBIOS | 56 | 106 | 52% |
| Line-A | 0 | 16 | 0% |
| AES | 69 | 78 | 88% |
| VDI | 71 | 112 | 63% |
| **All** | **262** | **378** | **69%** |

XBIOS: `DMAread`, `DMAwrite`, `Bconmap`, `NVMaccess`, `Dsp_DoBlock`, `Dsp_BlkHandShake`, `Dsp_BlkUnpacked`, `Dsp_InStream`, `Dsp_OutStream`, `Dsp_IOStream`, `Dsp_RemoveInterrupts`, `Dsp_GetWordSize`, `Dsp_Lock`, `Dsp_Unlock`, `Dsp_Available`, `Dsp_Reserve`, `Dsp_LoadProg`, `Dsp_ExecProg`, `Dsp_ExecBoot`, `Dsp_LodToBinary`, `Dsp_TriggerHC`, `Dsp_RequestUniqueAbility`, `Dsp_GetProgAbility`, `Dsp_FlushSubroutines`, `Dsp_LoadSubroutine`, `Dsp_InqSubrAbility`, `Dsp_RunSubroutine`, `Dsp_Hf0`, `Dsp_Hf1`, `Dsp_Hf2`, `Dsp_Hf3`, `Dsp_BlkWords`, `Dsp_BlkBytes`, `Dsp_HStat`, `Dsp_SetVectors`, `Dsp_MultBlocks`, `Locksnd`, `Unlocksnd`, `Soundcmd`, `Setbuffer`, `Setmode`, `Settracks`, `Setmontracks`, `Setinterrupt`, `Buffoper`, `Dsptristate`, `Gpio`, `Devconnect`, `Sndstatus`, `Buffptr`

Line-A: `linea0`, `linea1`, `linea2`, `linea3`, `linea4`, `linea5`, `linea6`, `linea7`, `linea8`, `linea9`, `lineaa`, `lineab`, `lineac`, `linead`, `lineae`, `lineaf`

AES: `appl_search`, `menu_popup`, `menu_attach`, `menu_istart`, `menu_settings`, `objc_sysvar`, `rsrc_rcfix`, `shel_get`, `shel_put`

VDI: `v_cellarray`, `v_contourfill`, `vsin_mode`, `vrq_locator`, `vsm_locator`, `vrq_valuator`, `vsm_valuator`, `vrq_choice`, `vsm_choice`, `vrq_string`, `vsm_string`, `vql_attributes`, `vqm_attributes`, `vqf_attributes`, `vqt_width`, `vqin_mode`, `vq_cellarray`, `vqt_fontinfo`, `v_curup`, `v_curdown`, `v_curright`, `v_curleft`, `v_curaddress`, `v_rvon`, `v_rvoff`, `vq_curaddress`, `vq_tabstatus`, `v_hardcopy`, `v_dspcur`, `v_rmcur`, `v_form_adv`, `v_output_window`, `v_clear_disp_list`, `v_bit_image`, `vq_scan`, `v_alpha_text`, `vs_palette`, `v_meta_extents`, `v_write_meta`, `vm_filename`, `v_fontinit`

## Notes

- GEMDOS and BIOS are complete for plain TOS.
- The missing XBIOS calls are the Falcon DSP and sound calls, and the
  TT and Falcon DMA, `Bconmap` and `NVMaccess` calls.
- There is no Line-A header. Atari told developers not to use Line-A on
  the TT and the Falcon, but older programs use it.
- The missing AES calls are the AES 3.3 and 4.x additions (pop-up menus,
  `objc_sysvar`, `appl_search`, `shel_get` and `shel_put`) and
  `rsrc_rcfix`.
- The missing VDI calls are mostly input in request and sample mode, the
  text-mode escapes, the printer escapes and the metafile escapes.
