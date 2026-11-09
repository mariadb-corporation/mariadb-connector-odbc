/************************************************************************************
   Copyright (C) 2013,2016 MariaDB Corporation AB
   
   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2.1 of the License, or (at your option) any later version.
   
   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.
   
   You should have received a copy of the GNU Library General Public
   License along with this library; if not see <http://www.gnu.org/licenses>
   or write to the Free Software Foundation, Inc., 
   51 Franklin St., Fifth Floor, Boston, MA 02110, USA
*************************************************************************************/
#ifndef _ma_string_h_
#define _ma_string_h_

char *MADB_ConvertFromWChar(const SQLWCHAR *Ptr, SQLINTEGER PtrLength, SQLULEN *Length, Client_Charset* cc, BOOL *DefaultCharUsed,
                            bool mustBeNullTerminated= false);
int MADB_ConvertAnsi2Unicode(Client_Charset* cc, const char *AnsiString, SQLLEN AnsiLength, 
                             SQLWCHAR *UnicodeString, SQLLEN UnicodeLength, 
                             SQLLEN *LengthIndicator, BOOL IsNull, MADB_Error *Error);
const mariadb::bytes_view& MADB_GetTableName(MADB_Stmt *Stmt);
const mariadb::bytes_view& MADB_GetCatalogName(MADB_Stmt *Stmt);
bool      MADB_DynStrUpdateSet(MADB_Stmt *Stmt, SQLString& DynString);
my_bool   MADB_DynStrInsertSet(MADB_Stmt *Stmt, MADB_DynString *DynString);
bool      MADB_DynStrGetWhere(MADB_Stmt *Stmt, SQLString& DynString, const mariadb::bytes_view& TableName, bool ParameterMarkers);
bool   MADB_DynStrAppendQuoted(MADB_Dbc *dbc, MADB_DynString *DynString, char *String, unsigned int Length);
my_bool   MADB_DynStrGetColumns(MADB_Stmt *Stmt, MADB_DynString *DynString);
my_bool   MADB_DynStrGetValues(MADB_Stmt *Stmt, MADB_DynString *DynString);
SQLWCHAR* MADB_ConvertToWchar(const char *Ptr, SQLLEN PtrLength, Client_Charset* cc);
SQLLEN    MADB_SetString(Client_Charset* cc, void *Dest, SQLULEN DestLength,
                        const char *Src, SQLLEN SrcLength, MADB_Error *Error);
bool      MADB_ValidateStmt(MADB_QUERY *Query);

SQLLEN     MbstrOctetLen(const char *str, SQLLEN *CharLen, MARIADB_CHARSET_INFO *cs);
SQLLEN     MbstrCharLen(const char *str, SQLINTEGER OctetLen, MARIADB_CHARSET_INFO *cs);
SQLINTEGER SqlwcsCharLen(SQLWCHAR *str, SQLLEN octets);
SQLLEN     SqlwcsLen(const SQLWCHAR *str, SQLLEN buff_length);
SQLLEN     SafeStrlen(SQLCHAR *str, SQLLEN buff_length);
void       StreamWstring (MADB_Stmt* Stmt, SQLUSMALLINT Offset, MADB_DescRecord* IrdRec, MYSQL_BIND& Bind,
                          SQLWCHAR* TargetValuePtr, SQLLEN BufferLength, SQLLEN* StrLen_or_IndPtr);

/* Reviving the extinct legend :) thus the name does not follows the commom pattern */
char* ma_strmov(char *dest, const char* src, size_t len);
/* Small helper to strmov string literals */
#define CONSTSTRMOV(DEST, SRC) ma_strmov(DEST, SRC, sizeof(SRC) - 1)

#define ADJUST_LENGTH(__ptr, __len)\
  if((__ptr) == NULL || (__len) == SQL_NTS)\
    { (__len)= (SQLSMALLINT)((__ptr) ? strlen((__ptr)) : 0); }
#define ADJUST_INTLENGTH(__ptr, __len)\
  if((__ptr) == NULL || (__len) == SQL_NTS)\
    { (__len)= (SQLINTEGER)((__ptr) ? strlen((__ptr)) : 0); }

#endif
