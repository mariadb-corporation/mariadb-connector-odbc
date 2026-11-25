/*
  Copyright (c) 2001, 2012, Oracle and/or its affiliates. All rights reserved.
                2013, 2026 MariaDB Corporation plc

  The MySQL Connector/ODBC is licensed under the terms of the GPLv2
  <http://www.gnu.org/licenses/old-licenses/gpl-2.0.html>, like most
  MySQL Connectors. There are special exceptions to the terms and
  conditions of the GPLv2 as it is applied to this software, see the
  FLOSS License Exception
  <http://www.mysql.com   q/about/legal/licensing/foss-exception.html>.
  
  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published
  by the Free Software Foundation; version 2 of the License.
  
  This program is distributed in the hope that it will be useful, but
  WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
  or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
  for more details.
  
  You should have received a copy of the GNU General Public License along
  with this program; if not, write to the Free Software Foundation, Inc.,
  51 Franklin St, Fifth Floor, Boston, MA 02110-1301  USA
*/

#include "tap.h"

#include <time.h>

#include <sqlucode.h>

ODBC_TEST(test_CONO1)
{
  /* check SQLColumns with ANSI_QUOTES on and off */
  SQLRETURN ret;
  SQLLEN rowCount;
  SQLWCHAR *create_table;
  
  create_table= CW("CREATE TABLE cono1 (InitialStartDateTime datetime NOT NULL,  TicketId int(11) NOT NULL AUTO_INCREMENT,  CallCount int(11) NOT NULL DEFAULT '1',  CalledNumber varchar(30) DEFAULT NULL,  CallingNumber varchar(30) DEFAULT NULL,  CallType tinyint(3) unsigned DEFAULT NULL,  ChargeUnits smallint(6) DEFAULT NULL,  NetworkAndTrunkNode int(11) DEFAULT NULL,  TrunkGroupIdentity varchar(10) DEFAULT NULL,  EntityId int(11) DEFAULT NULL,  PersonalOrBusiness tinyint(3) unsigned DEFAULT NULL,   WaitingDuration smallint(6) DEFAULT '0',  EffectiveCallDuration int(11) DEFAULT NULL,  ComType tinyint(3) unsigned DEFAULT NULL,  CostInfo double DEFAULT NULL,  InitialDialledNumber varchar(30) DEFAULT NULL,  Carrier varchar(5) DEFAULT NULL,  UserToUserVolume smallint(6) DEFAULT '0',  StartDateTime datetime DEFAULT NULL,  Duration int(11) DEFAULT NULL,  RedirectedCallIndicator tinyint(3) unsigned DEFAULT NULL,  Subaddress varchar(20) DEFAULT NULL,  HighLevelComp tinyint(3) unsigned DEFAULT NULL,  CostType tinyint(3) unsigned DEFAULT NULL,  TrunkIdentity smallint(6) DEFAULT NULL,  SpecificChargeInfo char(7) DEFAULT NULL,  BearerCapability tinyint(3) unsigned DEFAULT NULL,  DataVolume int(11) DEFAULT NULL,  AdditionalEntityId int(11) DEFAULT NULL,  FirstCarrierCost double NOT NULL,  FirstCarrierCostT double DEFAULT NULL,  SecondCarrierCost double NOT NULL,  SecondCarrierCostT double DEFAULT NULL,  FacilityCost double NOT NULL,  FacilityCostT double DEFAULT NULL,  FacturedCost double DEFAULT NULL,  FacturedCostT double DEFAULT NULL,  SubscriptionCost double NOT NULL DEFAULT '0',  SubscriptionCostT double DEFAULT NULL,  FirstCarrierId int(11) DEFAULT NULL,  SecondCarrierId int(11) DEFAULT NULL,  FirstCarrierDirectionId int(11) DEFAULT NULL,  SecondCarrierDirectionId int(11) DEFAULT NULL,  FirstCarrierCcnId int(11) DEFAULT NULL,  SecondCarrierCcnId int(11) DEFAULT NULL,  ActingExtensionNumber varchar(30) DEFAULT NULL,  TransitTrunkGroupIdentity varchar(5) DEFAULT NULL,  NodeTimeOffset smallint(6) DEFAULT NULL,  ExternFacilities binary(5) DEFAULT NULL,  InternFacilities binary(5) DEFAULT NULL,  TicketOrigin tinyint(3) unsigned DEFAULT '0',  TimeDlt int(11) DEFAULT NULL,  PRIMARY KEY (TicketId),  UNIQUE KEY IX_Ticket (TicketId),  KEY IX2_Ticket (EntityId),  KEY IX3_Ticket (InitialStartDateTime),  KEY IX4_Ticket (StartDateTime))");

  CHECK_STMT_RC(Stmt, SQLExecDirectW(Stmt, CW("SET SQL_MODE='ANSI_QUOTES'"), SQL_NTS));
  CHECK_STMT_RC(Stmt, SQLExecDirectW(Stmt, CW("DROP TABLE IF EXISTS cono1"), SQL_NTS));
  CHECK_STMT_RC(Stmt, SQLExecDirectW(Stmt, create_table, SQL_NTS));

  ret= SQLColumnsW(Stmt, NULL, 0, NULL, 0, CW("cono1"), SQL_NTS, NULL, 0);
  if (!SQL_SUCCEEDED(ret))
    return FAIL;

  SQLRowCount(Stmt, &rowCount);
  diag("row_count: %u", rowCount);

  CHECK_STMT_RC(Stmt, SQLExecDirectW(Stmt, CW("SET SQL_MODE=''"), SQL_NTS));

  ret= SQLColumnsW(Stmt, NULL, 0, NULL, 0, CW("cono1"), SQL_NTS, NULL, 0);
  if (!SQL_SUCCEEDED(ret))
    return FAIL;

  SQLRowCount(Stmt, &rowCount);
  diag("row_count: %u", rowCount);

  return OK;
}

ODBC_TEST(test_count)
{
  SQLWCHAR columnname[64];
  SQLSMALLINT columnlength, datatype, digits, nullable;
  SQLULEN columnsize;
  SQLRETURN rc;
 
  /* Strange test */
  rc= SQLExecDirectW(Stmt, CW("DROP TABLE IF EXISTS test_count"), SQL_NTS);
  rc= SQLExecDirectW(Stmt, CW("CREATE TABLE test_count (a int)"), SQL_NTS);
  rc= SQLExecDirectW(Stmt, CW("INSERT INTO test_count VALUES (1),(2)"), SQL_NTS);
  rc= SQLExecDirectW(Stmt, CW("SELECT count(*) RELEATED FROM test_count"), SQL_NTS);

  SQLBindCol(Stmt, 1, SQL_C_LONG, &columnsize, sizeof(SQLINTEGER), NULL);
  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 1L));  
  SQLDescribeColW(Stmt,1, columnname, 64, &columnlength, &datatype, &columnsize, &digits, &nullable);

  wprintf(L"%s: %lu\n", columnname, (unsigned long)columnsize);

  return (OK);
}

ODBC_TEST(sqlconnect)
{
  HDBC hdbc1;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1,
                            wdsn, SQL_NTS,
                            wuid, SQL_NTS,
                            wpwd, SQL_NTS));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlprepare)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLINTEGER data;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];
  SQLLEN len;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1,
                            wdsn, SQL_NTS,
                            wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(Connection, SQLAllocStmt(hdbc1, &hstmt1));

  CHECK_STMT_RC(hstmt1, SQLPrepareW(hstmt1,
                                    WW("SELECT '\x30a1' FROM DUAL WHERE 1 = ?"),
                                    SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLBindParameter(hstmt1, 1, SQL_PARAM_INPUT, SQL_C_LONG,
                                   SQL_INTEGER, 0, 0, &data, 0, NULL));
  data= 0;
  CHECK_STMT_RC(hstmt1, SQLExecute(hstmt1));

  FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  data= 1;
  CHECK_STMT_RC(hstmt1, SQLExecute(hstmt1));
  CHECK_STMT_RC(hstmt1, SQLBindCol(hstmt1, 1, SQL_C_WCHAR, wbuff, sizeof(wbuff), &len));
  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));
  IS_WSTR(wbuff, W(L"\x30a1"), 1);
  wbuff[0]= (SQLWCHAR)0;
  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 1, MAX_ROW_DATA_LEN+1), W(L"\x30a1"), 1);

  FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

  /*
    Some driver managers (like iODBC) will always do the character conversion
    themselves.
  */
  if (!using_dm())
  {
    CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

    /* Now try ANSI SQLPrepare. */
    CHECK_STMT_RC(hstmt1, SQLPrepare(hstmt1,
      (SQLCHAR *)"SELECT 0xc3a3 FROM DUAL WHERE 1 = ?",
                               SQL_NTS));

    data= 0;
    CHECK_STMT_RC(hstmt1, SQLExecute(hstmt1));

    FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

    data= 1;
    CHECK_STMT_RC(hstmt1, SQLExecute(hstmt1));

    CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));

    IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 1, MAX_ROW_DATA_LEN+1), L"\x00e3", 1);

    FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");
  }

  CHECK_STMT_RC(Stmt, SQLFreeStmt(hstmt1, SQL_DROP));

  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


/**
  Test calling SQLPrepareW() on an ANSI connection. Only tested when
  we're not using a driver manager, otherwise the driver manager does
  Unicode to ANSI translations.
*/
ODBC_TEST(sqlprepare_ansi)
{
  SQLINTEGER data;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];

 if (using_dm())
  skip("not relevant when using driver manager");

  /* Now try SQLPrepareW with an ANSI connection. */
  CHECK_STMT_RC(Stmt, SQLPrepareW(Stmt,
                             W(L"SELECT '\x00e3' FROM DUAL WHERE 1 = ?"),
                             SQL_NTS));

  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG,
                                  SQL_INTEGER, 0, 0, &data, 0, NULL));
  data= 0;
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));

  FAIL_IF(SQLFetch(Stmt)!= SQL_NO_DATA_FOUND, "eof expected");

  data= 1;
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));

  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));

  IS_WSTR(my_fetch_wstr(Stmt, wbuff, 1, MAX_ROW_DATA_LEN+1), L"\x00e3", 1);

  FAIL_IF(SQLFetch(Stmt)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  /* Now try SQLPrepareW with a character that doesn't translate. */
  FAIL_IF(SQLPrepareW(Stmt,  W(L"SELECT '\x30a1' FROM DUAL WHERE 1 = ?"), SQL_NTS) != SQL_ERROR, "Error expected");
              
  CHECK_SQLSTATE(Stmt, "22018");

  return OK;
}


ODBC_TEST(sqlchar)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLCHAR data[]= "S\xc3\xA3o Paolo", buff[30];
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN + 1];
  SQLWCHAR wcdata[]={'S', 0x00e3, 'o', ' ', 'P', 'a', 'o', 'l', 'o'};

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1,
    wdsn, SQL_NTS,
    wuid, SQL_NTS,
    wpwd, SQL_NTS));
  CHECK_DBC_RC(Connection, SQLAllocStmt(hdbc1, &hstmt1));

  CHECK_STMT_RC(hstmt1, SQLPrepareW(hstmt1, W(L"SELECT ? FROM DUAL"), SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLBindParameter(hstmt1, 1, SQL_PARAM_INPUT, SQL_C_CHAR,
    SQL_WVARCHAR, 0, 0, data, sizeof(data),
    NULL));
  CHECK_STMT_RC(hstmt1, SQLExecute(hstmt1));

  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));
  IS_STR(my_fetch_str(hstmt1, buff, 1), data, sizeof(data));

  FAIL_IF(SQLFetch(hstmt1) != SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  /* Do it again so we can try as SQLWCHAR */
  CHECK_STMT_RC(hstmt1, SQLExecute(hstmt1));
  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 1, MAX_ROW_DATA_LEN + 1), wcdata, 9);

  FAIL_IF(SQLFetch(hstmt1) != SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
// This check creates lots of noise with valgrind from inside unixODBC
#ifndef __has_feature
#  define __has_feature(x) 0
#endif
#ifndef MEMCHECK_SKIP_TEST
  // We probably could do that in driver as well, TODO: but do we really need
  if (using_dm())
  {
#if defined(__clang__) && __has_feature(memory_sanitizer)
    diag("Skipping invalid-handle check under MSan");
#else
    is_num(SQLFreeHandle(SQL_HANDLE_STMT, hstmt1), SQL_INVALID_HANDLE);
#endif
  }
#endif
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqldriverconnect)
{
  HDBC        hdbc1;
  HSTMT       hstmt1;
  wchar_t     conn_in[512];
  wchar_t     dummy[256];
  SQLWCHAR    conn_out[1024];
  SQLSMALLINT conn_out_len;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));

  *conn_in = L'\0';
  wcscat(conn_in, L"DRIVER=");
  mbstowcs(dummy, (char*)my_drivername, sizeof(dummy) / sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";UID=");
  mbstowcs(dummy, (char*)my_uid, sizeof(dummy) / sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";PWD=");
  mbstowcs(dummy, (char*)my_pwd, sizeof(dummy) / sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";DATABASE=");
  mbstowcs(dummy, (char*)my_schema, sizeof(dummy) / sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";SERVER=");
  mbstowcs(dummy, (char*)my_servername, sizeof(dummy) / sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";");
  mbstowcs(dummy, (char*)ma_strport, sizeof(dummy) / sizeof(wchar_t));
  wcscat(conn_in, dummy);
  if (strlen(add_connstr) > 0)
  {
    wcscat(conn_in, L";");
    mbstowcs(dummy, (char*)add_connstr, sizeof(dummy) / sizeof(wchar_t));
    wcscat(conn_in, dummy);
  }

  CHECK_DBC_RC(hdbc1, SQLDriverConnectW(hdbc1, NULL, W(conn_in),
                                  (SQLSMALLINT)wcslen(conn_in), conn_out, sizeof(conn_out),
                                  &conn_out_len, SQL_DRIVER_NOPROMPT));

  CHECK_DBC_RC(Connection, SQLAllocStmt(hdbc1, &hstmt1));

  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1, CW("SELECT 1234"), SQL_NTS));
  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));
  is_num(my_fetch_int(hstmt1, 1), 1234);

  CHECK_STMT_RC(Stmt, SQLFreeStmt(hstmt1, SQL_DROP));

  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}

/* Cobvers also ODBC-502 in its SQLNativeSqlW part */
ODBC_TEST(sqlnativesql)
{
  HDBC        hdbc1;
  SQLWCHAR    out[128];
  wchar_t     in[]= L"SELECT * FROM sanja";
  SQLWCHAR    withFakeSurrogate[]= { 'S','E','L','E','C','T',' '
    ,0x8fd9,'\0'/*This should be the end. Padding it with couple of SQLWCHARs*/, ' ', '\0'},
    withSurrogate[]= { 'S','E','L','E','C','T',' ', 0xd83d, 0xde00, '\0' };

  SQLINTEGER  len;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1,
                            wdsn, SQL_NTS,
                            wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  /* According to https://support.microsoft.com/en-us/kb/294169 out buffer length parameter is in chars, not in bytes */
  CHECK_DBC_RC(hdbc1, SQLNativeSqlW(hdbc1, W(in), SQL_NTS, out, sizeof(out)/sizeof(SQLWCHAR), &len));
  is_num(len, sizeof(in) / sizeof(wchar_t) - 1);
  IS_WSTR(sqlwchar_to_wchar_t(out), in, sizeof(in) / sizeof(wchar_t) - 1);

  CHECK_DBC_RC(hdbc1, SQLNativeSqlW(hdbc1, W(in), SQL_NTS, out, 8, &len));
  is_num(len, sizeof(in) / sizeof(wchar_t) - 1);
  IS_WSTR(sqlwchar_to_wchar_t(out), in, 7);
  IS(out[7] == 0);

  CHECK_DBC_RC(hdbc1, SQLNativeSqlW(hdbc1, withFakeSurrogate, SQL_NTS, out, sizeof(out)/sizeof(SQLWCHAR), &len));
  is_num(len, 8);
  IS_WSTR(withFakeSurrogate, out, len);
  is_num(out[len], 0);

  CHECK_DBC_RC(hdbc1, SQLNativeSqlW(hdbc1, withSurrogate, SQL_NTS, out, sizeof(out) / sizeof(SQLWCHAR), &len));
  is_num(len, 9);
  IS_WSTR(withSurrogate, out, len);
  is_num(out[len], 0);

  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlsetcursorname)
{
  HSTMT   hstmt_pos;
  SQLLEN  nRowCount;
  SQLCHAR data[10];

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS my_demo_cursor");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE my_demo_cursor (id INT, name VARCHAR(20))");
  OK_SIMPLE_STMT(Stmt, "INSERT INTO my_demo_cursor VALUES (0,'MySQL0'),(1,'MySQL1'),"
         "(2,'MySQL2'),(3,'MySQL3'),(4,'MySQL4')");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(wStmt, SQLSetStmtAttrW(wStmt, SQL_ATTR_CURSOR_TYPE,
                                  (SQLPOINTER)SQL_CURSOR_DYNAMIC, 0));

  CHECK_STMT_RC(wStmt, SQLSetCursorNameW(wStmt, WW("a\x00e3b"), SQL_NTS));

  /* Open the resultset of table 'my_demo_cursor' */
  OK_SIMPLE_STMT(wStmt, "SELECT * FROM my_demo_cursor");

  /* goto the last row */
  CHECK_STMT_RC(wStmt, SQLFetchScroll(wStmt, SQL_FETCH_LAST, 1L));

  /* create new statement handle */
  CHECK_DBC_RC(wConnection, SQLAllocHandle(SQL_HANDLE_STMT, wConnection, &hstmt_pos));

  /* now update the name field to 'updated' using positioned cursor */
  CHECK_STMT_RC(hstmt_pos,
          SQLExecDirectW(hstmt_pos,
                         W(L"UPDATE my_demo_cursor SET name='updated' "
                           L"WHERE CURRENT OF a\x00e3b"), SQL_NTS));

  CHECK_STMT_RC(hstmt_pos, SQLRowCount(hstmt_pos, &nRowCount));
  is_num(nRowCount, 1);

  CHECK_STMT_RC(hstmt_pos, SQLFreeStmt(hstmt_pos, SQL_CLOSE));
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  /* Now delete 2nd row */
  OK_SIMPLE_STMT(wStmt, "SELECT * FROM my_demo_cursor");

  /* goto the second row */
  CHECK_STMT_RC(wStmt, SQLFetchScroll(wStmt, SQL_FETCH_ABSOLUTE, 2L));

  /* now delete the current row */
  CHECK_STMT_RC(hstmt_pos,
          SQLExecDirectW(hstmt_pos,
                           W(L"DELETE FROM my_demo_cursor "
                             L"WHERE CURRENT OF a\x00e3b"), SQL_NTS));

  CHECK_STMT_RC(hstmt_pos, SQLRowCount(hstmt_pos, &nRowCount));
  is_num(nRowCount, 1);

  /* free the statement cursor */
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  /* Free the statement 'hstmt_pos' */
  CHECK_STMT_RC(hstmt_pos, SQLFreeHandle(SQL_HANDLE_STMT, hstmt_pos));

  /* Now fetch and verify the data */
  OK_SIMPLE_STMT(wStmt, "SELECT * FROM my_demo_cursor");

  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
  is_num(my_fetch_int(wStmt, 1), 0);
  IS_STR(my_fetch_str(wStmt, data, 2), "MySQL0", 6);

  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
  is_num(my_fetch_int(wStmt, 1), 2);
  IS_STR(my_fetch_str(wStmt, data, 2), "MySQL2", 6);

  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
  is_num(my_fetch_int(wStmt, 1), 3);
  IS_STR(my_fetch_str(wStmt, data, 2), "MySQL3", 6);

  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
  is_num(my_fetch_int(wStmt, 1), 4);
  IS_STR(my_fetch_str(wStmt, data, 2), "updated", 7);

  FAIL_IF(SQLFetch(wStmt)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS my_demo_cursor");

  return OK;
}


ODBC_TEST(sqlgetcursorname)
{
  SQLRETURN rc;
  HDBC hdbc1;
  SQLHSTMT hstmt1,hstmt2,hstmt3;
  SQLWCHAR curname[50];
  SQLSMALLINT nlen;


  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));
  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt2));
  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt3));

  rc= SQLGetCursorNameW(hstmt1, curname, 50, &nlen);
  if (SQL_SUCCEEDED(rc))
  {
    is_num(nlen, 8);
    IS_WSTR(curname, CW("SQL_CUR0"), 8);

    CHECK_STMT_RC(hstmt3,  SQLGetCursorNameW(hstmt3, curname, 50, &nlen));

    FAIL_IF(SQLGetCursorNameW(hstmt1, curname, 4, &nlen) !=
                SQL_SUCCESS_WITH_INFO, "SUCCESS_WITH_INFO expected");
    is_num(nlen, 8);
    IS_WSTR(curname, CW("SQL"), 4);

    FAIL_IF(SQLGetCursorNameW(hstmt1, curname, 0, &nlen) !=
                SQL_SUCCESS_WITH_INFO, "SUCCESS_WITH_INFO expected");
    //rc = SQLGetCursorNameW(hstmt1, curname, 0, &nlen);
    //mystmt_err(hstmt1,rc == SQL_SUCCESS_WITH_INFO, rc);
    is_num(nlen, 8);

    FAIL_IF(SQLGetCursorNameW(hstmt1, curname, 8, &nlen) !=
                SQL_SUCCESS_WITH_INFO, "SUCCESS_WITH_INFO expected");
    is_num(nlen, 8);
    IS_WSTR(curname, CW("SQL_CUR"), 8);

    CHECK_STMT_RC(hstmt1, SQLGetCursorNameW(hstmt1, curname, 9, &nlen));
    is_num(nlen, 8);
    IS_WSTR(curname, CW("SQL_CUR0"), 8);
  }

  CHECK_STMT_RC(hstmt1,  SQLSetCursorNameW(hstmt1, CW("venucur123"), 7));

  CHECK_STMT_RC(hstmt1,  SQLGetCursorNameW(hstmt1, curname, 8, &nlen));
  is_num(nlen, 7);
  IS_WSTR(curname, CW("venucur"), 8);

  CHECK_STMT_RC(hstmt3, SQLFreeStmt(hstmt3, SQL_DROP));
  CHECK_STMT_RC(hstmt2, SQLFreeStmt(hstmt2, SQL_DROP));
  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));

  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlcolattribute)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];
  SQLSMALLINT len;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS t_colattrib");
  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1,
                                 W(L"CREATE TABLE t_colattrib (a\x00E3g INT)"),
                                 SQL_NTS));

  OK_SIMPLE_STMT(hstmt1, "SELECT * FROM t_colattrib AS b");

  CHECK_STMT_RC(hstmt1, SQLColAttributeW(hstmt1, 1, SQL_DESC_NAME,
                                   wbuff, sizeof(wbuff), &len, NULL));
  is_num(len, 3 * sizeof(SQLWCHAR));
  IS_WSTR(wbuff, W(L"a\x00e3g"), 4);

  FAIL_IF(SQLColAttributeW(hstmt1, 1, SQL_DESC_BASE_TABLE_NAME,
                                       wbuff, 5 * sizeof(SQLWCHAR), &len, NULL) != SQL_SUCCESS_WITH_INFO, "Expected success_with_info");
  is_num(len, 11 * sizeof(SQLWCHAR));
  IS_WSTR(wbuff, CW("t_co"), 5);

  CHECK_STMT_RC(hstmt1, SQLColAttributeW(hstmt1, 1, SQL_DESC_TYPE_NAME,
                                   wbuff, sizeof(wbuff), &len, NULL));
  is_num(len, 7 * sizeof(SQLWCHAR));
  IS_WSTR(wbuff, CW("integer"), 8);

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS t_colattrib");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqldescribecol)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];
  SQLSMALLINT len;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS t_desc");
  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1,
                                 W(L"CREATE TABLE t_desc (a\x00e3g INT)"),
                                 SQL_NTS));

  OK_SIMPLE_STMT(hstmt1, "SELECT * FROM t_desc");

  CHECK_STMT_RC(hstmt1, SQLDescribeColW(hstmt1, 1, wbuff,
                                  sizeof(wbuff) / sizeof(wbuff[0]), &len,
                                  NULL, NULL, NULL, NULL));
  is_num(len, 3);
  IS_WSTR(wbuff, W(L"a\x00e3g"), 4);

  FAIL_IF(SQLDescribeColW(hstmt1, 1, wbuff, 3, &len,
                                      NULL, NULL, NULL, NULL) != SQL_SUCCESS_WITH_INFO, "Expected SQL_SUCCESS_WITH_INFO");
  is_num(len, 3);
  IS_WSTR(wbuff, W(L"a\x00e3"), 3);

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS t_desc");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlgetconnectattr)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];
  SQLINTEGER len;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));
  /* Since we use SQLConnectW here, there is the chance that my_schema/wschema is different from the one defined in the my_dsn/wdsn */
  CHECK_STMT_RC(hstmt1, SQLSetConnectAttrW(hdbc1, SQL_ATTR_CURRENT_CATALOG, wschema, SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLGetConnectAttrW(hdbc1, SQL_ATTR_CURRENT_CATALOG, wbuff,
                                     sizeof(wbuff), &len));
  /* Since we use SQLConnectW here, there is the chance that my_schema/wschema is different from the one defined in the */
  is_num(len, SqlwcsLen(wschema) * sizeof(SQLWCHAR));
  IS_WSTR(wbuff, wschema, len/sizeof(SQLWCHAR) + 1);

  FAIL_IF(SQLGetConnectAttrW(hdbc1, SQL_ATTR_CURRENT_CATALOG,
                                         wbuff, 3 * sizeof(SQLWCHAR), &len) != SQL_SUCCESS_WITH_INFO, "expected SUCCESS_WITH_INFO");
  is_num(len, SqlwcsLen(wschema) * sizeof(SQLWCHAR));
  /* Comparing 2 chars */
  IS_WSTR(wbuff, wschema, 2);
  /* And verifying that 3rd char is terminating NULL */
  is_num(wbuff[2], 0);

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlgetdiagrec)
{
  SQLWCHAR   sqlstate[6]= {0};
  SQLWCHAR   message[255]= {0};
  SQLINTEGER native_err= 0;
  SQLSMALLINT msglen= 0;
  HDBC hdbc1;
  HSTMT hstmt1;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));


  FAIL_IF(SQLExecDirect(hstmt1, (SQLCHAR*)"DROP TABLE t_odbc3_non_existent_table", SQL_NTS) != SQL_ERROR, "error expected");

#if UNIXODBC_BUG_FIXED
  /*
   This should report no data found, but unixODBC doesn't even pass this
   down to the driver.
  */
  FAIL_IF(SQLGetDiagRecW(SQL_HANDLE_STMT, hstmt1, 2, sqlstate,
                                     &native_err, message, 0, &msglen),
              SQL_NO_DATA_FOUND);
#endif

  CHECK_STMT_RC(Stmt, SQLGetDiagRecW(SQL_HANDLE_STMT, hstmt1, 1, sqlstate,
                                &native_err, message, 255, &msglen));
  diag("%s %s", sqlstate, message);

  /* it has to comply to the bugfix for bug 14285620  */
  FAIL_IF(SQLGetDiagRecW(SQL_HANDLE_STMT, hstmt1, 1, sqlstate,
                                     &native_err, message, 0, &msglen) != SQL_SUCCESS, "success expected");

  FAIL_IF(SQLGetDiagRecW(SQL_HANDLE_STMT, hstmt1, 1, sqlstate,
                                     &native_err, message, 10, &msglen) != SQL_SUCCESS_WITH_INFO, "success with info expected");

  FAIL_IF(SQLGetDiagRecW(SQL_HANDLE_STMT, hstmt1, 1, sqlstate,
                                     &native_err, message, -1, &msglen) != SQL_ERROR, "Error expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlgetdiagfield)
{
  SQLWCHAR   message[255]= {0};
  SQLSMALLINT len;
  SQLINTEGER data;
  HDBC hdbc1;
  HSTMT hstmt1;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));


  FAIL_IF(SQLExecDirect(hstmt1, (SQLCHAR*)"DROP TABLE t_odbc3_non_existent_table", SQL_NTS) != SQL_ERROR, "Error expected");

  CHECK_STMT_RC(Stmt, SQLGetDiagFieldW(SQL_HANDLE_STMT, hstmt1, 0,
                                  SQL_DIAG_NUMBER, &data, 0, NULL));
  is_num(data, 1);

  CHECK_STMT_RC(Stmt, SQLGetDiagFieldW(SQL_HANDLE_STMT, hstmt1, 1,
                                  SQL_DIAG_CLASS_ORIGIN, message,
                                  sizeof(message), &len));
  is_num(len, 8 * sizeof(SQLWCHAR));
  IS_WSTR(message, CW("ISO 9075"), 9);

  FAIL_IF(SQLGetDiagFieldW(SQL_HANDLE_STMT, hstmt1, 1,
                                      SQL_DIAG_SQLSTATE, message,
                                      4 * sizeof(SQLWCHAR), &len) != SQL_SUCCESS_WITH_INFO, "SUCCESS_W_I expected");
  is_num(len, 5 * sizeof(SQLWCHAR));
  IS_WSTR(message, CW("42S"), 4);

  CHECK_STMT_RC(Stmt, SQLGetDiagFieldW(SQL_HANDLE_STMT, hstmt1, 1,
                                  SQL_DIAG_SUBCLASS_ORIGIN, message,
                                  sizeof(message), &len));
  is_num(len, 8 * sizeof(SQLWCHAR));
  IS_WSTR(message, CW("ODBC 3.0"), 9);

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlcolumns)
{
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN + 1];

  OK_SIMPLE_STMT(wStmt, "DROP TABLE IF EXISTS t_columns");
  CHECK_STMT_RC(wStmt, SQLExecDirectW(wStmt,
    W(L"CREATE TABLE t_columns (a\x00e3g INT)"),
    SQL_NTS));

  CHECK_STMT_RC(wStmt, SQLColumnsW(wStmt, wschema, SQL_NTS, NULL, 0,
    CW("t_columns"), SQL_NTS,
    W(L"a\x00e3g"), SQL_NTS));

  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));

  IS_WSTR(my_fetch_wstr(wStmt, wbuff, 4, MAX_ROW_DATA_LEN + 1), W(L"a\x00e3g"), 4);

  FAIL_IF(SQLFetch(wStmt) != SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  OK_SIMPLE_STMT(wStmt, "DROP TABLE IF EXISTS t_columns");

  return OK;
}


ODBC_TEST(sqltables)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1,
                                 W(L"DROP TABLE IF EXISTS t_a\x00e3g"),
                                 SQL_NTS));
  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1,
                                 W(L"CREATE TABLE t_a\x00e3g (a INT)"),
                                 SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLTablesW(hstmt1, NULL, 0, NULL, 0,
                             W(L"t_a\x00e3g"), SQL_NTS,
                             NULL, 0));

  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 3, MAX_ROW_DATA_LEN+1), W(L"t_a\x00e3g"), 6);

  FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1,
                                 W(L"DROP TABLE IF EXISTS t_a\x00e3g"),
                                 SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlspecialcolumns)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS t_spec");
  CHECK_STMT_RC(hstmt1,
          SQLExecDirectW(hstmt1,
                         W(L"CREATE TABLE t_spec (a\x00e3g INT PRIMARY KEY)"),
                         SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLSpecialColumnsW(hstmt1, SQL_BEST_ROWID, NULL, 0, NULL, 0,
                             W(L"t_spec"), SQL_NTS, SQL_SCOPE_SESSION,
                             SQL_NULLABLE));

  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 2, MAX_ROW_DATA_LEN+1), W(L"a\x00e3g"), 4);

  FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS t_spec");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlforeignkeys)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];

  /** @todo re-enable this test when I_S based SQLForeignKeys is done. */


  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  CHECK_STMT_RC(hstmt1,
          SQLExecDirectW(hstmt1,
                         W(L"DROP TABLE IF EXISTS t_fk_\x00e5, t_fk_\x00e3"),
                         SQL_NTS));
  CHECK_STMT_RC(hstmt1,
          SQLExecDirectW(hstmt1,
                         W(L"CREATE TABLE t_fk_\x00e3 (a INT PRIMARY KEY) "
                           L"ENGINE=InnoDB"), SQL_NTS));
  CHECK_STMT_RC(hstmt1,
          SQLExecDirectW(hstmt1,
                         W(L"CREATE TABLE t_fk_\x00e5 (b INT, parent_id INT,"
                         L"                       FOREIGN KEY (parent_id)"
                         L"                        REFERENCES"
                         L"                          t_fk_\x00e3(a)"
                         L"                        ON DELETE SET NULL)"
                         L" ENGINE=InnoDB"), SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLForeignKeysW(hstmt1, NULL, 0, NULL, 0, NULL, 0, NULL, 0,
                                  NULL, 0, W(L"t_fk_\x00e5"), SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));
  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 3, MAX_ROW_DATA_LEN+1), W(L"t_fk_\x00e3"), 7);
  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 4, MAX_ROW_DATA_LEN+1), W(L"a"), 2);
  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 7, MAX_ROW_DATA_LEN+1), W(L"t_fk_\x00e5"), 7);
  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 8, MAX_ROW_DATA_LEN+1), W(L"parent_id"), 10);

  FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  CHECK_STMT_RC(hstmt1,
          SQLExecDirectW(hstmt1,
                         W(L"DROP TABLE IF EXISTS t_fk_\x00e5, t_fk_\x00e3"),
                         SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlprimarykeys)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1, W(L"DROP TABLE IF EXISTS t_a\x00e3g"),
                                 SQL_NTS));
  CHECK_STMT_RC(hstmt1,
          SQLExecDirectW(hstmt1,
                         W(L"CREATE TABLE t_a\x00e3g (a INT PRIMARY KEY)"),
                         SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLPrimaryKeysW(hstmt1, NULL, 0, NULL, 0,
                                  W(L"t_a\x00e3g"), SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 3, MAX_ROW_DATA_LEN+1), W(L"t_a\x00e3g"), 6);

  FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1, W(L"DROP TABLE IF EXISTS t_a\x00e3g"),
                                 SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


ODBC_TEST(sqlstatistics)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];
  SQLWCHAR table[]= {'t', 'a', '\x00e3', 'g', '\0'};

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1,
                                 W(L"DROP TABLE IF EXISTS t_a\x00e3g"),
                                 SQL_NTS));
  CHECK_STMT_RC(hstmt1,
          SQLExecDirectW(hstmt1,
                         W(L"CREATE TABLE t_a\x00e3g (a INT PRIMARY KEY)"),
                         SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLStatisticsW(hstmt1, NULL, 0, NULL, 0,
                                 W(L"t_a\x00e3g"), SQL_NTS,
                                 SQL_INDEX_UNIQUE, SQL_QUICK));

  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 3, MAX_ROW_DATA_LEN+1), W(L"t_a\x00e3g"), 6);

  FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1,
                                 W(L"DROP TABLE IF EXISTS t_a\x00e3g"),
                                 SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


/**
 Bug #32161: SQLDescribeColW returns UTF-8 column as SQL_VARCHAR instead of
 SQL_WVARCHAR
*/
ODBC_TEST(t_bug32161)
{
  HDBC hdbc1;
  HSTMT hstmt1;
  SQLWCHAR wbuff[MAX_ROW_DATA_LEN+1];
  SQLSMALLINT nlen;
  SQLSMALLINT ctype;

  CHECK_ENV_RC(Env, SQLAllocConnect(Env, &hdbc1));
  CHECK_DBC_RC(hdbc1, SQLConnectW(hdbc1, wdsn, SQL_NTS, wuid, SQL_NTS,
                            wpwd, SQL_NTS));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS t_bug32161");
  OK_SIMPLE_STMT(hstmt1, "CREATE TABLE t_bug32161 ("
                 "col1 varchar(32),"
                 "col2 char(32),"
                 "col3 tinytext,"
                 "col4 mediumtext,"
                 "col5 text,"
                 "col6 longtext"
                 ") DEFAULT CHARSET=utf8");

  /* Greek word PSARO - FISH */
  CHECK_STMT_RC(hstmt1,
          SQLExecDirectW(hstmt1,
                         W(L"INSERT INTO t_bug32161 VALUES ("
                         L"\"\x03A8\x0391\x03A1\x039F 1\","
                         L"\"\x03A8\x0391\x03A1\x039F 2\","
                         L"\"\x03A8\x0391\x03A1\x039F 3\","
                         L"\"\x03A8\x0391\x03A1\x039F 4\","
                         L"\"\x03A8\x0391\x03A1\x039F 5\","
                         L"\"\x03A8\x0391\x03A1\x039F 6\")"),
                         SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));
  OK_SIMPLE_STMT(hstmt1, "SELECT * FROM t_bug32161");
  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 1, MAX_ROW_DATA_LEN+1), W(L"\x03A8\x0391\x03A1\x039F 1"), 4);
  CHECK_STMT_RC(hstmt1, SQLDescribeColW(hstmt1, 1, wbuff, MAX_ROW_DATA_LEN, &nlen,
                                  &ctype, NULL, NULL, NULL));
  is_num(ctype, SQL_WVARCHAR);

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 2, MAX_ROW_DATA_LEN+1), W(L"\x03A8\x0391\x03A1\x039F 2"), 4);
  CHECK_STMT_RC(hstmt1, SQLDescribeColW(hstmt1, 2, wbuff, MAX_ROW_DATA_LEN, &nlen,
                                  &ctype, NULL, NULL, NULL));
  is_num(ctype, SQL_WCHAR);

  /* All further calls of SQLDescribeColW should return SQL_WLONGVARCHAR */
  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 3, MAX_ROW_DATA_LEN+1), W(L"\x03A8\x0391\x03A1\x039F 3"), 4);
  CHECK_STMT_RC(hstmt1, SQLDescribeColW(hstmt1, 3, wbuff, MAX_ROW_DATA_LEN, &nlen,
                                  &ctype, NULL, NULL, NULL));
  is_num(ctype, SQL_WLONGVARCHAR);

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 4, MAX_ROW_DATA_LEN+1), W(L"\x03A8\x0391\x03A1\x039F 4"), 4);
  CHECK_STMT_RC(hstmt1, SQLDescribeColW(hstmt1, 4, wbuff, MAX_ROW_DATA_LEN, &nlen,
                                  &ctype, NULL, NULL, NULL));
  is_num(ctype, SQL_WLONGVARCHAR);

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 5, MAX_ROW_DATA_LEN+1), W(L"\x03A8\x0391\x03A1\x039F 5"), 4);
  CHECK_STMT_RC(hstmt1, SQLDescribeColW(hstmt1, 5, wbuff, MAX_ROW_DATA_LEN, &nlen,
                                  &ctype, NULL, NULL, NULL));
  is_num(ctype, SQL_WLONGVARCHAR);

  IS_WSTR(my_fetch_wstr(hstmt1, wbuff, 6, MAX_ROW_DATA_LEN+1), W(L"\x03A8\x0391\x03A1\x039F 6"), 4);
  CHECK_STMT_RC(hstmt1, SQLDescribeColW(hstmt1, 6, wbuff, MAX_ROW_DATA_LEN, &nlen,
                                  &ctype, NULL, NULL, NULL));
  is_num(ctype, SQL_WLONGVARCHAR);

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));
  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS t_bug32161");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}


/*
  Bug#34672 - Unable to insert surrogate pairs into or fetch surrogate pairs
              from unicode column
*/
ODBC_TEST(t_bug34672)
{
  SQLWCHAR   chars[3];
  SQLINTEGER inchars, i;
  SQLWCHAR   result[3];
  SQLLEN     reslen;
  SQLHDBC    hdbc1;
  SQLHSTMT   Stmt1;

  AllocEnvConn(&Env, &hdbc1);
  Stmt1= ConnectWithCharset(&hdbc1, "utf8mb4", NULL); /* For connection charset we need something, that has representation for those characters */

  if (sizeof(SQLWCHAR) == 2)
  {
    chars[0]= 0xd802;
    chars[1]= 0xdc60;
    chars[2]= 0;
    inchars= 2;
  }
  else
  {
    chars[0]= (SQLWCHAR) 0x10860;
    chars[1]= 0;
    inchars= 1;
  }

  CHECK_STMT_RC(Stmt1, SQLBindParameter(Stmt1, 1, SQL_PARAM_INPUT, SQL_C_WCHAR,
                                  SQL_WCHAR, 0, 0, chars,
                                  inchars * sizeof(SQLWCHAR), NULL));

  CHECK_STMT_RC(Stmt1, SQLExecDirectW(Stmt1, CW("SELECT ? FROM DUAL"), SQL_NTS));
  CHECK_STMT_RC(Stmt1, SQLFetch(Stmt1));
  CHECK_STMT_RC(Stmt1, SQLGetData(Stmt1, 1, SQL_C_WCHAR, result,
                            sizeof(result), &reslen));
  is_num(result[iOdbc() ? 1 : 2], 0);
  for (i= 0; i < inchars; ++i)
  {
    is_num(result[i], chars[i]);
  }

  is_num(reslen, inchars * sizeof(SQLWCHAR));

  CHECK_STMT_RC(Stmt1, SQLFreeStmt(Stmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));

  return OK;
}

/*
Bug#28168 odbc, non 7-bit password, connection failed
*/
ODBC_TEST(t_bug28168)
{
  SQLHANDLE hdbc1, hdbc2;
  SQLHANDLE hstmt1;

  wchar_t conn_in[512]= {0}, work_conn_in[512]= {0};
  wchar_t dummy[256]= {0};
  wchar_t *wstr;
  SQLWCHAR errmsgtxt[256]= {0}, sqlstate[6]= {0};
  SQLWCHAR *grantQuery= W(L"GRANT ALL ON t_bug28168 to "
    L"'\x03A8\x0391\x03A1\x039F uid'@"
    L"localhost identified by "
    L"'\x03A8\x0391\x03A1\x039F pWd@2019'");
  SQLWCHAR *grantQuery2= W(L"GRANT ALL ON t_bug28168 to "
    L"'\x03A8\x0391\x03A1\x039F uid'@"
    L"'%' identified by "
    L"'\x03A8\x0391\x03A1\x039F pWd@2019'");
  SQLSMALLINT errmsglen;
  SQLINTEGER native_error= 0;

  SKIPIF(IsMaxScale || IsSkySqlHa, "Doesn't make sense with Maxscale, as we kill connection from MaxScale to one of servers, and our connection to MaxScale persists");
  SKIPIF(IsMysql, "MySQL does not support the syntax used in this test");
  /* Create tables to give permissions */
  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bug28168");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_bug28168 (x int)");

  *work_conn_in= L'\0';
  wcscat(work_conn_in, L"DSN=");
  mbstowcs(dummy, (char *)my_dsn, sizeof(dummy)/sizeof(wchar_t));
  wcscat(work_conn_in, dummy);
  wcscat(work_conn_in, L";UID=");
  mbstowcs(dummy, (char *)my_uid, sizeof(dummy)/sizeof(wchar_t));
  wcscat(work_conn_in, dummy);
  wcscat(work_conn_in, L";PWD=");
  mbstowcs(dummy, (char *)my_pwd, sizeof(dummy)/sizeof(wchar_t));
  wcscat(work_conn_in, dummy);

  CHECK_ENV_RC(Env, SQLAllocHandle(SQL_HANDLE_DBC, Env, &hdbc1));

  /* Connect using UTF8 as transport to avoid server bug with user names */
  CHECK_DBC_RC(hdbc1, SQLDriverConnectW(hdbc1, NULL, WL(work_conn_in, 
                                  (SQLSMALLINT)wcslen(work_conn_in)),
                                  (SQLSMALLINT)wcslen(work_conn_in), NULL, 0,
                                  0, SQL_DRIVER_NOPROMPT));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  /* 
    Grant for localhost and for all other hosts if the test server
    runs remotely
  */
  if (!SQL_SUCCEEDED(SQLExecDirectW(hstmt1, grantQuery, SQL_NTS)))
  {
    odbc_print_error(SQL_HANDLE_STMT, hstmt1);
    if (get_native_errcode(hstmt1) == 1142)
    {
      skip("Test user doesn't have enough privileges to run this test");
    }
    return FAIL;
  }
  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1, grantQuery2, SQL_NTS));
  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1, CW("FLUSH PRIVILEGES"), SQL_NTS));

  *conn_in= L'\0';
  wcscat(conn_in, L"DRIVER=");
  mbstowcs(dummy, (char *)my_drivername, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";UID=");
  wcscat(conn_in, L"{\x03A8\x0391\x03A1\x039F uid}");
  wcscat(conn_in, L";PWD=");
  wcscat(conn_in, L"{\x03A8\x0391\x03A1\x039F pWd@2019}");
  wcscat(conn_in, L";DATABASE=");
  mbstowcs(dummy, (char *)my_schema, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";SERVER=");
  mbstowcs(dummy, (char *)my_servername, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";");
  mbstowcs(dummy, (char *)ma_strport, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  if (strlen(add_connstr) > 0)
  {
    wcscat(conn_in, L";");
    mbstowcs(dummy, (char*)add_connstr, sizeof(dummy) / sizeof(wchar_t));
    wcscat(conn_in, dummy);
  }
  CHECK_ENV_RC(Env, SQLAllocHandle(SQL_HANDLE_DBC, Env, &hdbc2));
  CHECK_DBC_RC(hdbc2, SQLDriverConnectW(hdbc2, NULL, W(conn_in), SQL_NTS, NULL, 0,
    NULL, SQL_DRIVER_NOPROMPT));
  CHECK_DBC_RC(hdbc2, SQLDisconnect(hdbc2));

  /* we change the password in the connection string to test the error msg */
  wstr= wcsstr(conn_in, L" pWd@2019}") - 4;
  *wstr++= 'x';

  FAIL_IF(SQLDriverConnectW(hdbc2, NULL, W(conn_in), SQL_NTS,
                  (SQLWCHAR*)NULL, 0, NULL, SQL_DRIVER_NOPROMPT) != SQL_ERROR, "error expected");

  CHECK_DBC_RC(hdbc2, SQLGetDiagRecW(SQL_HANDLE_DBC, hdbc2, 1,
                               sqlstate, &native_error, errmsgtxt,
                               256 * sizeof(SQLWCHAR), &errmsglen));
  CHECK_DBC_RC(hdbc2, SQLFreeHandle(SQL_HANDLE_DBC, hdbc2));

  /* 
    The returned error message has to contain the substring
    with the username
  */
   wstr= sqlwchar_to_wchar_t(errmsgtxt);
   IS(wcsstr(wstr,  
             L"Access denied for user '\x03A8\x0391\x03A1\x039F uid'@") != NULL);
  CHECK_STMT_RC(hstmt1,SQLExecDirectW(hstmt1,
    W(L"DROP USER "
    L"'\x03A8\x0391\x03A1\x039F uid'@localhost"), SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeHandle(SQL_HANDLE_DBC, hdbc1));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bug28168");

  return OK;
}


/*
  Bug#14363601 MY_ISSPACE CALLS CAUSE ODBC DRIVER CRASHES
*/
ODBC_TEST(t_bug14363601)
{
  HENV Env1;
  HDBC hdbc1;
  HSTMT hstmt1;
  int i;
  wchar_t conn_in[512];
  wchar_t dummy[256];

  SQLWCHAR conn_out[1024];
  SQLSMALLINT conn_out_len;
  SQLLEN strlen_or_ind= 10;
  SQLINTEGER col_id= 1234;
  SQLWCHAR *col_vc= W(L"abcdefg\x30a1"), col_vc_res[30];
  double col_dc= 12345.678, col_dc_res= 0;
  unsigned char col_bc[10]= {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}, col_bc_res[10];

  CHECK_ENV_RC(Env1, SQLAllocEnv(&Env1));
  CHECK_ENV_RC(Env1, SQLAllocConnect(Env1, &hdbc1));

  *conn_in= L'\0';
  wcscat(conn_in, L"DRIVER=");
  mbstowcs(dummy, (char *)my_drivername, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";UID=");
  mbstowcs(dummy, (char *)my_uid, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";PWD=");
  mbstowcs(dummy, (char *)my_pwd, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";DATABASE=");
  mbstowcs(dummy, (char *)my_schema, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";SERVER=");
  mbstowcs(dummy, (char *)my_servername, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  wcscat(conn_in, L";");
  mbstowcs(dummy, (char *)ma_strport, sizeof(dummy)/sizeof(wchar_t));
  wcscat(conn_in, dummy);
  if (strlen(add_connstr) > 0)
  {
    wcscat(conn_in, L";");
    mbstowcs(dummy, (char*)add_connstr, sizeof(dummy) / sizeof(wchar_t));
    wcscat(conn_in, dummy);
  }
  wcscat(conn_in, L";CHARSET=utf8");

  CHECK_DBC_RC(hdbc1, SQLDriverConnectW(hdbc1, NULL, WL(conn_in, wcslen(conn_in)),
                                  (SQLSMALLINT)wcslen(conn_in), conn_out, sizeof(conn_out),
                                  &conn_out_len, SQL_DRIVER_NOPROMPT));

  CHECK_DBC_RC(hdbc1, SQLAllocStmt(hdbc1, &hstmt1));

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS bug14363601");
  OK_SIMPLE_STMT(hstmt1, "CREATE TABLE bug14363601("
                 "id INT, vc VARCHAR(32),"
                 "dc DOUBLE, bc BLOB)CHARSET=UTF8");

  CHECK_STMT_RC(hstmt1, SQLPrepareW(hstmt1, 
		    CW("INSERT INTO bug14363601 (id, vc, dc, bc) "
           "VALUES (?, ?, ?, ?)"), SQL_NTS));

  /* Bind 1st INT param */
  CHECK_STMT_RC(hstmt1, SQLBindParameter(hstmt1, 1, SQL_PARAM_INPUT, SQL_C_LONG,
                                  SQL_INTEGER, 0, 0, &col_id, 0, NULL));
  
  /* Bind 2nd VARCHAR param */
  CHECK_STMT_RC(hstmt1, SQLBindParameter(hstmt1, 2, SQL_PARAM_INPUT, SQL_C_WCHAR,
				   SQL_WCHAR, 10, 0, col_vc, 
                                  10*sizeof(SQLWCHAR), NULL));

  /* Bind 3rd DECIMAL param */
  CHECK_STMT_RC(hstmt1, SQLBindParameter(hstmt1, 3, SQL_PARAM_INPUT, SQL_C_DOUBLE,
                                  SQL_DOUBLE, 0, 0, &col_dc, sizeof(col_dc),
                                  NULL));

  /* Bind 4th BLOB param */
  CHECK_STMT_RC(hstmt1, SQLBindParameter(hstmt1, 4, SQL_PARAM_INPUT, SQL_C_BINARY,
                                  SQL_BINARY, (SQLULEN)sizeof(col_bc), 0, &col_bc, 
                                  sizeof(col_bc), &strlen_or_ind));

  CHECK_STMT_RC(hstmt1, SQLExecute(hstmt1));

  CHECK_STMT_RC(hstmt1, SQLExecDirectW(hstmt1, CW("SELECT * FROM bug14363601"), 
                                 SQL_NTS));

  CHECK_STMT_RC(hstmt1, SQLFetch(hstmt1));

  is_num(my_fetch_int(hstmt1, 1), col_id);

  CHECK_STMT_RC(hstmt1, SQLGetData(hstmt1, 2, SQL_C_WCHAR, col_vc_res,
                             sizeof(col_vc_res), NULL));

  /* we want to compare SQLWCHAR instead of wchar_t */
  for (i= 0; i < 8; i++)
  {
    IS(col_vc[i] == col_vc_res[i]);
  }

  CHECK_STMT_RC(hstmt1, SQLGetData(hstmt1, 3, SQL_C_DOUBLE, &col_dc_res, 
                             sizeof(col_dc_res), NULL));
  IS(col_dc == col_dc_res);

  CHECK_STMT_RC(hstmt1, SQLGetData(hstmt1, 4, SQL_C_BINARY, &col_bc_res, 
                             sizeof(col_bc_res), NULL));

  /* check the binary buffer byte by byte */
  for (i= 0; i < sizeof(col_bc_res); i++)
  {
    is_num(col_bc[i], col_bc_res[i]);
  }

  FAIL_IF(SQLFetch(hstmt1)!= SQL_NO_DATA_FOUND, "eof expected");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_CLOSE));

  OK_SIMPLE_STMT(hstmt1, "DROP TABLE IF EXISTS bug14363601");

  CHECK_STMT_RC(hstmt1, SQLFreeStmt(hstmt1, SQL_DROP));
  CHECK_DBC_RC(hdbc1, SQLDisconnect(hdbc1));
  CHECK_DBC_RC(hdbc1, SQLFreeConnect(hdbc1));
  CHECK_ENV_RC(Env1, SQLFreeEnv(Env1));
  
  /* OK if it has not crashed */
  return OK;
}


/* Issue ODBC-19 - if same ptr used for StrLen_IndPtr when binding columns, */
ODBC_TEST(t_odbc19)
{
  SQLLEN   lenPtr;
  SQLWCHAR a[10], b[10], c[10];
  SQLWCHAR a_ref[]= {'M', 'a', 'r', 'i', 'a', 'D', 'B', 0}, c_ref[]= {'S', 'k', 'y', 0};

  a[0]= b[0]= c[0]= 0;

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc19");

  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_odbc19(a VARCHAR(10), b VARCHAR(10), c VARCHAR(10))");

  OK_SIMPLE_STMT(Stmt, "INSERT INTO t_odbc19(a, c) VALUES( 'MariaDB', 'Sky')");

  OK_SIMPLE_STMTW(Stmt, CW("SELECT a, b, c FROM t_odbc19"));

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_WCHAR, a, sizeof(a), &lenPtr));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 2, SQL_C_WCHAR, b, sizeof(b), &lenPtr));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 3, SQL_C_WCHAR, c, sizeof(c), &lenPtr));

  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));

  IS_WSTR(a, a_ref, sizeof(a_ref)/sizeof(SQLWCHAR));
  IS_WSTR(c, c_ref, sizeof(c_ref)/sizeof(SQLWCHAR));

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE t_odbc19");

  return OK;
}


/* Issue ODBC-19 - if same ptr used for StrLen_IndPtr when binding columns, */
ODBC_TEST(t_odbc72)
{
  SQLLEN   len, counter= 0;
  SQLWCHAR a[3]= {0};
  SQLRETURN rc= SQL_ERROR;
  SQLHDBC    hdbc1;
  SQLHSTMT   Stmt1;

#ifndef _WIN32
  skip("There seems to be problem with converting of utf8mb4 to Utf16 on *nix");
#endif
  AllocEnvConn(&Env, &hdbc1);
  Stmt1= ConnectWithCharset(&hdbc1, "utf8mb4", NULL);

  OK_SIMPLE_STMT(Stmt1, "SELECT 0x61F09F98986400");

  CHECK_STMT_RC(Stmt1, SQLFetch(Stmt1));

  while (rc != SQL_SUCCESS && counter < 3)
  {
    rc= SQLGetData(Stmt1, 1, SQL_C_WCHAR, a, sizeof(a), &len);
    ++counter; /* To avoid indefinite loop */
    switch (counter)
    {
    case 1:
      EXPECT_STMT(Stmt1, rc, SQL_SUCCESS_WITH_INFO);
      /* Here \0 is part of data, not terminating NULL, thus it has to be included into total length, as it would also be
       * included while inserting data and having it included in the given length of the data buffer. Otherwise written and
       * read data will be different
       */
      is_num(len, 10);
      is_num(a[0], 'a');
      is_num(a[1], 0xd83d);
      is_num(a[2], 0);
      break;
    case 2:
      EXPECT_STMT(Stmt1, rc, SQL_SUCCESS_WITH_INFO);
      is_num(len, 6);
      is_num(a[0], 0xde18);
      is_num(a[1], 'd');
      is_num(a[2], 0);
      break;
    case 3:
      EXPECT_STMT(Stmt1, rc, SQL_SUCCESS);
      is_num(len, 2);
      is_num(a[0], 0);
      is_num(a[1], 0);
      break;
    case 4:
      FAIL_IF(1, "SQLGetData's \"stuck\" in eternal cycle");
    }
  }

  CHECK_STMT_RC(Stmt1, SQLFreeStmt(Stmt1, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt1, "SELECT 0xF09F989800");

  CHECK_STMT_RC(Stmt1, SQLFetch(Stmt1));

  while (rc != SQL_SUCCESS && counter < 3)
  {
    rc= SQLGetData(Stmt1, 1, SQL_C_WCHAR, a, 2, &len);
    ++counter; /* To avoid indefinite loop */
    switch (counter)
    {
    case 1:
      EXPECT_STMT(Stmt1, rc, SQL_SUCCESS_WITH_INFO);
      is_num(len, 4);
      is_num(a[0], 0xd83d);
      is_num(a[1], 0);
      break;
    case 2:
      EXPECT_STMT(Stmt1, rc, SQL_SUCCESS);
      is_num(len, 2);
      is_num(a[0], 0xde18);
      is_num(a[1], 0);
      break;
    case 3:
      FAIL_IF(1, "SQLGetData's \"stuck\" in eternal cycle");
    }
  }

  return OK;
}


ODBC_TEST(t_odbc203)
{
  wchar_t Query[][80]= {L"SELECT 1 Col1; SELECT * from t_odbc203", L"SELECT * from t_odbc203 ORDER BY col1 DESC; SELECT col3, col2 from t_odbc203",
                        L"INSERT INTO t_odbc203 VALUES(8, 7, 'Row #4');SELECT * from t_odbc203"};
  wchar_t Expected[][3][7]={{L"1", L"", L""},        /* RS 1*/
                            {L"1", L"2", L"Row 1"},  /* RS 2*/
                            {L"3", L"4", L"Row 2"},
                            {L"5", L"6", L"Row 3"},
                            {L"5", L"6", L"Row 3"},  /* RS 3*/
                            {L"3", L"4", L"Row 2"},
                            {L"1", L"2", L"Row 1"},
                            {L"Row 1", L"2" , L""},  /* RS 4*/
                            {L"Row 2", L"4" , L""},
                            {L"Row 3", L"6" , L""},

                            //{L"---", L"--", L"--"},  /* RS 5 - placeholder, that RS is empty */
                            {L"1", L"2", L"Row 1"},  /* RS 6*/
                            {L"3", L"4", L"Row 2"},
                            {L"5", L"6", L"Row 3"},
                            {L"8", L"7", L"Row #4"}
                           };
  unsigned int i, RsIndex= 0, ExpectedRows[]= {1, 3, 3, 3, 0, 4, 1};
  SQLLEN Rows, ExpRowCount[]= {1, 3, 3, 3, 1, 4, 0}; /*{0, 0, 0, 0, 1, 0, 0} <-- before 3.2.0 */
  SQLSMALLINT ColumnsCount, expCols[]= {1, 3, 3, 2, 0, 3, 1};
  SQLRETURN rc;
  SQLSMALLINT Column, Row= 0;
  SQLWCHAR    ColumnData[MAX_ROW_DATA_LEN]= {0};

  OK_SIMPLE_STMTW(wStmt, WW("DROP TABLE IF EXISTS t_odbc203"));
  OK_SIMPLE_STMTW(wStmt, WW("CREATE TABLE t_odbc203(col1 INT, col2 INT, col3 varchar(32) not null)"));
  OK_SIMPLE_STMTW(wStmt, WW("INSERT INTO t_odbc203 VALUES(1, 2, 'Row 1'),(3, 4, 'Row 2'), (5, 6, 'Row 3')"));

  for (i= 0; i < sizeof(Query)/sizeof(Query[0]); ++i)
  {
    OK_SIMPLE_STMTW(wStmt, W(Query[i]));

    do {
      if (!RSSTREAMING)
      {
        CHECK_STMT_RC(wStmt, SQLRowCount(wStmt, &Rows));
        is_num(Rows, ExpRowCount[RsIndex]);
      }
      CHECK_STMT_RC(wStmt, SQLNumResultCols(wStmt, &ColumnsCount));
      is_num(ColumnsCount, expCols[RsIndex]);

      if (iOdbc() && RsIndex == 5)
      {
        diag("Skipping values check in the last resultset, because of the bug in the iODBC");
        break;
      }

      Rows= 0;
      while (SQL_SUCCEEDED(SQLFetch(wStmt)))
      {
        for (Column= 0; Column < ColumnsCount; ++Column)
        {
          IS_WSTR(my_fetch_wstr(wStmt, ColumnData, Column + 1, sizeof(ColumnData)), W(Expected[Row][Column]), wcslen(Expected[Row][Column]));
        }
        ++Row;
        ++Rows;
      }
      is_num(Rows, ExpectedRows[RsIndex]);

      rc= SQLMoreResults(wStmt);
      ++RsIndex;
    } while (rc != SQL_NO_DATA);

    CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));
  }

  OK_SIMPLE_STMTW(wStmt, WW("DROP TABLE t_odbc203"));

  return OK;
}

/* ODBC-253 - a try to directly execute empty string, crashes the connector */
ODBC_TEST(t_odbc253)
{
  EXPECT_STMT(wStmt, SQLExecDirectW(wStmt, WW(""), SQL_NTS), SQL_ERROR);
  CHECK_SQLSTATE(wStmt, "42000");

  return OK;
}

/* ODBC-321 atm it appears that crash occurs because bind length given in bytes, treated as char length during result conversion.
   The test tries provides shorter buffer, than needed. But bytes length is > then required length in chars */
ODBC_TEST(t_odbc321)
{
  SQLWCHAR a[2];
  SQLWCHAR a_ref[] = { 'a', 0 };
  SQLLEN   lenPtr;

  OK_SIMPLE_STMTW(Stmt, CW("SELECT 'abc'"));

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_WCHAR, a, sizeof(a), &lenPtr));

  EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_SUCCESS_WITH_INFO);

  IS_WSTR(a, a_ref, sizeof(a_ref) / sizeof(SQLWCHAR));

  /*TODO: check with 3.52.12. Not quite clear why does it change from 12 to 4 */
  if (!iOdbc())
  {
    is_num(lenPtr, 3/*'abc'*/*sizeof(SQLWCHAR));
  }

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  return OK;
}

/* ODBC-418 It boils down to widechar string got truncated if the field contained \0 */
ODBC_TEST(t_odbc418)
{
  SQLWCHAR wparam[]= {'a', 0, 'b', 0, 0}, wvalue[sizeof(wparam)];
  SQLCHAR  aparam[]={'a', 0, 'b', 0, 0}, avalue[7];// just to shut up warnings - sizeof(aparam)] should be really enough;
  SQLLEN   len= 4*sizeof(SQLWCHAR);
  int i= 0, j;

  /* Somehow iOdbc does its values sanitation that nobody asks it for. In the first run of
   * SQLExecDirectW here after SQLBindParameter the value pointed by SQL_DESC_OCTET_LENGTH_PTR
   * descriptor field(i.e. len), which was 16 after SQLBindParameter, happens to be already 4
   * If we change param valus so 2nd character is not null, that value will be 12. i.e. seems
   * like iOdbc does smth like _wcslen on param value, and cnahges the length accordingly.
   */
  if (iOdbc())
  {
    skip("The test won't work due to iOdbc pecularities");
  }
  OK_SIMPLE_STMTW(wStmt, WW("DROP TABLE IF EXISTS t_odbc418"));
  OK_SIMPLE_STMTW(wStmt, WW("CREATE TABLE t_odbc418(id INT NOT NULL PRIMARY KEY, value  varchar(5) not null)"));

  /* First as WCHAR on both connections connection */
  CHECK_STMT_RC(wStmt, SQLBindParameter(wStmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 0, 0, wparam, sizeof(wparam), &len));
  OK_SIMPLE_STMTW(wStmt, WW("INSERT INTO t_odbc418 VALUES(1,?)"));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 0, 0, wparam, sizeof(wparam), &len));
  OK_SIMPLE_STMT(Stmt, "INSERT INTO t_odbc418 VALUES(3,?)");
  /* Now the same as ansi CHAR */
  len= 4;
  CHECK_STMT_RC(wStmt, SQLBindParameter(wStmt, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 0, 0, aparam, sizeof(aparam), &len));
  OK_SIMPLE_STMTW(wStmt, WW("INSERT INTO t_odbc418 VALUES(2,?)"));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 0, 0, aparam, sizeof(aparam), &len));
  OK_SIMPLE_STMT(Stmt, "INSERT INTO t_odbc418 VALUES(4,?)");

  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));
  CHECK_STMT_RC(wStmt, SQLSetStmtAttr(wStmt, SQL_ATTR_CURSOR_TYPE, (SQLPOINTER)SQL_CURSOR_STATIC, 0));
  OK_SIMPLE_STMTW(wStmt, WW("SELECT id, value FROM t_odbc418 ORDER BY id"));
  CHECK_STMT_RC(wStmt, SQLBindCol(wStmt, 2, SQL_C_WCHAR, wvalue, sizeof(wvalue), &len));
  //1st run - getting data as WCHAR types, 2nd run - as CHAR. Both times both ways - SQLFetch and SQLGetData
  for (j= 0; j < 2; ++j)
  {
    for (i=1; i < 5; ++i)
    {
      switch (i)
      {
      case 1: diag("Checking inserted as WCHAR on W connection ");
        break;
      case 2: diag("Checking inserted as CHAR on W connection ");
        break;
      case 3: diag("Checking inserted as WCHAR on A connection ");
        break;
      case 4: diag("Checking inserted as CHAR on A connection ");
        break;
      }
      len= 0;
      if (i == 1 && !RSSTREAMING)
      {
        CHECK_STMT_RC(wStmt, SQLFetchScroll(wStmt, SQL_FETCH_FIRST, 0));
      }
      else
      {
        CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
      }
      
      is_num(i, my_fetch_int(wStmt, 1));
      if (j)
      {
        is_num(4, len);
        IS_STR(aparam, avalue, len);
        memset(avalue, 0xfe, sizeof(avalue));
        IS_STR(aparam, my_fetch_str(wStmt, avalue, 2), len);
        memset(avalue, 0xfe, sizeof(avalue));
      }
      else
      {
        is_num(4 * sizeof(SQLWCHAR), len);
        IS_WSTR(wparam, wvalue, len/sizeof(SQLWCHAR));
        memset(wvalue, 0xfe, sizeof(wvalue));
        IS_WSTR(wparam, my_fetch_wstr(wStmt, wvalue, 2, sizeof(wvalue)), len/sizeof(SQLWCHAR));
        memset(wvalue, 0xfe, sizeof(wvalue));
      }
    }
    if (!j)
    {
      if (RSSTREAMING)
      {
        // We can't get back if RS streaming, thus - re-executing
        CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));
        OK_SIMPLE_STMTW(wStmt, WW("SELECT id, value FROM t_odbc418 ORDER BY id"));
      }
      CHECK_STMT_RC(wStmt, SQLBindCol(wStmt, 2, SQL_C_CHAR, avalue, sizeof(avalue), &len));
    }
  }
  
  /* Now the same on ANSI connection */
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE, (SQLPOINTER)SQL_CURSOR_STATIC, 0));
  OK_SIMPLE_STMT(Stmt, "SELECT id, value FROM t_odbc418 ORDER BY id");
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 2, SQL_C_WCHAR, wvalue, sizeof(wvalue), &len));
  //1st run - getting data as WCHAR types, 2nd run - as CHAR. Both times both ways - SQLFetch and SQLGetData
  for (j= 0; j < 2; ++j)
  {
    for (i=1; i < 5; ++i)
    {
      switch (i)
      {
      case 1: diag("Checking inserted as WCHAR on W connection ");
        break;
      case 2: diag("Checking inserted as CHAR on W connection ");
        break;
      case 3: diag("Checking inserted as WCHAR on A connection ");
        break;
      case 4: diag("Checking inserted as CHAR on A connection ");
        break;
      }
      len= 0;
      if (i == 1 && !RSSTREAMING)
      {
        CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_FIRST, 0));
      }
      else
      {
        CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
      }

      is_num(i, my_fetch_int(Stmt, 1));
      if (j)
      {
        is_num(4, len);
        IS_STR(aparam, avalue, len);
        memset(avalue, 0xfe, sizeof(avalue));
        IS_STR(aparam, my_fetch_str(Stmt, avalue, 2), len);
        memset(avalue, 0xfe, sizeof(avalue));
      }
      else
      {
        is_num(4 * sizeof(SQLWCHAR), len);
        IS_WSTR(wparam, wvalue, len / sizeof(SQLWCHAR));
        memset(wvalue, 0xfe, sizeof(wvalue));
        IS_WSTR(wparam, my_fetch_wstr(Stmt, wvalue, 2, sizeof(wvalue)), len / sizeof(SQLWCHAR));
        memset(wvalue, 0xfe, sizeof(wvalue));
      }
    }
    if (!j)
    {
      if (RSSTREAMING)
      {
        CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
        OK_SIMPLE_STMT(Stmt, "SELECT id, value FROM t_odbc418 ORDER BY id");
      }
      CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 2, SQL_C_CHAR, avalue, sizeof(avalue), &len));
    }
  }
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));
  OK_SIMPLE_STMTW(wStmt, WW("DROP TABLE t_odbc418"));

  return OK;
}

/* ODBC-437 
 */
ODBC_TEST(t_odbc437)
{
  SQLWCHAR a[2];
  SQLWCHAR a_ref[] ={0xe9, 0}, query[]= {'S','E','L','E','C','T',' ','\'',0xe9,'\'',0};
  SQLLEN   len, coLen;
  SQLSMALLINT colType, colScale, colNullable;

  OK_SIMPLE_STMTW(wStmt, query);

  CHECK_STMT_RC(wStmt, SQLDescribeColW(wStmt, 1, NULL, 0, NULL, &colType, &coLen, &colScale, &colNullable));
  is_num(1, coLen);
  CHECK_STMT_RC(wStmt, SQLBindCol(wStmt, 1, SQL_C_WCHAR, a, sizeof(a), &len));

  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
  IS_WSTR(a, a_ref, sizeof(a_ref) / sizeof(SQLWCHAR));
  if (!iOdbc())
  {
    is_num(len, 1/**/ * sizeof(SQLWCHAR));
  }
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  CHECK_STMT_RC(wStmt, SQLPrepare(wStmt, "SELECT ?", SQL_NTS));
  CHECK_STMT_RC(wStmt, SQLBindParameter(wStmt, 1, SQL_PARAM_INPUT, SQL_C_WCHAR,
    SQL_WVARCHAR, 0, 0, a, sizeof(a),
    NULL));
  CHECK_STMT_RC(wStmt, SQLExecute(wStmt));
  CHECK_STMT_RC(wStmt, SQLDescribeColW(wStmt, 1, NULL, 0, NULL, &colType, &coLen, &colScale, &colNullable));
  /* MySQL returns some strange metadata in this case */
  if (!IsMysql)
  {
    is_num(1, coLen);
  }
  CHECK_STMT_RC(wStmt, SQLBindCol(wStmt, 1, SQL_C_WCHAR, a, sizeof(a), &len));

  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
  IS_WSTR(a, a_ref, sizeof(a_ref) / sizeof(SQLWCHAR));
  if (!iOdbc())
  {
    is_num(len, 1/**/ * sizeof(SQLWCHAR));
  }
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  return OK;
}


/* ODBC-443
 */
ODBC_TEST(t_odbc443)
{
  SQLWCHAR a[5], a_ref[]= {0xD83E, 0xDD23, 0xD83D, 0xDC4D};
  SQLLEN   len;

  if (iOdbc())
  {
    a_ref[0]= (SQLWCHAR)0x1F923;
    a_ref[1]= (SQLWCHAR)0x1F44D;
    a_ref[2]= 0;
  }

  OK_SIMPLE_STMTW(wStmt, WW("SELECT _utf8mb4 0xF09FA4A3F09F918D"));

  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
  EXPECT_STMT(wStmt, SQLGetData(wStmt, 1, SQL_C_WCHAR, a, 0, &len), SQL_SUCCESS_WITH_INFO);
  if (!iOdbc())
  {
    //2 surrogate pairs in utf16= 4 * sizeof(SQLWCHAR). in utf32 it's 2*sizeof(SQLWCHAR) = 8 bytes in each case
    is_num(len, 8);
  }
  CHECK_STMT_RC(wStmt, SQLGetData(wStmt, 1, SQL_C_WCHAR, a, len + sizeof(SQLWCHAR), &len));
  if (iOdbc())
  {
    IS_WSTR(a, a_ref, 3);
  }
  else
  {
    is_num(len, 8);
    IS_WSTR(a, a_ref, len / sizeof(SQLWCHAR));
  }
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  return OK;
}


/* Executes the query from the heap buffer, that is allocated to fit the query exactly. That makes any
   read of the query text past its terminating null the read past the end of the buffer, and thus
   catchable by asan/valgrind.
   @Units[in] - length of the query in SQLWCHAR units including the terminating null */
SQLRETURN ExecDirectWExactBuffer(SQLHSTMT hStmt, const SQLWCHAR *Query, size_t Units)
{
  SQLRETURN rc;
  SQLWCHAR  *Buffer= (SQLWCHAR*)malloc(Units*sizeof(SQLWCHAR));

  if (Buffer == NULL)
  {
    diag("Could not allocate the buffer for the query");
    return SQL_ERROR;
  }
  memcpy(Buffer, Query, Units*sizeof(SQLWCHAR));
  rc= SQLExecDirectW(hStmt, Buffer, SQL_NTS);
  free(Buffer);

  return rc;
}


/* Verifies the resultset of the "SELECT 1 AS <U+8FD9>" query - i.e. that the driver has sent exactly
   the query it was given. Closes the cursor */
int CheckOdbc502Rs(SQLHSTMT hStmt)
{
  SQLWCHAR    ExpectedName[]= {0x8fd9, '\0'}, Name[8];
  SQLSMALLINT NameLen, DataType, Scale, Nullable;
  SQLULEN     ColSize;

  CHECK_STMT_RC(hStmt, SQLDescribeColW(hStmt, 1, Name, sizeof(Name)/sizeof(SQLWCHAR), &NameLen,
                                       &DataType, &ColSize, &Scale, &Nullable));
  is_num(NameLen, 1);
  IS_WSTR(Name, ExpectedName, 2);
  CHECK_STMT_RC(hStmt, SQLFetch(hStmt));
  is_num(my_fetch_int(hStmt, 1), 1);
  CHECK_STMT_RC(hStmt, SQLFreeStmt(hStmt, SQL_CLOSE));

  return OK;
}


/* ODBC-502 The driver looked past query's terminating null while converting it to connection charset,
   if one of charactesrs of the characters had low byte like the high byte of the leading unit of a
   surrogate pair. That is mainly the case for the unixODBC as on Windows different approach is used. */
ODBC_TEST(t_odbc502)
{
  /* The low byte of the U+8FD9 UTF-16 code unit is 0xD9. i.e. if the whole code unit is (mistakenly)
     taken for a single byte, the character looks like the leading unit of a surrogate pair, and the
     driver consumes 2 code units instead of 1, stepping over the terminating null */
  SQLWCHAR  Query[]=    {'S','E','L','E','C','T',' ','1',' ','A','S',' ', 0x8fd9, '\0'};
  /* The same query, but the memory right after the terminating null contains characters, that make the
     query syntactically incorrect. Thus this case catches the bug also w/out asan/valgrind */
  SQLWCHAR  Padded[]=   {'S','E','L','E','C','T',' ','1',' ','A','S',' ', 0x8fd9, '\0', ',', ',', '\0'};
  /* Well-formed surrogate pair(U+1F600) as the last character of the query. The trailing comment is the
     only way to have an arbitrary character at the very end of a valid query */
  SQLWCHAR  Pair[]=     {'S','E','L','E','C','T',' ','1',' ','-','-',' ', 0xd83d, 0xde00, '\0'};
  /* ...and the unpaired leading unit - the driver may not go for the trailing unit, that is not there */
  SQLWCHAR  Unpaired[]= {'S','E','L','E','C','T',' ','1',' ','-','-',' ', 0xd83d, '\0'};
  size_t    PairUnits=  sizeof(Pair)/sizeof(SQLWCHAR);

  if (iOdbc())
  {
    /* SQLWCHAR is UTF-32 in case of iODBC, and the character is a single code unit there */
    Pair[12]= (SQLWCHAR)0x1F600;
    Pair[13]= '\0';
    --PairUnits;
  }

  /* 1) Nothing but the query in the buffer - the read past the terminating null is the read past the
        end of the buffer */
  CHECK_STMT_RC(wStmt, ExecDirectWExactBuffer(wStmt, Query, sizeof(Query)/sizeof(SQLWCHAR)));
  IS(CheckOdbc502Rs(wStmt));

  /* 2) The query is followed by the characters making it incorrect, if they are read */
  CHECK_STMT_RC(wStmt, SQLExecDirectW(wStmt, Padded, SQL_NTS));
  IS(CheckOdbc502Rs(wStmt));

  /* 3) Same, but the length is given, and the terminating null is not included in it */
  CHECK_STMT_RC(wStmt, SQLExecDirectW(wStmt, Padded, sizeof(Query)/sizeof(SQLWCHAR) - 1));
  IS(CheckOdbc502Rs(wStmt));

  /* 4) The valid surrogate pair at the very end of the query - the pair has to be consumed as whole,
        and the driver has to stop at the terminating null right after it */
  CHECK_STMT_RC(wStmt, ExecDirectWExactBuffer(wStmt, Pair, PairUnits));
  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
  is_num(my_fetch_int(wStmt, 1), 1);
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  /* 5) The unpaired leading unit is not a valid character, and the driver does not have to accept such
        query(iconv won't convert it, while Windows substitutes it with U+FFFD). But it may not read the
        memory past the terminating null looking for the trailing unit. If the query has been executed,
        the "bad" character is inside the comment, and the resultset has to be the normal one */
  if (SQL_SUCCEEDED(ExecDirectWExactBuffer(wStmt, Unpaired, sizeof(Unpaired) / sizeof(SQLWCHAR))))
  {
    CHECK_STMT_RC(wStmt, SQLFetch(wStmt));
    is_num(my_fetch_int(wStmt, 1), 1);
  }
  else
  {
    diag("The query with an unpaired leading unit has been rejected");
  }
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  return OK;
}


/* ODBC-515 WCHAR buffer shorter than the fetched string - both for the bound column and SQLGetData.
   The data has to be truncated and null-terminated, and the length has to be the length of the whole string */
ODBC_TEST(t_odbc515)
{
  SQLWCHAR a[4]; /* 3 characters + the terminating null */
  SQLLEN   len, totalCharLen=20;
  /* Expected pieces of '12345678901234567890', that SQLGetData returns with the 4 units buffer */
  const SQLWCHAR Parts[][4]= {{'1','2','3','\0'},
                             {'4','5','6','\0'},
                             {'7','8','9','\0'},
                             {'0','1','2','\0'},
                             {'3','4','5','\0'},
                             {'6','7','8','\0'},
                             {'9','0','\0'} };
  int      i;

  /* The length of the string has to be longer than number of bytes in the buffer*1.5.
     20 works for all DM's/SQLWCHAR lengths */
  OK_SIMPLE_STMTW(wStmt, WW("SELECT '12345678901234567890'"));
  CHECK_STMT_RC(wStmt, SQLBindCol(wStmt, 1, SQL_C_WCHAR, a, sizeof(a), &len));

  EXPECT_STMT(wStmt, SQLFetch(wStmt), SQL_SUCCESS_WITH_INFO);
  IS_WSTR(a, Parts[0], 4);
  if (!iOdbc())
  {
    is_num(len, totalCharLen*sizeof(SQLWCHAR));
  }
  EXPECT_STMT(wStmt, SQLFetch(wStmt), SQL_NO_DATA);
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_UNBIND));
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  /* 2) SQLGetData after the fetch, consecutive calls have to return the rest of the string by the parts */
  OK_SIMPLE_STMTW(wStmt, WW("SELECT '12345678901234567890'"));
  CHECK_STMT_RC(wStmt, SQLFetch(wStmt));

  for (i= 0; i < sizeof(Parts)/sizeof(Parts[0]); ++i)
  {
    memset(a, 0xff, sizeof(a));
    if (i < sizeof(Parts)/sizeof(Parts[0]) - 1)
    {
      EXPECT_STMT(wStmt, SQLGetData(wStmt, 1, SQL_C_WCHAR, a, sizeof(a), &len), SQL_SUCCESS_WITH_INFO);
      if (!iOdbc() && i == 0)
      {
        /* The 1st call reports the length of the whole string */
        is_num(len, totalCharLen*sizeof(SQLWCHAR));
      }
    }
    else
    {
      /* The last piece fits into the buffer */
      CHECK_STMT_RC(wStmt, SQLGetData(wStmt, 1, SQL_C_WCHAR, a, sizeof(a), &len));
      if (!iOdbc())
      {
        is_num(len, (totalCharLen - i*(sizeof(a)/sizeof(SQLWCHAR) - 1))*sizeof(SQLWCHAR));
      }
    }
    IS_WSTR(a, Parts[i], i < sizeof(Parts)/sizeof(Parts[0]) - 1 ? 4 : 3);
  }
  EXPECT_STMT(wStmt, SQLGetData(wStmt, 1, SQL_C_WCHAR, a, sizeof(a), &len), SQL_NO_DATA);
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_CLOSE));

  return OK;
}

/* Compares SQLWCHAR string with the ASCII one, terminating null included */
static int WstrIsAscii(const SQLWCHAR *wstr, const char *str)
{
  do
  {
    if (*wstr++ != (SQLWCHAR)(unsigned char)*str)
    {
      return 0;
    }
  } while (*str++);

  return 1;
}

/* Reads next 2 characters of the value. The rest of the value stays in the internal buffer of the driver */
#define ODBC521_PART(_Stmt, _Col, _Expected, _CharsLeft) do {\
  SQLWCHAR part[3]; SQLLEN partLen= 0;\
  EXPECT_STMT(_Stmt, SQLGetData(_Stmt, _Col, SQL_C_WCHAR, part, sizeof(part), &partLen), SQL_SUCCESS_WITH_INFO);\
  is_num(partLen, (_CharsLeft)*sizeof(SQLWCHAR));\
  IS(WstrIsAscii(part, _Expected));\
} while(0)

/* Reads the whole value from its beginning */
#define ODBC521_FULL(_Stmt, _Col, _Expected) do {\
  SQLWCHAR full[32]; SQLLEN fullLen= 0;\
  EXPECT_STMT(_Stmt, SQLGetData(_Stmt, _Col, SQL_C_WCHAR, full, sizeof(full), &fullLen), SQL_SUCCESS);\
  is_num(fullLen, strlen(_Expected)*sizeof(SQLWCHAR));\
  IS(WstrIsAscii(full, _Expected));\
} while(0)

/* ODBC-521 If a value is read with SQLGetData in parts, or needs additional conversion, the driver keeps it in the internal
   buffer of the column. The buffer has to be gone, when the cursor moves to other row, the statement gets other result set,
   or is executed again - otherwise the value of the previous row is returned (or the empty string instead of the value) */
ODBC_TEST(t_odbc521)
{
  SQLWCHAR        last[3];
  SQLLEN          len= 0;
  SQL_DATE_STRUCT date;
  SQLINTEGER      id= 1;

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc521");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_odbc521 (id INT NOT NULL PRIMARY KEY, a VARCHAR(20), b VARCHAR(20), d VARCHAR(20))");
  OK_SIMPLE_STMT(Stmt, "INSERT INTO t_odbc521 VALUES (1, 'abcdefgh', 'ijklmnop', '2024-01-02'),"
                       "(2, 'qrstuvwx', 'yzABCDEF', '2025-03-04'), (3, '12345678', '87654321', '2026-05-06')");

  /* 1. Next row of the same result set */
  OK_SIMPLE_STMT(Stmt, "SELECT a, b, d FROM t_odbc521 ORDER BY id");

  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_PART(Stmt, 1, "ab", 8);
  /* The rest of the value of the 2nd column is left unread */
  ODBC521_PART(Stmt, 2, "ij", 8);

  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_FULL(Stmt, 2, "yzABCDEF");
  /* The date from the string field also uses the internal buffer */
  CHECK_STMT_RC(Stmt, SQLGetData(Stmt, 3, SQL_C_TYPE_DATE, &date, sizeof(date), &len));
  is_num(date.year, 2025);
  is_num(date.month, 3);
  is_num(date.day, 4);
  ODBC521_PART(Stmt, 1, "qr", 8);

  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  /* Reading the value in parts till its end */
  ODBC521_PART(Stmt, 1, "12", 8);
  ODBC521_PART(Stmt, 1, "34", 6);
  ODBC521_PART(Stmt, 1, "56", 4);
  EXPECT_STMT(Stmt, SQLGetData(Stmt, 1, SQL_C_WCHAR, last, sizeof(last), &len), SQL_SUCCESS);
  is_num(len, 2*sizeof(SQLWCHAR));
  IS(WstrIsAscii(last, "78"));
  EXPECT_STMT(Stmt, SQLGetData(Stmt, 1, SQL_C_WCHAR, last, sizeof(last), &len), SQL_NO_DATA);
  CHECK_STMT_RC(Stmt, SQLGetData(Stmt, 3, SQL_C_TYPE_DATE, &date, sizeof(date), &len));
  is_num(date.year, 2026);
  is_num(date.month, 5);
  is_num(date.day, 6);
  ODBC521_FULL(Stmt, 2, "87654321");

  EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  /* 2. Other query on the same handle */
  OK_SIMPLE_STMT(Stmt, "SELECT a, b FROM t_odbc521 ORDER BY id");
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_PART(Stmt, 2, "ij", 8);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "SELECT id, b FROM t_odbc521 WHERE id=2");
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_FULL(Stmt, 2, "yzABCDEF");
  ODBC521_FULL(Stmt, 1, "2");
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  /* 3. The same prepared statement is executed again */
  CHECK_STMT_RC(Stmt, SQLPrepare(Stmt, (SQLCHAR*)"SELECT a, b FROM t_odbc521 WHERE id=?", SQL_NTS));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &id, 0, NULL));

  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_PART(Stmt, 1, "ab", 8);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  id= 2;
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_FULL(Stmt, 1, "qrstuvwx");
  ODBC521_PART(Stmt, 2, "yz", 8);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  id= 3;
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_FULL(Stmt, 2, "87654321");
  ODBC521_FULL(Stmt, 1, "12345678");
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_RESET_PARAMS));

  /* 4. Next result set of the same statement */
  OK_SIMPLE_STMT(Stmt, "DROP PROCEDURE IF EXISTS p_odbc521");
  OK_SIMPLE_STMT(Stmt, "CREATE PROCEDURE p_odbc521() "
                       "BEGIN "
                       "  SELECT a, b FROM t_odbc521 WHERE id=1;"
                       "  SELECT a, b FROM t_odbc521 WHERE id=2;"
                       "END");
  OK_SIMPLE_STMT(Stmt, "CALL p_odbc521()");
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_PART(Stmt, 2, "ij", 8);

  CHECK_STMT_RC(Stmt, SQLMoreResults(Stmt));
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_FULL(Stmt, 2, "yzABCDEF");
  ODBC521_FULL(Stmt, 1, "qrstuvwx");
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  /* 5. The cursor returns to the rows it has already been at */
  if (ForwardOnly != TRUE)
  {
    SQLULEN cursorType= SQL_CURSOR_FORWARD_ONLY;

    CHECK_STMT_RC(Stmt, SQLGetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE, &cursorType, 0, NULL));
    CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE, (SQLPOINTER)SQL_CURSOR_STATIC, 0));

    OK_SIMPLE_STMT(Stmt, "SELECT a, b FROM t_odbc521 ORDER BY id");
    CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
    CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
    CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
    ODBC521_PART(Stmt, 1, "12", 8);
    /* The fetch, that does not get a row, and the cursor is returned to the 1st row after it */
    EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);

    CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_FIRST, 0));
    ODBC521_FULL(Stmt, 1, "abcdefgh");
    ODBC521_PART(Stmt, 2, "ij", 8);

    CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_ABSOLUTE, 3));
    ODBC521_FULL(Stmt, 2, "87654321");
    ODBC521_PART(Stmt, 1, "12", 8);

    CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_PRIOR, 0));
    ODBC521_FULL(Stmt, 1, "qrstuvwx");
    ODBC521_FULL(Stmt, 2, "yzABCDEF");

    CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
    CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE, (SQLPOINTER)cursorType, 0));
  }

  /* 6. Other query is executed without closing the cursor. Some driver managers (unixODBC) allow that after the end of
        the result set has been reached, and the driver re-uses the descriptor records in this case */
  OK_SIMPLE_STMT(Stmt, "SELECT a, b FROM t_odbc521 WHERE id=1");
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_PART(Stmt, 2, "ij", 8);
  EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);

  if (!SQL_SUCCEEDED(SQLExecDirect(Stmt, (SQLCHAR*)"SELECT a, b FROM t_odbc521 WHERE id=2", SQL_NTS)))
  {
    /* The driver manager requires the cursor to be closed */
    CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
    OK_SIMPLE_STMT(Stmt, "SELECT a, b FROM t_odbc521 WHERE id=2");
  }
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_FULL(Stmt, 2, "yzABCDEF");
  ODBC521_PART(Stmt, 1, "qr", 8);
  /* Same, but it is SQLMoreResults, that tells there is nothing more to read */
  EXPECT_STMT(Stmt, SQLMoreResults(Stmt), SQL_NO_DATA);

  if (!SQL_SUCCEEDED(SQLExecDirect(Stmt, (SQLCHAR*)"SELECT a, b FROM t_odbc521 WHERE id=3", SQL_NTS)))
  {
    CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
    OK_SIMPLE_STMT(Stmt, "SELECT a, b FROM t_odbc521 WHERE id=3");
  }
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  ODBC521_FULL(Stmt, 1, "12345678");
  ODBC521_FULL(Stmt, 2, "87654321");
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP PROCEDURE p_odbc521");
  OK_SIMPLE_STMT(Stmt, "DROP TABLE t_odbc521");

  return OK;
}

MA_ODBC_TESTS my_tests[]=
{
  {test_CONO1,        "test_CONO1",         NORMAL},
  {test_count,        "test_count",         NORMAL},
  {sqlconnect,        "sqlconnect",         NORMAL},
  {sqlprepare,        "sqlprepare",         NORMAL},
  {sqlprepare_ansi,   "sqlprepare_ansi",    NORMAL},
  {sqlchar,           "sqlchar",            NORMAL},
  {sqldriverconnect,  "sqldriverconnect",   NORMAL},
  {sqlnativesql,      "sqlnativesql_odbc502",       NORMAL},
  {sqlsetcursorname,  "sqlsetcursorname",   NORMAL, SkipIfRsStreaming},
  {sqlgetcursorname,  "sqlgetcursorname",   NORMAL},
  {sqlcolattribute,   "sqlcolattribute",    NORMAL},
  {sqldescribecol,    "sqldescribecol",     NORMAL},
  {sqlgetconnectattr, "sqlgetconnectattr",  NORMAL},
  {sqlgetdiagrec,     "sqlgetdiagrec",      NORMAL},
  {sqlgetdiagfield,   "sqlgetdiagfield",    NORMAL},
  {sqlcolumns,        "sqlcolumns",         NORMAL},
  {sqltables,         "sqltables",          NORMAL},
  {sqlspecialcolumns, "sqlspecialcolumns",  NORMAL},
  {sqlforeignkeys,    "sqlforeignkeys",     NORMAL},
  {sqlprimarykeys,    "sqlprimarykeys",     NORMAL},
  {sqlstatistics,     "sqlstatistics",      NORMAL},
  {t_bug32161,        "t_bug32161",         NORMAL},
  {t_bug34672,        "t_bug34672",         NORMAL},
  {t_bug28168,        "t_bug28168",         NORMAL},
  {t_bug14363601,     "t_bug14363601",      NORMAL},
  {t_odbc19,          "test_issue_odbc19",  NORMAL},
  {t_odbc72,          "odbc72_surrogate_pairs",  NORMAL},
  {t_odbc203,         "t_odbc203",          NORMAL},
  {t_odbc253,         "t_odbc253_empty_str_crash", NORMAL},
  {t_odbc321,         "t_odbc321_short_buffer", NORMAL},
  {t_odbc418,         "t_odbc418_0in_string", NORMAL},
  {t_odbc437,         "t_odbc437_stringlen", NORMAL},
  {t_odbc443,         "t_odbc443_SQLGetData_surrogatePair", NORMAL},
  {t_odbc502,         "t_odbc502_query_past_terminating_null", NORMAL},
  {t_odbc515,         "t_odbc515_short_wchar_buffer", NORMAL},
  {t_odbc521,         "t_odbc521_getdata_internal_buffer", NORMAL},

  {NULL, NULL}
};


int main(int argc, char **argv)
{
  int tests= sizeof(my_tests)/sizeof(MA_ODBC_TESTS) - 1;
  int result;
  char setrcallback[256];
  sprintf(setrcallback, "%s;RCALLBACK=0", add_connstr);
  add_connstr= setrcallback;
  get_options(argc, argv);
  plan(tests);
  result= run_tests_ex(my_tests, TRUE);

  sprintf(setrcallback, "%s;RCALLBACK=1", add_connstr);
  add_connstr= setrcallback;
  return run_tests_ex(my_tests, TRUE) || result;
}
