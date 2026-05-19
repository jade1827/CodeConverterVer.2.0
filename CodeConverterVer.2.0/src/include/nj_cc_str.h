/*
 * @author
 *   Copyright (C) OMRON SOFTWARE Co., Ltd. 2005-2023 All Rights Reserved.
 */
#ifndef __NJ_CC_STR_H__
#define __NJ_CC_STR_H__

/* type definitions for storing code table data */

#include "nj_cc_sdef.h"

/* header section of binary table */
typedef struct _NJ_CC_BT_Header {
    NJ_CC_UINT16    encodingNo;
    NJ_CC_UINT32    index_l_base;
    NJ_CC_UINT32    data_l2u_base;
    NJ_CC_UINT32    index_u_base;
    NJ_CC_UINT32    data_u2l_base;
    NJ_CC_UINT32    fub_base;
    NJ_CC_UINT32    fbu_base;
    NJ_CC_UINT32    data_4b_ucs2_base;    /* for gb18030 encoding */
    NJ_CC_UINT32    data_4b_ucs4_base;    /* for gb18030 encoding */
    NJ_CC_UINT16    index_u_8859_base;    /* for iso-8859-series */
    NJ_CC_UINT16    data_8859_base;       /* for iso-8859-series */
} NJ_CC_BT_Header;

typedef struct _NJ_CC_BinaryTable {
    NJ_CC_UINT8 *      table_ptr;         /* pointer to binary table */
    NJ_CC_BT_Header    header;            /* header section of binary table */
} NJ_CC_BinaryTable;

#endif
