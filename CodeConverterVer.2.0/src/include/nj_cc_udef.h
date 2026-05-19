/*
 * @author
 *   Copyright (C) OMRON SOFTWARE Co., Ltd. 2005-2023 All Rights Reserved.
 */
#ifndef __NJ_CC_UDEF_H__
#define __NJ_CC_UDEF_H__

/* definitions defined by "#define" symbol */

/* hex codes */
#define NJ_CC_UNDEFINED_CODE                 0x3F    /* half_width '?' char */
#define NJ_CC_GB_CODE_OVER_2B                0x90    /* 1st byte standard value of gb18030 (4 bytes Unicode Range) */

/* terminal zero num */
#define NJ_CC_NON_UCS2_TERMINAL_ZERO_NUM     1        /* terminal 0 num of non-ucs-2 encoded string */
#define NJ_CC_UCS2_TERMINAL_ZERO_NUM         2        /* terminal 0 num of ucs-2 encoded string */
#define NJ_CC_UCS4_TERMINAL_ZERO_NUM         4        /* terminal 0 num of ucs-4 encoded string */

/* flags related */
#define NJ_CC_FLAG_LEFT_PART                 0        /* left part(4 byte) of 8-byte-long flag */
#define NJ_CC_FLAG_RIGHT_PART                1        /* right part */
#define NJ_CC_FLAG_EQUAL                     0
#define NJ_CC_FLAG_GREATER_THAN              1
#define NJ_CC_FLAG_LESS_THAN                -1

/* size of codes */
#define NJ_CC_LOCAL_MAX_SIZE                 4
#define NJ_CC_UCS2_SIZE                      2
#define NJ_CC_UCS4_SIZE                      4
#define NJ_CC_UTF8_SIZE                      4
#define NJ_CC_LOCAL_2B_SIZE                  2
#define NJ_CC_GB18030_4B_SIZE                4
#define NJ_CC_8859_SIZE                      1
#define NJ_CC_BITCODE_SIZE                   1        /* bitcode is the 2nd byte of a localcode(2 byte) */

/* size (byte num) of storage-units in header section of binary code-table */
#define NJ_CC_HEADER_ENCODINGNO_SIZE         2
#define NJ_CC_HEADER_NORMAL_STARTPOS_SIZE    4
#define NJ_CC_HEADER_8859_STARTPOS_SIZE      2

/* size of storage-unit which contains elemNum for bsearch */
#define NJ_CC_DATA_2B_ELEMNUM_SIZE           1        /* in data_l2u/data_u2l section */
#define NJ_CC_FALLBACK_ELEMNUM_SIZE          2        /* in fub/fbu section */
#define NJ_CC_DATA_4B_ELEMNUM_SIZE           2        /* in data_4b section */
#define NJ_CC_8859_ELEMNUM_SIZE              1        /* in index_u_8859/data_8859 section */

/* size of storage-unit which contains len of a consecutive mapping */
#define NJ_CC_DATA_2B_CONTINUOUS_LEN_SIZE    1        /* in data_l2u/data_u2l section */
#define NJ_CC_DATA_4B_CONTINUOUS_LEN_SIZE    2        /* in data_4b section */
#define NJ_CC_DATA_8859_CONTINUOUS_LEN_SIZE  1        /* in data_8859 section */

/* size of storage-unit which contains an index */
#define NJ_CC_INDEX_2B_STARTPOS_SIZE         2        /* in index_l/index_u section */
#define NJ_CC_INDEX_U_8859_STARTPOS_SIZE     1        /* in index_u_8859 section */

/* encoding */
#define NJ_CC_ENC_UNKNOWN                  999

#define NJ_CC_ENC_GB2312                    11
#define NJ_CC_ENC_CP936                     12
#define NJ_CC_ENC_GB18030                   13

#define NJ_CC_ENC_SJIS                      21
#define NJ_CC_ENC_CP932                     22
#define NJ_CC_ENC_EUC_JP_SJIS               23
#define NJ_CC_ENC_EUC_JP_CP932              24

#define NJ_CC_ENC_CP949                     31

#define NJ_CC_ENC_BIG5                      41
#define NJ_CC_ENC_CP950                     42
#define NJ_CC_ENC_CP950_HKSCS               43

#define NJ_CC_ENC_ISO_8859_START            50
#define NJ_CC_ENC_ISO_8859_1                51
#define NJ_CC_ENC_ISO_8859_2                52
#define NJ_CC_ENC_ISO_8859_3                53
#define NJ_CC_ENC_ISO_8859_4                54
#define NJ_CC_ENC_ISO_8859_5                55
#define NJ_CC_ENC_ISO_8859_6                56
#define NJ_CC_ENC_ISO_8859_7                57
#define NJ_CC_ENC_ISO_8859_8                58
#define NJ_CC_ENC_ISO_8859_9                59
#define NJ_CC_ENC_ISO_8859_10               60
#define NJ_CC_ENC_ISO_8859_11               61
#define NJ_CC_ENC_ISO_8859_13               63
#define NJ_CC_ENC_ISO_8859_14               64
#define NJ_CC_ENC_ISO_8859_15               65
#define NJ_CC_ENC_ISO_8859_16               66

/* consts for calculating total size of C_Block (Compressed Block) & U_Block (UnCompressed Block) */
#define NJ_CC_FLAG_UNIT_SIZE                 8        /* size of every flag */
#define NJ_CC_FLAG_SUM_UNIT_SIZE             1        /* size of every flag_sum */

#define NJ_CC_L_BYTE1_FLAG_NUM               2        /* number of zone code flags */
#define NJ_CC_U_BYTE1_FLAG_NUM               4        /* number of first code flags */
#define NJ_CC_L_BYTE2_FLAG_NUM               3        /* number of bit code flags */
#define NJ_CC_U_BYTE2_FLAG_NUM               4        /* number of second code flags */

#define NJ_CC_INDEX_BLOCK_UNIT_SIZE          3        /* size of N1 */
#define NJ_CC_C_BLOCK_UNIT_SIZE              4        /* size of N3(Compressed) */
#define NJ_CC_U_BLOCK_UNIT_SIZE              2        /* size of N3(Uncompressed) */
#define NJ_CC_FUB_BLOCK_UNIT_SIZE            4        /* size of N4 */
#define NJ_CC_FBU_BLOCK_UNIT_SIZE            4        /* size of N5 */

#define NJ_CC_DATA_4B_BLOCK_UNIT_SIZE        8        /* size of N6 in DATA_4B(4 byte GB18030) */
#define NJ_CC_DATA_4B_UCS4_BLOCK_UNIT_SIZE  10        /* size of N6 in DATA_4B_UCS4(4 byte GB18030) */

#define NJ_CC_INDEX_U_8859_BLOCK_UNIT_SIZE    3       /* size of N7 in INDEX_U_8859 section */
#define NJ_CC_DATA_8859_BLOCK_UNIT_SIZE       4       /* size of N8 in DATA_8859 section */

/* macro-defined functions */
#define NJ_CC_UINT16_READ(ptr)    (( ((ptr)[0] << 8) & 0xFF00) + ((ptr)[1] & 0xFF))

#define NJ_CC_UINT32_READ(ptr)    (( ((NJ_CC_INT32)((ptr)[0]) << 24) & 0xFF000000) \
                                | (((NJ_CC_INT32)((ptr)[1]) << 16) & 0xFF0000) \
                                | (((ptr)[2] << 8) & 0xFF00) \
                                | ((ptr)[3] & 0xFF))

#endif
