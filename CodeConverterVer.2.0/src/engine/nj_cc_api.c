/*
 * @file
 *   provide api for converting CJK & iso-8859 series local code <=> unicode
 *
 * @author
 *   Copyright (C) OMRON SOFTWARE Co., Ltd. 2005-2023 All Rights Reserved.
 */

#include "nj_cc_lib.h"
#include "nj_cc_udef.h"
#include "nj_cc_sdef.h"
#include "nj_cc_str.h"

/* function declarations */
static NJ_CC_FLAG nj_cc_selfcode_to_iso8859(NJ_CC_UINT8 * dst, NJ_CC_UINT8 * src, NJ_CC_UINT32 dst_size, NJ_CC_UINT16 mode);

/* lookup functions */
static NJ_CC_BOOLEAN nj_cc_lookup_ascii(NJ_CC_UINT8 * lc, NJ_CC_UINT8 * uc, NJ_CC_UINT16 encodingNo, NJ_CC_UINT16 mode);
static NJ_CC_BOOLEAN nj_cc_lookup_l2u(NJ_CC_UINT8 lc[], NJ_CC_UINT8 * uc, NJ_CC_BinaryTable * bt);
static NJ_CC_BOOLEAN nj_cc_lookup_u2l(NJ_CC_UINT8 uc[], NJ_CC_UINT8 * lc, NJ_CC_BinaryTable * bt);
static NJ_CC_BOOLEAN nj_cc_lookup_l2u_4byte(NJ_CC_UINT8 lc[], NJ_CC_UINT8 * uc, NJ_CC_BinaryTable * bt);
static NJ_CC_BOOLEAN nj_cc_lookup_u2l_gb18030(NJ_CC_UINT8 uc[], NJ_CC_UINT8 * lc, NJ_CC_UINT32 * lc_len, NJ_CC_BinaryTable * bt);
static NJ_CC_BOOLEAN nj_cc_lookup_l2u_8859(NJ_CC_UINT8 lc, NJ_CC_UINT8 * uc, NJ_CC_BinaryTable * bt);
static NJ_CC_BOOLEAN nj_cc_lookup_u2l_8859(NJ_CC_UINT8 uc[], NJ_CC_UINT8 * lc, NJ_CC_BinaryTable * bt);
static NJ_CC_BOOLEAN nj_cc_lookup_u4l_gb18030(NJ_CC_UINT8 ucs_code[], NJ_CC_UINT8 * local_code, NJ_CC_UINT32 * local_code_len, NJ_CC_BinaryTable * bt);
static NJ_CC_BOOLEAN nj_cc_lookup_l4u_4byte(NJ_CC_UINT8 local_code[], NJ_CC_UINT8 * ucs_code, NJ_CC_BinaryTable * bt);

/* binary search function */
static NJ_CC_UINT8 * nj_cc_bsearch(NJ_CC_UINT8 * key, NJ_CC_UINT8 * base, NJ_CC_UINT32 num, NJ_CC_UINT32 width, NJ_CC_FLAG(*fncompare)(NJ_CC_UINT8 *, NJ_CC_UINT8 *));

/* compare functions */
static NJ_CC_FLAG nj_cc_compare_data_l2u(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_data_u2l(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_fub(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_fbu(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_data_4b_l2u(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_data_4b_u2l(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_index_u_8859(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_data_8859(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_data_4b_u4l(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);
static NJ_CC_FLAG nj_cc_compare_data_4b_l4u(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp);

/* utility functions */
static NJ_CC_BOOLEAN nj_cc_check_param(NJ_CC_UINT8 * dst, NJ_CC_UINT8 * src, NJ_CC_UINT32 dst_size, NJ_CC_UINT8 * table_ptr, NJ_CC_UINT16 code2_type, NJ_CC_UINT16 mode);
static void nj_cc_read_header(NJ_CC_BinaryTable * bt);
static void nj_cc_mread_uint8(NJ_CC_UINT8 * buf, NJ_CC_UINT32 unitnum, NJ_CC_BinaryTable * bt, NJ_CC_UINT32 pos);
static void nj_cc_mread_uint16(NJ_CC_UINT16 * buf, NJ_CC_UINT32 unitnum, NJ_CC_BinaryTable * bt, NJ_CC_UINT32 pos);
static void nj_cc_mread_uint32(NJ_CC_UINT32 * buf, NJ_CC_UINT32 unitnum, NJ_CC_BinaryTable * bt, NJ_CC_UINT32 pos);
static void nj_cc_initialize(NJ_CC_UINT8 lc[], NJ_CC_UINT8 ucs2[], NJ_CC_UINT8 ucs4[], NJ_CC_UINT8 utf8[]);
static NJ_CC_UINT8 nj_cc_sum_left_digits(NJ_CC_UINT32 flag_p, NJ_CC_FLAG part, NJ_CC_UINT16 flag_sum[], NJ_CC_UINT8 bitPos);
static NJ_CC_INT32 nj_cc_sub4b(NJ_CC_UINT8 num1[], NJ_CC_UINT8 num2[]);
static NJ_CC_INT8 nj_cc_add4b(NJ_CC_UINT8 * num1, NJ_CC_INT32 num2);
static NJ_CC_INT8 nj_cc_utf8_to_ucs(NJ_CC_UINT8 utf8[], NJ_CC_UINT8 * ucs_code);
static NJ_CC_INT32 nj_cc_ucs_to_utf8(NJ_CC_UINT8 ucs_code[], NJ_CC_UINT8 * utf8, NJ_CC_UINT16 code2_type);

/*************************
 * --------------------- *
 * | main api function | *
 * --------------------- *
 *************************/

NJ_CC_INT32 nj_code_convert(NJ_CC_UINT8 * dst, NJ_CC_UINT8 * src, NJ_CC_UINT32 dst_size, NJ_CC_UINT8 * table_ptr, NJ_CC_UINT16 code2_type, NJ_CC_UINT16 mode) {
    NJ_CC_UINT32        i = 0;
    NJ_CC_UINT32        ind_s = 0, ind_d = 0;                  /* index for buffer (src & dst) */
    NJ_CC_UINT32        lc_len = 0;                            /* local code length */
    NJ_CC_INT32         utf8_len = 0;                          /* utf-8 code length */
    NJ_CC_INT32         retFlag = 0;                           /* success or fail flag */
    NJ_CC_BinaryTable   bt;                                    /* binary table wrapper */
    NJ_CC_BOOLEAN       bUndefinedFlag = NJ_CC_FALSE;
    NJ_CC_BOOLEAN       paddingFlag = NJ_CC_FALSE;
    NJ_CC_INT8          ucs_len = 0;                           /* ucs code length */
    NJ_CC_UINT8         lc[NJ_CC_LOCAL_MAX_SIZE];              /* local code */
    NJ_CC_UINT8         ucs2[NJ_CC_UCS2_SIZE];                 /* ucs-2 code */
    NJ_CC_UINT8         ucs4[NJ_CC_UCS4_SIZE];                 /* ucs-4 code */
    NJ_CC_UINT8         utf8[NJ_CC_UTF8_SIZE];                 /* utf-8 code */

    /* check params */
    if (nj_cc_check_param(dst, src, dst_size, table_ptr, code2_type, mode) == NJ_CC_FALSE) {
        return NJ_CC_ERROR_INVALID_ARGUMENT;
    }

    /* initialize vars */
    bt.header.data_4b_ucs2_base = 0;
    bt.header.data_4b_ucs4_base = 0;
    bt.header.data_8859_base    = 0;
    bt.header.data_l2u_base     = 0;
    bt.header.data_u2l_base     = 0;
    bt.header.encodingNo        = 0;
    bt.header.fbu_base          = 0;
    bt.header.fub_base          = 0;
    bt.header.index_l_base      = 0;
    bt.header.index_u_8859_base = 0;
    bt.header.index_u_base      = 0;
    bt.table_ptr                = NJ_CC_NULL;
    for (i = 0; i < dst_size; i++) {
        *(dst + i) = 0;
    }

    /* conversion between self code & iso-8859 series */
    if (code2_type == NJ_CC_ISO_8859) {
        return nj_cc_selfcode_to_iso8859(dst, src, dst_size, mode);
    }

    /* read header */
    bt.table_ptr = table_ptr;
    nj_cc_read_header(&bt);

    /* byte by byte conversion loop */
    if (mode == NJ_CC_CONVERT) {
        while (*(src + ind_s) != 0) {
            /* terminal with one zero */

            /* initialize for buffer */
            nj_cc_initialize(lc, ucs2, ucs4, utf8);

            bUndefinedFlag = NJ_CC_FALSE;
            /* set flag for change to UCS4 code size */
            if ((code2_type == NJ_CC_UCS_4) && (bt.header.encodingNo == NJ_CC_ENC_GB18030)) {
                paddingFlag = NJ_CC_TRUE;
            }
            /* get 1st byte */
            lc[0] = *(src + ind_s++);

            /* 1 byte ascii */
            if (lc[0] > 0x00 && lc[0] <= 0x7F) {
                bUndefinedFlag = !nj_cc_lookup_ascii(lc, ucs2, bt.header.encodingNo, mode);

            /* iso-8859 series */
            } else if (bt.header.encodingNo >= NJ_CC_ENC_ISO_8859_START) {

                /* check if first byte is fixed 0x81 */
                if (lc[0] == 0x81) {
                    /* get second byte */
                    lc[1] = *(src + ind_s++);
                    if (lc[1] >= 0x80 && lc[1] <= 0xFF) {
                        bUndefinedFlag = !nj_cc_lookup_l2u_8859(lc[1], ucs2, &bt);
                    } else {
                        /* set index back before 0x00, exit at next time */
                        if (lc[1] == 0x00) {
                            ind_s--;
                        }
                        bUndefinedFlag = NJ_CC_TRUE;
                    }
                } else {
                    bUndefinedFlag = NJ_CC_TRUE;
                }
            } else if (lc[0] == 0x80) {
                 /* euro sign for GB2312 & GBK */
                if (bt.header.encodingNo == NJ_CC_ENC_GB2312 || bt.header.encodingNo == NJ_CC_ENC_CP936) {
                    ucs2[0] = 0x20;
                    ucs2[1] = 0xAC;
                } else {
                    bUndefinedFlag = NJ_CC_TRUE;
                }

            /* shift-jis half-width katakana */
            } else if ((bt.header.encodingNo == NJ_CC_ENC_SJIS || bt.header.encodingNo == NJ_CC_ENC_CP932) && 
                (lc[0] >= 0xA1 && lc[0] <= 0xDF)) {
                ucs2[0] = 0xFF;
                ucs2[1] = 0x61 + (lc[0] - 0xA1);

            /* 2 or 4 byte CJK  [ lc[0] >= 0x81 && lc[0] <= 0xFF ] */
            } else {
                /* get second byte */
                lc[1] = *(src + ind_s++);

                /* common conditions in cjk */
                if (lc[1] >= 0x40) {
                    bUndefinedFlag = !nj_cc_lookup_l2u(lc, ucs2, &bt);

                /* gb18030(4 byte) */
                } else if (lc[1] >= 0x30 && lc[1] <= 0x39 && 
                    bt.header.encodingNo == NJ_CC_ENC_GB18030) {
                    /* get third byte */
                    lc[2] = *(src + ind_s++);
                    /* get third byte */
                    lc[3] = *(src + ind_s++);

                    if (lc[2] >= 0x81 && lc[3] >= 0x30 && lc[3] <= 0x39) {
                        /* 1st byte exceeds certain value, guaranteed to be UCS4 code */
                        if (lc[0] >= NJ_CC_GB_CODE_OVER_2B) {

                            /* specified UCS2 is not large enough and cannot be converted as UCS4. */
                            if (code2_type == NJ_CC_UCS_2) {
                                retFlag = NJ_CC_ERROR_INVALID_UCS_CODE;
                                bUndefinedFlag = NJ_CC_TRUE;
                            } else {
                                /* set flag for change to UCS4 code size */
                                if (code2_type == NJ_CC_UCS_4) {
                                    paddingFlag = NJ_CC_FALSE;
                                }
                                bUndefinedFlag = !nj_cc_lookup_l4u_4byte(lc, ucs4, &bt);
                            }
                        } else {
                            bUndefinedFlag = !nj_cc_lookup_l2u_4byte(lc, ucs2, &bt);
                        }
                    } else {
                        /* set index back before 0x00, exit at next time */
                        if (lc[2] == 0) {
                            ind_s -= 2;

                        /* set index back before 0x00, exit at next time */
                        } else if (lc[3] == 0) {
                            ind_s--;
                        }
                        bUndefinedFlag = NJ_CC_TRUE;
                    }
                } else {
                    /* set index back before 0x00, exit at next time */
                    if (lc[1] == 0x00) {
                        ind_s--;
                    }
                    bUndefinedFlag = NJ_CC_TRUE;
                }
            }

            /* undefined, out of mapping */
            if (bUndefinedFlag == NJ_CC_TRUE) {
                ucs2[0] = 0x00;
                ucs2[1] = NJ_CC_UNDEFINED_CODE;

                ucs4[0] = 0x00;
                ucs4[1] = 0x00;
                ucs4[2] = 0x00;
                ucs4[3] = NJ_CC_UNDEFINED_CODE;
                if (!retFlag) {
                    retFlag = NJ_CC_ERROR_OOM;
                }
            }

            /* output, convert to utf-8 if necessary */
            if (code2_type == NJ_CC_UTF_8) {
                if (lc[0] >= 0x90 && lc[1] >= 0x30 && lc[1] <= 0x39) {
                    /* convert from ucs-4 to utf-8 */
                    utf8_len = nj_cc_ucs_to_utf8(ucs4, utf8, NJ_CC_UCS_4);
                } else {
                    /* convert from ucs-2 to utf-8 */
                    utf8_len = nj_cc_ucs_to_utf8(ucs2, utf8, NJ_CC_UCS_2);
                }

                if (utf8_len < 0) {
                    retFlag = NJ_CC_ERROR_OOM;
                    break;
                }

                /* check size */
                if (ind_d + utf8_len + NJ_CC_NON_UCS2_TERMINAL_ZERO_NUM > dst_size) {
                    retFlag = NJ_CC_ERROR_OVERFLOW;
                    break;

                /* write each byte in utf-8 encoding */
                } else {
                    for (i = 0; i < utf8_len; i++) {
                        *(dst + ind_d++) = utf8[i];
                    }
                }
            } else if (code2_type == NJ_CC_UCS_4) {
                if (ind_d + NJ_CC_UCS4_SIZE + NJ_CC_UCS4_TERMINAL_ZERO_NUM > dst_size) {
                    retFlag = NJ_CC_ERROR_OVERFLOW;
                    break;
                } else {
                    if (paddingFlag) {
                        /* write 4 bytes in ucs-2 encoding */
                        *(dst + ind_d++) = 0x00;
                        *(dst + ind_d++) = 0x00;
                        *(dst + ind_d++) = ucs2[0];
                        *(dst + ind_d++) = ucs2[1];
                    } else {
                        /* write 4 bytes in ucs-4 encoding */
                        *(dst + ind_d++) = ucs4[0];
                        *(dst + ind_d++) = ucs4[1];
                        *(dst + ind_d++) = ucs4[2];
                        *(dst + ind_d++) = ucs4[3];
                    }
                }

            /* code2_type == NJ_CC_UCS_2 */
            } else {
                /* check size */
                if (ind_d + NJ_CC_UCS2_SIZE + NJ_CC_UCS2_TERMINAL_ZERO_NUM > dst_size) {
                    retFlag = NJ_CC_ERROR_OVERFLOW;
                    break;
                } else {
                    /* write 2 bytes in ucs-2 encoding */
                    *(dst + ind_d++) = ucs2[0];
                    *(dst + ind_d++) = ucs2[1];
                }
            }
        }

    /* mode == NJ_CC_REV_CONVERT*/
    } else {
        NJ_CC_UINT16    unicode_ucs2 = 0x0000;
        NJ_CC_UINT32    unicode_ucs4 = 0x00000000;
        NJ_CC_UINT8     magicFlag = 0x00;

        /* terminal with two zero if ucs-2 or ucs-4, terminal with one zero if utf-8 */
        if (code2_type == NJ_CC_UCS_2 || code2_type == NJ_CC_UCS_4) {
            magicFlag = 0xFF;

        /* code2_type == NJ_CC_UTF_8 */
        } else {
            magicFlag = 0x00;
        }

        while (*(src + ind_s) != 0 || (*(src + ind_s + 1) & magicFlag) != 0) {
            /* initialize for buffer */
            nj_cc_initialize(lc, ucs2, ucs4, utf8);

            bUndefinedFlag = NJ_CC_FALSE;
            lc_len = 0;

            if (code2_type == NJ_CC_UCS_2) {
                /* directly read 2 bytes */
                ucs2[0] = *(src + ind_s);
                ucs2[1] = *(src + ind_s + 1);
                /* wide char: step = 2 */
                ind_s += NJ_CC_UCS2_SIZE;

            } else if (code2_type == NJ_CC_UCS_4) {
                ucs4[0] = *(src + ind_s);
                ucs4[1] = *(src + ind_s + 1);
                ucs4[2] = *(src + ind_s + 2);
                ucs4[3] = *(src + ind_s + 3);
                ind_s += NJ_CC_UCS4_SIZE;

            /* code2_type == NJ_CC_UTF_8 */
            } else {
                /* read bytes one by one, utf8_len can be 1 - 4 */
                utf8[0] = *(src + ind_s);

                /* utf8[0].bit[0] == 0 */
                if ((utf8[0] >> 7) == 0) {
                    utf8_len = 1;

                /* utf8[0].bit[0,1,2] = 110 */
                } else if ((utf8[0] >> 5) == 0x06) {
                    utf8[1] = *(src + ind_s + 1);
                    utf8_len = 2;

                    /* utf8[1].bit[0,1] != 10 */
                    if ((utf8[1] & 0xC0) != 0x80) {

                        /* set index back before 0x00, exit at next time */
                        if (utf8[1] == 0x00) {
                            utf8_len = 1;
                        }
                        bUndefinedFlag = NJ_CC_TRUE;
                    }

                /* utf8[0].bit[0,1,2,3] = 1110 */
                } else if ((utf8[0] >> 4) == 0x0E) {
                    utf8[1] = *(src + ind_s + 1);
                    utf8[2] = *(src + ind_s + 2);
                    utf8_len = 3;

                    /* utf8[1,2].bit[0,1] != 10 */
                    if (((utf8[1] & 0xC0) != 0x80) || 
                        ((utf8[2] & 0xC0) != 0x80)) {

                        /* set index back before 0x00, exit at next time */
                        if (utf8[1] == 0x00) {
                            utf8_len = 1;
                        } else if (utf8[2] == 0x00) {
                            utf8_len = 2;
                        }
                        bUndefinedFlag = NJ_CC_TRUE;
                    }

                /* utf8[0].bit[0,1,2,3] = 1111 */
                } else if ((utf8[0] >> 4) == 0x0F) {
                    utf8[1] = *(src + ind_s + 1);
                    utf8[2] = *(src + ind_s + 2);
                    utf8[3] = *(src + ind_s + 3);
                    utf8_len = 4;

                    /* utf8[1,2,3].bit[0,1] != 10 */
                    if (((utf8[1] & 0xC0) != 0x80) ||
                        ((utf8[2] & 0xC0) != 0x80) ||
                        ((utf8[3] & 0xC0) != 0x80)) {

                        /* set index back before 0x00, exit at next time */
                        if (utf8[1] == 0x00) {
                            utf8_len = 1;
                        } else if (utf8[2] == 0x00) {
                            utf8_len = 2;
                        } else if (utf8[3] == 0x00) {
                            utf8_len = 3;
                        }
                        bUndefinedFlag = NJ_CC_TRUE;
                    }

                /* utf8[0] start with 100 or 101 */
                } else {
                    utf8_len = 1;
                    bUndefinedFlag = NJ_CC_TRUE;
                }

                /* when no error, do convert from utf-8 to ucs */
                if (bUndefinedFlag == NJ_CC_FALSE) {
                    if (utf8_len == 4) {
                        ucs_len = nj_cc_utf8_to_ucs(utf8, ucs4);
                    } else {
                        ucs_len = nj_cc_utf8_to_ucs(utf8, ucs2);
                    }
                    if (ucs_len < 0) {
                        retFlag = NJ_CC_ERROR_OOM;
                        break;
                    }
                }

                /* step = 1 or 2 or 3 or 4 */
                ind_s += utf8_len;
            }
            if (utf8_len == 4) {
                unicode_ucs4 =  ucs4[0] << 24;
                unicode_ucs4 += ucs4[1] << 16;
                unicode_ucs4 += ucs4[2] << 8;
                unicode_ucs4 += ucs4[3];
            } else {
                unicode_ucs2 =  ucs2[0] << 8;
                unicode_ucs2 += ucs2[1];
            }

            /* when no error, do convert from ucs to local code */
            if (bUndefinedFlag == NJ_CC_FALSE) {
                /* special mappings */
                if ((bt.header.encodingNo == NJ_CC_ENC_GB2312 || bt.header.encodingNo == NJ_CC_ENC_CP936) && unicode_ucs2 == 0x20AC) {
                    /* euro sign */
                    lc[0] = 0x80;
                    lc_len = 1;

                /* sjis half-width katakana range */
                } else if ((bt.header.encodingNo == NJ_CC_ENC_SJIS || bt.header.encodingNo == NJ_CC_ENC_CP932) && 
                    unicode_ucs2 >= 0xFF61 && unicode_ucs2 <= 0xFF9F) {
                    lc[0] = 0xA1 + (ucs2[1] - 0x61);
                    lc_len = 1;
                /* sjis special mappings */
                } else if (bt.header.encodingNo == NJ_CC_ENC_SJIS || bt.header.encodingNo == NJ_CC_ENC_EUC_JP_SJIS) {
                    switch(unicode_ucs2) {
                    case 0x00A5:
                        /* yen sign */
                        lc[0] = 0x5C;
                        lc_len = 1;
                        break;
                    case 0x005C:
                        if (bt.header.encodingNo == NJ_CC_ENC_SJIS) {
                            lc[0] = 0x81;
                            lc[1] = 0x5F;
                        /* bt.header.encodingNo == NJ_CC_ENC_EUC_JP_SJIS */
                        } else {
                            lc[0] = 0xA1;
                            lc[1] = 0xC0;
                        }
                        lc_len = NJ_CC_LOCAL_2B_SIZE;
                        break;
                    case 0x203E:
                        /* overline */
                        lc[0] = 0x7E;
                        lc_len = 1;
                        break;
                    }
                }

                /* normal mappings has not been converted */
                if (lc_len == 0) {
                    /* ascii range */
                    if (unicode_ucs2 > 0x0000 && unicode_ucs2 <= 0x007F) {
                        bUndefinedFlag = !nj_cc_lookup_ascii(lc, ucs2, bt.header.encodingNo, mode);
                        lc_len = 1;

                    /* iso-8859 series */
                    } else if (bt.header.encodingNo >= NJ_CC_ENC_ISO_8859_START) {
                        bUndefinedFlag = !nj_cc_lookup_u2l_8859(ucs2, lc, &bt);
                        lc_len = 1;
                        if (bUndefinedFlag == NJ_CC_FALSE && lc[0] >= 0x80) {
                            /* add 0x81 at head (self code) */
                            lc[1] = lc[0];
                            lc[0] = 0x81;
                            lc_len = NJ_CC_LOCAL_2B_SIZE;
                        }
                    } else if (unicode_ucs2 == 0x0080) {
                        if (bt.header.encodingNo == NJ_CC_ENC_GB18030) {
                            lc[0] = 0x81;
                            lc[1] = 0x30;
                            lc[2] = 0x81;
                            lc[3] = 0x30;
                            lc_len = NJ_CC_GB18030_4B_SIZE;
                        } else {
                            bUndefinedFlag = NJ_CC_TRUE;
                        }

                    /* most conditions */
                    } else {
                        if (bt.header.encodingNo == NJ_CC_ENC_GB18030) {
                            if ((code2_type == NJ_CC_UCS_4) ||
                                ((code2_type == NJ_CC_UTF_8) && (utf8_len == 4))) {
                                bUndefinedFlag = !nj_cc_lookup_u4l_gb18030(ucs4, lc, &lc_len, &bt);
                            } else {
                                bUndefinedFlag = !nj_cc_lookup_u2l_gb18030(ucs2, lc, &lc_len, &bt);
                            }
                        } else {
                            bUndefinedFlag = !nj_cc_lookup_u2l(ucs2, lc, &bt);
                            /*
                             * if lc is like 0x00XX, then delete first byte (0x00)
                             * this is necessary for mappings in FUB section where 1-byte localcodes also exist
                             */
                            if (lc[0] == 0x00) {
                                lc[0] = lc[1];
                                lc_len = 1;
                            } else {
                                lc_len = NJ_CC_LOCAL_2B_SIZE;
                            }
                        }
                    }
                }
            }

            /* undefined, out of mapping */
            if (bUndefinedFlag == NJ_CC_TRUE) {
                lc[0] = NJ_CC_UNDEFINED_CODE;
                lc_len = 1;
                retFlag = NJ_CC_ERROR_OOM;
            } 

            /* check size */
            if (ind_d + lc_len + NJ_CC_NON_UCS2_TERMINAL_ZERO_NUM > dst_size) {
                    retFlag = NJ_CC_ERROR_OVERFLOW;
                    break;

            /* output local code */
            } else {
                for (i = 0; i < lc_len; i++) {
                    *(dst + ind_d++) = lc[i];
                }
            }
        }
    }

    /* if no error, then return the length of dst string */
    if (retFlag == 0) {
        retFlag = ind_d;
    }

    return retFlag;
}

/* do convert between self code & iso-8859 series */
static NJ_CC_FLAG nj_cc_selfcode_to_iso8859(NJ_CC_UINT8 * dst, NJ_CC_UINT8 * src, NJ_CC_UINT32 dst_size, NJ_CC_UINT16 mode) {
    NJ_CC_UINT32    i = 0;
    NJ_CC_UINT32    ind_s = 0, ind_d = 0;    /* index for buffer (src & dst) */
    NJ_CC_UINT8     sc[2] = {0x00, 0x00}, ic = 0x00, sc_len = 0;
    NJ_CC_BOOLEAN   bUndefinedFlag = NJ_CC_FALSE;
    NJ_CC_FLAG      retFlag = 0;

    /* self code => iso-8859 series */
    if (mode == NJ_CC_CONVERT) {
        while (*(src + ind_s) != 0) {
            bUndefinedFlag = NJ_CC_FALSE;
            sc[0] = *(src + ind_s++);

            /* ASCII code range */
            if (sc[0] < 0x80) {
                ic = sc[0];
            } else if (sc[0] == 0x81) {
                sc[1] = *(src + ind_s++);

                /* 0x80-0xFF is valid */
                if (sc[1] >= 0x80) {
                    /* just cut off head 0x81 */
                    ic = sc[1];
                } else {
                    /* set index back before 0x00, exit at next time */
                    if (sc[1] == 0x00) {
                        ind_s--;
                    }
                    bUndefinedFlag = NJ_CC_TRUE;
                }
            } else {
                bUndefinedFlag = NJ_CC_TRUE;
            }

            if (bUndefinedFlag == NJ_CC_TRUE) {
                ic = NJ_CC_UNDEFINED_CODE;
                retFlag = NJ_CC_ERROR_OOM;
            }

            if (ind_d + 1 + NJ_CC_NON_UCS2_TERMINAL_ZERO_NUM > dst_size) {
                retFlag = NJ_CC_ERROR_OVERFLOW;
                break;

            /* output iso-8859 code */
            } else {
                *(dst + ind_d++) = ic;
            }
        }

    /* mode == NJ_CC_REV_CONVERT */
    } else {
        while (*(src + ind_s) != 0) {
            ic = *(src + ind_s++);

            if (ic < 0x80) {
                sc[0] = ic;
                sc_len = 1;
            } else {
                /* add 0x81 at head (self code) */
                sc[0] = 0x81;
                sc[1] = ic;
                sc_len = 2;
            }

            if (ind_d + sc_len + NJ_CC_NON_UCS2_TERMINAL_ZERO_NUM > dst_size) {
                retFlag = NJ_CC_ERROR_OVERFLOW;
                break;
            } else {
                /* write every byte */
                for (i = 0; i < sc_len; i++) {
                    *(dst + ind_d++) = sc[i];
                }
            }
        }
    }

    /* if no error, then return the length of dst string */
    if (retFlag == 0) {
        retFlag = ind_d;
    }

    return retFlag;
}


/*****************************************************************
 * ------------------------------------------------------------- *
 * | lookup (in binary codetables) functions for convertor api | *
 * ------------------------------------------------------------- *
 *****************************************************************/

/*
 * convert between local code (1 byte: 0x00 - 0x80) and unicode
 * lc: 1-byte(L2U) or 1/2-byte(U2L), uc: 2-byte
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_ascii(NJ_CC_UINT8 * lc, NJ_CC_UINT8 * uc, NJ_CC_UINT16 encodingNo, NJ_CC_UINT16 mode) {
    if (mode == NJ_CC_CONVERT) {
        /* normal mappings */
        uc[0] = 0x00;
        uc[1] = *lc;

        /* special mappings */
        if (encodingNo == NJ_CC_ENC_SJIS || encodingNo == NJ_CC_ENC_EUC_JP_SJIS) {
            switch(*lc) {
            case 0x5C:
                uc[0] = 0x00;
                uc[1] = 0xA5;
                break;
            case 0x7E:
                uc[0] = 0x20;
                uc[1] = 0x3E;
                break;
            /* undefined */
            case 0x7F:
                return NJ_CC_FALSE;
            }
        }

    /* mode == NJ_CC_REV_CONVERT */
    } else {
        /* normal mappings */
        lc[0] = uc[1];

        /* special mappings */
        if ((encodingNo == NJ_CC_ENC_SJIS || encodingNo == NJ_CC_ENC_EUC_JP_SJIS) && 
            (uc[1] == 0x7E || uc[1] == 0x7F)) {
            return NJ_CC_FALSE;
        }
    }

    return NJ_CC_TRUE;
}

/* return value:    whether mapping is undefined / not found (FALSE) or not (TRUE) */
static NJ_CC_BOOLEAN nj_cc_lookup_fub(NJ_CC_UINT8 uc[]/*[2]*/, NJ_CC_UINT8 * lc, NJ_CC_BinaryTable * bt) {
    /* if fub section not exist */
    if (bt->header.fub_base == 0) {
        return NJ_CC_FALSE;

    } else {
        NJ_CC_UINT32    memPos = 0;
        NJ_CC_UINT16    elemNum = 0, mapToCode = 0;
        NJ_CC_UINT8     * pElem = NJ_CC_NULL;
        NJ_CC_UINT8     key[4];
        key[0] = uc[0];
        key[1] = uc[1];
        key[2] = 0x00;
        key[3] = 0x00;

        memPos = bt->header.fub_base - 1;
        /* get elemNum in fub section */
        nj_cc_mread_uint16(&elemNum, 1, bt, memPos);
        
        /* search by key uc[0] & uc[1] in fub section */
        pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_FALLBACK_ELEMNUM_SIZE, elemNum, NJ_CC_FUB_BLOCK_UNIT_SIZE, nj_cc_compare_fub);

        /* unicode found */
        if (pElem != NJ_CC_NULL) {
            /* get mapToCode (local code) in returned elem */
            memPos = pElem - bt->table_ptr;
            nj_cc_mread_uint16(&mapToCode, 1, bt, memPos + NJ_CC_UCS2_SIZE);
            lc[0] = (NJ_CC_UINT8)((mapToCode & 0xFF00) >> 8);
            lc[1] = (NJ_CC_UINT8) (mapToCode & 0x00FF);

        /* local code not found */
        } else {
            return NJ_CC_FALSE;
        }
    }

    return NJ_CC_TRUE;
}

/* return value:    whether mapping is undefined / not found (FALSE) or not (TRUE) */
static NJ_CC_BOOLEAN nj_cc_lookup_fbu(NJ_CC_UINT8 lc[]/*[2]*/, NJ_CC_UINT8 * uc, NJ_CC_BinaryTable * bt) {
    /* if fbu section not exist */
    if (bt->header.fbu_base == 0) {
        return NJ_CC_FALSE;

    } else {
        NJ_CC_UINT32    memPos = 0;
        NJ_CC_UINT16    elemNum = 0, mapToCode = 0;
        NJ_CC_UINT8     * pElem = NJ_CC_NULL;
        NJ_CC_UINT8     key[4];
        key[0] = lc[0];
        key[1] = lc[1];
        key[2] = 0x00;
        key[3] = 0x00;

        memPos = bt->header.fbu_base - 1;
        /* get elemNum in fbu section */
        nj_cc_mread_uint16(&elemNum, 1, bt, memPos);

        /* search by key lc[0] & lc[1] in fbu section */
        pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_FALLBACK_ELEMNUM_SIZE, elemNum, NJ_CC_FBU_BLOCK_UNIT_SIZE, nj_cc_compare_fbu);

        /* local code found */
        if (pElem != NJ_CC_NULL) {
            /* get mapToCode (unicode) in returned elem */
            memPos = pElem - bt->table_ptr;
            nj_cc_mread_uint16(&mapToCode, 1, bt, memPos + NJ_CC_LOCAL_2B_SIZE);
            uc[0] = (NJ_CC_UINT8)((mapToCode & 0xFF00) >> 8);
            uc[1] = (NJ_CC_UINT8) (mapToCode & 0x00FF);

        /* local code not found */
        } else {
            return NJ_CC_FALSE;
        }
    }

    return NJ_CC_TRUE;
}

/*
 * convert from local code (2 byte) to unicode, lookup index_l & data_l2u
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_l2u(NJ_CC_UINT8 lc[]/*[2]*/, NJ_CC_UINT8 * uc, NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32    memPos = 0;
    /* flags related */
    NJ_CC_UINT8     m = 0, n = 0;
    NJ_CC_UINT32    flag_p = 0;                                    /* left | right part of a flag (8 bytes) */
    NJ_CC_UINT16    flag_sum[2] = {0, 0};                          /* prev & cur cumsum of flags */
    NJ_CC_UINT8     bitPos = 0, sum_left = 0, tmp_flag_sum = 0;    /* tmp_flag_sum for fixing last flag_sum = 0 problem */
    NJ_CC_UINT16    zoneStartPos = 0;
    NJ_CC_BOOLEAN   compress_flag = NJ_CC_FALSE;
    NJ_CC_UINT16    mapToCode = 0;

    /* get cur zone code flag */
    m = (lc[0] - 0x80) / 0x40;
    n = (lc[0] - 0x80 - m * 0x40) / 0x20;

    /* get left | right part of the flag which lc[0] exists in */
    memPos = bt->header.index_l_base - 1 + 
                m * (NJ_CC_FLAG_UNIT_SIZE + NJ_CC_FLAG_SUM_UNIT_SIZE);
    nj_cc_mread_uint32(&flag_p, 1, bt, memPos + n * NJ_CC_FLAG_UNIT_SIZE / 2);

    /* check whether the zone code exists or not */
    bitPos = lc[0] - 0x80 - 0x40 * m - 0x20 * n;

    /* zone code not found */
    if ((flag_p & (1 << (31 - bitPos))) == 0) {
        /* redirect to fbu section */
        return nj_cc_lookup_fbu(lc, uc, bt);
    }

    /* get flag_sum of prev & cur zone code flag */
    if (m == 0) {
        flag_sum[0] = 0;
    } else {
        /* get prev flag_sum */
        nj_cc_mread_uint8(&tmp_flag_sum, 1, bt, memPos - NJ_CC_FLAG_SUM_UNIT_SIZE);
        flag_sum[0] = tmp_flag_sum;
    }
    /* get cur flag_sum */
    nj_cc_mread_uint8(&tmp_flag_sum, 1, bt, memPos + NJ_CC_FLAG_UNIT_SIZE);
    flag_sum[1] = tmp_flag_sum;

    /* sum all binary digits before bitPos */
    sum_left = nj_cc_sum_left_digits(flag_p, n, flag_sum, bitPos);

    /* get start pos in data_l2u section & compress flag of this zone code */
    memPos = bt->header.index_l_base - 1 + 
                NJ_CC_L_BYTE1_FLAG_NUM * (NJ_CC_FLAG_UNIT_SIZE + NJ_CC_FLAG_SUM_UNIT_SIZE) + 
                sum_left * NJ_CC_INDEX_BLOCK_UNIT_SIZE;
    nj_cc_mread_uint16(&zoneStartPos, 1, bt, memPos);
    nj_cc_mread_uint8(&compress_flag, 1, bt, memPos + NJ_CC_INDEX_2B_STARTPOS_SIZE);

    /* redirect to data_l2u section */

    /* uncompressed block */
    if (compress_flag != NJ_CC_TRUE) {
        /* get cur bit code flag */
        m = (lc[1] - 0x40) / 0x40;
        n = (lc[1] - 0x40 - m * 0x40) / 0x20;
        /* get left | right part of the flag which lc[1] exists in */
        memPos = bt->header.data_l2u_base - 1 + 
                    zoneStartPos - 1 + 
                    m * (NJ_CC_FLAG_UNIT_SIZE + NJ_CC_FLAG_SUM_UNIT_SIZE);
        nj_cc_mread_uint32(&flag_p, 1, bt, memPos + n * NJ_CC_FLAG_UNIT_SIZE / 2);

        /* check whether the bit code exists or not */
        bitPos = lc[1] - 0x40 - 0x40 * m - 0x20 * n;
        /* bit code not found */
        if ((flag_p & (1 << (31 - bitPos))) == 0) {
            /* redirect to fbu section */
            return nj_cc_lookup_fbu(lc, uc, bt);
        }

        /* get flag_sum of prev & cur bit code flag */
        if (m == 0) {
            flag_sum[0] = 0;

        /* get prev flag_sum */
        } else {
            /* get prev flag_sum */
            nj_cc_mread_uint8(&tmp_flag_sum, 1, bt, memPos - NJ_CC_FLAG_SUM_UNIT_SIZE);
            flag_sum[0] = tmp_flag_sum;
        }
        /* get cur flag_sum */
        nj_cc_mread_uint8(&tmp_flag_sum, 1, bt, memPos + NJ_CC_FLAG_UNIT_SIZE);
        flag_sum[1] = tmp_flag_sum;

        /* sum all binary digits before bitPos */
        sum_left = nj_cc_sum_left_digits(flag_p, n, flag_sum, bitPos);

        /* get unicode which this local code is mapped to */
        memPos = bt->header.data_l2u_base - 1 + 
                zoneStartPos - 1 + 
                NJ_CC_L_BYTE2_FLAG_NUM * (NJ_CC_FLAG_UNIT_SIZE + NJ_CC_FLAG_SUM_UNIT_SIZE) + 
                sum_left * NJ_CC_U_BLOCK_UNIT_SIZE;
        nj_cc_mread_uint16(&mapToCode, 1, bt, memPos);
        uc[0] = (NJ_CC_UINT8)((mapToCode & 0xFF00) >> 8);
        uc[1] = (NJ_CC_UINT8) (mapToCode & 0x00FF);

    /* compressed block */
    } else {
        NJ_CC_UINT8 elemNum = 0, * pElem = NJ_CC_NULL, bitCode = 0;
        NJ_CC_UINT8 key[4];
        key[0] = lc[1];
        key[1] = 0x00;
        key[2] = 0x00;
        key[3] = 0x00;

        memPos = bt->header.data_l2u_base - 1 + 
                    zoneStartPos - 1;
        /* get elemNum in this c_block */
        nj_cc_mread_uint8(&elemNum, 1, bt, memPos);

        /* search by key lc[1] in this c_block */
        pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_DATA_2B_ELEMNUM_SIZE, elemNum, NJ_CC_C_BLOCK_UNIT_SIZE, nj_cc_compare_data_l2u);

        /* bit code found */
        if (pElem != NJ_CC_NULL) {
            /* get bit code, mapToCode (unicode) in returned elem */
            memPos = pElem - bt->table_ptr;
            nj_cc_mread_uint8(&bitCode, 1, bt, memPos);
            nj_cc_mread_uint16(&mapToCode, 1, bt, memPos + NJ_CC_BITCODE_SIZE);
            /* calculate final value with start & shift value */
            mapToCode += lc[1] - bitCode;
            uc[0] = (NJ_CC_UINT8)((mapToCode & 0xFF00) >> 8);
            uc[1] = (NJ_CC_UINT8) (mapToCode & 0x00FF);

        /* bit code not found */
        } else {
            /* redirect to fbu section */
            return nj_cc_lookup_fbu(lc, uc, bt);
        }
    }

    return NJ_CC_TRUE;
}

/*
 * convert from unicode to local code (2 byte), lookup index_u & data_u2l section
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_u2l(NJ_CC_UINT8 uc[]/*[2]*/, NJ_CC_UINT8 * lc, NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32    memPos = 0;
    /* flags related */
    NJ_CC_UINT8     m = 0, n = 0;
    NJ_CC_UINT32    flag_p = 0;                                     /* eft | right part of a flag (8 bytes) */
    NJ_CC_UINT16    flag_sum[2] = {0, 0};                           /* prev & cur cumsum of flags */
    NJ_CC_UINT8     bitPos = 0, sum_left = 0, tmp_flag_sum = 0;   /* tmp_flag_sum for fixing last flag_sum = 0 problem */
    /* data_u2l section related */
    NJ_CC_UINT16    zoneStartPos = 0;
    NJ_CC_BOOLEAN   compress_flag = NJ_CC_FALSE;
    NJ_CC_UINT16    mapToCode = 0;
    
    /* get cur zone code flag */
    m = uc[0] / 0x40;
    n = (uc[0] - m * 0x40) / 0x20;
    /* get left | right part of the flag which uc[0] exists in */
    memPos = bt->header.index_u_base - 1 + 
                m * (NJ_CC_FLAG_UNIT_SIZE + NJ_CC_FLAG_SUM_UNIT_SIZE);
    nj_cc_mread_uint32(&flag_p, 1, bt, memPos + n * NJ_CC_FLAG_UNIT_SIZE / 2);

    /* check whether the zone code exists or not */
    bitPos = uc[0] - 0x40 * m - 0x20 * n;
    /* zone code not found */
    if ((flag_p & (1 << (31 - bitPos))) == 0) {
        /* redirect to fub section */
        return nj_cc_lookup_fub(uc, lc, bt);
    }

    /* get flag_sum of prev & cur zone code flag */
    if (m == 0) {
        flag_sum[0] = 0;
    } else {
        /* get prev flag_sum */
        nj_cc_mread_uint8(&tmp_flag_sum, 1, bt, memPos - NJ_CC_FLAG_SUM_UNIT_SIZE);
        flag_sum[0] = tmp_flag_sum;
    }
    /* get cur flag_sum */
    nj_cc_mread_uint8(&tmp_flag_sum, 1, bt, memPos + NJ_CC_FLAG_UNIT_SIZE);
    flag_sum[1] = tmp_flag_sum;

    /* fix last flag_sum = 0 problem */
    if (m == NJ_CC_U_BYTE1_FLAG_NUM - 1 && flag_sum[1] == 0) {
        flag_sum[1] = NJ_CC_BYTE_MAX + 1;
    }

    /* sum all binary digits before bitPos */
    sum_left = nj_cc_sum_left_digits(flag_p, n, flag_sum, bitPos);

    /* get start pos in data_u2l section & compress flag of this zone code */
    memPos = bt->header.index_u_base - 1 + 
                NJ_CC_U_BYTE1_FLAG_NUM * (NJ_CC_FLAG_UNIT_SIZE + NJ_CC_FLAG_SUM_UNIT_SIZE) + 
                sum_left * NJ_CC_INDEX_BLOCK_UNIT_SIZE;
    nj_cc_mread_uint16(&zoneStartPos, 1, bt, memPos);
    nj_cc_mread_uint8(&compress_flag, 1, bt, memPos + NJ_CC_INDEX_2B_STARTPOS_SIZE);

    /* redirect to data_u2l section */

    /* uncompressed block */
    if (compress_flag != NJ_CC_TRUE) {
        /* get cur bit code flag */
        m = uc[1] / 0x40;
        n = (uc[1] - m * 0x40) / 0x20;
        memPos = bt->header.data_u2l_base - 1 + 
                    zoneStartPos - 1 + 
                    m * (NJ_CC_FLAG_UNIT_SIZE + NJ_CC_FLAG_SUM_UNIT_SIZE);
        /* get left | right part of the flag which uc[1] exists in */
        nj_cc_mread_uint32(&flag_p, 1, bt, memPos + n * NJ_CC_FLAG_UNIT_SIZE / 2);

        /* check whether the bit code exists or not */
        bitPos = uc[1] - 0x40 * m - 0x20 * n;

        /* bit code not found */
        if ((flag_p & (1 << (31 - bitPos))) == 0) {
            /* redirect to fub section */
            return nj_cc_lookup_fub(uc, lc, bt);
        }

        /* get flag_sum of prev & cur bit code flag */
        if (m == 0) {
            flag_sum[0] = 0;
        } else {
            /* get prev flag_sum */
            nj_cc_mread_uint8(&tmp_flag_sum, 1, bt, memPos - NJ_CC_FLAG_SUM_UNIT_SIZE);
            flag_sum[0] = tmp_flag_sum;
        }

        /* get cur flag_sum */
        nj_cc_mread_uint8(&tmp_flag_sum, 1, bt, memPos + NJ_CC_FLAG_UNIT_SIZE);
        flag_sum[1] = tmp_flag_sum;

        /* fix last flag_sum = 0 problem */
        if (m == NJ_CC_U_BYTE2_FLAG_NUM - 1 && flag_sum[1] == 0) {
            flag_sum[1] = NJ_CC_BYTE_MAX + 1;
        }

        /* sum all binary digits before bitPos */
        sum_left = nj_cc_sum_left_digits(flag_p, n, flag_sum, bitPos);
        
        /* get local code which unicode code is mapped to */
        memPos = bt->header.data_u2l_base - 1 + 
                zoneStartPos - 1 + 
                NJ_CC_U_BYTE2_FLAG_NUM * (NJ_CC_FLAG_UNIT_SIZE + NJ_CC_FLAG_SUM_UNIT_SIZE) + 
                sum_left * NJ_CC_U_BLOCK_UNIT_SIZE;
        nj_cc_mread_uint16(&mapToCode, 1, bt, memPos);
        lc[0] = (NJ_CC_UINT8)((mapToCode & 0xFF00) >> 8);
        lc[1] = (NJ_CC_UINT8) (mapToCode & 0x00FF);

    /* compressed block */
    } else {
        NJ_CC_UINT8 elemNum = 0, * pElem = NJ_CC_NULL, bitCode = 0;
        NJ_CC_UINT8 key[4];
        key[0] = uc[1];
        key[1] = 0x00;
        key[2] = 0x00;
        key[3] = 0x00;

        memPos = bt->header.data_u2l_base - 1 + 
                    zoneStartPos - 1;
        /* get elemNum in this c_block */
        nj_cc_mread_uint8(&elemNum, 1, bt, memPos);

        /* search by key uc[1] in this c_block */
        pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + 1, elemNum, NJ_CC_C_BLOCK_UNIT_SIZE, nj_cc_compare_data_u2l);

         /* bit code found */
        if (pElem != NJ_CC_NULL) {
            /* get bit code, mapToCode (local code) in returned elem */
            memPos = pElem - bt->table_ptr;
            nj_cc_mread_uint8(&bitCode, 1, bt, memPos);
            nj_cc_mread_uint16(&mapToCode, 1, bt, memPos + NJ_CC_BITCODE_SIZE);
            /* calculate final value with start & shift value */
            mapToCode += uc[1] - bitCode;
            lc[0] = (NJ_CC_UINT8)((mapToCode & 0xFF00) >> 8);
            lc[1] = (NJ_CC_UINT8) (mapToCode & 0x00FF);

        /* bit code not found */
        } else {
            /* redirect to fub section */
            return nj_cc_lookup_fub(uc, lc, bt);
        }
    }

    return NJ_CC_TRUE;
}

/*
 * convert from gb18030 (4 byte) to unicode, lookup data_4b section
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_l2u_4byte(NJ_CC_UINT8 lc[]/*[4]*/, NJ_CC_UINT8 * uc, NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32    memPos = 0;
    NJ_CC_UINT16    elemNum = 0, unicode = 0;
    NJ_CC_UINT8     * pElem = NJ_CC_NULL, gb18030_start[4] = {0, 0, 0, 0};
    NJ_CC_UINT8     key[8];
    key[0] = lc[0];
    key[1] = lc[1];
    key[2] = lc[2];
    key[3] = lc[3];
    key[4] = 0x00;
    key[5] = 0x00;
    key[6] = 0x00;
    key[7] = 0x00;

    memPos = bt->header.data_4b_ucs2_base - 1;
    /* get elemNum in data_4b section */
    nj_cc_mread_uint16(&elemNum, 1, bt, memPos);

    /* search by key lc[0], lc[1], lc[2] & lc[3] in data_4b section */
    pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_DATA_4B_ELEMNUM_SIZE, elemNum, NJ_CC_DATA_4B_BLOCK_UNIT_SIZE, nj_cc_compare_data_4b_l2u);

    /* gb18030 code found */
    if (pElem != NJ_CC_NULL) {
        /* get gb18030_start & unicode_start code in returned elem */
        memPos = pElem - bt->table_ptr;
        nj_cc_mread_uint8(gb18030_start, 4, bt, memPos);
        nj_cc_mread_uint16(&unicode, 1, bt, memPos + NJ_CC_GB18030_4B_SIZE);
        /* calculate final value with start & shift value */
        unicode += nj_cc_sub4b(lc, gb18030_start);
        uc[0] = (NJ_CC_UINT8)((unicode & 0xFF00) >> 8);
        uc[1] = (NJ_CC_UINT8) (unicode & 0x00FF);

    /* gb18030 code not found */
    } else {
        return NJ_CC_FALSE;
    }

    return NJ_CC_TRUE;
}

/*
 * convert from gb18030 (4 byte) to unicode, lookup data_4b section
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_l4u_4byte(NJ_CC_UINT8 local_code[]/*[4]*/, NJ_CC_UINT8 * ucs_code, NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32    memPos = 0;
    NJ_CC_UINT16    elemNum = 0;
    NJ_CC_UINT32    unicode = 0x00000000;
    NJ_CC_INT32     sub_range = 0x00000000;
    NJ_CC_UINT8     * pElem = NJ_CC_NULL, gb18030_start[4] = {0, 0, 0, 0};
    NJ_CC_UINT8     key[10];
    key[0] = local_code[0];
    key[1] = local_code[1];
    key[2] = local_code[2];
    key[3] = local_code[3];
    key[4] = 0x00;
    key[5] = 0x00;
    key[6] = 0x00;
    key[7] = 0x00;
    key[8] = 0x00;
    key[9] = 0x00;

    memPos = bt->header.data_4b_ucs4_base - 1;
    /* get elemNum in data_4b section */
    nj_cc_mread_uint16(&elemNum, 1, bt, memPos);

    /* search by key local_code[0], local_code[1], local_code[2] & local_code[3] in data_4b section */
    pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_DATA_4B_ELEMNUM_SIZE, elemNum, NJ_CC_DATA_4B_UCS4_BLOCK_UNIT_SIZE, nj_cc_compare_data_4b_l4u);

    /* gb18030 code found */
    if (pElem != NJ_CC_NULL) {
        /* get gb18030_start & unicode_start code in returned elem */
        memPos = pElem - bt->table_ptr;
        nj_cc_mread_uint8(gb18030_start, 4, bt, memPos);
        nj_cc_mread_uint32(&unicode, 1, bt, memPos + NJ_CC_GB18030_4B_SIZE);
        /* calculate final value with start & shift value */
        sub_range = nj_cc_sub4b(local_code, gb18030_start);
        if (sub_range < 0) {
            return NJ_CC_FALSE;
        }
        unicode += sub_range;
        ucs_code[0] = (NJ_CC_UINT8)((unicode & 0xFF000000) >> 24);
        ucs_code[1] = (NJ_CC_UINT8)((unicode & 0x00FF0000) >> 16);
        ucs_code[2] = (NJ_CC_UINT8)((unicode & 0x0000FF00) >> 8);
        ucs_code[3] = (NJ_CC_UINT8) (unicode & 0x000000FF);

    /* gb18030 code not found */
    } else {
        return NJ_CC_FALSE;
    }

    return NJ_CC_TRUE;
}

/*
 * convert from unicode to GB18030 (2 / 4 bytes), lookup data_4b | index_u & data_u2l section
 * lc_len(out):    GB18030 code length(2 / 4)
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_u2l_gb18030(NJ_CC_UINT8 uc[]/*[2]*/, NJ_CC_UINT8 * lc, NJ_CC_UINT32 * lc_len, NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32    memPos = 0;
    NJ_CC_UINT16    elemNum = 0, unicode_start = 0;
    NJ_CC_UINT16    unicode = (uc[0] << 8) + uc[1];
    NJ_CC_INT8      retCode = NJ_CC_TRUE;
    NJ_CC_UINT8     * pElem = NJ_CC_NULL;
    NJ_CC_UINT8     key[8];
    key[0] = 0x00;
    key[1] = 0x00;
    key[2] = 0x00;
    key[3] = 0x00;
    key[4] = uc[0];
    key[5] = uc[1];
    key[6] = 0x00;
    key[7] = 0x00;

    /* all unicode in this range mapped to 2 byte gb18030 code, 0xD800 && unicode <= 0xE76B is unassigned code. */
    if (((unicode >= 0x4E00) && (unicode <= 0x9FA5)) || 
        ((unicode >= 0xD800) && (unicode <= 0xE76B))) {
        *lc_len = NJ_CC_LOCAL_2B_SIZE;
        return nj_cc_lookup_u2l(uc, lc, bt);

    /* most of the unicode in rest range mapped to 4 byte gb18030, several mapped to 2 byte */
    } else {
        /* firstly lookup in data_4b section */
        memPos = bt->header.data_4b_ucs2_base - 1;
        /* get elemNum in data_4b section */
        nj_cc_mread_uint16(&elemNum, 1, bt, memPos);

        /* search by key uc[0] & uc[1] in data_4b section */
        pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_DATA_4B_ELEMNUM_SIZE, elemNum, NJ_CC_DATA_4B_BLOCK_UNIT_SIZE, nj_cc_compare_data_4b_u2l);

        /* unicode found */
        if (pElem != NJ_CC_NULL) {
            *lc_len = NJ_CC_GB18030_4B_SIZE;
            /* get gb18030_start & unicode_start code in returned elem */
            memPos = pElem - bt->table_ptr;
            nj_cc_mread_uint8(lc, 4, bt, memPos);
            nj_cc_mread_uint16(&unicode_start, 1, bt, memPos + NJ_CC_GB18030_4B_SIZE);
            /* calculate final value with start & shift value */
            retCode = nj_cc_add4b(lc, unicode - unicode_start);
        /* unicode not found */
        } else {
            /* redirect to data_u2l (2 byte) section */
            *lc_len = NJ_CC_LOCAL_2B_SIZE;
            return nj_cc_lookup_u2l(uc, lc, bt);
        }
    }

    return retCode;
}

/*
 * convert from unicode to GB18030 (4 bytes), lookup data_4b_ucs4 section
 * lc_len(out):    GB18030 code length(4)
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_u4l_gb18030(NJ_CC_UINT8 ucs_code[]/*[4]*/, NJ_CC_UINT8 * local_code, NJ_CC_UINT32 * local_code_len, NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32    unicode = 0x00000000;
    NJ_CC_UINT32    memPos = 0;
    NJ_CC_UINT32    unicode_start = 0;
    NJ_CC_UINT16    elemNum = 0;
    NJ_CC_INT8      retCode = NJ_CC_TRUE;
    NJ_CC_UINT8     * pElem = NJ_CC_NULL;
    NJ_CC_UINT8     key[10];
    key[0] = 0x00;
    key[1] = 0x00;
    key[2] = 0x00;
    key[3] = 0x00;
    key[4] = ucs_code[0];
    key[5] = ucs_code[1];
    key[6] = ucs_code[2];
    key[7] = ucs_code[3];
    key[8] = 0x00;
    key[9] = 0x00;

    unicode =  ucs_code[0] << 24;
    unicode += ucs_code[1] << 16;
    unicode += ucs_code[2] << 8;
    unicode += ucs_code[3];

    /* firstly lookup in data_4b section */
    memPos = bt->header.data_4b_ucs4_base - 1;
    /* get elemNum in data_4b section */
    nj_cc_mread_uint16(&elemNum, 1, bt, memPos);
    /* search by key ucs_code[0] & ucs_code[1] & ucs_code[2] & ucs_code[3] in data_4b section */
    pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_DATA_4B_ELEMNUM_SIZE, elemNum, NJ_CC_DATA_4B_UCS4_BLOCK_UNIT_SIZE, nj_cc_compare_data_4b_u4l);

    /* unicode found */
    if (pElem != NJ_CC_NULL) {
        *local_code_len = NJ_CC_GB18030_4B_SIZE;
        /* get gb18030_start & unicode_start code in returned elem */
        memPos = pElem - bt->table_ptr;
        nj_cc_mread_uint8(local_code, 4, bt, memPos);
        nj_cc_mread_uint32(&unicode_start, 1, bt, memPos + NJ_CC_GB18030_4B_SIZE);
        /* calculate final value with start & shift value */
        retCode = nj_cc_add4b(local_code, unicode - unicode_start);
    /* unicode not found */
    } else {
        return NJ_CC_FALSE;
    }

    return retCode;
}

/*
 * convert from iso-8859 series to unicode
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_l2u_8859(NJ_CC_UINT8 lc, NJ_CC_UINT8 * uc, NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32    memPos = 0;
    NJ_CC_UINT16    mapToCode = 0;
    NJ_CC_UINT8     * pElem = NJ_CC_NULL, elemNum = 0, iso8859_start = 0;
    NJ_CC_UINT8     key[4];
    key[0] = lc;
    key[1] = 0x00;
    key[2] = 0x00;
    key[3] = 0x00;

    memPos = bt->header.data_8859_base - 1;
    /* get elemNum in data_8859 section */
    nj_cc_mread_uint8(&elemNum, 1, bt, memPos);

    /* search by key lc in data_8859 section */
    pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_8859_ELEMNUM_SIZE, elemNum, NJ_CC_DATA_8859_BLOCK_UNIT_SIZE, nj_cc_compare_data_8859);

    /* iso-8859 code found */
    if (pElem != NJ_CC_NULL) {
        /* get iso-8859 start code & mapToCode (unicode) in returned elem */
        memPos = pElem - bt->table_ptr;
        nj_cc_mread_uint8(&iso8859_start, 1, bt, memPos);
        nj_cc_mread_uint16(&mapToCode, 1, bt, memPos + NJ_CC_8859_SIZE);
        /* calculate final value with start & shift value */
        mapToCode += lc - iso8859_start;
        uc[0] = (NJ_CC_UINT8)((mapToCode & 0xFF00) >> 8);
        uc[1] = (NJ_CC_UINT8) (mapToCode & 0x00FF);

    /* iso-8859 code not found */
    } else {
        return NJ_CC_FALSE;
    }

    return NJ_CC_TRUE;
}

/*
 * convert from unicode to iso-8859 series
 * return value:    whether mapping is undefined / not found (FALSE) or not (TRUE)
 */
static NJ_CC_BOOLEAN nj_cc_lookup_u2l_8859(NJ_CC_UINT8 uc[]/*[2]*/, NJ_CC_UINT8 * lc, NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32    memPos = 0;
    NJ_CC_UINT16    unicode_start = 0;
    NJ_CC_UINT8     * pElem = 0, elemNum = 0, u_index = 0, iso8859_start = 0, len = 0;
    NJ_CC_UINT8     key[3];
    key[0] = uc[0];
    key[1] = uc[1];
    key[2] = 0x00;

    memPos = bt->header.index_u_8859_base - 1;
    /* get elemNum in index_u_8859 section */
    nj_cc_mread_uint8(&elemNum, 1, bt, memPos);

    /* search by key lc in index_u_8859 section */
    pElem = nj_cc_bsearch(key, bt->table_ptr + memPos + NJ_CC_8859_ELEMNUM_SIZE, elemNum, NJ_CC_INDEX_U_8859_BLOCK_UNIT_SIZE, nj_cc_compare_index_u_8859);

    /* unicode found */
    if (pElem != NJ_CC_NULL) {
        /* get u_index in returned elem */
        memPos = pElem - bt->table_ptr;
        /* jump over unicode */
        nj_cc_mread_uint8(&u_index, 1, bt, memPos + NJ_CC_UCS2_SIZE);

        /*
         * redirect to data_8859 section
         * get iso 8859 code
         */
        memPos = bt->header.data_8859_base - 1 + NJ_CC_8859_ELEMNUM_SIZE + 
                 (u_index - 1) * NJ_CC_DATA_8859_BLOCK_UNIT_SIZE;
        nj_cc_mread_uint8(&iso8859_start, 1, bt, memPos);
        /* set mapToCode */
        *lc = iso8859_start;

    /* unicode not found */
    } else {
        NJ_CC_UINT16 unicode = (uc[0] << 8) + uc[1];

        /* get u_index in key elem */
        u_index = key[2];

        /*
         * redirect to data_8859 section
         * get iso 8859 & unicode start code & length of consecutive mappings
         */
        memPos = bt->header.data_8859_base - 1 + NJ_CC_8859_ELEMNUM_SIZE + 
                 (u_index - 1) * NJ_CC_DATA_8859_BLOCK_UNIT_SIZE;
        nj_cc_mread_uint8(&iso8859_start, 1, bt, memPos);
        nj_cc_mread_uint16(&unicode_start, 1, bt, memPos + NJ_CC_8859_SIZE);
        nj_cc_mread_uint8(&len, 1, bt, memPos + NJ_CC_8859_SIZE + NJ_CC_UCS2_SIZE);

        /* out of consecutive mapping range */
        if (unicode - unicode_start > len - 1) {
            return NJ_CC_FALSE;
        } else {
            /*
             * calculate final value with start & shift value
             * set mapToCode
             */
            *lc = iso8859_start    + (unicode - unicode_start);
        }
    }

    return NJ_CC_TRUE;
}



/***************************************************
 * ----------------------------------------------- *
 * | binary search function for lookup functions | *
 * ----------------------------------------------- *
 ***************************************************/

/* binary search function like bsearch (stdlib.h) */
static NJ_CC_UINT8 * nj_cc_bsearch(NJ_CC_UINT8 * key, NJ_CC_UINT8 * base, NJ_CC_UINT32 num, NJ_CC_UINT32 width, NJ_CC_FLAG(*fncompare)(NJ_CC_UINT8 *, NJ_CC_UINT8 *)) {
    NJ_CC_UINT32    low = 1, high = num, mid = 0;
    NJ_CC_FLAG      cmpFlag = NJ_CC_FLAG_EQUAL;
    NJ_CC_UINT8     * cmp;

    while (low <= high) {
        mid = (low + high) / 2;
        cmp = base + (mid - 1) * width;
        cmpFlag = fncompare(key, cmp);
        if (cmpFlag == NJ_CC_FLAG_EQUAL) {
            return cmp;
        } else if (cmpFlag == NJ_CC_FLAG_GREATER_THAN) {
            low = mid + 1;
        /* cmpFlag == NJ_CC_FLAG_LESS_THAN */
        } else {
            high = mid - 1;
        }
    }
    return NJ_CC_NULL;
}



/**************************************************************
 * ---------------------------------------------------------- *
 * | compare functions for bsearch (binary search) function | *
 * ---------------------------------------------------------- *
 **************************************************************/

/* compare function for binary search op. in c_block of data_l2u section */
static NJ_CC_FLAG nj_cc_compare_data_l2u(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    NJ_CC_FLAG retValue = NJ_CC_FLAG_EQUAL;

    /* check whether key.bitCode is in [cmp.bitCode, cmp.bitCode + len) or not */
    if (*pKey < *pCmp) {
        retValue = NJ_CC_FLAG_LESS_THAN;
    } else if (*pKey >= *pCmp + *(pCmp + 3)) {
        retValue = NJ_CC_FLAG_GREATER_THAN;
    /* *pKey in [*pCmp, *pCmp + *(pCmp + 3) */
    } else {
        retValue = NJ_CC_FLAG_EQUAL;
    }

    return retValue;
}

/* compare function for binary search op. in c_block of data_u2l section */
static NJ_CC_FLAG nj_cc_compare_data_u2l(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    /* just use compare function for data_l2u section because they are all same */
    return nj_cc_compare_data_l2u(pKey, pCmp);
}

/* compare function for binary search op. in fub section */
static NJ_CC_FLAG nj_cc_compare_fub(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    NJ_CC_FLAG retValue = NJ_CC_FLAG_EQUAL;

    /* do cmp by uc[0] & uc[1] */
    if (*pKey < *pCmp) {
        retValue = NJ_CC_FLAG_LESS_THAN;
    } else if (*pKey > *pCmp) {
        retValue = NJ_CC_FLAG_GREATER_THAN;
    /* *pKey == *pCmp */
    } else {
        if (*(pKey + 1) < *(pCmp + 1)) {
            retValue = NJ_CC_FLAG_LESS_THAN;
        } else if (*(pKey + 1) > *(pCmp + 1)) {
            retValue = NJ_CC_FLAG_GREATER_THAN;
        /* *(pKey + 1) == *(pCmp + 1) */
        } else {
            retValue = NJ_CC_FLAG_EQUAL;
        }
    }

    return retValue;
}

/* compare function for binary search op. in fbu section */
static NJ_CC_FLAG nj_cc_compare_fbu(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    /* just use compare function for fub section because they are all same */
    return nj_cc_compare_fub(pKey, pCmp);
}

/* compare function for binary search op. (L2U) in data_4b section */
static NJ_CC_FLAG nj_cc_compare_data_4b_l2u(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    NJ_CC_INT32  sub = 0;
    NJ_CC_UINT16 len = 0;
    NJ_CC_FLAG   retValue = NJ_CC_FLAG_EQUAL;

    sub = nj_cc_sub4b(pKey, pCmp);
    len =  *(pCmp + 6) << 8;
    len += *(pCmp + 7);

    if (sub < 0) {
        retValue = NJ_CC_FLAG_LESS_THAN;
    } else if (sub >= len) {
        retValue = NJ_CC_FLAG_GREATER_THAN;
    } else {
        retValue = NJ_CC_FLAG_EQUAL;
    }

    return retValue;
}

/* compare function for binary search op. (L4U) in data_4b section */
static NJ_CC_FLAG nj_cc_compare_data_4b_l4u(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    NJ_CC_INT32  sub = 0;
    NJ_CC_UINT16 len = 0;
    NJ_CC_FLAG   retValue = NJ_CC_FLAG_EQUAL;

    sub = nj_cc_sub4b(pKey, pCmp);
    len =  *(pCmp + 8) << 8;
    len += *(pCmp + 9);

    if (sub < 0) {
        retValue = NJ_CC_FLAG_LESS_THAN;
    /* if pKey.gb18030 - pCmp.gb18030 >= pCmp.len */
    } else if (sub >= len) {
        retValue = NJ_CC_FLAG_GREATER_THAN;
    } else {
        retValue = NJ_CC_FLAG_EQUAL;
    }

    return retValue;
}

/* compare function for binary search op. (U2L) in data_4b section */
static NJ_CC_FLAG nj_cc_compare_data_4b_u2l(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    NJ_CC_INT32  sub = 0;
    NJ_CC_UINT16 len = 0;
    NJ_CC_FLAG   retValue = NJ_CC_FLAG_EQUAL;

    sub = (*(pKey + 4) - *(pCmp + 4)) << 8;
    sub += *(pKey + 5) - *(pCmp + 5);

    len =  (*(pCmp + 6)) << 8;
    len +=  *(pCmp + 7);

    if (sub < 0) {
        retValue = NJ_CC_FLAG_LESS_THAN;
    } else if (sub >= len) {
        retValue = NJ_CC_FLAG_GREATER_THAN;
    } else {
        retValue = NJ_CC_FLAG_EQUAL;
    }

    return retValue;
}

/* compare function for binary search op. (U4L) in data_4b section */
static NJ_CC_FLAG nj_cc_compare_data_4b_u4l(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    NJ_CC_INT32  sub = 0;
    NJ_CC_UINT16 len = 0;
    NJ_CC_FLAG   retValue = NJ_CC_FLAG_EQUAL;

    sub =  (*(pKey + 4) - *(pCmp + 4)) << 24;
    sub += (*(pKey + 5) - *(pCmp + 5)) << 16;
    sub += (*(pKey + 6) - *(pCmp + 6)) << 8;
    sub +=  *(pKey + 7) - *(pCmp + 7);

    len =  (*(pCmp + 8)) << 8;
    len +=  *(pCmp + 9);

    if (sub < 0) {
        retValue = NJ_CC_FLAG_LESS_THAN;
    /* if pKey.uc - pCmp.uc >= pCmp.len */
    } else if (sub >= len) {
        retValue = NJ_CC_FLAG_GREATER_THAN;
    } else {
        retValue = NJ_CC_FLAG_EQUAL;
    }

    return retValue;
}

/*
 * compare function for binary search op. in index_u_8859 section
 * set pKey[2](pKey.u_index) = (most closest elem from left)pLeftCmp[2]
 */
static NJ_CC_FLAG nj_cc_compare_index_u_8859(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    NJ_CC_FLAG retValue = NJ_CC_FLAG_EQUAL;

    /* do cmp by uc[0] & uc[1] */
    if (*pKey < *pCmp) {
        retValue = NJ_CC_FLAG_LESS_THAN;
    } else if (*pKey > *pCmp) {
        /* copy pCmp.u_index to pKey.u_index */
        *(pKey + 2) = *(pCmp + 2);
        retValue = NJ_CC_FLAG_GREATER_THAN;
    /* *pKey == *pCmp) */
    } else {
        if (*(pKey + 1) < *(pCmp + 1)) {
            retValue = NJ_CC_FLAG_LESS_THAN;
        } else if (*(pKey + 1) > *(pCmp + 1)) {
            /* copy pCmp.u_index to pKey.u_index */
            *(pKey + 2) = *(pCmp + 2);
            retValue = NJ_CC_FLAG_GREATER_THAN;
        /* *(pKey + 1) == *(pCmp + 1)) */
        } else {
            retValue = NJ_CC_FLAG_EQUAL;
        }
    }

    return retValue;
}

/* compare function for binary search op. in data_8859 section */
static NJ_CC_FLAG nj_cc_compare_data_8859(NJ_CC_UINT8 * pKey, NJ_CC_UINT8 * pCmp) {
    NJ_CC_FLAG retValue = NJ_CC_FLAG_EQUAL;

    /* check whether key.iso-8859 is in [cmp.iso-8859, cmp.iso-8859 + len) or not */
    if (*pKey < *pCmp) {
        retValue = NJ_CC_FLAG_LESS_THAN;
    } else if (*pKey >= *pCmp + *(pCmp + 3)) {
        retValue = NJ_CC_FLAG_GREATER_THAN;
    /* *pKey in [*pCmp, *pCmp + *(pCmp + 3) */
    } else {
        retValue = NJ_CC_FLAG_EQUAL;
    }

    return retValue;
}


/*************************
 * --------------------- *
 * | utility functions | *
 * --------------------- *
 *************************/

/* check if param of main function is valid (TRUE) or not (FALSE) */
static NJ_CC_BOOLEAN nj_cc_check_param(NJ_CC_UINT8 * dst, NJ_CC_UINT8 * src, NJ_CC_UINT32 dst_size, NJ_CC_UINT8 * table_ptr, NJ_CC_UINT16 code2_type, NJ_CC_UINT16 mode) {
    if (dst == NJ_CC_NULL) {
        return NJ_CC_FALSE;
    }
    if (src == NJ_CC_NULL) {
        return NJ_CC_FALSE;
    }
    if (dst_size == 0) {
        return NJ_CC_FALSE;
    }
    if (code2_type != NJ_CC_ISO_8859 && table_ptr == NJ_CC_NULL) {
        return NJ_CC_FALSE;
    }
    if (code2_type != NJ_CC_UCS_2 && code2_type != NJ_CC_UTF_8 && code2_type != NJ_CC_ISO_8859 && code2_type != NJ_CC_UCS_4) {
        return NJ_CC_FALSE;
    }
    if (mode != NJ_CC_CONVERT && mode != NJ_CC_REV_CONVERT) {
        return NJ_CC_FALSE;
    }

    return NJ_CC_TRUE;
}

/* read from binary table stream & set into binary table wrapper */
static void nj_cc_read_header(NJ_CC_BinaryTable * bt) {
    NJ_CC_UINT32 offset = 0;

    /* get encoding no (first 2 byte) */
    nj_cc_mread_uint16(&bt->header.encodingNo, 1, bt, offset);
    offset += NJ_CC_HEADER_ENCODINGNO_SIZE;

    /* CJK encodings */
    if (bt->header.encodingNo < NJ_CC_ENC_ISO_8859_START) {
        nj_cc_mread_uint32(&bt->header.index_l_base, 1, bt, offset);
        offset += NJ_CC_HEADER_NORMAL_STARTPOS_SIZE;
        nj_cc_mread_uint32(&bt->header.data_l2u_base, 1, bt, offset);
        offset += NJ_CC_HEADER_NORMAL_STARTPOS_SIZE;
        nj_cc_mread_uint32(&bt->header.index_u_base, 1, bt, offset);
        offset += NJ_CC_HEADER_NORMAL_STARTPOS_SIZE;
        nj_cc_mread_uint32(&bt->header.data_u2l_base, 1, bt, offset);
        offset += NJ_CC_HEADER_NORMAL_STARTPOS_SIZE;

        if (bt->header.encodingNo == NJ_CC_ENC_GB18030) {
            nj_cc_mread_uint32(&bt->header.data_4b_ucs2_base, 1, bt, offset);
            offset += NJ_CC_HEADER_NORMAL_STARTPOS_SIZE;
            nj_cc_mread_uint32(&bt->header.data_4b_ucs4_base, 1, bt, offset);
        } else {
            nj_cc_mread_uint32(&bt->header.fub_base, 1, bt, offset);
            offset += NJ_CC_HEADER_NORMAL_STARTPOS_SIZE;
            nj_cc_mread_uint32(&bt->header.fbu_base, 1, bt, offset);
        }

    /* iso-8859-series encodings */
    } else {
        nj_cc_mread_uint16(&bt->header.index_u_8859_base, 1, bt, offset);
        offset += NJ_CC_HEADER_8859_STARTPOS_SIZE;
        nj_cc_mread_uint16(&bt->header.data_8859_base, 1, bt, offset);
    }
}

/*
 * read from memory function (endian set to big endian)
 * design for byte
 * parameter "pos" is 0-based
 */
static void nj_cc_mread_uint8(NJ_CC_UINT8 * buf, NJ_CC_UINT32 unitnum, NJ_CC_BinaryTable * bt, NJ_CC_UINT32 pos) {
    NJ_CC_UINT32    i;

    for (i = 0; i < unitnum; i++) {
        *(buf + i) = *(bt->table_ptr + pos + i);
    }
}

/*
 * read from memory function (endian set to big endian)
 * design for ushrt
 * parameter "pos" is 0-based
 */
static void nj_cc_mread_uint16(NJ_CC_UINT16 * buf, NJ_CC_UINT32 unitnum, NJ_CC_BinaryTable * bt, NJ_CC_UINT32 pos) {
    NJ_CC_UINT8 *   pMem;
    NJ_CC_UINT16    us;
    NJ_CC_UINT32    i;

    for (i = 0; i < unitnum; i++) {
        pMem = bt->table_ptr + pos + i * 2;
        us = NJ_CC_UINT16_READ(pMem);
        *(buf + i) = us;
    }
}

/*
 * read from memory function (endian set to big endian)
 * design for ulong
 * parameter "pos" is 0-based
 */
static void nj_cc_mread_uint32(NJ_CC_UINT32 * buf, NJ_CC_UINT32 unitnum, NJ_CC_BinaryTable * bt, NJ_CC_UINT32 pos) {
    NJ_CC_UINT8 *   pMem;
    NJ_CC_UINT32    ul;
    NJ_CC_UINT32    i;

    for (i = 0; i < unitnum; i++) {
        pMem = bt->table_ptr + pos + i * 4;
        ul = NJ_CC_UINT32_READ(pMem);
        *(buf + i) = ul;
    }
}

/* initialize for buffer */
static void nj_cc_initialize(NJ_CC_UINT8 lc[], NJ_CC_UINT8 ucs2[], NJ_CC_UINT8 ucs4[], NJ_CC_UINT8 utf8[]) {
    NJ_CC_UINT8    i;

    for (i = 0; i < NJ_CC_LOCAL_MAX_SIZE; i++) {
        lc[i] = 0x00;
    }
    for (i = 0; i < NJ_CC_UCS2_SIZE; i++) {
        ucs2[i] = 0x00;
    }
    for (i = 0; i < NJ_CC_UCS4_SIZE; i++) {
        ucs4[i] = 0x00;
    }
    for (i = 0; i < NJ_CC_UTF8_SIZE; i++) {
        utf8[i] = 0x00;
    }

}

/*
 * calc & return the sum of all binary digits before a certain point of all flags(16/24/32 bytes)
 * flag_p is left/right part of the cur flag
 * part_flag indicates whether flag_p is the left part or the right part
 * flag_sum[0] is flag_sum of the prev flag, flag_sum[1] is flag_sum of the cur flag
 * bitPos indicates the relative pos of a certain bit in a left/right part of the cur flag
 */
static NJ_CC_UINT8 nj_cc_sum_left_digits(NJ_CC_UINT32 flag_p, NJ_CC_FLAG part, NJ_CC_UINT16 flag_sum[]/*[2]*/, NJ_CC_UINT8 bitPos) {
    NJ_CC_UINT8   sum = 0;
    NJ_CC_INT32   i;

    /* left part */
    if (part == NJ_CC_FLAG_LEFT_PART) {
        for (i = 31; i > 31 - bitPos; i--) {
            sum += ((flag_p & (1 << i)) >> i);
        }
        sum += flag_sum[0];

    /* part_flag == NJ_CC_FLAG_RIGHT_PART  (right part) */
    } else {
        for (i = 0; i <= 31 - bitPos; i++) {
            sum += ((flag_p & (1 << i)) >> i);
        }
        sum = flag_sum[1] - sum;
    }

    return sum;
}

/*
 * sub operator for gb18030(4 byte)
 * num1 & num2 must be in gb18030(4 byte) form
 * return num1 - num2
 */
static NJ_CC_INT32 nj_cc_sub4b(NJ_CC_UINT8 num1[]/*[4]*/, NJ_CC_UINT8 num2[]/*[4]*/) {
    NJ_CC_INT16        sub[4];
    NJ_CC_INT32        i;

    for (i = 0; i < 4; i++) {
        sub[i] = num1[i] - num2[i];
    }

    return (sub[0] * 12600) + (sub[1] * 1260) + (sub[2] * 10) + sub[3];
}

/*
 * add operator for gb18030(4 byte)
 * num1 must be in gb18030(4 byte) form
 * num2 is integer
 * num1(out) = num1(in) + num2(in)
 */
static NJ_CC_INT8 nj_cc_add4b(NJ_CC_UINT8 * num1, NJ_CC_INT32 num2) {
    NJ_CC_UINT8     zero4b[4]   = {0x81, 0x30, 0x81, 0x30};
    NJ_CC_UINT16    coeff[4]    = {12600, 1260, 10, 1};
    NJ_CC_INT32     sub         = nj_cc_sub4b(num1, zero4b) + num2;
    NJ_CC_INT32     i, tmp_num1;

    if (sub < 0) {
        return NJ_CC_FALSE;
    }
    for (i = 0; i < 4; i++) {
        num1[i] = (sub / coeff[i]);
        tmp_num1 = num1[i];
        sub -= tmp_num1 * coeff[i];
        num1[i] += zero4b[i];
    }
    return NJ_CC_TRUE;
}

/*
 * convert from utf-8 encoding to ucs encoding
 * return value:    whether converted ucs code. / success (1 ` 4) or not (-1)
 */
static NJ_CC_INT8 nj_cc_utf8_to_ucs(NJ_CC_UINT8 utf8[], NJ_CC_UINT8 * ucs_code) {
    NJ_CC_UINT32 ucs4_tmp[4] = {0};
    NJ_CC_UINT32 ucs4_work;
    NJ_CC_INT32  loop_cnt, len = 0;
    NJ_CC_INT32  utf8_byte;
    NJ_CC_UINT8  *ptr;

    ptr = utf8;
    utf8_byte = 0x00000000;

    /* UTF8 1byte */
    if ((*ptr <= 0x7F)) {
        len = 1;
        utf8_byte = *ptr;
        ptr++;

        /* UTF8 -> UCS CODE */
        *ucs_code = 0x00;
        ucs_code++;
        *ucs_code = (NJ_CC_UINT8)(utf8_byte & 0x000000FF);
        ucs_code++;

    /* UTF8 2byte */
    } else if ((*ptr >= 0xC2) && (*ptr <= 0xDF)) {
        len = 2;

        /* Remove the first bit of each byte */
        for (loop_cnt = 0; loop_cnt < len; loop_cnt++) {
            utf8_byte = *ptr;
            if (loop_cnt == 0) {
                /* UCS4 1st byte calculation */
                ucs4_tmp[loop_cnt] = utf8_byte & 0x1F;
            } else {
                /* UCS4 processing after the 2nd byte */
                ucs4_tmp[loop_cnt] = utf8_byte & 0x3F;
            }
            ptr++;
        }

        /* Concatenation of created bit patterns */
        ucs4_work = 0x0000;
        for (loop_cnt = 0 ; loop_cnt < len ; loop_cnt++) {
            ucs4_work += ucs4_tmp[loop_cnt];
            if (loop_cnt == 0) {
                ucs4_work = ucs4_work << 6 ;
            }
        }

        for (loop_cnt = (len-1) ; loop_cnt >= 0; loop_cnt--) {
            if (loop_cnt != 0) {
                *ucs_code = (NJ_CC_UINT8)((ucs4_work >> 8) & 0xFF);
            } else {
                *ucs_code = (NJ_CC_UINT8)(ucs4_work & 0x00FF);
            }
            ucs_code++;
        }

    /* UTF8 3byte */
    } else if ((*ptr >= 0xE0) && (*ptr <= 0xEF)) {
        len = 3;

        /* Remove the first bit of each byte */
        for (loop_cnt = 0; loop_cnt < len; loop_cnt++) {
            utf8_byte = *ptr;
            if (loop_cnt == 0) {
                /* UCS4 1st byte calculation */
                ucs4_tmp[loop_cnt] = utf8_byte & 0x0F;
            } else {
                /* UCS4 processing after the 2nd byte */
                ucs4_tmp[loop_cnt] = utf8_byte & 0x3F;
            }
            ptr++;
        }

        /* Concatenation of created bit patterns */
        ucs4_work = 0x0000;
        for (loop_cnt = 0 ; loop_cnt < len ; loop_cnt++) {
            if (loop_cnt == 0) {
                ucs4_work += ucs4_tmp[loop_cnt] << 12 ;
            } else if (loop_cnt == 1) {
                ucs4_work += (ucs4_tmp[loop_cnt] & 0x3F) << 6;
            } else {
                ucs4_work += (ucs4_tmp[loop_cnt] & 0x3F);
            }
        }

        for (loop_cnt = (len-2) ; loop_cnt >= 0; loop_cnt--) {
            if (loop_cnt != 0) {
                *ucs_code = (NJ_CC_UINT8)((ucs4_work >> 8) & 0xFF);
            } else {
                *ucs_code = (NJ_CC_UINT8)(ucs4_work & 0x00FF);
            }
            ucs_code++;
        }

    /* UTF8 4byte */
    } else if ((*ptr >= 0xF0) && (*ptr <= 0xF4)) {
        len = 4;

        ucs4_work = 0x0000;
        /* Remove the first bit of each byte */
        for (loop_cnt = 0; loop_cnt < len; loop_cnt++) {
            utf8_byte = *ptr;
            if (loop_cnt == 0) {
                /* UCS4 1st byte calculation */
                ucs4_tmp[loop_cnt] = utf8_byte & 0x07;
            } else {
                /* UCS4 processing after the 2nd byte */
                ucs4_tmp[loop_cnt] = utf8_byte & 0x3F;
            }
            ptr++;
        }

        /* Concatenation of created bit patterns */
        ucs4_work = 0x0000;
        for (loop_cnt = 0 ; loop_cnt < len ; loop_cnt++) {
            if (loop_cnt == 0) {
                ucs4_tmp[loop_cnt] = ucs4_tmp[loop_cnt] << 18 ;
            } else if (loop_cnt == 1) {
                ucs4_tmp[loop_cnt] = ucs4_tmp[loop_cnt] << 12 ;
            } else if (loop_cnt == 2) {
                ucs4_tmp[loop_cnt] = ucs4_tmp[loop_cnt] <<  6 ;
            }
            ucs4_work += ucs4_tmp[loop_cnt];
        }

        /* Copy of UCS4 */
        for (loop_cnt = 0 ; loop_cnt < len; loop_cnt++) {
            if (loop_cnt == 0) {
                ucs4_tmp[loop_cnt] = ucs4_work & 0xFF000000;
                ucs4_tmp[loop_cnt] = ucs4_tmp[loop_cnt] >> 24;
            } else if (loop_cnt == 1) {
                ucs4_tmp[loop_cnt] = ucs4_work & 0x00FF0000;
                ucs4_tmp[loop_cnt] = ucs4_tmp[loop_cnt] >> 16;
            } else if (loop_cnt == 2) {
                ucs4_tmp[loop_cnt] = ucs4_work & 0x0000FF00;
                ucs4_tmp[loop_cnt] = ucs4_tmp[loop_cnt] >> 8;
            } else {
                ucs4_tmp[loop_cnt] = ucs4_work & 0x000000FF;
            }
        }

        for (loop_cnt = 0; loop_cnt < len; loop_cnt++) {
            *ucs_code = (NJ_CC_UINT8)(ucs4_tmp[loop_cnt]);
            ucs_code++;
        }
    } else {
        /* unexpected error */
        return NJ_CC_ERROR_OOM;
    }

    /* no error */
    return len;
}

/*
 * convert from [ucs-2 or ucs-4] encoding to utf-8 encoding
 * return utf-8 byte num (1 ` 4)
 */
static NJ_CC_INT32 nj_cc_ucs_to_utf8(NJ_CC_UINT8 ucs_code[], NJ_CC_UINT8 * utf8, NJ_CC_UINT16 code2_type) {
    NJ_CC_UINT32  unicode = 0x00000000;
    NJ_CC_INT16   loop_cnt, len;
    NJ_CC_UINT8   utf8_tmp[4] = {0x00};

    if (code2_type == NJ_CC_UCS_4) {
        unicode =  ucs_code[0] << 24;
        unicode += ucs_code[1] << 16;
        unicode += ucs_code[2] << 8;
        unicode += ucs_code[3];
    } else {
        unicode =  ucs_code[0] << 8;
        unicode += ucs_code[1];
    }

    /* Range check, calculate the number of bytes, and convert each to UTF8*/
    if (unicode <= 0x0000007F) {
        len = 1;
        *utf8 = (NJ_CC_UINT8)(unicode & 0x0000007F);
        utf8++;

    } else if (unicode <= 0x000007FF) {
        len = 2;
        for (loop_cnt = (len - 1); loop_cnt >= 0; loop_cnt--) {
            utf8_tmp[loop_cnt] = 0x00;
            if (loop_cnt == 0) {
                /* UTF8 1st byte calculation */
                utf8_tmp[loop_cnt] = (NJ_CC_UINT8)(unicode & 0x0000001F);
                utf8_tmp[loop_cnt] += 0xC0;
            } else {
                /* UTF8 processing after the 2nd byte */
                utf8_tmp[loop_cnt] = (NJ_CC_UINT8)(unicode & 0x0000003F);
                utf8_tmp[loop_cnt] += 0x80;
                unicode = unicode >> 6;
            }
        }
        /* Copy of UTF8 created */
        for (loop_cnt = 0; loop_cnt < len; loop_cnt++) {
            *utf8 = utf8_tmp[loop_cnt];
            utf8++;
        }

    } else if (unicode <= 0x0000FFFF) {
        len = 3;
        for (loop_cnt = (len - 1); loop_cnt >= 0; loop_cnt--) {
            utf8_tmp[loop_cnt] = 0x00;
            if (loop_cnt == 0) {
                /* UTF8 1st byte calculation */
                utf8_tmp[loop_cnt] = (NJ_CC_UINT8)(unicode & 0x0000000F);
                utf8_tmp[loop_cnt] += 0xE0;
            } else {
                /* UTF8 processing after the 2nd byte */
                utf8_tmp[loop_cnt] = (NJ_CC_UINT8)(unicode & 0x0000003F);
                utf8_tmp[loop_cnt] += 0x80;
                unicode = unicode >> 6;
            }
        }
        /* Copy of UTF8 created */
        for (loop_cnt = 0; loop_cnt < len; loop_cnt++) {
            *utf8 = utf8_tmp[loop_cnt];
            utf8++;
        }

    } else if (unicode <= 0x001FFFFF) {
        len = 4;
        for (loop_cnt = (len - 1); loop_cnt >= 0; loop_cnt--) {
            utf8_tmp[loop_cnt] = 0x00;
            if (loop_cnt == 0) {
                /* UTF8 1st byte calculation */
                utf8_tmp[loop_cnt] = (NJ_CC_UINT8)(unicode & 0x00000007);
                utf8_tmp[loop_cnt] += 0xF0;
            } else {
                /* UTF8 processing after the 2nd byte */
                utf8_tmp[loop_cnt] = (NJ_CC_UINT8)(unicode & 0x0000003F);
                utf8_tmp[loop_cnt] += 0x80;
                unicode = unicode >> 6;
            }
        }
        /* Copy of UTF8 created */
        for (loop_cnt = 0; loop_cnt < len; loop_cnt++) {
            *utf8 = utf8_tmp[loop_cnt];
            utf8++;
        }
    } else {
        return NJ_CC_ERROR_OOM;
    }

    return len;
}
