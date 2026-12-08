/*
  Copyright (c) 2001, 2012, Oracle and/or its affiliates. All rights reserved.
                2013, 2025 MariaDB Corporation AB

  The MySQL Connector/ODBC is licensed under the terms of the GPLv2
  <http://www.gnu.org/licenses/old-licenses/gpl-2.0.html>, like most
  MySQL Connectors. There are special exceptions to the terms and
  conditions of the GPLv2 as it is applied to this software, see the
  FLOSS License Exception
  <http://www.mysql.com/about/legal/licensing/foss-exception.html>.
  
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

#define MAX_INSERT_COUNT 800

ODBC_TEST(t_bulk_insert_nts)
{
  char a[2][30]= {"Name 1", "Name 23"};
  SQLLEN indicator[2]= {SQL_NTS, SQL_NTS};

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bulk_insert");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_bulk_insert (a VARCHAR(20))");
         
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE,
                                (SQLPOINTER)SQL_CURSOR_FORWARD_ONLY, 0));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
                                (SQLPOINTER)2, 0));
  
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_CHAR, &a[0], 30, indicator));

  OK_SIMPLE_STMT(Stmt, "SELECT a FROM t_bulk_insert LIMIT 1");

 
  CHECK_STMT_RC(Stmt, SQLBulkOperations(Stmt, SQL_ADD));

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_UNBIND));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
                                (SQLPOINTER)1, 0));
 
  OK_SIMPLE_STMT(Stmt, "SELECT * FROM t_bulk_insert");
  is_num(myrowcount(Stmt), 2);

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bulk_insert");

  return OK;
}

/* This is changed to cover ODBC-374 - crash if SQL_C_FLOAT array bound for fetching */
ODBC_TEST(t_bulk_insert_test)
{
  char a[2][32]= {"Name 1", "Name 23"}, res_a[2][32];
  float b[2]= {5.78f, 6.78f}, res_b[2];
  double d[2]= {1.23, 3.45}, res_d[2];
  SQLLEN indicator[2]= {SQL_NTS, SQL_NTS};
  SQLLEN b_indicator[2]= {0,0};
  SQLLEN d_indicator[2]= {0,0}, nLen;
  size_t i= 0;

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bulk_insert");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_bulk_insert (a VARCHAR(20), b FLOAT NOT NULL, d DECIMAL(15,2))");
         
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE,
                                (SQLPOINTER)SQL_CURSOR_FORWARD_ONLY, 0));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE,
                                (SQLPOINTER)2, 0));

  CHECK_STMT_RC(Stmt, SQLPrepare(Stmt, (SQLCHAR*)"INSERT INTO t_bulk_insert VALUES (?,?,?)", SQL_NTS));
  
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 0, 0, &a[0], sizeof(a[0]), indicator));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_FLOAT, SQL_REAL, 0, 0, &b[0], 0, b_indicator));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 3, SQL_PARAM_INPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &d[0], 8, d_indicator));
  
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));
  CHECK_STMT_RC(Stmt, SQLRowCount(Stmt, &nLen));
  is_num(2, nLen);

  CHECK_DBC_RC(Stmt, SQLEndTran(SQL_HANDLE_DBC, Connection, SQL_COMMIT));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE, (SQLPOINTER)1, 0));
  OK_SIMPLE_STMT(Stmt, "SELECT a,b,d FROM t_bulk_insert");
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,(SQLPOINTER)2, 0));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_CHAR, &res_a[0], sizeof(res_a[0]), indicator));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 2, SQL_C_FLOAT, &res_b[0], 4, b_indicator));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 3, SQL_C_DOUBLE, &res_d[0], 0, d_indicator));

  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  for (i = 0; i < sizeof(indicator) / sizeof(SQLLEN); ++i)
  {
    IS_STR(a[i], res_a[i], strlen(a[i]) + 1);
    IS(b[i] == res_b[i]);
    IS(d[i] == res_d[i]);
  }
  EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE, (SQLPOINTER)1, 0));

  return OK;
}

ODBC_TEST(t_bulk_insert)
{
  SQLINTEGER i, id[MAX_INSERT_COUNT+1];
  SQLCHAR    name[MAX_INSERT_COUNT][40],
             txt[MAX_INSERT_COUNT][60],
             ltxt[MAX_INSERT_COUNT][70];
  SQLDOUBLE  dt, dbl[MAX_INSERT_COUNT];

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bulk_insert");
  /* Xpand does not know LONG VARCHAR. Probably iT's ok to use everywhere. Unlikely using LONG VARCHAR has some subtle sense in the test */
  if (IsXpand)
  { 
    OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_bulk_insert (id INT, v VARCHAR(100),"
         "txt TEXT, ft FLOAT(10), ltxt MEDIUMTEXT)");
  }
  else
  {
    OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_bulk_insert (id INT, v VARCHAR(100),"
      "txt TEXT, ft FLOAT(10), ltxt LONG VARCHAR)");
  }

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  dt= 0.23456;

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE,
                                (SQLPOINTER)SQL_CURSOR_FORWARD_ONLY, 0));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
                                (SQLPOINTER)MAX_INSERT_COUNT, 0));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CONCURRENCY,
                                (SQLPOINTER)SQL_CONCUR_ROWVER, 0));

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, id, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 2, SQL_C_CHAR, name, sizeof(name[0]), NULL));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 3, SQL_C_CHAR, txt, sizeof(txt[0]), NULL));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 4, SQL_C_DOUBLE, dbl, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 5, SQL_C_CHAR, ltxt, sizeof(ltxt[0]), NULL));

  OK_SIMPLE_STMT(Stmt, "SELECT id, v, txt, ft, ltxt FROM t_bulk_insert");

  FAIL_IF(SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0)!= SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  for (i= 0; i < MAX_INSERT_COUNT; i++)
  {
    id[i]= i;
    dbl[i]= i + dt;
    sprintf((char *)name[i], "Varchar%d", i);
    sprintf((char *)txt[i],  "Text%d", i);
    sprintf((char *)ltxt[i], "LongText, id row:%d", i);
  }

  CHECK_STMT_RC(Stmt, SQLBulkOperations(Stmt, SQL_ADD));
  CHECK_STMT_RC(Stmt, SQLBulkOperations(Stmt, SQL_ADD));

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_UNBIND));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
                                (SQLPOINTER)1, 0));

  OK_SIMPLE_STMT(Stmt, "SELECT * FROM t_bulk_insert");
  is_num(myrowcount(Stmt), MAX_INSERT_COUNT * 2);

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bulk_insert");

  return OK;
}


ODBC_TEST(t_mul_pkdel)
{
  SQLINTEGER nData;
  SQLLEN nlen;
  SQLULEN pcrow;

  if (ForwardOnly == TRUE && NoCache == TRUE)
  {
    skip("The test cannot be run if FORWARDONLY and NOCACHE options are selected");
  }
  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_mul_pkdel");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_mul_pkdel (a INT NOT NULL, b INT,"
         "c VARCHAR(30) NOT NULL, PRIMARY KEY(a, c))");
  OK_SIMPLE_STMT(Stmt, "INSERT INTO t_mul_pkdel VALUES (100,10,'MySQL1'),"
         "(200,20,'MySQL2'),(300,20,'MySQL3'),(400,20,'MySQL4')");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetCursorName(Stmt, (SQLCHAR *)"venu", SQL_NTS));

  OK_SIMPLE_STMT(Stmt, "SELECT a, c FROM t_mul_pkdel");

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, &nData, 0, NULL));

  CHECK_STMT_RC(Stmt, SQLExtendedFetch(Stmt, SQL_FETCH_NEXT, 1, &pcrow, NULL));
  CHECK_STMT_RC(Stmt, SQLSetPos(Stmt, 1, SQL_POSITION, SQL_LOCK_NO_CHANGE));

  CHECK_STMT_RC(Stmt, SQLSetPos(Stmt, 1, SQL_DELETE, SQL_LOCK_NO_CHANGE));
  CHECK_STMT_RC(Stmt, SQLRowCount(Stmt, &nlen));
  is_num(nlen, 1);

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_UNBIND));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "SELECT * FROM t_mul_pkdel");

  is_num(myrowcount(Stmt), 3);

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_mul_pkdel");

  return OK;
}


/**
  Bug #24306: SQLBulkOperations always uses indicator varables' values from
  the first record
*/
ODBC_TEST(t_bulk_insert_indicator)
{
  SQLINTEGER id[4], nData;
  SQLLEN     indicator[4], nLen;

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS my_bulk");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE my_bulk (id int default 5)");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE,
                                (SQLPOINTER)SQL_CURSOR_STATIC, 0));

  CHECK_STMT_RC(Stmt,
          SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE, (SQLPOINTER)3, 0));

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, id, 0, indicator));

  OK_SIMPLE_STMT(Stmt, "SELECT id FROM my_bulk");

  FAIL_IF(SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0)!=SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  id[0]= 1; indicator[0]= SQL_COLUMN_IGNORE;
  id[1]= 2; indicator[1]= SQL_NULL_DATA;
  id[2]= 3; indicator[2]= 0;

  CHECK_STMT_RC(Stmt, SQLBulkOperations(Stmt, SQL_ADD));

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_UNBIND));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
                                (SQLPOINTER)1, 0));

  OK_SIMPLE_STMT(Stmt, "SELECT id FROM my_bulk");

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, &nData, 0, &nLen));

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(nData, 5);
  IS(nLen != SQL_NULL_DATA);

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(nLen, SQL_NULL_DATA);

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(nData, 3);
  IS(nLen != SQL_NULL_DATA);

  FAIL_IF(SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0)!=SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_UNBIND));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS my_bulk");

  return OK;
 }


/**
  Simple structure for a row (just one element) plus an indicator column.
*/
typedef struct {
  SQLINTEGER val;
  SQLLEN     ind;
} row;

/**
  This is related to the fix for Bug #24306 -- handling of row-wise binding,
  plus handling of SQL_ATTR_ROW_BIND_OFFSET_PTR, within the context of
  SQLBulkOperations(Stmt, SQL_ADD).
*/
ODBC_TEST(t_bulk_insert_rows)
{
  row        rows[3];
  SQLINTEGER nData;
  SQLLEN     nLen, offset;

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS my_bulk");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE my_bulk (id int default 5)");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE,
                                (SQLPOINTER)SQL_CURSOR_STATIC, 0));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
                                (SQLPOINTER)3, 0));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_BIND_TYPE,
                                (SQLPOINTER)sizeof(row), 0));

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, &rows[0].val, 0,
                            &rows[0].ind));

  OK_SIMPLE_STMT(Stmt, "SELECT id FROM my_bulk");

  FAIL_IF(SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0)!=SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  rows[0].val= 1; rows[0].ind= SQL_COLUMN_IGNORE;
  rows[1].val= 2; rows[1].ind= SQL_NULL_DATA;
  rows[2].val= 3; rows[2].ind= 0;

  CHECK_STMT_RC(Stmt, SQLBulkOperations(Stmt, SQL_ADD));

  /* Now re-insert the last row using SQL_ATTR_ROW_BIND_OFFSET_PTR */
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
                                (SQLPOINTER)1, 0));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_BIND_OFFSET_PTR,
                                (SQLPOINTER)&offset, 0));

  offset= 2 * sizeof(row);

  CHECK_STMT_RC(Stmt, SQLBulkOperations(Stmt, SQL_ADD));

  /* Remove SQL_ATTR_ROW_BIND_OFFSET_PTR */
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_BIND_OFFSET_PTR,
                                NULL, 0));

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_UNBIND));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "SELECT id FROM my_bulk");

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, &nData, 0, &nLen));

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(nData, 5);
  IS(nLen != SQL_NULL_DATA);

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(nLen, SQL_NULL_DATA);

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(nData, 3);
  IS(nLen != SQL_NULL_DATA);

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(nData, 3);
  IS(nLen != SQL_NULL_DATA);

  FAIL_IF(SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0)!=SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_UNBIND));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS my_bulk");

  return OK;
}

/** SQLBulkOperations/SQLSetPos SQL_ADD would fail if TIMESTAMP column ignored */
#define MAODBC_ROWS 2
ODBC_TEST(t_odbc90)
{
  SQLHANDLE  henv1;
  SQLHANDLE  Connection1;
  SQLHANDLE  Stmt1;
  SQLCHAR    conn[512], sval[MAODBC_ROWS][32]={"Record 1", "Record 21"};
  SQLLEN     ind1[MAODBC_ROWS]= {SQL_COLUMN_IGNORE, 0}, ind2[MAODBC_ROWS]= {sizeof(int), sizeof(int)},
             ind3[MAODBC_ROWS]= {8, 9}, ind4[MAODBC_ROWS]={SQL_COLUMN_IGNORE, SQL_COLUMN_IGNORE};
  SQLINTEGER nval[MAODBC_ROWS]={100, 500}, id[MAODBC_ROWS]={2, 7};
 
  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS odbc90");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE odbc90 (id INT NOT NULL PRIMARY KEY AUTO_INCREMENT, \
                          nval INT NOT NULL, sval VARCHAR(32) NOT NULL, ts TIMESTAMP)");

  /* odbc 3 */
  /* This cursor closing is required, otherwise DM(on Windows) freaks out */
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_CURSOR_TYPE,
    (SQLPOINTER)SQL_CURSOR_STATIC, 0));

  CHECK_STMT_RC(Stmt,
    SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE, (SQLPOINTER)MAODBC_ROWS, 0));

  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, id, 0, ind1));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 2, SQL_C_LONG, nval, 0, ind2));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 3, SQL_C_CHAR, sval, sizeof(sval[0]), ind3));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 4, SQL_C_CHAR, NULL, 0, ind4));

  OK_SIMPLE_STMT(Stmt, "SELECT id, nval, sval, ts FROM odbc90");

  FAIL_IF(SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0)!=SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  CHECK_STMT_RC(Stmt, SQLBulkOperations(Stmt, SQL_ADD));

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_UNBIND));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
    (SQLPOINTER)1, 0));

  OK_SIMPLE_STMT(Stmt, "SELECT id, nval, sval, ts FROM odbc90");

  ind4[0]= 0;
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, id, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 2, SQL_C_LONG, nval, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 3, SQL_C_CHAR, sval[0], sizeof(sval[0]), NULL));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 4, SQL_C_CHAR, sval[1], sizeof(sval[0]), ind4));

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(id[0], 1);
  is_num(nval[0], 100);
  IS_STR(sval[0], "Record 1", ind3[0] + 1);
  /* Here and below in few places - with 10.11 we get NULL here.
     Not sure if make sense check server version and expect exactly either NULL or value length */
  if (ind4[0] != SQL_NULL_DATA)
  {
    is_num(ind4[0], 19);
  }

  CHECK_STMT_RC(Stmt, SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0));
  is_num(id[0], 7);
  is_num(nval[0], 500);
  IS_STR(sval[0], "Record 21", ind3[1] + 1);
  if (ind4[0] != SQL_NULL_DATA)
  {
    is_num(ind4[0], 19);
  }

  FAIL_IF(SQLFetchScroll(Stmt, SQL_FETCH_NEXT, 0)!=SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  /* odbc 2. Not sure if it's really needed internaly one call is mapped to another as well. But won't hurt. */
  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS odbc90");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE odbc90 (id INT NOT NULL PRIMARY KEY AUTO_INCREMENT, \
                                            nval INT NOT NULL, sval VARCHAR(32) NOT NULL, ts TIMESTAMP)");
  id[0]= 2;
  ind4[0]= SQL_COLUMN_IGNORE;
  strcpy((char*)(sval[0]), "Record 1");
  strcpy((char*)(sval[1]), "Record 21");
  nval[0]= 100;
  /* Making sure we can make static cursor(and not forward-only) */
  sprintf((char*)conn, "DRIVER=%s;SERVER=%s;UID=%s;PASSWORD=%s;DATABASE=%s;%s;%s;FORWARDONLY=0",
    my_drivername, my_servername, my_uid, my_pwd, my_schema, ma_strport, add_connstr);
  CHECK_ENV_RC(henv1, SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv1));
  CHECK_ENV_RC(henv1, SQLSetEnvAttr(henv1, SQL_ATTR_ODBC_VERSION,
    (SQLPOINTER)SQL_OV_ODBC2, SQL_IS_INTEGER));
  CHECK_ENV_RC(henv1, SQLAllocHandle(SQL_HANDLE_DBC, henv1, &Connection1));
  CHECK_DBC_RC(Connection1, SQLDriverConnect(Connection1, NULL, conn, (SQLSMALLINT)strlen((const char*)conn), NULL, 0,
    NULL, SQL_DRIVER_NOPROMPT));
  CHECK_DBC_RC(Connection1, SQLAllocHandle(SQL_HANDLE_STMT, Connection1, &Stmt1));

  /* This cursor closing is required, otherwise DM(on Windows) freaks out */
  CHECK_STMT_RC(Stmt1, SQLFreeStmt(Stmt1, SQL_CLOSE));
  CHECK_STMT_RC(Stmt1, SQLSetStmtAttr(Stmt1, SQL_ATTR_CURSOR_TYPE,
    (SQLPOINTER)SQL_CURSOR_STATIC, 0));

  CHECK_STMT_RC(Stmt1,
    SQLSetStmtAttr(Stmt1, SQL_ATTR_ROW_ARRAY_SIZE, (SQLPOINTER)MAODBC_ROWS, 0));

  CHECK_STMT_RC(Stmt1, SQLBindCol(Stmt1, 1, SQL_C_LONG, id, 0, ind1));
  CHECK_STMT_RC(Stmt1, SQLBindCol(Stmt1, 2, SQL_C_LONG, nval, 0, ind2));
  CHECK_STMT_RC(Stmt1, SQLBindCol(Stmt1, 3, SQL_C_CHAR, sval, sizeof(sval[0]), ind3));
  CHECK_STMT_RC(Stmt1, SQLBindCol(Stmt1, 4, SQL_C_CHAR, NULL, 0, ind4));

  OK_SIMPLE_STMT(Stmt1, "SELECT id, nval, sval, ts FROM odbc90");

  FAIL_IF(SQLExtendedFetch(Stmt1, SQL_FETCH_FIRST, 2, NULL, NULL)!=SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  CHECK_STMT_RC(Stmt1, SQLSetPos(Stmt1, 0, SQL_ADD, SQL_LOCK_NO_CHANGE));

  CHECK_STMT_RC(Stmt1, SQLFreeStmt(Stmt1, SQL_UNBIND));
  CHECK_STMT_RC(Stmt1, SQLFreeStmt(Stmt1, SQL_CLOSE));

  CHECK_STMT_RC(Stmt1, SQLSetStmtAttr(Stmt1, SQL_ATTR_ROW_ARRAY_SIZE,
    (SQLPOINTER)1, 0));

  OK_SIMPLE_STMT(Stmt1, "SELECT id, nval, sval, ts FROM odbc90");

  ind4[0]= 0;
  CHECK_STMT_RC(Stmt1, SQLBindCol(Stmt1, 1, SQL_C_LONG, id, 0, NULL));
  CHECK_STMT_RC(Stmt1, SQLBindCol(Stmt1, 2, SQL_C_LONG, nval, 0, NULL));
  CHECK_STMT_RC(Stmt1, SQLBindCol(Stmt1, 3, SQL_C_CHAR, sval[0], sizeof(sval[0]), NULL));
  CHECK_STMT_RC(Stmt1, SQLBindCol(Stmt1, 4, SQL_C_CHAR, sval[1], sizeof(sval[0]), ind4));

  CHECK_STMT_RC(Stmt1, SQLFetch(Stmt1));
  is_num(id[0], 1);
  is_num(nval[0], 100);
  IS_STR(sval[0], "Record 1", ind3[0] + 1);
  if (ind4[0] != SQL_NULL_DATA)
  {
    is_num(ind4[0], 19);
  }
  CHECK_STMT_RC(Stmt1, SQLFetch(Stmt1));
  is_num(id[0], 7);
  is_num(nval[0], 500);
  IS_STR(sval[0], "Record 21", ind3[1] + 1);
  if (ind4[0] != SQL_NULL_DATA)
  {
    is_num(ind4[0], 19);
  }

  FAIL_IF(SQLFetch(Stmt1)!=SQL_NO_DATA_FOUND, "SQL_NO_DATA_FOUND expected");

  CHECK_STMT_RC(Stmt1, SQLFreeHandle(SQL_HANDLE_STMT, Stmt1));
  CHECK_DBC_RC(Connection1, SQLDisconnect(Connection1));
  CHECK_DBC_RC(Connection1, SQLFreeHandle(SQL_HANDLE_DBC, Connection1));
  CHECK_ENV_RC(henv1, SQLFreeHandle(SQL_HANDLE_ENV, henv1));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE odbc90");

  return OK;
}
#undef MAODBC_ROWS

/* This is test of DELETE statemten with param array. The primary goal is to test MariaDB bulk operation,
   thus putting it into "bulk". ODBC-117 is corresponding bug report */
ODBC_TEST(t_bulk_delete)
{
  SQLINTEGER a[3]= {1, 3, 2};
  SQLCHAR val[7], insert_val[][7]= {"first", "third", "second"};
  SQLLEN val_indicator[]= {SQL_NTS, SQL_NTS, SQL_NTS}, id_ind[]= {4, 4, 4};

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bulk_delete");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_bulk_delete (id INT unsigned not null primary key, val VARCHAR(20) not null)");
  /*OK_SIMPLE_STMT(Stmt, "INSERT INTO t_bulk_delete VALUES(1, 'first'), (2, 'second'), (3, 'third')");*/
         
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE,
    (SQLPOINTER)3, 0));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, a, 0, id_ind));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 0, 0, insert_val, sizeof(insert_val[0]), val_indicator));

  /* Needed for crazy iODBC on OS X */
  is_num(iOdbcSetParamBufferSize(Stmt, 2, sizeof(insert_val[0])), OK);

  OK_SIMPLE_STMT(Stmt, "INSERT INTO t_bulk_delete VALUES(?, ?)");

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE,
                                (SQLPOINTER)2, 0));
  OK_SIMPLE_STMT(Stmt, "DELETE FROM t_bulk_delete WHERE id=?");

  OK_SIMPLE_STMT(Stmt, "SELECT id, val FROM t_bulk_delete");

  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  is_num(my_fetch_int(Stmt, 1), 2);
  IS_STR(my_fetch_str(Stmt, val, 2), "second", 7);

  EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
                                (SQLPOINTER)1, 0));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_bulk_delete");

  return OK;
}

#define MAODBC_ROWS 3
ODBC_TEST(t_odbc149)
{
  SQL_TIMESTAMP_STRUCT  Val[MAODBC_ROWS];
  SQLINTEGER id[]= {2, 1, 3}, idBuf, row= 0;
  /* Garbage in Len */
  SQLLEN tsLen[]= {0x01800000, SQL_NULL_DATA, 0x01800000}, bLen[]= {5, 3, 6}, bBufLen;
  SQLCHAR c[][8]= {"str1", "abcd", "xxxxxxy"}, cBuf[16];
  SQLCHAR b[][8]= {"\x1f\x1f\x1f\x00\x1f", "\x00\x44\x88", "\xcd\xcd\xcd\xcd\xcd\xcd"}, bBuf[256];
  SQLLEN  cInd[]= {SQL_NTS, SQL_NTS, SQL_NTS}, wLen; 
  SQLWCHAR w[][8]= {{'x', 'x', 'x', 0}, {'y', 'y', 0}, {'z', 'z', 'z', 'a', 0}}, wBuf[16];

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS odbc149");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE odbc149 (id INT NOT NULL, ts TIMESTAMP, c VARCHAR(16), b TINYBLOB, w VARCHAR(16))");

  /* This cursor closing is required, otherwise DM(not on Windows) freaks out */
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLPrepare(Stmt, (SQLCHAR*)"INSERT INTO odbc149(id, ts, c, b, w) values(?, ?, ?, ?, ?)", SQL_NTS));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE, (SQLPOINTER)MAODBC_ROWS, 0));

  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, id, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP, 0, 0, Val,
    tsLen[0]/* Garbage as buffer len */, tsLen));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, 0, 0, c, sizeof(c[0]), cInd));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 4, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_BINARY, 0, 0, b, sizeof(b[0]), bLen));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 5, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WCHAR, 0, 0, w, sizeof(w[0]), cInd));

  is_num(iOdbcSetParamBufferSize(Stmt, 3, sizeof(c[0])), OK);
  is_num(iOdbcSetParamBufferSize(Stmt, 4, sizeof(b[0])), OK);
  is_num(iOdbcSetParamBufferSize(Stmt, 5, sizeof(w[0])), OK);

  memset(Val, 0, sizeof(Val));
  Val[0].year= 2017;
  Val[0].month= 6;
  Val[0].day= 22;
  Val[2].year= 2018;
  Val[2].month= 7;
  Val[2].day= 27;
  diag("About to execute bulk");
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));
  diag("Running select to verify bulk results");
  OK_SIMPLE_STMT(Stmt, "SELECT id, ts, c, b, w FROM odbc149")
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 1, SQL_C_LONG, &idBuf, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 2, SQL_C_TIMESTAMP, &Val[1], 0, tsLen));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 3, SQL_C_CHAR, cBuf, sizeof(cBuf), cInd));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 4, SQL_C_BINARY, bBuf, sizeof(bBuf), &bBufLen));
  CHECK_STMT_RC(Stmt, SQLBindCol(Stmt, 5, SQL_C_WCHAR, wBuf, sizeof(wBuf), &wLen));
 
  for (row= 0; row < MAODBC_ROWS; ++row)
  {
    memset(&Val[1], 0, sizeof(SQL_TIMESTAMP_STRUCT));
    CHECK_STMT_RC(Stmt, SQLFetch(Stmt));

    if (row != 1)
    {
      is_num(tsLen[0], sizeof(SQL_TIMESTAMP_STRUCT));
      is_num(Val[1].year, Val[row].year);
      is_num(Val[1].month, Val[row].month);
      is_num(Val[1].day, Val[row].day);
    }
    else
    {
      if (tsLen[0] != SQL_NULL_DATA)
      {
        is_num(tsLen[0], sizeof(SQL_TIMESTAMP_STRUCT));
        /* We are supposed to get current timestamp in this row. Just checking that date's got some value */
        FAIL_IF(Val[1].day + Val[1].month + Val[1].year == 0, "Date shouldn't be zeroes")
      }
    }
    
    is_num(idBuf, id[row]);
    IS_STR(cBuf, c[row], strlen((const char*)(c[row])) + 1);
    is_num(bBufLen, bLen[row]);
    memcmp(bBuf, b[row], bBufLen);
    IS_WSTR(wBuf, w[row], wLen/sizeof(SQLWCHAR));
  }

  EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE odbc149");

  return OK;
}

/* These testcase doesn't reproduce the described issue, but it shows that the sane use works */
ODBC_TEST(t_odbc235)
{
  SQLINTEGER a[MAODBC_ROWS]= { 1, 2, 3 };
  SQLWCHAR val[7], insert_val[][7]= { {'s','e','c','o','n','d','\0'}, {'f','i','r','s','t','\0'}, {'t','h','i','r','d','\0'} };
  SQLWCHAR* insert_query= WW("INSERT INTO t_odbc235(id, comment) VALUES(?, ?)");
  SQLLEN val_indicator[]= { 6*sizeof(SQLWCHAR), 5 * sizeof(SQLWCHAR), 5 * sizeof(SQLWCHAR) }, id_ind[] = { 4, 4, 4 };
  unsigned int i;

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc235");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE `t_odbc235` (\
    `id` double NOT NULL,\
    `comment` longtext DEFAULT NULL,\
    PRIMARY KEY(`id`)) ENGINE = InnoDB DEFAULT CHARSET = utf8");

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  IS(ODBC_ConnectW(Env, &wConnection, &wStmt));

  CHECK_STMT_RC(wStmt, SQLPrepareW(wStmt, insert_query, SQL_NTS));
  CHECK_STMT_RC(wStmt, SQLSetStmtAttr(wStmt, SQL_ATTR_PARAMSET_SIZE,
    (SQLPOINTER)MAODBC_ROWS, 0));
  CHECK_STMT_RC(wStmt, SQLBindParameter(wStmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, a, 0, /*NULL*/id_ind));
  CHECK_STMT_RC(wStmt, SQLBindParameter(wStmt, 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR, 16777215, 0, insert_val,sizeof(insert_val[0]), val_indicator));
  /* Needed for crazy iODBC on OS X */
  is_num(iOdbcSetParamBufferSize(wStmt, 2, sizeof(insert_val[0])), OK);
  CHECK_STMT_RC(wStmt, SQLExecute(wStmt));

  OK_SIMPLE_STMT(Stmt, "SELECT id, comment FROM t_odbc235");

  for (i = 0; i < MAODBC_ROWS; ++i)
  {
    CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
    is_num(my_fetch_int(Stmt, 1), a[i]);
    IS_WSTR(my_fetch_wstr(Stmt, val, 2, sizeof(val)), insert_val[i], SqlwcsLen(insert_val[i]) + 1);
  }

  EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_ROW_ARRAY_SIZE,
    (SQLPOINTER)1, 0));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc235");
  CHECK_STMT_RC(wStmt, SQLFreeStmt(wStmt, SQL_DROP));
  wStmt= NULL;

  return OK;
}

/* Crash on direct execution of UPDATE with paramset. Extended to cover ODBC-462 - 
   testing w/ both multistatement option on and off
 */
ODBC_TEST(t_odbc460)
{
  int runs= 0;
  do
  {
    SQLINTEGER   a[MAODBC_ROWS]={1, 2, 3};
    unsigned int i;
    SQLUSMALLINT paramStatusArray[MAODBC_ROWS]={0xffff, 0xffff, 0xffff};
    SQLULEN      paramsProcessed;
    SQLHANDLE    conNoMultist= NULL;
    unsigned long options= my_options & (~ 67108864UL);

    OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc460");
    OK_SIMPLE_STMT(Stmt, "CREATE TABLE `t_odbc460` (`id` int NOT NULL)");
    CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

    CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE,
      (SQLPOINTER)MAODBC_ROWS, 0));
    CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, a, 0, NULL));

    /* For INSERT driver will create INSERT INTO ... VALUES(),()... and that did not crash */
    CHECK_STMT_RC(Stmt, SQLExecDirect(Stmt, "INSERT INTO t_odbc460 VALUES(?)", SQL_NTS));
    CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, a, 0, NULL));
    CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAM_STATUS_PTR, paramStatusArray, 0));
    CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMS_PROCESSED_PTR, &paramsProcessed, 0));
    CHECK_STMT_RC(Stmt, SQLExecDirect(Stmt, "UPDATE t_odbc460 SET id=id*? WHERE id=?", SQL_NTS));
    is_num(paramsProcessed, MAODBC_ROWS);
    for (i= 0; i < paramsProcessed; ++i)
    {
      is_num(paramStatusArray[i], SQL_PARAM_SUCCESS);
    }
    OK_SIMPLE_STMT(Stmt, "SELECT id FROM t_odbc460");

    for (i= 0; i < sizeof(a) / sizeof(a[0]); ++i) {
      CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
      is_num(a[i] * a[i], my_fetch_int(Stmt, 1));
    }
    EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);

    if (!runs) {
      // We don't want to connect 2nd time
      diag("Connecting and testing if multistatemnt is not allowed");
      CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_DROP));
      AllocEnvConn(&Env, &conNoMultist);
      Stmt= DoConnect(conNoMultist, FALSE, NULL, NULL, NULL, 0, NULL, &options, NULL, NULL);
      FAIL_IF(Stmt == NULL, "Connection without multistatements failed");
    }
    else {
      // It was last run - cleaning after onceself
      CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
      OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc460");
      CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_DROP));
      Stmt= NULL;
    }
  } while (++runs < 2);
  return OK;
}
#undef MAODBC_ROWS


#define ODBC506_ROWS 3
/* How many paramsets of the interrupted operation the server has actually got */
#define ODBC506_INSERTED (ODBC506_ROWS - 1)

/* The paramset of the row-wise bound array. Its layout does not matter - what matters is that the
   binding is row-wise */
typedef struct {
  SQLINTEGER Id;
  SQLLEN     IdLen;
  SQLCHAR    Val[16];
  SQLLEN     ValLen;
} odbc506_paramset;

/*
  ODBC-506 - The driver kept the progress(the offset in the parameter arrays) of the parameter array
  operation, that had been interrupted by an error on its very last paramset. It is only reset after
  the array has been processed to its end, and that never happened for such operation. The next array
  operation on the same handle then started at that stale offset instead of the beginning of the
  arrays
 */
ODBC_TEST(t_odbc506)
{
  odbc506_paramset Param[ODBC506_ROWS];
  SQLINTEGER       Id[ODBC506_ROWS];
  SQLCHAR          Val[ODBC506_ROWS][16], Buffer[32], Expected[16];
  SQLLEN           ValLen[ODBC506_ROWS];
  unsigned int     i;

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc506");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_odbc506(id INT NOT NULL PRIMARY KEY, val VARCHAR(15) NOT NULL)");
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  /* ---- The operation, that is interrupted on its very last paramset ---- */
  for (i= 0; i < ODBC506_ROWS; ++i)
  {
    Param[i].Id=     (SQLINTEGER)(i + 1);
    Param[i].IdLen=  sizeof(SQLINTEGER);
    snprintf((char*)Param[i].Val, sizeof(Param[i].Val), "row%u", i + 1);
    Param[i].ValLen= strlen((char*)Param[i].Val);
  }
  /* The last paramset duplicates the PK value of the first one */
  Param[ODBC506_ROWS - 1].Id= Param[0].Id;

  CHECK_STMT_RC(Stmt, SQLPrepare(Stmt, (SQLCHAR*)"INSERT INTO t_odbc506(id, val) VALUES(?, ?)", SQL_NTS));
  /* The row-wise binding stops the driver from sending the array to the server as a single bulk
     operation, and makes it to loop thru the paramsets advancing the offset */
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAM_BIND_TYPE, (SQLPOINTER)sizeof(odbc506_paramset), 0));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE, (SQLPOINTER)ODBC506_ROWS, 0));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0,
                                       &Param[0].Id, 0, &Param[0].IdLen));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR,
                                       sizeof(Param[0].Val) - 1, 0, Param[0].Val,
                                       sizeof(Param[0].Val), &Param[0].ValLen));
  /* Only the last paramset fails, thus this is not a complete failure of the operation */
  EXPECT_STMT(Stmt, SQLExecute(Stmt), SQL_SUCCESS_WITH_INFO);
  CHECK_SQLSTATE(Stmt, "23000");

  /* ---- The next array operation on the same handle ---- */
  for (i= 0; i < ODBC506_ROWS; ++i)
  {
    Id[i]= (SQLINTEGER)(ODBC506_ROWS + i + 1);
    snprintf((char*)Val[i], sizeof(Val[i]), "col%u", i + 1);
    ValLen[i]= strlen((char*)Val[i]);
  }
  /* Switching to the column-wise binding invalidates the interrupted operation, and lets the driver
     to use the server's bulk operation. Converting the values of the array, the driver walks its own
     bind buffers from the offset it has stopped at - i.e. past their end, unless the offset of the
     interrupted operation has been reset */
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAM_BIND_TYPE, (SQLPOINTER)SQL_PARAM_BIND_BY_COLUMN, 0));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, Id, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR,
                                       sizeof(Val[0]) - 1, 0, Val, sizeof(Val[0]), ValLen));
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_RESET_PARAMS));

  /* Every paramset of both operations, but the failed one, has to be in the table */
  OK_SIMPLE_STMT(Stmt, "SELECT id, val FROM t_odbc506 ORDER BY id");
  for (i= 0; i < ODBC506_INSERTED; ++i)
  {
    CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
    is_num(my_fetch_int(Stmt, 1), i + 1);
    snprintf((char*)Expected, sizeof(Expected), "row%u", i + 1);
    IS_STR(my_fetch_str(Stmt, Buffer, 2), Expected, strlen((char*)Expected) + 1);
  }
  for (i= 0; i < ODBC506_ROWS; ++i)
  {
    CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
    is_num(my_fetch_int(Stmt, 1), ODBC506_ROWS + i + 1);
    snprintf((char*)Expected, sizeof(Expected), "col%u", i + 1);
    IS_STR(my_fetch_str(Stmt, Buffer, 2), Expected, strlen((char*)Expected) + 1);
  }
  EXPECT_STMT(Stmt, SQLFetch(Stmt), SQL_NO_DATA);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE t_odbc506");

  return OK;
}
#undef ODBC506_INSERTED
#undef ODBC506_ROWS

#define MAODBC_ROWS 3
/*
  ODBC-512 - Crash on execution of the same prepared statement, i.e. same query and not the same handle,
  after an error in the execution with param array. The poroblem happened only with PS cache enabled.
  In this case the driver reused the prepared statement from the cache for the second execution and that
  statement still had array size > 1. That did not happen if param array operation was successful.
 */
ODBC_TEST(t_odbc512)
{
  SQLCHAR          query[]= "INSERT INTO t_odbc512 (id, val) VALUES (?, ?)";
  SQLINTEGER       Id[MAODBC_ROWS]= { 2, 1, 3 };
  SQLCHAR          Val[MAODBC_ROWS][16]= { "a", "b", "c" };
  SQLLEN           ValLen[MAODBC_ROWS]= { 1, 1, 1 };


  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc512");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_odbc512(id INT NOT NULL PRIMARY KEY, val VARCHAR(32) NOT NULL)");
  OK_SIMPLE_STMT(Stmt, "INSERT INTO t_odbc512(id, val) VALUES(1, 'The key we will later duplicate')");
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLPrepare(Stmt, query, SQL_NTS));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAM_BIND_TYPE, (SQLPOINTER)SQL_PARAM_BIND_BY_COLUMN, 0));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE, (SQLPOINTER)MAODBC_ROWS, 0));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, Id, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR,
    sizeof(Val[0]) - 1, 0, Val, sizeof(Val[0]), ValLen));
  EXPECT_STMT(Stmt, SQLExecute(Stmt), SQL_ERROR);
  SQLFreeHandle(SQL_HANDLE_STMT, Stmt);

  SQLAllocHandle(SQL_HANDLE_STMT, Connection, &Stmt);
  CHECK_STMT_RC(Stmt, SQLPrepare(Stmt, query, SQL_NTS));
  SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &Id[2], 0, NULL);
  SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 20, 0, Val[2], sizeof(Val[2]), &ValLen[2]);
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE t_odbc512");

  return OK;
}


ODBC_TEST(t_odbc513)
{
  SQLCHAR         query[]= "INSERT INTO t_odbc513 (id, val) VALUES (?, ?)";
  SQLINTEGER      Id[MAODBC_ROWS]= { 2, 1, 3 };
  SQL_DATE_STRUCT dates[MAODBC_ROWS] = { {2026, 2, 1}, {2026, 2, 2}, {1999, 12, 31} };
  SQLLEN          valInd[MAODBC_ROWS]= { 0, 0, 0 };

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc513");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_odbc513(id INT NOT NULL PRIMARY KEY, val DATE NOT NULL)");
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLPrepare(Stmt, query, SQL_NTS));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAM_BIND_TYPE, (SQLPOINTER)SQL_PARAM_BIND_BY_COLUMN, 0));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE, (SQLPOINTER)MAODBC_ROWS, 0));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, Id, 0, NULL));
  CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_TYPE_DATE, SQL_TYPE_DATE,
    0, 0, dates, 0, valInd));
  CHECK_STMT_RC(Stmt, SQLExecute(Stmt));

  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
  OK_SIMPLE_STMT(Stmt, "SELECT COUNT(*) FROM t_odbc513");
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  is_num(my_fetch_int(Stmt, 1), 3);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
  OK_SIMPLE_STMT(Stmt, "DROP TABLE t_odbc513");

  return OK;
}


/* ODBC-531 Resetting and rebinding of the parameters between 2 subsequent param array executions of the same
   (server side prepared) statement. The driver kept the parameter callbacks(codecs) of the 1st execution, and these
   were still pointing to the buffers bound on the 1st execution, which had been freed by the application. The
   buffers freed after the 1st execution are replaced by the 'poison' allocations of the same size, so they most
   probably take the same addresses. The test is based on the reproducer from the issue */

#define T531_STRIDE 32
ODBC_TEST(t_odbc531)
{
  SQLCHAR     query[]= "INSERT INTO t_odbc531 (id, name) VALUES (?, ?)";
  SQLBIGINT   *ids, *poisonIds= NULL;
  SQLLEN      *idInd, *nameInd, *poisonIdInd= NULL, *poisonNameInd= NULL;
  char        *names, *poisonNames= NULL, name[T531_STRIDE];
  const char  *roundNames[2][3]= { {"r1-0", "r1-1", "r1-2"}, {"r2-0", "r2-1", ""} };
  int         round, row;
  size_t      batch[]= {3, 2};

  OK_SIMPLE_STMT(Stmt, "DROP TABLE IF EXISTS t_odbc531");
  OK_SIMPLE_STMT(Stmt, "CREATE TABLE t_odbc531(id BIGINT NOT NULL PRIMARY KEY, name VARCHAR(64) NOT NULL)");
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  CHECK_STMT_RC(Stmt, SQLPrepare(Stmt, query, SQL_NTS));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAM_BIND_TYPE, (SQLPOINTER)SQL_PARAM_BIND_BY_COLUMN, 0));
  CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE, (SQLPOINTER)batch[0], 0));

  for (round= 0; round < 2; ++round)
  {
    /* The 2nd round uses the smaller array, so the stale data would not be just the same as the right one */
    ids=     (SQLBIGINT*)malloc(batch[round] * sizeof(SQLBIGINT));
    idInd=   (SQLLEN*)malloc(batch[round] * sizeof(SQLLEN));
    names=   (char*)malloc(batch[round] * T531_STRIDE);
    nameInd= (SQLLEN*)malloc(batch[round] * sizeof(SQLLEN));
    FAIL_IF(ids == NULL || idInd == NULL || names == NULL || nameInd == NULL, "Could not allocate memory");

    for (row= 0; row < batch[round]; ++row)
    {
      ids[row]= (SQLBIGINT)(round + 1)*1000 + row + 1;
      idInd[row]= sizeof(SQLBIGINT);
      memset(names + (size_t)row * T531_STRIDE, 0, T531_STRIDE);
      memcpy(names + (size_t)row * T531_STRIDE, roundNames[round][row], strlen(roundNames[round][row]));
      nameInd[row]= (SQLLEN)strlen(roundNames[round][row]);
    }

    CHECK_STMT_RC(Stmt, SQLSetStmtAttr(Stmt, SQL_ATTR_PARAMSET_SIZE, (SQLPOINTER)(SQLLEN)batch[round], 0));
    CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, ids,
      sizeof(SQLBIGINT), idInd));
    CHECK_STMT_RC(Stmt, SQLBindParameter(Stmt, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, T531_STRIDE - 1, 0, names,
      T531_STRIDE, nameInd));
    CHECK_STMT_RC(Stmt, SQLExecute(Stmt));

    /* Reset the parameters, free the buffers and make the same size allocations filled with the garbage */
    CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_RESET_PARAMS));
    free(ids);
    free(idInd);
    free(names);
    free(nameInd);

    if (round == 0)
    {
      /* The poison stays allocated during the 2nd round, thus the 2nd round buffers get other addresses, and
         the addresses of the 1st round buffers are occupied by the garbage */
      poisonNames=   (char*)malloc(batch[0] * T531_STRIDE);
      poisonNameInd= (SQLLEN*)malloc(batch[0] * sizeof(SQLLEN));
      poisonIds=     (SQLBIGINT*)malloc(batch[0] * sizeof(SQLBIGINT));
      poisonIdInd=   (SQLLEN*)malloc(batch[0] * sizeof(SQLLEN));
      FAIL_IF(poisonNames == NULL || poisonNameInd == NULL || poisonIds == NULL || poisonIdInd == NULL,
        "Could not allocate memory");
      memset(poisonNames, 0x41, batch[0] * T531_STRIDE);
      memset(poisonNameInd, 0x41, batch[0] * sizeof(SQLLEN));
      memset(poisonIds, 0x41, batch[0] * sizeof(SQLBIGINT));
      memset(poisonIdInd, 0x41, batch[0] * sizeof(SQLLEN));
    }
  }
  free(poisonNames);
  free(poisonNameInd);
  free(poisonIds);
  free(poisonIdInd);

  OK_SIMPLE_STMT(Stmt, "SELECT COUNT(*) FROM t_odbc531");
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  is_num(my_fetch_int(Stmt, 1), batch[0] + batch[1]);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  /* The values of the 2nd round have to be inserted, not the garbage or the values of the 1st round */
  OK_SIMPLE_STMT(Stmt, "SELECT name FROM t_odbc531 WHERE id=2001");
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  IS_STR(my_fetch_str(Stmt, name, 1), roundNames[1][0], strlen(roundNames[1][0]) + 1);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));
  OK_SIMPLE_STMT(Stmt, "SELECT name FROM t_odbc531 WHERE id=2002");
  CHECK_STMT_RC(Stmt, SQLFetch(Stmt));
  IS_STR(my_fetch_str(Stmt, name, 1), roundNames[1][1], strlen(roundNames[1][1]) + 1);
  CHECK_STMT_RC(Stmt, SQLFreeStmt(Stmt, SQL_CLOSE));

  OK_SIMPLE_STMT(Stmt, "DROP TABLE t_odbc531");

  return OK;
}


MA_ODBC_TESTS my_tests[]=
{
  {t_bulk_insert_nts, "t_bulk_insert_nts"},
  {t_bulk_insert_test, "t_bulk_insert_test"},
  {t_bulk_insert, "t_bulk_insert"},
  {t_mul_pkdel, "t_mul_pkdel"}, 
  {t_bulk_insert_indicator, "t_bulk_insert_indicator"},
  {t_bulk_insert_rows, "t_bulk_insert_rows"},
  {t_odbc90, "odbc90_insert_with_ts_col"},
  {t_bulk_delete, "t_bulk_delete"},
  {t_odbc149, "odbc149_ts_col_insert" },
  {t_odbc235, "odbc235_bulk_with_longtext"},
  {t_odbc460, "odbc460plusOdbc462"},
  {t_odbc506, "odbc506_array_offset_reset"},
  {t_odbc512, "odbc512_reuse_after_error"},
  {t_odbc513, "odbc513_bulk_date_param_callback"},
  {t_odbc531, "odbc531_rebind_params_between_execs"},
  {NULL, NULL}
};

int main(int argc, char **argv)
{
  int tests= sizeof(my_tests)/sizeof(MA_ODBC_TESTS) - 1;
  int result;
  char setpcallback[256], *original;
  get_options(argc, argv);
  original= add_connstr;
  sprintf(setpcallback, "%s;PCALLBACK=0", add_connstr);
  storedAddConnstr= add_connstr= setpcallback;
  plan(tests);
  mark_all_tests_normal(my_tests);
  result= run_tests(my_tests);

  sprintf(setpcallback, "%s;PCALLBACK=1", original);
  storedAddConnstr= add_connstr= setpcallback;
  return run_tests(my_tests) || result;
}
