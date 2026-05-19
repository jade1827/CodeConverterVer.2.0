/*
 * @file
 *   header file includes exported api function, necessary type definitions & macro definitions
 *   please include this file to your project before using the api function
 *
 * @author
 *   Copyright (C) OMRON SOFTWARE Co., Ltd. 2005-2023 All Rights Reserved.
 */
#ifndef __NJ_CC_LIB_H__
#define __NJ_CC_LIB_H__

#define NJ_CC_VERSION "Code Converter Version 2.0"

/* standard type definition */
typedef signed char     NJ_CC_INT8;
typedef unsigned char   NJ_CC_UINT8;
typedef signed short    NJ_CC_INT16;
typedef unsigned short  NJ_CC_UINT16;
#ifdef WIN32
typedef signed long     NJ_CC_INT32;
typedef unsigned long   NJ_CC_UINT32;
#else  /* WIN32 */
typedef signed int      NJ_CC_INT32;
typedef unsigned int    NJ_CC_UINT32;
#endif  /* WIN32 */

#define NJ_CC_EXTERN extern

/* function declaration */
#ifdef __cplusplus
    NJ_CC_EXTERN "C"
#else
    NJ_CC_EXTERN
#endif

NJ_CC_INT32 nj_code_convert(NJ_CC_UINT8 * dst, NJ_CC_UINT8 * src, NJ_CC_UINT32 dst_size, NJ_CC_UINT8 * table_ptr, NJ_CC_UINT16 code2_type, NJ_CC_UINT16 mode);

/* macrodef */
#define NJ_CC_CONVERT                   0        /* 文字コード1から文字コード2に変換する。*/
#define NJ_CC_REV_CONVERT               1        /* 文字コード2から文字コード1に変換する。*/

#define NJ_CC_UCS_2                     0        /* 文字コード2はUCS-2です。*/
#define NJ_CC_UTF_8                     1        /* 文字コード2はUTF-8です。*/
#define NJ_CC_ISO_8859                  2        /* 文字コード2はISO-8859です。*/
#define NJ_CC_UCS_4                     3        /* 文字コード2はUCS-4です。*/


#define NJ_CC_ERROR_OOM                -1        /* 変換中エラーあり：変換できない文字がある。*/
#define NJ_CC_ERROR_OVERFLOW           -2        /* 変換中エラーあり：変換後文字列格納バッファの容量が不足です。*/
#define NJ_CC_ERROR_INVALID_ARGUMENT   -3        /* 変換中エラーあり：入力パラメーターが正しくない。*/
#define NJ_CC_ERROR_INVALID_UCS_CODE   -4        /* 変換中エラーあり：文字コード2に設定しているUCS形式が正しくない。*/

#endif
