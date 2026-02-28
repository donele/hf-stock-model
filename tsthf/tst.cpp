// tst.cpp : Defines the entry point for the console application.
//

#include "HFStockParams.h"
//#include "tickData.h"
//#include "HFTrees.h"

#include <iostream>
#include <algorithm>
#include <time.h> 


int __cdecl Rand(int n)
{
    return rand() % n ;
}

using namespace std;

/*  SCHEDULE: ALL PARAMS finished by 3:30PM CST 
//  Schedule so that job runs after 

		SKIP in FIT   MM NEEDS BY    WINDOW (Depends on Jedong)	RUNTIME		PARAMS DATE   TICK/STCHAR DAY T READY BY
ASIA	T-1,T		  6AM T+1		 (3PM T-1,3PM T)		12:05AM T		T+1			  (4AM T+1, 2:30PM T+1)  // job needs to be BEFORE stockparamsOK writes for T-1
EUR		T			  11AM T+1		 (9PM T-1,3PM T)		 3:00AM  T		T+1           (12PM T, 9:00PM T)  
NA		T-1,T         7AM T+1		 (7AM T-1,3PM T)						T+1           (2AM, T, 7:00AM T+1)
*/

//int main(int argc, char* argv[])
int mainPRODBM(int argc, char* argv[])
{
	printf("calcParamsHFS\n");
	long useOm[1000];
	long useTm[1000];
	long useSm[1000];
	for(int i=0;i<1000;i++){
		useOm[i]=1;
		useTm[i]=1;
		useSm[i]=1;}
	useOm[52]=useOm[53]=useOm[54]=useOm[55]=useOm[60]=useOm[61]=0;
	
	vector<long> Sflags;
	Sflags.resize(50);

	Sflags[0] = 101;  // Sflags[0] = 1 ==> isNY;
	Sflags[1] = 1;  //   Sflags[1] = 1 ==> writeFilters; 2 means write to debug
	Sflags[2] = 1;  // Sflags[2] = 1 ==> writeWtsToDB
	Sflags[3] = 1;  // Sflags[3] = 1 ==> Add60m
	Sflags[4] = 0;  // Sflags[4] = 1 ==> wtsToDBAllDays; 0 in prod
	Sflags[5] = 1;  // Sflags[5] = 1 ==> do OOS
	Sflags[6] = 0;  // Sflags[6] = 1 ==> write to Debug DB; 0 in prod
					//indices  7 - 9 are tree related 
	Sflags[12] = 0; // Sflags[12] = 1 ==> calc MI filter

	long ndts= 74; // 74;
	Exchange ex("US");
	QuoteTime qtnowStart=CurrentTime();
	QuoteTime qtnow;
	qtnow = ex.NextOpen(qtnowStart); // new ---> do two days ahead
	long udate = (long) ex.NextOpen(qtnow).Date();

	Sflags[20]=4;

	int nrows=0;
	int paramsOK=0;
	char sqlCmd[LARGEBUFFSIZE];

	// US 
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	//	 write to stockParams OK table 
	ODBCConnection odbcHF;
	if(Sflags[6])
		odbcHF.Set("hfDebug","mercator1","DBacc101");
	else
		odbcHF.Set("hfStock","mercator1","DBacc101");
	odbcHF.Open();
	sprintf(sqlCmd,"select Count(symbol) from hfuniverse where idate=%d and secType != 'F' ",udate);

	vector<vector<string>> rowInfo;
	odbcHF.ReadTable(sqlCmd,&rowInfo);
	if(rowInfo.size()==1)
		nrows=atoi(rowInfo[0][0].c_str());
	if(nrows>2650) paramsOK=1;
	string texchange = "U"; 
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
		"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,texchange.c_str());
	odbcHF.ExecDirect(sqlCmd); 

	//US CEFS
	Sflags[0] = 115; 
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
//	 write to stockParams OK table 
	sprintf(sqlCmd,"select Count(symbol) from hfuniverse where idate=%d and secType = 'F' ",udate);
	vector<vector<string>> rowInfoF;
	odbcHF.ReadTable(sqlCmd,&rowInfoF);
	if(rowInfoF.size()==1)
		nrows=atoi(rowInfoF[0][0].c_str());
	if(nrows>150) paramsOK=1;
	texchange = "F"; 
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
		"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,texchange.c_str());
	odbcHF.ExecDirect(sqlCmd); 

	//// CANADA
	Sflags[0] = 105;  // Toronto
	Sflags[20]=10;

	Exchange exc("CA");
	qtnow = exc.NextOpen(qtnowStart); // new ---> do two days ahead
	udate = (long) exc.NextOpen(qtnow).Date();

	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	// write to stockParams OK table 
	ODBCConnection odbcHFC;
	if(Sflags[6])
		odbcHFC.Set("hfStockTsx_debug","mercator1","DBacc101");
	else
		odbcHFC.Set("hfStocktsx","mercator1","DBacc101");
	odbcHFC.Open();

	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d ",udate);
	vector<vector<string>> rowInfoC;
	odbcHFC.ReadTable(sqlCmd,&rowInfoC);
	nrows=0;
	if(rowInfoC.size()==1)
		nrows=atoi(rowInfoC[0][0].c_str());

	paramsOK=0;
	if(nrows>3500) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo)"
			"VALUES (%d,%d,%d,%d,%d,%d)",udate,nrows,nrows,1,1,paramsOK);

	odbcHFC.ExecDirect(sqlCmd); 

	return 0;
}

int mainPRODEU(int argc, char* argv[])
//int main(int argc, char* argv[])
{
	printf("calcParamsHFS\n");
	long useOm[1000];
	long useTm[1000];
	long useSm[1000];
	for(int i=0;i<1000;i++){
		useOm[i]=1;
		useTm[i]=1;
		useSm[i]=1;}
	useOm[52]=useOm[53]=useOm[54]=useOm[55]=useOm[60]=useOm[61]=0;
	
	vector<long> Sflags;
	Sflags.resize(50);

	Sflags[1] = 1;  // Sflags[1] = 1 ==> writeFilters; 2 = write to debug
	Sflags[2] = 1;  // Sflags[2] = 1 ==> writeWtsToDB
	Sflags[3] = 1;  // Sflags[3] = 1 ==> Add60m
	Sflags[4] = 0;  // Sflags[4] = 1 ==> wtsToDBAllDays
	Sflags[5] = 1;  // Sflags[5] = 1 ==> do OOS
	Sflags[6] = 0;  // Sflags[6] = 1 ==> write to Debug DB
					//indices  7 - 9 are tree related 
	Sflags[12] = 0; // Sflags[12] = 1 ==> calc MI filter
	Sflags[20] = 10;// nthreads
	Sflags[21] = 1;		// Sflags[21] = 1 ==> usePrimEx ticker

	long ndts=74; // 74

	ODBCConnection odbcHFC;
	if(Sflags[6]==0)
		odbcHFC.Set("hfStockEU","mercator1","DBacc101");
	else
		odbcHFC.Set("hfStockEU_debug","mercator1","DBacc101");

	odbcHFC.Open();
	char sqlCmd[LARGEBUFFSIZE];
	int nminrows=500;

	Exchange ex; 

	Sflags[0]  = 107; 
	string market="E";
	string	pseudomarket;
	pseudomarket = " exchange IN ('A','B','F','I','P','Z','X','C','W','Y','M','D','O','L')  ";
	ex.Set("FR");
	QuoteTime qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	long udate = (long) ex.NextOpen(qtnow).Date();
	cout << "do E" << endl;  
	cout << "udate = " << udate<< endl;
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
		sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and (exchange = '%s' ) ",udate, market.c_str());
		odbcHFC.ExecDirect(sqlCmd);
		sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and ( %s )",udate, pseudomarket.c_str());

		vector<vector<string>> rowInfoCL;
		odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
		int nrows=0;
		if(rowInfoCL.size()==1)
			nrows=atoi(rowInfoCL[0][0].c_str());
		int paramsOK=0;
			if(nrows>nminrows) paramsOK=1;
		sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
				"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
		odbcHFC.ExecDirect(sqlCmd); 
	}

	return 0;
}

int mainPRODASIA(int argc, char* argv[])
//int main(int argc, char* argv[])
{
	printf("calcParamsHFS\n");
	long useOm[1000];
	long useTm[1000];
	long useSm[1000];
	for(int i=0;i<1000;i++){
		useOm[i]=1;
		useTm[i]=1;
		useSm[i]=1;}
	useOm[52]=useOm[53]=useOm[54]=useOm[55]=useOm[60]=useOm[61]=0;
	
	vector<long> Sflags;
	Sflags.resize(50);

	Sflags[1] = 1;  // Sflags[1] = 1 ==> writeFilters;
	Sflags[2] = 1;  // Sflags[2] = 1 ==> writeWtsToDB
	Sflags[3] = 1;  // Sflags[3] = 1 ==> Add60m
	Sflags[4] = 0;  // Sflags[4] = 1 ==> wtsToDBAllDays
	Sflags[5] = 1;  // Sflags[5] = 1 ==> do OOS
	Sflags[6] = 0;  // Sflags[6] = 1 ==> write to Debug DB
					//indices  7 - 9 are tree related 
	Sflags[12] = 0; // Sflags[12] = 1 ==> calc MI filter
	Sflags[20] = 10; // numThreads

	long ndts=74;

	ODBCConnection odbcHFC;
	odbcHFC.Set("hfstockasia","mercator1","DBacc101");

	odbcHFC.Open();
	char sqlCmd[LARGEBUFFSIZE];
	int nminrows=500;

	QuoteTime qtnow; //=CurrentTime();
	Exchange ex; 
	string market;
	long udate = 0;

	// T
	Sflags[0] = 110;  
	ex.Set("JP");
	qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	udate = (long) ex.NextOpen(qtnow).Date();

	market="T";
	cout << "do T" << endl;  
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
	sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",udate, market.c_str());
	odbcHFC.ExecDirect(sqlCmd);
	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",udate, market.c_str());
	vector<vector<string>> rowInfoCL;
	odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
	int nrows=0;
	if(rowInfoCL.size()==1)
		nrows=atoi(rowInfoCL[0][0].c_str());
	int paramsOK=0;
		if(nrows>nminrows) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
			"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
	odbcHFC.ExecDirect(sqlCmd); 
	}

	// H
	ex.Set("HK");
	qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	udate = (long) ex.NextOpen(qtnow).Date();

	Sflags[0] = 112;  
	market="H";
	cout << "do H" << endl;  
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
	sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",udate, market.c_str());
	odbcHFC.ExecDirect(sqlCmd);
	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",udate, market.c_str());
	vector<vector<string>> rowInfoCL;
	odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
	int nrows=0;
	if(rowInfoCL.size()==1)
		nrows=atoi(rowInfoCL[0][0].c_str());
	int paramsOK=0;
		if(nrows>nminrows) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
			"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
	odbcHFC.ExecDirect(sqlCmd); 
	}

	// S
	ex.Set("AU");
	qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	udate = (long) ex.NextOpen(qtnow).Date();

	Sflags[0] = 113;  
	market="S";
	cout << "do S" << endl;  
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
	sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",udate, market.c_str());
	odbcHFC.ExecDirect(sqlCmd);
	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",udate, market.c_str());
	vector<vector<string>> rowInfoCL;
	odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
	int nrows=0;
	if(rowInfoCL.size()==1)
		nrows=atoi(rowInfoCL[0][0].c_str());
	int paramsOK=0;
		if(nrows>nminrows) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
			"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
	odbcHFC.ExecDirect(sqlCmd); 
	}


	// KR
	ex.Set("KR");
	qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	udate = (long) ex.NextOpen(qtnow).Date();

	Sflags[0] = 114;  
	market="K";
	string	pseudomarket;
	pseudomarket = " exchange IN ('K','Q')  ";

	cout << "do K" << endl;  
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
	sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",udate, market.c_str());
	odbcHFC.ExecDirect(sqlCmd);
//	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",udate, market.c_str());
	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and ( %s )",udate, pseudomarket.c_str());
	vector<vector<string>> rowInfoCL;
	odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
	int nrows=0;
	if(rowInfoCL.size()==1)
		nrows=atoi(rowInfoCL[0][0].c_str());
	int paramsOK=0;
		if(nrows>nminrows) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
			"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
	odbcHFC.ExecDirect(sqlCmd); 
	}

	// G
	ex.Set("SG");
	qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	udate = (long) ex.NextOpen(qtnow).Date();

	Sflags[0] = 118;  
	Sflags[21] = 1;		// Sflags[21] = 1 ==> usePrimEx ticker
	market="G";
	cout << "do G" << endl;  
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
	sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",udate, market.c_str());
	odbcHFC.ExecDirect(sqlCmd);
	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",udate, market.c_str());
	vector<vector<string>> rowInfoCL;
	odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
	int nrows=0;
	if(rowInfoCL.size()==1)
		nrows=atoi(rowInfoCL[0][0].c_str());
	int paramsOK=0;
		if(nrows>nminrows) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
			"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
	odbcHFC.ExecDirect(sqlCmd); 
	}

	// W
	ex.Set("TW");
	qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	udate = (long) ex.NextOpen(qtnow).Date();

	Sflags[0] = 119;  
	Sflags[21] = 1;		// Sflags[21] = 1 ==> usePrimEx ticker
	market="W";
	cout << "do W" << endl;  
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
	sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",udate, market.c_str());
	odbcHFC.ExecDirect(sqlCmd);
	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",udate, market.c_str());
	vector<vector<string>> rowInfoCL;
	odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
	int nrows=0;
	if(rowInfoCL.size()==1)
		nrows=atoi(rowInfoCL[0][0].c_str());
	int paramsOK=0;
		if(nrows>nminrows) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
			"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
	odbcHFC.ExecDirect(sqlCmd); 
	}

	return 0;
}

int mainPRODMA(int argc, char* argv[])
//int main(int argc, char* argv[])
{
	printf("calcParamsHFS\n");
	long useOm[1000];
	long useTm[1000];
	long useSm[1000];
	for(int i=0;i<1000;i++){
		useOm[i]=1;
		useTm[i]=1;
		useSm[i]=1;}
	useOm[52]=useOm[53]=useOm[54]=useOm[55]=useOm[60]=useOm[61]=0;
	
	vector<long> Sflags;
	Sflags.resize(50);

	Sflags[1] = 1;  // Sflags[1] = 1 ==> writeFilters;
	Sflags[2] = 1;  // Sflags[2] = 1 ==> writeWtsToDB
	Sflags[3] = 1;  // Sflags[3] = 1 ==> Add60m
	Sflags[4] = 0;  // Sflags[4] = 1 ==> wtsToDBAllDays
	Sflags[5] = 1;  // Sflags[5] = 1 ==> do OOS
	Sflags[6] = 0;  // Sflags[6] = 1 ==> write to Debug DB
					//indices  7 - 9 are tree related 
	Sflags[12] = 0; // Sflags[12] = 1 ==> calc MI filter
	Sflags[20] = 10; // numThreads
	Sflags[21] = 1;		// Sflags[21] = 1 ==> usePrimEx ticker

	long ndts=74;

	ODBCConnection odbcHFC;
	odbcHFC.Set("hfstockma","mercator1","DBacc101");

	odbcHFC.Open();
	char sqlCmd[LARGEBUFFSIZE];
	int nminrows=50;

	QuoteTime qtnow; //=CurrentTime();
	Exchange ex; 
	string market;

	// J
	Sflags[0] = 117;  
	ex.Set("ZA");
	qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	long udate = (long) ex.NextOpen(qtnow).Date();

	market="J";
	cout << "do J" << endl;  
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
	sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",udate, market.c_str());
	odbcHFC.ExecDirect(sqlCmd);
	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",udate, market.c_str());
	vector<vector<string>> rowInfoCL;
	odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
	int nrows=0;
	if(rowInfoCL.size()==1)
		nrows=atoi(rowInfoCL[0][0].c_str());
	int paramsOK=0;
		if(nrows>nminrows) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
			"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
	odbcHFC.ExecDirect(sqlCmd); 
	}

	return 0;
}

int mainPRODSA(int argc, char* argv[])
//int main(int argc, char* argv[])
{
	printf("calcParamsHFS\n");
	long useOm[1000];
	long useTm[1000];
	long useSm[1000];
	for(int i=0;i<1000;i++){
		useOm[i]=1;
		useTm[i]=1;
		useSm[i]=1;}
	useOm[52]=useOm[53]=useOm[54]=useOm[55]=useOm[60]=useOm[61]=0;
	
	vector<long> Sflags;
	Sflags.resize(50);

	Sflags[1] = 1;  // Sflags[1] = 1 ==> writeFilters;
	Sflags[2] = 1;  // Sflags[2] = 1 ==> writeWtsToDB
	Sflags[3] = 1;  // Sflags[3] = 1 ==> Add60m
	Sflags[4] = 0;  // Sflags[4] = 1 ==> wtsToDBAllDays
	Sflags[5] = 1;  // Sflags[5] = 1 ==> do OOS
	Sflags[6] = 0;  // Sflags[6] = 1 ==> write to Debug DB
					//indices  7 - 9 are tree related 
	Sflags[12] = 0; // Sflags[12] = 1 ==> calc MI filter
	Sflags[20] = 10; // numThreads
	Sflags[21] = 1;		// Sflags[21] = 1 ==> usePrimEx ticker

	long ndts=74;

	ODBCConnection odbcHFC;
	odbcHFC.Set("hfstocksa","mercator1","DBacc101");

	odbcHFC.Open();
	char sqlCmd[LARGEBUFFSIZE];
	int nminrows=50;

	QuoteTime qtnow; //=CurrentTime();
	Exchange ex; 
	string market;

	// J
	Sflags[0] = 121;  
	ex.Set("BR");
	qtnow=CurrentTime();
	qtnow = ex.NextOpen(qtnow); // new ---> do two days ahead
	long udate = (long) ex.NextOpen(qtnow).Date();

	market="S";
	cout << "do S" << endl;  
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));
	{
	sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",udate, market.c_str());
	odbcHFC.ExecDirect(sqlCmd);
	sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",udate, market.c_str());
	vector<vector<string>> rowInfoCL;
	odbcHFC.ReadTable(sqlCmd,&rowInfoCL);
	int nrows=0;
	if(rowInfoCL.size()==1)
		nrows=atoi(rowInfoCL[0][0].c_str());
	int paramsOK=0;
		if(nrows>nminrows) paramsOK=1;
	sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
			"VALUES (%d,%d,%d,%d,%d,%d,'%s')",udate,nrows,nrows,1,1,paramsOK,market.c_str());
	odbcHFC.ExecDirect(sqlCmd); 
	}

	return 0;
}

int mainPRODPTBOOST(int argc, char* argv[])
//int main(int argc, char* argv[])
{
	vector<long> Sflags;
	Sflags.resize(50);

	cout << "Fit 29 input 1 and 70 40 min models" << endl; 

	Sflags[6] = 0;  // Sflags[6] = 1 ==> write to Debug DB
	Sflags[7] = 1;  // Sflags[7] = 1 ==> calc trees
	Sflags[8] = 1;  // Sflags[8] = 1 ==> write trees to DB
	Sflags[9] = 1;  // Sflags[9] = 1 ==> do OOS cor for trees
	Sflags[20] =5;  // nThreads 

	for(int u=0;u<Sflags.size();u++)
		cout << "Sflags[" <<u<<"] = " << Sflags[u] << endl;   

	long ndts=0; // not used 
	long oosStartDate;
	long oosEndDate;

////  CHECK OLD MODELS 
vector<int> mkts;

//mkts.push_back(117);
//mkts.push_back(107);

//mkts.push_back(110);
//mkts.push_back(112);
//mkts.push_back(113);
//mkts.push_back(114);
//mkts.push_back(118);
//mkts.push_back(119);

//mkts.push_back(105);
//mkts.push_back(121);
mkts.push_back(101);
mkts.push_back(115);



for(int i=0;i<mkts.size();i++)
{
	Sflags[16]=1; // use f
	Sflags[0]=mkts[i];

	oosStartDate=20120131;
	oosEndDate  =20120220;
	cout << "oosStartDate = " << oosStartDate << endl;
	cout << "oosEndDate = " << oosEndDate << endl;

	cout << "Start " << Sflags[0] << endl;
	Sflags[14]=0; // start analysis with old model

	Sflags[11]=10*Sflags[0];
	Sflags[13] =43;  
	cout << "Starting " << Sflags[11] << endl;
	smodel(oosStartDate, oosEndDate,Sflags);

	Sflags[11]=100*Sflags[0];
	Sflags[13] =31;  // 70L
	cout << "Starting " << Sflags[11] << endl;
	smodel(oosStartDate, oosEndDate,Sflags);

	//// UPDATE MODELS
	Sflags[14]=10; // start new fit and analysis

	oosStartDate=20120215;

	cout << "oosStartDate = " << oosStartDate << endl;
	cout << "oosEndDate = " << oosEndDate << endl;

	Sflags[8] = 1;
	Sflags[20] =70;  // nThreads 

	Sflags[13] =31;  // 70 input
	Sflags[11]=100*Sflags[0];
	cout << "Starting " << Sflags[11] << endl;
	smodel(oosStartDate, oosEndDate,Sflags);

	// UPDATE NEW 1 MIN MODEL

	Sflags[8] = 1;  // Sflags[8] = 1 ==> write trees to DB
	Sflags[20] =29;  // nThreads 
	Sflags[13] = 43;  // 29 input model 1 min model 70 days 
	Sflags[11]=10*Sflags[0];
	cout << "Starting " << Sflags[11] << endl;
	smodel(oosStartDate, oosEndDate,Sflags);

	}
	return 0;
}
//
//////////////////// NON-PRODUCTION RELATED STUFF ////////////////////////////
//int mainTESTBM(int argc, char* argv[]) 
int main(int argc, char* argv[])  // ROB HERE
{
	printf("tstHFS\n");
	long useOm[1000];
	long useTm[1000];
	long useSm[1000];
	for(int i=0;i<1000;i++){
		useOm[i]=1;
		useTm[i]=1;
		useSm[i]=1;}
	useOm[52]=useOm[53]=useOm[54]=useOm[55]=useOm[60]=useOm[61]=0;
	vector<long> Sflags;
	Sflags.resize(50); 
	Sflags[3]  = 1;  // Sflags[3] = 1 ==> Add60m
	Sflags[5]  = 1;  // Sflags[5] = 1 ==> do OOS

	// safe or unsafe 
//!!!!!!!!!!!!!!!!!!!!!!! EXPER !!!!!!!!!!!!!!!!!!!!!
	int writeToDB = 0; // 0;
	Sflags[1]  =  writeToDB;  // Sflags[1] = 1 ==> writeFilters;
	Sflags[2]  =  0; //  writeToDB;  // Sflags[2] = 1 ==> writeWtsToDB
	Sflags[4]  =  writeToDB;  // Sflags[4] = 1 ==> wtsToDBAllDays
	Sflags[6]  =  1; // 0;  // Sflags[6] = 1 ==> write to Debug DB 
	if(Sflags[6]==1 && Sflags[1]==1)
		Sflags[1]=2; // write filters to debug

	Sflags[10] = 20110601; 
	long ndts  = 270;
	long udate = 20110724;
	Sflags[13] = 1;  // research = 1
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10;  // nThreads
	Sflags[21] = 0;  // use prim-ex 
	Sflags[23] = 0;  // 30 non-zero value affect frequency of sampling rate in textfile 
	Sflags[25] = 0;  // if = 1, then calculate spread signals and targets 
	//EXPER
	Sflags[30] = 0;  // 1 means do event stuff 
	Sflags[31] = 0;  // 1 means do MI study; 

	Sflags[0]  = 101;  //US 
	ndts	   = 1; // 270
	udate      = 20120405;
	Sflags[10] = 20110901; 
	Sflags[13] = 1;  // research = 1
	Sflags[16] = 1;	// 0 = e; 1 = f drive
	Sflags[20] = 1; // 4; 
	Sflags[21] = 0;  // use prim-ex 
	Sflags[30] = 0; // event 
	Sflags[31] = 0;
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0] = 115;  //US CEFS
	ndts  = 275;
	udate = 20120221;
	Sflags[10] = 20110601; 
	Sflags[16] = 1;	// 0 = e; 1 = f drive
	Sflags[20] = 4; 
	Sflags[21] = 0;  // use prim-ex 
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0] = 120;  //US 
	ndts  =  1;// 450; 
	udate =  20111208; // 20101102; 
	Sflags[21] = 0;  // use prim-ex 
	Sflags[10] = 20100901; 
	Sflags[16] = 0;	// 0 = e; 1 = f drive
	Sflags[20] = 1; // 4
	Sflags[30] = 1; // event 
	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0]  = 107; 
	udate = 20120405; // 20100203; 
	ndts  = 1; // 450; 
	Sflags[10] = 20110901;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; // 10; 
	Sflags[21] = 1;  // use prim-ex 
	Sflags[23] = 0; 
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));	

	Sflags[0]  = 117;  // ZA
	ndts  = 1; // 350; 
	udate = 20120211; 
	Sflags[10] = 20110601;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 1; // nthreads
	Sflags[21] = 1;  // use prim-ex 
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0]  = 105;  //CA 
	ndts	= 200; // 250; // 400; //270;
	udate =  20120510; // 20101208;
	Sflags[10] = 20110601;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; // 10; // nthreads
//	Sflags[13] = 1; // 77 =  netbook
	Sflags[21] = 0;  // use prim-ex 
	Sflags[23] = 0; // 30; // 30 non-zero value affect frequency of sampling rate in textfile 
	Sflags[30] = 0;
	Sflags[31] = 0;
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));	

	Sflags[0]  = 121;  
	ndts  = 1; // 300; 
	udate = 20120405; 
	Sflags[10] = 20110901;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; // nthreads
	Sflags[21] = 0;  // use prim-ex 
	Sflags[30] = 0;
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0]  = 110; // JP
	udate = 20120405; // 20100203; 
	ndts  = 1; // 450; 
	Sflags[10] = 20110601;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; 
	Sflags[21] = 0;  // use prim-ex 
	Sflags[30] = 0;
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0]  = 112;  //HK
	udate = 20120405; // 20100203; 
	ndts  = 1; // 270; // 450; 
	Sflags[10] = 20110601;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; // 10; 
	Sflags[21] = 0;  // use prim-ex
	Sflags[30] = 0; 
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0]  = 113;  //AU
	ndts  = 250; // 350; // 200; 
	udate = 20120405; // 20120330; // 20110818; // 20110620;
	Sflags[10] = 20100101;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; // 10; 
	Sflags[21] = 0;  // use prim-ex 
	Sflags[30] = 0;  // 1 means do event stuff 
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0]  = 114;  //KR
	ndts  = 1; // 450; 
	udate = 20120405; 
	Sflags[10] = 20110601;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; // nthreads
	Sflags[21] = 0;  // use prim-ex 
	Sflags[30] = 0; 
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0]  = 118;  
	ndts  = 275; // 300; 
	udate = 20120221; 
	Sflags[10] = 20110601;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; // nthreads
	Sflags[21] = 1;  // use prim-ex 
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));

	Sflags[0]  = 119;  
	ndts  = 275; // 300; 
	udate = 20120221; 
	Sflags[10] = 20110601;
	Sflags[16] = 1;  // 0 = e; 1 = f drive
	Sflags[20] = 10; // nthreads
	Sflags[21] = 1;  // use prim-ex 
//	Shf(&udate, &ndts, useOm, useTm, useSm, &(Sflags[0]));


	return 0;
}
struct modelRun
{
	int start;
	int end; 
	int model;
	int oneTen;
	int nonLinModel;
	int eOrF;
	int fitPred;
	int nThreads;
	int euMkt;
};


//int main(int argc, char* argv[])   // generate tree boosts 
int mainTBFitModels(int argc, char* argv[])
{
	printf("buildModel\n");
	vector<long> Sflags;
	Sflags.resize(50);

	// Sflags[11] = 0 ==> tm tree boost; = 1 = om tree; 2 = ompb; 3 = nnet; 4 = opt
	// Sflags[11] = 6 ==> tm tree boost with no linear model 
	// 400 is nnet for options 

	Sflags[6]  = 0; // 0;  // Sflags[6] = 1 ==> write to Debug DB

//	 test cat code 
	//Sflags[8]  = 0; 
	//Sflags[9]  = 1;
	//Sflags[0]  = 101;  // Sflags[0] = 1 ==> isNY;
	//Sflags[11] = 12; 

	Sflags[8]  = 0; // write to DB !!!!!!!!!!!!!!!!!!!!!

	Sflags[9]  = 1;  // do oos perf 

	Sflags[26] = 2; // specifies target for sprd model 0 = .1, 1 = .5, 2 = 2, 3 = 60, 4= 300;  

	long oosStartDate;
	long oosEndDate ;
	if(argc==3)
	{
		Sflags[0]=atoi(argv[1]);
		Sflags[11]=atoi(argv[2]);
	}

		// 12 is the 60 input model 

		// 19 is the CC model
		// 10 is the MI model with no book (39 sigs)
		// 11 is book with no MI
		// 13 is modified P and V 60 or 23 signal model
		// 14 is modified P and V 61 or 24 signal model	
	
		// 9 is the 39 - 3 input model for the US
	
		// 20 is a 57 input model using 250 days to fit
		// 21 is a 60 input model using 250 days to fit
		//10 is US 39 ordinary fit
		// 8 is US long fit
		// 30 is 70 input model 140
		// 31 is 70 input model 250
		// 34 = 31 except with ten min target + .5 * 60 +  .5 * 60intra
		// 35 = 31 except with 10 min target  + .5 * 60 + .25 * 60intra 
	
        // 36 is 62 input model = 70 input - 4 TOB - 4 minor 
		// 37  is 70 input using $ volume and $ price (for europe)  NEW 
		// 38 is 78 input model = 70 + 5 new wt book + 2 new bollinger + 1 moc
		// 52 is 71 input model - 70 +  MOC for canada
		// 39 is same as 37 but with 
	
		// 42 is same as 43 except bm pred is one min stock spec - no univ 
		// 43 is 29 input 70
	    // 44 is 36 input etf model, 70 days 
	    // 45 is 31 input model : BM + 1sec and .5 sec returns  
		// 46 add sprd in cents 
		// 47 29 input model but target is pure stock specific model residual 
		
		// 52 is 32 input TARGET = 60 second return model pure tb
		// 54 is the EC version of 52

		// 55 is 29 sig, target = 60 sec residual; 45 trees (for fits)
		// I think 53 i 29 sig, target = BM but add BM to target = 0 -> maybe for using BM model on event data? 
		
	    // 62 is 1 min model with qId 
		
		// 104 is 13 input sprd, 1 min target 
		// 103 is 13 input sprd, 2 sec target 
		// 101 is 13 input sprd, .1 sec target 
		// 102 is 13 input sprd, .5 min target 
		// 105 is 13 input sprd, 5 min target 
		// 106 is 1 min target  with more inputs - start with current book inputs and then think about it - maybe short term vol - 
		// or absolute value of returns? abs rets/vol 


		// 50 72 inputs. like 70L except 2 ETF signals
		// 51 72 inputs. same as 50 except target is 5 MIN

	    // 38 is 75 inputs 40 min ----> includes news signals

		// Sflags[22]=1; // use unhedged 1 min target for analysis

		//	Sflags[20]=55; // nthreads 
		//	Sflags[14]=10; // 1 = do bin; 0 = doAnalysis; 10 = do Analysis+Fit; 100 = doAnalysis,fit, preds ; 1000 = just preds; 10000 = analysis + preds 
		//  Sflags[14] = 4 make predictions; read in all data

		// Sflags[30] = 1 ==> useEventData 

	int nRuns=8;
	vector<modelRun> mR;
	mR.resize(nRuns);
	mR[0].start=20111207; // 20111101; 
	mR[1].start=20120215;
	mR[2].start=20111101;
	mR[3].start=20110331;
	mR[4].start=20110101;
	mR[5].start=20110101;
	mR[6].start=20110101;
	mR[7].start=20110101;

	mR[0].end=20111208; // 20110722; // 20110418;  //20091030;
	mR[1].end=20120430;
	mR[2].end=20111115;
	mR[3].end=20120221;
	mR[4].end=20110131;
	mR[5].end=20110131;
	mR[6].end=20110131;
	mR[7].end=20110131;

	mR[0].model=120; // 112;
	mR[1].model=105;
	mR[2].model=107;
	mR[3].model=107;
	mR[4].model=101;
	mR[5].model=101;
	mR[6].model=101;
	mR[7].model=101;
//42 = pure stock specific
	mR[0].nonLinModel=43; // 42; // 55; // 43; // 52; // 55 is EC 29? 
	mR[1].nonLinModel=42; // 45; // 44;
	mR[2].nonLinModel=42; // 51;
	mR[3].nonLinModel=42; // 44;
	mR[4].nonLinModel=2; // 44;
	mR[5].nonLinModel=2; // 51;
	mR[6].nonLinModel=2;
	mR[7].nonLinModel=2;

	mR[0].eOrF=0;
	mR[1].eOrF=1;
	mR[2].eOrF=0;
	mR[3].eOrF=0;
	mR[4].eOrF=1;
	mR[5].eOrF=1;
	mR[6].eOrF=1;
	mR[7].eOrF=1;

	mR[0].fitPred=4; // 4 = make lin bin files //1000000 1 = bin
	mR[1].fitPred=10;
	mR[2].fitPred=10;
	mR[3].fitPred=0;
	mR[4].fitPred=1000;
	mR[5].fitPred=1000;
	mR[6].fitPred=1000;
	mR[7].fitPred=1000;
	
	mR[0].nThreads=29; // 29; //29;
	mR[1].nThreads=29;
	mR[2].nThreads=5;
	mR[3].nThreads=5;
	mR[4].nThreads=13;
	mR[5].nThreads=13;
	mR[6].nThreads=13;
	mR[7].nThreads=13;

	mR[0].oneTen=10*mR[0].model;
	mR[1].oneTen=10*mR[1].model;
	mR[2].oneTen=10*mR[2].model;
	mR[3].oneTen=10*mR[3].model;
	mR[4].oneTen=1000*mR[4].model;
	mR[5].oneTen=1000*mR[5].model;
	mR[6].oneTen=1000*mR[6].model;
	mR[7].oneTen=1000*mR[7].model;

	int ns =0;
	int ne = 1;
// EXPER!!! read text files !!! 
	Sflags[30] = 1; // 1; 

	for(int i=ns;i<ne;i++)
	{
		Sflags[0]=mR[i].model;
		Sflags[11]=mR[i].oneTen;
		Sflags[13]= mR[i].nonLinModel;
		Sflags[14]= mR[i].fitPred;
		Sflags[16]= mR[i].eOrF;
		Sflags[20]= mR[i].nThreads;
		Sflags[19]= 100; // number of days to bin
		Sflags[18]= 100; // number of bins
		Sflags[24]= mR[i].euMkt;
		Sflags[26]=i; // target for sprd model 
		smodel(mR[i].start,mR[i].end,Sflags);
	}

	// OPTIONS
	Sflags[14] = 10; //10; 
	Sflags[8]  = 0; 
	Sflags[9]  = 1;

	Sflags[11] = 49; // 48; 
	Sflags[20] = 52; // 35; // nthreads 
	Sflags[29] = 1; // 1 => don't use piecewise linear models 

	Sflags[22]=0; // 0 = use local option data	; 1 = use data on 46 

	//Sflags[14]=0; // 1 = do bin; 0 = doAnalysis; 10 = do Analysis+Fit; 100 = doAnalysis,fit, preds ; 1000 = just preds; 10000 = analysis + preds 
	oosStartDate = 20100901; // 20100517;  
	oosEndDate   = 20101004; // 20100520; // 520;//224; // 117; 
//	smodel(oosStartDate, oosEndDate,Sflags);

	return 0;
} 

//int main(int argc, char* argv[])   // generate tree boosts 
int mainMITest(int argc, char* argv[])
{

	// 1. define market etc 

	int model = 101; 
	int n1sec = 60*60*6.5; 
	int gPts = (int)(n1sec/GRID_INTERVAL + 1); 
	string exchangeList="('U')";

	// 2. set date; next step 

	vector<int> idts;
	idts.resize(1);
	idts[0] = 20110801; 
	int n = 0; 

	// 3. read trades and orders.
		
//	calcMISigs mIObj(idts[n],model,mIBinsPerSampleTime*gPts,exchangeList);
//	mIObj.doMICalcs(sigc,Nids);
	
	// 4. for each symbol, calculate the pnl at various time scales



	// 5. condition this on other trades made on the same signal 


	return 0;
}





////int main(int argc, char* argv[])   // nnet stuff
//int mainFitNNModels(int argc, char* argv[])
//{
//	printf("buildModel\n");
//	vector<long> Sflags;
//	Sflags.resize(13);
//
//	Sflags[0] = 0;  // Sflags[0] = 1 ==> isNY;
//	Sflags[1] = 0;  // Sflags[1] = 1 ==> writeFilters;
//	Sflags[2] = 0;  // Sflags[2] = 1 ==> writeWtsToDB
//	Sflags[3] = 1;  // Sflags[3] = 1 ==> Add60m
//	Sflags[4] = 0;  // Sflags[4] = 1 ==> wtsToDBAllDays
//	Sflags[5] = 1;  // Sflags[5] = 1 ==> do OOS
/////!!!!! //// 
//Sflags[6] = 0;  // Sflags[6] = 1 ==> write to Debug DB
//Sflags[8] = 1;  // Sflags[8] = 1 ==> write trees to DB
//
//Sflags[7] = 1;  // Sflags[7] = 1 ==> calc trees; NOT used 
//
//
//Sflags[9] = 1;  // Sflags[9] = 1 ==> do OOS cor for trees
//Sflags[11] = 100;  // Sflags[11] = 0 ==> tm tree boost; = 1 = om tree; 2 = ompb; 3 = nnet; 4 = opt
//                  // Sflags[11] = 6 ==> tm tree boost with no linear model 
//				  // = 7 ==> treeboost + lin 
//				  // 8 ==> treeboost + BM 
//	int time = 9;
//	if(argc==4)
//	{
//		Sflags[0]=atoi(argv[1]);
//		time     =atoi(argv[2]);
//		Sflags[11]=atoi(argv[3]);
//	}
//
//	vector<long> newdts;
//	vector<long> oosdts;
//	int nmdts=10;
//	newdts.resize(nmdts);
//	oosdts.resize(nmdts);
//
//	newdts[0]=20050614;  // udates
//	newdts[1]=20050815; 
//	newdts[2]=20051007; 
//	newdts[3]=20051129; 
//	newdts[4]=20060125; 
//	newdts[5]=20060317; 
//	newdts[6]=20060517; 
//	newdts[7]=20060726; 
//	newdts[8]=20060915; 
//	newdts[9]=20061023; // should be pushed out 
//
//	oosdts[0]=20050718;  // oos dates
//	oosdts[1]=20050914; 
//	oosdts[2]=20051104; 
//	oosdts[3]=20051228; 
//	oosdts[4]=20060223; 
//	oosdts[5]=20060424; 
//	oosdts[6]=20060623; 
//	oosdts[7]=20060824;
//	oosdts[8]=20061004;
//	oosdts[9]=20061024;  // NB same as 8
//
//	long udateS  = newdts[time];
//	long pdateE = oosdts[time]; 
////	long udateS  = 20061002;
////	long pdateE  = 20061002; 
//
////	if(Sflags[11]==4)
////	{
////		udateS  = 20060823;
////		pdateE = 20060923;
////	}
//
//	long ndts=140; // is irrelevant 
//
//
//	int nsigs = 4; 
//	int nnodes = 5;
//	fitNNet( "e:\\hfs\\optimalRamp\\", // where summary stats will go
//					nsigs,   // how many signals (not including constant offset or target) 
//					nnodes,    // how many hidden nodes
//					0.0000F,    // regularization term; set it to zero to start
//					0.0000F,    // regularization term; set it to whatever regB is
//					0,     // random seed to initialize wts 
//					"e:\\hfs\\optimalRamp\\aTrdsFit.txt",  // e.g. "e:\\hfs\\optimalRamp\\dataFit.txt"    format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
//					"e:\\hfs\\optimalRamp\\aTrdsTest.txt" // e.g. "e:\\hfs\\optimalRamp\\dataTest.txt"   format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
//				 ); 
//
//	nNetPred("e:\\hfs\\optimalRamp\\",// where output will go
//					nsigs,   // how many signals (not including constant offset) 
//					nnodes,    // how many hidden nodes
//					"e:\\hfs\\optimalRamp\\NetWts0-0.txt", // e.g. "e:\\hfs\\optimalRamp\\NetWts0-0.txt"    format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
//					50,  // row to read wts from in file; corresponds to number of iterations in fit
//					"e:\\hfs\\optimalRamp\\aTrdsTest.txt" // e.g. "e:\\hfs\\optimalRamp\\dataTest.txt"   format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
//				 );
//
////	for(int k=0;k<2;k++)  // NB k<1
////	{
////		Sflags[0]=k;
////		for(int i=5;i<9;i++)// newdts.size();i++)
////		{
////		long udateS = newdts[i];  // data to make tree strictly prior to this date/		
////		long pdateE = newdts[i+1]; // data to make preds prior to this date
////		long pdateE = oosdts[i]; // data to make preds prior to this date
//
////		SFitTreeBoost(&udateS, &ndts, &pdateE, &(Sflags[0]));
//
////		Shfnet(&udateS, &ndts, &pdateE, &(Sflags[0]));
////		ShfnetBoost(&udateS, &ndts, &pdateE, &(Sflags[0]));
////		Shflin(&udateS, &ndts, &pdateE, &(Sflags[0]));
////		}
////	}
//	return 0;
//}
//
//int maingetOMPriceGrid(int argc, char* argv[])
////int main(int argc, char* argv[])
//{
//	int sdate = 20060701;	
//	int edate = 20070226;
//	int nDates=0;
//
//	if(argc==3)
//	{
//		sdate=atoi(argv[1]);
//		edate=atoi(argv[2]);
//	}
//
//	string market = "N";
//	getValidDatesSdEd(edate,sdate,&nDates,&nDates,0,market);
//	vector<int> testDates;
//	if(nDates>0)
//	{
//		testDates.resize(nDates);
//		getValidDatesSdEd(edate,sdate,&nDates,&(testDates[0]),1,market);
//		for(int i=0;i<nDates;i++)
//		{
//			char fname[BUFFSIZE];
//			sprintf(fname,"e:\\griddata\\oneMinPrices\\%i.txt",testDates[i]);
//			//open file for binary reading
//			fstream fsRead(fname,ios::in);
//			long dt=testDates[i];
//			if( !fsRead.is_open() ) //check whether file was opened for reading
//				getOMPriceGrid(&dt);
//		}
//	}
//	return 0;
//}
//
////// OTHER STUFF 
//// calc I second returns for the binary data 
//#define MIN_SXF_NQUOTES 1000
////int main(void)
//
//
//// derivative of objective function in my portfolio optimization routine
////  sum_i  ( profit - r*n*S - k/2 n^2 S^2) 
//struct portOptParams
//	{	
//	double	r;  // =  rate /252 ; multiplies spot and shares 
//	double  spot;
//	double  vol; // volatility - on the order of 100; what appears in 10min params table
//	double  alpha;  // .534
//	double  beta; // .794
//	double  g;   // .00093; profit per day = g * n^alpha * vol^beta
//	double  k;  // risk coef; determines size of portfolio	
//	};
//
//double dObjFunc(const double x,const void* params)
//{	const portOptParams* op=(const portOptParams*)params;
//		
//	double dobj = op->alpha * op->g * pow(op->vol,op->beta) * pow(x,op->alpha-1);
//	dobj -= op->r;
//	dobj -= op->k * op->spot * x;
//	return(dobj);
//}
//
//
////int main(int argc, char* argv[])
//int mainBrentTest(int argc, char* argv[])
//{
//	portOptParams op;
//	op.alpha = .534;
//	op.beta  = .794;
//	op.g     = .00093; 
//	op.spot = 30;
//	op.r = .01;
//	op.r /= 252.;
//	op.vol = 122;
//	op.k = .000000002; 
//
//	// read in SQL data 
//	ODBCConnection hfData("hfstock","mercator1","DBacc101");
//	string sqlstring;
//	sqlstring = "SELECT d.symbol, d.shortrebate, p.close_, p.volatility, p.volume FROM desbalance d,  stockparams10bysymbol p where d.idate = 20070720 and  d.idate = p.idate and d.isinUniverse = 1 and p.itime = 0 and p.inUniverse > 0 and p.symbol = d.symbol";
//	vector<vector<string> >   rebates;
//	hfData.ReadTable(sqlstring,&rebates);
//
////	sqlstring = "SELECT symbol,close_, volatility FROM stockparams10bysymbol where idate = 20070720 and inUniverse >0 and itime = 0 ";
////	vector<vector<string> >   params;
////	hfData.ReadTable(sqlstring,&params);
//
//	pair<double,double> bds;
//	bds.first = .1;
//	bds.second = 20000;
//	double prec;
//	prec=1.; 
//
//	vector<double> pos;
//	vector<double> brentpos;
//	vector<double> adjpos;
//	pos.resize(rebates.size());
//	brentpos.resize(rebates.size());
//	adjpos.resize(rebates.size());
//	double  tot=0,brenttot=0,adjtot=0; 
//
//	for(int i=0; i<rebates.size();i++)
//	{
//		op.spot = atof(rebates[i][2].c_str());
//		op.r = 0.;
//		op.vol = atof(rebates[i][3].c_str());
//		pos[i] = pow( (op.alpha*op.g*pow(op.vol,op.beta))/(op.k*op.spot), 1/(2.-op.alpha)); 
//		bds.second = 100 + pos[i]; 
//		brentpos[i]=  BrentRoot(dObjFunc,(const void*)&op,bds,&prec,1000);
//	
//		pos[i] = min(pos[i], .2* atof(rebates[i][4].c_str()));
//		brentpos[i] = min(brentpos[i], .2* atof(rebates[i][4].c_str()));		
//		
//		pos[i] *= op.spot;
//		brentpos[i] *= op.spot;
//
//		tot+=pos[i];
//		brenttot+=brentpos[i];
//
//		op.r = .0505  - atof(rebates[i][1].c_str()) ;
//		op.r /= 252.;
//		adjpos[i] =  BrentRoot(dObjFunc,(const void*)&op,bds,&prec,1000);
//		adjpos[i] = min(adjpos[i], .2* atof(rebates[i][4].c_str()));	
//
//		adjpos[i] *= op.spot;		
//		adjtot+=adjpos[i];
//	}
//	
//	op.k = .000000001730; 
//	adjtot=0;
// 	for(int i=0; i<rebates.size();i++)
//	{
//		op.spot = atof(rebates[i][2].c_str());
//		op.r = 0.;
//		op.vol = atof(rebates[i][3].c_str());
//		double tmp = pow( (op.alpha*op.g*pow(op.vol,op.beta))/(op.k*op.spot), 1/(2.-op.alpha)); 
//		bds.second = 100 + tmp; 
//		
//		op.r = .0505  - atof(rebates[i][1].c_str()) ;
//		op.r /= 252.;
//
//		adjpos[i] =  BrentRoot(dObjFunc,(const void*)&op,bds,&prec,1000);
//		adjpos[i] = min(adjpos[i], .2* atof(rebates[i][4].c_str()));	
//
//		adjpos[i] *= op.spot;		
//		adjtot+=adjpos[i];
//	}
//	
//
//	fstream fsWrite("e:\\rebateadjposlim.txt",ios::out);
//	fsWrite.precision(6);
//	fsWrite << "ticker" << "\t" << "maxrebate-rebate" << "\t" << "spot" << "\t" 
//		<< "volat" << "\t" << ".2*volu" << "\t" << "analyticPos" <<  "\t" << "brentPos" 
//		<<  "\t" << "rebateAdjPos" << endl;
//
//	for(int i=0;i<rebates.size();i++)
//	{
//		fsWrite << FirstWord(rebates[i][0].c_str()) << "\t";
//		op.r = .0505  - atof(rebates[i][1].c_str()) ;
//		fsWrite << op.r << "\t";
//
//		op.spot = atof(rebates[i][2].c_str());
//		fsWrite << op.spot << "\t";
//
//		op.vol = atof(rebates[i][3].c_str());
//		fsWrite << op.vol << "\t";
//
//		fsWrite << op.spot * .2*atof(rebates[i][4].c_str()) << "\t";
//
//		double tmp = pow( (op.alpha*op.g*pow(op.vol,op.beta))/(op.k*op.spot), 1/(2.-op.alpha)); 
//		bds.second = 100 + tmp; 
//		
//		fsWrite << pos[i] << "\t";
//		fsWrite << brentpos[i] << "\t";
//		fsWrite << adjpos[i] << endl;
//	}
//
//	
//	return 0;
//}


//int mainTest(int argc, char* argv[])
//{
//	Exchange ex("US");
// 	char fname[BUFFSIZE];
//	//get all days that have valid data 
//	int idx=0;
//	vector<int> dates;
//	dates.resize(10);
//	dates[0]=20061201;
//	dates[1]=20061129;
//	dates[2]=20061127;
//	dates[3]=20061122;
//	dates[4]=20061121;
//	dates[5]=20061120;
//	dates[6]=20061117;
//	dates[7]=20061116;
//	dates[8]=20061115;
//	dates[9]=20061114;
//	string tbinDir="\\\\smrc-chi-lacie3\\data\\optionSample\\20070618\\";
////	string tbinDir="E:\\optionSample\\20070618\\";
////	string tbinDir="W:\\optionSample\\20070618\\";
//
//	//const int firstDate=20060313;
//	//const int lastDate=20070610;
//	//const int nDaysFit=90;
//	const int nUniverse=900;
//	//const double inpLimit=4.;//restrict inputs to 4 stddev
//	////2x24 input model fit to on returns
//	//HfoForecParams<hfoLinFrc<BilinInput24ON> > olsParams;
//	//olsParams.LoadData("\\\\smrc-chi-lacie3\\data\\optionSample\\OLS0706\\on\\hybrid\\bil24on",nUniverse,nDaysFit,firstDate,lastDate);
// 
//	for(unsigned dt=0;dt<dates.size();++dt)
//	{	int idate=dates[dt];
//		//open the file with sample data
//
//		const int BUFF_SIZE =  0x80000;
//		char buffer[BUFF_SIZE+1];
//
//		sprintf(fname,"%s\\smpl%d_%d.bin",tbinDir.c_str(),idate,nUniverse);
//		fstream fs2(fname,ios::in|ios::binary);
//
//		std::streambuf * pbuf;
//		pbuf = fs2.rdbuf();
//		pbuf->pubsetbuf(buffer,BUFF_SIZE);
//
//		if(fs2.is_open())
//		{   //load contract mask information for idate
//			//sprintf(fname,"%s\\cm%d_%d.txt",binDir.c_str(),idate,nUniverse);
//			//ContractMasks cm;
//			//cm.LoadFromTextFile(fname,ex);
//
//			////extract universe of underlying stocks
//			//vector<string> uni=cm.UnderSyms();
//
//			////load tomorrow's data (average spot and average mid premium)
//			//map<int,pair<double,double> > tomData;
//			//int tomDate=(int)ex.NextClose(QuoteTime(idate,200000,ex.TZ())).Date();
//			//LoadTomData(tomDate,cm,th,&tomData);
//
//			////load today's stock price data (need for delta hedging)
//			//StockReturn sRet(idate);
//			//for(unsigned u=0;u<uni.size();++u)
//			//	sRet.InsertUniverse(uni[u]);
//			//sRet.DoneUniverse();
//
//			////load today's index returns
//			//MarketReturn mRet(idate);
//			//hfoLinFrc<BilinInput24ON> lfc(BilinInput24ON(),10);
//
//			////extract parameters
//			//int paramsOK = olsParams.ExtractParams(lastDate,nDaysFit,&lfc); 
//			////if(!olsParams.ExtractParams(lastDate,nDaysFit,&lfc))
//			////	continue;
//			////init forecast with input limit
//			//lfc.InitForecast(inpLimit);
//			//
//			// read option tick data
//			while(true)
//			{   OptionDataPoint200707 odpOld;//old data format needed to load data before 7/2007
//				fs2.read((char*)&odpOld,sizeof(OptionDataPoint200707));
//				if(!(fs2.rdstate()==0))
//					break;
//			
//				//convert into current format (no LT forecast)
////				OptionDataPoint odp;
////				odpOld.Extract(&odp);
//		
//				//check for data validity
////				if(odp.inputs.spot<=0.||odp.inputs.midPrice<=0.||odp.fwdPrice120<=0.||odp.fwdPrice180<=0.||odp.closePrice<=0.)
////					continue;
//
////				//retrieve contract mask information for contract ID
////				Option opt;
////				if(!cm.FindContract(odp.inputs.contractID,&opt))
////				{	ERROR_HANDLER("unknown contract ID",EL_WARNING);//this should not happen
////					continue;
////				}
////
//////Calculate all the pieces needed for the target:
//////The over-night target is defined as the price difference between now tomorrow's average price,
//////market-hedged between 1m and 120m and delta-hedged between 120m and tomorrow.
//////The different hedging period are used to avoid hedging away the underlying forecast
////
////				int uSymID=HFO_CM_USYM_ID(odp.inputs.contractID);
////
////				//market return between now +1m and now +120m
////				double mRet120=mRet.GetReturn(odp.inputs.msecs+60000,odp.inputs.msecs+7200000);
////
////				//underlying return between now and now +120m
////				double stockRet120=sRet.GetReturn(uSymID,odp.inputs.msecs,odp.inputs.msecs+7200000);
////
////				//market hedged underlying return (no hedge in the first minute)
////				double stockRet120H=stockRet120 -mRet120;
////
////				//underlying return between now and now and the close
////				double stockRetCls=sRet.GetReturn(uSymID,odp.inputs.msecs,NYSE_CLOSE_MSECS);
////
////				//market hedged 120m target
////				double tgt120H=(odp.fwdPrice120-odp.inputs.midPrice)/odp.inputs.spot -odp.inputs.delta*mRet120;
////
////				//target to close
////				double tgtClose=(odp.closePrice-odp.inputs.midPrice)/odp.inputs.spot;
////
////				//hedged target to close (no hedge between 0 and 1m, market hedge between 1m and 120m, delta hedge between 120m and close)
////				double tgtCloseHD=tgtClose-odp.inputs.delta*(stockRetCls -stockRet120H);
////				
////				//overnight target defaults to close target
////				double tgtTom=tgtClose;
////
////				//hedged overnight target defaults to hedged close target
////				double tgtTomHD=tgtCloseHD;
////				map<int,pair<double,double> >::iterator itTom=tomData.find(odp.inputs.contractID);
////				if(itTom!=tomData.end())//calculate overnight target (if not available use close target)
////				{	double fwdSpot=itTom->second.first;
////					double fwdMid=itTom->second.second;
////					double stockRetTom=fwdSpot/odp.inputs.spot -1.;			
////					tgtTom=(fwdMid-odp.inputs.midPrice)/odp.inputs.spot;
////					tgtTomHD=tgtTom -odp.inputs.delta*(stockRetTom -stockRet120H);
////				}
////
////				//skip outliers
////				if(fabs(tgtTom)>0.15 || fabs(tgtTomHD)>0.15 || fabs(tgt120H)>0.15)
////					continue;
////				
//				++idx;
//			}
//		}
//		cout << "date = " << "\t" << idate << "\t" <<  "idx = " << idx << endl; 
//	}
//	return idx; 
//}

//




