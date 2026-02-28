#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>
#include <time.h> 

using namespace std;


void writeCovs(dynCoVar * cov, int time, string uid)
{
	char fsigs[BUFFSIZE];
	sprintf(fsigs,"%scov.%d.%d.%s.txt",DEBUG_DIR, time, cov[0].date, uid.c_str() );
	fstream fsTMSPCov(fsigs,ios::out);
	fsTMSPCov.precision(6);

	fsTMSPCov << cov[0].npts << endl;

	for(int i=0;i<cov[0].size;i++)
		fsTMSPCov << cov[0].rhs[i] << "\t";
		fsTMSPCov << endl;

	for(int i=0;i<cov[0].size;i++)
		fsTMSPCov << cov[0].rhs2[i] << "\t";
		fsTMSPCov << endl;

	double **scov;
	scov  = dmatcalloc(cov[0].size, cov[0].size);
	int ic=0;
	for(int j=0;j<cov[0].size;j++)
	{	
		for(int k =0;k<=j;k++) 
		{
			scov[j][k]  = scov[k][j]  = cov[0].cov[ic];
			++ic;
		}
	}		

	for(int i=0;i<cov[0].size;i++)
	{
		for(int j=0;j<cov[0].size;j++)
			fsTMSPCov << scov[i][j] << "\t";
	
		fsTMSPCov << endl;
	}

	dmatfree(scov,cov[0].size); 
	return;
}


void CALL_CONVENTION writeTSCovs(fstream& fscovs, tsCov** cov, int tsLen, tsmodel mod)
{
	int i,j,k;
	int numTs = mod.numTs;

	for(i=0; i< numTs; i++)
		for(j=0;j<numTs;j++)
			fscovs << cov[i][j].func << "\t" << cov[i][j].p[0] << "\t" << cov[i][j].p[1] << "\t" << cov[i][j].p[2] << endl;

	fscovs << "lag" << "\t";
	for(i=0; i< numTs; i++)
		for(j=0;j<numTs;j++)
			fscovs << i << j << "\t" << "covfit" << "\t" << "cor" << i << "\t" << "corfit" << i << "\t" ;

	fscovs << endl;
	
	for(i=0;i<tsLen;i++) 
		{
			fscovs << i;
			for(j=0;j<numTs;j++)
				for(k=0;k<numTs;k++)
					fscovs << "\t" << cov[j][k].cov[i] << "\t" << cov[j][k].covfit[i] << "\t" << cov[j][k].cor[i] << "\t" << cov[j][k].corfit[i];
			fscovs << "\t" << endl;
		} 

	return;
}

void writegSigs(gSig* gsig, string where)
{
	fstream fgsig(where.c_str(),ios::out);
	fgsig << "time" << "\t" << "spxPspx" << "\t" << "spfPspx" << "\t" << 
				"rusfPspx" << "\t" << "lcPlc" << "\t" << "lcPlc5" << "\t" << 
				"spfPlc" << "\t" << "rusfPlc" << "\t" << endl;

	for(int i=0;i<gsig[0].gPts;i++) 
		fgsig << i*GRID_INTERVAL << "\t" << 
			gsig[0].spxPspx[i] << "\t" << gsig[0].spfPspx[i] << "\t" << 
			gsig[0].rusfPspx[i] << "\t" << gsig[0].lcPlc[i]  << "\t" <<
			gsig[0].lcPlc5[i] << "\t" << gsig[0].spfPlc[i] << "\t" << 
			gsig[0].rusfPlc[i] << "\t" << endl;

	return; 
}

void writeWts(weights* wts, int exper)
{
	// this function will have five parts.
	// - write the 1 min wts
	// - write the 1 min univ wts
	// - write the fac wts
	// - write the 10 min wts
	// - write the 60 min wts

	char fsigs[BUFFSIZE];
	int i;

	sprintf(fsigs,"%sOMwts-%s-%d-%d.txt",DEBUG_DIR, wts[0].market.c_str(), wts[0].date, exper);
	fstream fOM(fsigs,ios::out);

/*	sprintf(fsigs,"%sOMUnivwts-%s-%d-%d.txt",DEBUG_DIR, wts[0].market.c_str(), wts[0].date, exper);
	fstream fOMUniv(fsigs,ios::out);

	sprintf(fsigs,"%sFACwts-%s-%d-%d.txt",DEBUG_DIR, wts[0].market.c_str(), wts[0].date, exper);
	fstream fFAC(fsigs,ios::out);

	sprintf(fsigs,"%sTMwts-%s-%d-%d.txt",DEBUG_DIR, wts[0].market.c_str(), wts[0].date, exper);
	fstream fTM(fsigs,ios::out);
*/
//	sprintf(fsigs,"%sTMewts-%s-%d-%d.txt",DEBUG_DIR, wts[0].market.c_str(), wts[0].date, exper);
//	fstream fTMe(fsigs,ios::out);

//	sprintf(fsigs,"%sSMwts-%s-%d-%d.txt",DEBUG_DIR, wts[0].market.c_str(), wts[0].date, exper);
//	fstream fSM(fsigs,ios::out);

	for(i=0;i<wts[0].nsyms;i++)
	{
	//	fFAC << wts[0].stweight[i].uid;
		fOM  << wts[0].stweight[i].uid;
		fOM  << "\t" << wts[0].stweight[i].ticker;
		fOM  << "\t" << wts[0].stweight[i].exchange;
		fOM  << "\t" << wts[0].stweight[i].exchangeChar;
		fOM  << "\t" << wts[0].stweight[i].inUniverse;

	//	for(int j=0;j<FAC_NUM_SIG;j++)
	//		fFAC << "\t" << wts[0].stweight[i].Fweight[j]; 
		for(int j=0;j<OM_NUM_ERR_SIG;j++)
			fOM << "\t" << wts[0].stweight[i].omweight[j]; 
	//	fFAC<<endl;
		fOM<<endl;
	}
	return;
}

// USS = Universal and stock specific OM model
void writeOMUSSWtsToDB(int udate, long* Sflags,  weights *wts)
{
	int osV, osS, osSprd;
	int ntsigs, nsigg, npsigs;
	double omwts[OM_NUM_BASIC_SIG];

	ntsigs = OM_NUM_SIG;         // eg 64
	npsigs = OM_NUM_BASIC_SIG;   // eg 16
	nsigg  = ntsigs/npsigs;      // eg 4
	
	osV = npsigs;
	osS = 2*npsigs;
	osSprd = 3*npsigs;

	ODBCConnection odbcHFWrite;	
	if(Sflags[0]==101 || Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120)
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfDebug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStock","mercator1","DBacc101");
	}
	else if(Sflags[0] ==105) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStockTsx_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStocktsx","mercator1","DBacc101");
	}
	else if((Sflags[0]>=106 && Sflags[0]<=109) ) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStockEU_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStockEU","mercator1","DBacc101");
	}
	else if(Sflags[0]==110 || Sflags[0]==112|| Sflags[0]==113|| Sflags[0]==114 || Sflags[0]==118 || Sflags[0]==119) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStockasia_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStockasia","mercator1","DBacc101");
	}
	else if(Sflags[0]==117) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStockma_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStockma","mercator1","DBacc101");
	}
	else if(Sflags[0]==121) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStocksa_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStocksa","mercator1","DBacc101");
	}
	odbcHFWrite.Open();
	char sqlCmd[LARGEBUFFSIZE];
	
	// delete table 
	if(Sflags[0] == 101 || Sflags[0]==105) 
	{
		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);
	}	
	else if( (Sflags[6] == 1) && ( Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120) ) 
	{
//      NEVER delete because this is to the US prod db
		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);
	}	
	else if(Sflags[0]==108 || Sflags[0]==110 || Sflags[0]==112|| Sflags[0]==113|| Sflags[0]==117
		|| Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121) 
	{
		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and exchange = '%s' ",udate, wts[0].market.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and exchange = '%s' ",udate,wts[0].market.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and exchange = '%s'",udate,wts[0].market.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);
	}
	else if(Sflags[0]==107) 
	{
		string mkt;
		mkt = " exchange IN ('A','B','F','I','P','Z','X','C','W','Y','M','D','O','L')  ";

		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);
	}
	else if(Sflags[0]==114) 
	{
		string mkt;
		mkt = " exchange IN ('K','Q')  ";

		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);
	}

	// added for LSE/euronext etc 
	vector<int> timeSliceStart;
	timeSliceStart.push_back(0);
	int timeFac =  ceil( float(wts[0].gpts-1)/NUM_TIME_SLICES );
	int tgrp=0;
	for(int z=0;z<wts[0].gpts-1;z++)
	{
		int timeGrp = z/timeFac;
		if(timeGrp>tgrp)
		{
			tgrp++;
			timeSliceStart.push_back(30*z);
		}
	}
	if(timeSliceStart.size()!=NUM_TIME_SLICES )
		cout << "problem in HFWrite: timeSliceStart isn't correct length" << endl;

	for(int n=0;n<wts[0].nsyms;++n)
	{	
		if(wts[0].stweight[n].omweight[2] <= -100)
			continue; 
		if(Sflags[0] != 110 && Sflags[0]!= 112 && Sflags[0]!= 118) // new on 20080826
		{
			if(wts[0].stweight[n].omweight[2] <= -100 || wts[0].stweight[n].omweight[0] == 0) 
				continue; 
		}

		if(wts[0].stweight[n].volume <= 1 || wts[0].stweight[n].close <= MIN_PRICE ||
				wts[0].stweight[n].volatility <= 0.00001 || wts[0].stweight[n].medSprd <= .00001)
			continue;
		if( strcmp(wts[0].stweight[n].ticker,"")==0)
			continue;

		double logV = log10(wts[0].stweight[n].volume);
		double logS = log10(wts[0].stweight[n].close);

		for(int u=0;u<NUM_TIME_SLICES;u++)
		{
			for(int i=0;i<OM_NUM_BASIC_SIG;i++)
			{
				omwts[i] =  wts[0].weight1[u][i]  + logV * wts[0].weight1[u][i+osV] + 
							logS * wts[0].weight1[u][i+osS]; 
			
				// to which must be added the stock specific correction

if(Sflags[0] != 110 && Sflags[0]!= 112 && Sflags[0]!= 118) // new on 20080826 
				omwts[i] +=	wts[0].stweight[n].omweight[i];
else{
	if(wts[0].valid1Err) // new on 20080826 
omwts[i] +=	wts[0].stweight[n].omweight[i];
}
	// EXPER!!!
if(DOPSS && Sflags[0] == 105 && wts[0].stweight[n].inUniverse > -2)
		omwts[i] =	wts[0].stweight2[n].omweight[i];

			}

			int inUniv=wts[0].stweight[n].inUniverse;

			if(Sflags[0]==101||Sflags[0]==115||Sflags[0]==116||Sflags[0]==120)
			{
				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime, idate,qutImb,fillImb,ret,hilo,retMkt,retFut,lowcapIdx,lowcapFut,inUniverse,qutImb1,qutImb2, midOff1,midOff2, russIdx, russLowcap, mret300, mret300lag) "
					"VALUES ('%s',%d, %d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
					wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
					omwts[2],omwts[3],omwts[4],omwts[5],omwts[6], omwts[7], 
					wts[0].stweight[n].inUniverse, omwts[8], omwts[9], 
					omwts[10], omwts[11], omwts[12], omwts[13], omwts[14], omwts[15]);
			}
			else if(Sflags[0]==105)
			{
				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime,idate,qutImb,fillImb,ret,hilo,tsxPtsx,sxfPtsx,volatility,volume,inUniverse,qutImb1,qutImb2,midOff1,midOff2,close_,mret300,mret300lag,medSprd) "
					"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
					wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
					omwts[2],omwts[3],omwts[4],omwts[5], 
					wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
					inUniv, omwts[8], omwts[9], omwts[10], omwts[11],
					wts[0].stweight[n].close,omwts[14], omwts[15],wts[0].stweight[n].medSprd);
			}
			else if( (Sflags[0]>=106 && Sflags[0]<=113) || Sflags[0] == 114 || Sflags[0] == 117 || Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121)
			{
				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime,idate,qutImb,fillImb,ret,hilo,euxPeux,volatility,volume,inUniverse,close_,qutImb1,qutImb2, midOff1,midOff2,mret300,mret300lag,medSprd,exchange) "
					"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f,'%s')",
					wts[0].stweight[n].ticker,timeSliceStart[u],(int)udate,omwts[0],omwts[1],
					omwts[2],omwts[3],omwts[4], 
					wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
					inUniv, wts[0].stweight[n].close,omwts[8], omwts[9], omwts[10], omwts[11],
					omwts[14], omwts[15],wts[0].stweight[n].medSprd,wts[0].stweight[n].exchangeChar);
			}

			odbcHFWrite.ExecDirect(sqlCmd); 

			// write hfUniverse
			if(u==0)
			{
				sprintf(sqlCmd,"insert into hfUniverse (idate,symbol,inUniverse,exchange,volatility,volume,close_,medsprd,nFFundRST,nFFundTRD,nFFundBP,secType) "
					"VALUES (%d,'%s',%d,'%s',%f,%f,%f,%f,%f,%f,%f,'%s')",
					(int)udate,wts[0].stweight[n].ticker,wts[0].stweight[n].inUniverse,wts[0].stweight[n].exchangeChar,
					wts[0].stweight[n].volatility,wts[0].stweight[n].volume, wts[0].stweight[n].close, 
					wts[0].stweight[n].medSprd, wts[0].stweight[n].nFFundRST,wts[0].stweight[n].nFFundTRD,wts[0].stweight[n].nFFundBP,
					wts[0].stweight[n].secType); 
				odbcHFWrite.ExecDirect(sqlCmd); 
			}

			if(nsigg > 3 )  // write sprd weights  
			{
				for(int i=0;i<OM_NUM_BASIC_SIG;i++)
					omwts[i] = wts[0].weight1[u][i+osSprd];


if(DOPSS && Sflags[0] == 105 && wts[0].stweight[n].inUniverse > -2)
	for(int i=0;i<OM_NUM_BASIC_SIG;i++)
		omwts[i] =	0;

				if(Sflags[0]==101||Sflags[0]==115||Sflags[0]==116||Sflags[0]==120)
					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime, idate,qutImb,fillImb,ret,hilo,retMkt,retFut,lowcapIdx,lowcapFut,inUniverse,qutImb1,qutImb2,midOff1,midOff2, russIdx, russLowcap, mret300, mret300lag) "
						"VALUES ('%s',%d, %d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
						wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
						omwts[2],omwts[3],omwts[4],omwts[5],omwts[6], omwts[7], 
						wts[0].stweight[n].inUniverse, omwts[8], omwts[9], 
						omwts[10], omwts[11], omwts[12], omwts[13], omwts[14], omwts[15]);
				else if(Sflags[0]==105)			
					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime,idate,qutImb,fillImb,ret,hilo,tsxPtsx,sxfPtsx,volatility,volume,inUniverse,qutImb1,qutImb2,midOff1,midOff2,close_,mret300,mret300lag) "
						"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f)",
						wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
						omwts[2],omwts[3],omwts[4],omwts[5], 
						wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
						inUniv,omwts[8], omwts[9], omwts[10],omwts[11], 
						wts[0].stweight[n].close,omwts[14], omwts[15]);
				else if((Sflags[0]>=107 && Sflags[0]<=113) || Sflags[0] == 114 || Sflags[0] == 117 || Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121)			
					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime,idate,qutImb,fillImb,ret,hilo,euxPeux,volatility,volume,inUniverse,close_,qutImb1,qutImb2,midOff1,midOff2,mret300,mret300lag,exchange) "
						"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,'%s')",
						wts[0].stweight[n].ticker,timeSliceStart[u],(int)udate,omwts[0],omwts[1],
						omwts[2],omwts[3],omwts[4],
						wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
						inUniv, wts[0].stweight[n].close,omwts[8], omwts[9], omwts[10], omwts[11],
						omwts[14], omwts[15],wts[0].stweight[n].exchangeChar);

				odbcHFWrite.ExecDirect(sqlCmd); 
			}
		}
 	}

	return;
}

void writeOMUSSWtsToDBTMP(int udate, long* Sflags,  weights *wts, weights *wts2)
{
	int osV, osS, osSprd;
	int ntsigs, nsigg, npsigs;
	double omwts[OM_NUM_BASIC_SIG];

	ntsigs = OM_NUM_SIG;         // eg 64
	npsigs = OM_NUM_BASIC_SIG;   // eg 16
	nsigg  = ntsigs/npsigs;      // eg 4
	
	osV = npsigs;
	osS = 2*npsigs;
	osSprd = 3*npsigs;

	ODBCConnection odbcHFWrite;	
	if(Sflags[0]==101 || Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120)
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfDebug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStock","mercator1","DBacc101");
	}
	else if(Sflags[0] ==105) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStockTsx_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStocktsx","mercator1","DBacc101");
	}
	else if((Sflags[0]>=106 && Sflags[0]<=109) ) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStockEU_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStockEU","mercator1","DBacc101");
	}
	else if(Sflags[0]==110 || Sflags[0]==112|| Sflags[0]==113|| Sflags[0]==114 || Sflags[0]==118 || Sflags[0]==119) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStockasia_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStockasia","mercator1","DBacc101");
	}
	else if(Sflags[0]==117) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStockma_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStockma","mercator1","DBacc101");
	}
	else if(Sflags[0]==121) 
	{
		if(Sflags[6])
			odbcHFWrite.Set("hfStocksa_debug","mercator1","DBacc101");
		else
			odbcHFWrite.Set("hfStocksa","mercator1","DBacc101");
	}
	odbcHFWrite.Open();
	char sqlCmd[LARGEBUFFSIZE];
	
	// delete table 
	if(Sflags[0] == 101 || Sflags[0]==105) 
	{
		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);
	}	
	else if( (Sflags[6] == 1) && ( Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120) ) 
	{
//      NEVER delete because this is to the US prod db
		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d ",udate);
		odbcHFWrite.ExecDirect(sqlCmd);
	}	
	else if(Sflags[0]==108 || Sflags[0]==110 || Sflags[0]==112|| Sflags[0]==113|| Sflags[0]==117
		|| Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121) 
	{
		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and exchange = '%s' ",udate, wts[0].market.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and exchange = '%s' ",udate,wts[0].market.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and exchange = '%s'",udate,wts[0].market.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);
	}
	else if(Sflags[0]==107) 
	{
		string mkt;
		mkt = " exchange IN ('A','B','F','I','P','Z','X','C','W','Y','M','D','O','L')  ";

		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);
	}
	else if(Sflags[0]==114) 
	{
		string mkt;
		mkt = " exchange IN ('K','Q')  ";

		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);

		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and ( %s ) ",udate, mkt.c_str());
		odbcHFWrite.ExecDirect(sqlCmd);
	}

	// added for LSE/euronext etc 
	vector<int> timeSliceStart;
	timeSliceStart.push_back(0);
	int timeFac =  ceil( float(wts[0].gpts-1)/NUM_TIME_SLICES );
	int tgrp=0;
	for(int z=0;z<wts[0].gpts-1;z++)
	{
		int timeGrp = z/timeFac;
		if(timeGrp>tgrp)
		{
			tgrp++;
			timeSliceStart.push_back(30*z);
		}
	}
	if(timeSliceStart.size()!=NUM_TIME_SLICES )
		cout << "problem in HFWrite: timeSliceStart isn't correct length" << endl;

	for(int n=0;n<wts[0].nsyms;++n)
	{	
		if(wts[0].stweight[n].omweight[2] <= -100)
			continue; 
		if(Sflags[0] != 110 && Sflags[0]!= 112 && Sflags[0]!= 118) // new on 20080826
		{
			if(wts[0].stweight[n].omweight[2] <= -100 || wts[0].stweight[n].omweight[0] == 0) 
				continue; 
		}

		if(wts[0].stweight[n].volume <= 1 || wts[0].stweight[n].close <= MIN_PRICE ||
				wts[0].stweight[n].volatility <= 0.00001 || wts[0].stweight[n].medSprd <= .00001)
			continue;
		if( strcmp(wts[0].stweight[n].ticker,"")==0)
			continue;

		double logV = log10(wts[0].stweight[n].volume);
		double logS = log10(wts[0].stweight[n].close);

		for(int u=0;u<NUM_TIME_SLICES;u++)
		{
			for(int i=0;i<OM_NUM_BASIC_SIG;i++)
			{
	//			omwts[i] =  wts[0].weight1[u][i]  + logV * wts[0].weight1[u][i+osV] + 
	//							logS * wts[0].weight1[u][i+osS]; 

	//			if(DOJEDONGTEST == 1 && Sflags[0]== 113 && wts[0].stweight[n].inUniverse > 0 && wts[0].stweight[n].inUniverse <= 8 )
	//			{
//					omwts[i] =  wts2[0].weight1[u][i]  + logV * wts2[0].weight1[u][i+osV] + 
//							logS * wts2[0].weight1[u][i+osS];
	//			}
			
				// to which must be added the stock specific correction
				// no universal piece 
				omwts[i] = 0;

				if(Sflags[0] != 110 && Sflags[0]!= 112 && Sflags[0]!= 118) // new on 20080826 
				{
				

						// omwts[i] +=	wts2[0].stweight[n].omweight[i];
				
					//else
						omwts[i] +=	wts[0].stweight[n].omweight[i];
				}
				else
				{
					if(wts[0].valid1Err) // new on 20080826 
						omwts[i] +=	wts[0].stweight[n].omweight[i];
				}
			}

			int inUniv=wts[0].stweight[n].inUniverse;

			if(Sflags[0]==101||Sflags[0]==115||Sflags[0]==116||Sflags[0]==120)
				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime, idate,qutImb,fillImb,ret,hilo,retMkt,retFut,lowcapIdx,lowcapFut,inUniverse,qutImb1,qutImb2, midOff1,midOff2, russIdx, russLowcap, mret300, mret300lag) "
					"VALUES ('%s',%d, %d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
					wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
					omwts[2],omwts[3],omwts[4],omwts[5],omwts[6], omwts[7], 
					wts[0].stweight[n].inUniverse, omwts[8], omwts[9], 
					omwts[10], omwts[11], omwts[12], omwts[13], omwts[14], omwts[15]);
			else if(Sflags[0]==105)
				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime,idate,qutImb,fillImb,ret,hilo,tsxPtsx,sxfPtsx,volatility,volume,inUniverse,qutImb1,qutImb2,midOff1,midOff2,close_,mret300,mret300lag,medSprd) "
					"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
					wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
					omwts[2],omwts[3],omwts[4],omwts[5], 
					wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
					inUniv, omwts[8], omwts[9], omwts[10], omwts[11],
					wts[0].stweight[n].close,omwts[14], omwts[15],wts[0].stweight[n].medSprd);
			else if( (Sflags[0]>=106 && Sflags[0]<=113) || Sflags[0] == 114 || Sflags[0] == 117 || Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121)
				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime,idate,qutImb,fillImb,ret,hilo,euxPeux,volatility,volume,inUniverse,close_,qutImb1,qutImb2, midOff1,midOff2,mret300,mret300lag,medSprd,exchange) "
					"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f,'%s')",
					wts[0].stweight[n].ticker,timeSliceStart[u],(int)udate,omwts[0],omwts[1],
					omwts[2],omwts[3],omwts[4], 
					wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
					inUniv, wts[0].stweight[n].close,omwts[8], omwts[9], omwts[10], omwts[11],
					omwts[14], omwts[15],wts[0].stweight[n].medSprd,wts[0].stweight[n].exchangeChar);

			odbcHFWrite.ExecDirect(sqlCmd); 

			// write hfUniverse
			if(u==0)
			{
				sprintf(sqlCmd,"insert into hfUniverse (idate,symbol,inUniverse,exchange,volatility,volume,close_,medsprd,nFFundRST,nFFundTRD,nFFundBP,secType) "
					"VALUES (%d,'%s',%d,'%s',%f,%f,%f,%f,%f,%f,%f,'%s')",
					(int)udate,wts[0].stweight[n].ticker,wts[0].stweight[n].inUniverse,wts[0].stweight[n].exchangeChar,
					wts[0].stweight[n].volatility,wts[0].stweight[n].volume, wts[0].stweight[n].close, 
					wts[0].stweight[n].medSprd, wts[0].stweight[n].nFFundRST,wts[0].stweight[n].nFFundTRD,wts[0].stweight[n].nFFundBP,
					wts[0].stweight[n].secType); 
				odbcHFWrite.ExecDirect(sqlCmd); 
			}

			if(nsigg > 3 )  // write sprd weights  
			{
				for(int i=0;i<OM_NUM_BASIC_SIG;i++)
				{
						omwts[i] = wts[0].weight1[u][i+osSprd];
					if(DOJEDONGTEST == 1 && Sflags[0]== 113 && wts[0].stweight[n].inUniverse <= 8 )
						//EXPER
						omwts[i] = wts2[0].weight1[u][i+osSprd];

				}
				if(Sflags[0]==101||Sflags[0]==115||Sflags[0]==116||Sflags[0]==120)
					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime, idate,qutImb,fillImb,ret,hilo,retMkt,retFut,lowcapIdx,lowcapFut,inUniverse,qutImb1,qutImb2,midOff1,midOff2, russIdx, russLowcap, mret300, mret300lag) "
						"VALUES ('%s',%d, %d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
						wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
						omwts[2],omwts[3],omwts[4],omwts[5],omwts[6], omwts[7], 
						wts[0].stweight[n].inUniverse, omwts[8], omwts[9], 
						omwts[10], omwts[11], omwts[12], omwts[13], omwts[14], omwts[15]);
				else if(Sflags[0]==105)			
					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime,idate,qutImb,fillImb,ret,hilo,tsxPtsx,sxfPtsx,volatility,volume,inUniverse,qutImb1,qutImb2,midOff1,midOff2,close_,mret300,mret300lag) "
						"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f)",
						wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
						omwts[2],omwts[3],omwts[4],omwts[5], 
						wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
						inUniv,omwts[8], omwts[9], omwts[10],omwts[11], 
						wts[0].stweight[n].close,omwts[14], omwts[15]);
				else if((Sflags[0]>=107 && Sflags[0]<=113) || Sflags[0] == 114 || Sflags[0] == 117 || Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121)			
					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime,idate,qutImb,fillImb,ret,hilo,euxPeux,volatility,volume,inUniverse,close_,qutImb1,qutImb2,midOff1,midOff2,mret300,mret300lag,exchange) "
						"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,'%s')",
						wts[0].stweight[n].ticker,timeSliceStart[u],(int)udate,omwts[0],omwts[1],
						omwts[2],omwts[3],omwts[4],
						wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
						inUniv, wts[0].stweight[n].close,omwts[8], omwts[9], omwts[10], omwts[11],
						omwts[14], omwts[15],wts[0].stweight[n].exchangeChar);

				odbcHFWrite.ExecDirect(sqlCmd); 
			}
		}
 	}
	return;
}



int __cdecl Rand(int n)
{
    return rand() % n ;
}

void writeWtsToDBNew(Exchange ex, int udate, long* Sflags, int nids, SigC* sig, weights *wts)
{
	ODBCConnection odbcHF;
	if(Sflags[0] == 101  ||Sflags[0]==115||Sflags[0]==116||Sflags[0]==120)
		odbcHF.Set("hfStock","mercator1","DBacc101");
	else if(Sflags[0]==104 || Sflags[0]==105)
		odbcHF.Set("hfStocktsx","mercator1","DBacc101");
	else if(( Sflags[0]>=106 && Sflags[0]<=109) )
		odbcHF.Set("hfStockEU","mercator1","DBacc101");
	else if(Sflags[0]==110 || Sflags[0]==112 || Sflags[0]==113|| Sflags[0]==114 || Sflags[0]==118 || Sflags[0]==119)
		odbcHF.Set("hfStockasia","mercator1","DBacc101");
	else if(Sflags[0]==117)
		odbcHF.Set("hfStockma","mercator1","DBacc101");
	else if(Sflags[0]==121)
		odbcHF.Set("hfStocksa","mercator1","DBacc101");

	odbcHF.Open();
	char sqlCmd[LARGEBUFFSIZE];

	// assign the appropriate ticker to the wts object
	set<string> allTickers;
	if( Sflags[0] == 101 || Sflags[0] == 105 || Sflags[0] == 110)
	{
		for(int i=0;i<nids;i++)
		{
			string ticker = sig[i].ticker;
			if(binary_search(allTickers.begin(),allTickers.end(),ticker))
				ticker = "";
			strcpy(wts[0].stweight[i].ticker,ticker.c_str());
			allTickers.insert(ticker);
		}
	}
	else
	{
		for(int i=0;i<nids;i++)
		{
			string ticker = sig[i].ticker;
			strcpy(wts[0].stweight[i].ticker,ticker.c_str());	
		}
	}

	// figure out which names are in our portfolio but not in the universe
	if(Sflags[0] == 101)
	{
		sprintf(sqlCmd," select hfp.symbol from "
			" ( SELECT DISTINCT(b.symbol) as symbol FROM hfBalancePosition b WHERE  b.pos != 0 "
			" UNION "
			" SELECT DISTINCT(h.symbol) as symbol FROM hfLivePosition h WHERE  h.pos != 0 "
			" ) hfp "
			" join "
			" stockcharacteristics sc "
			" on (  (hfp.symbol COLLATE SQL_Latin1_General_CP1_CI_AS) = sc.ticker   ) "
			" where sc.secType != 'F' and sc.idate = %i ", sig[0].date);
	}
	else if(Sflags[0] == 115)
	{
		sprintf(sqlCmd," select hfp.symbol from "
			" ( SELECT DISTINCT(b.symbol) as symbol FROM hfBalancePosition b WHERE  b.pos != 0 "
			" UNION "
			" SELECT DISTINCT(h.symbol) as symbol FROM hfLivePosition h WHERE  h.pos != 0 "
			" ) hfp "
			" join "
			" stockcharacteristics sc "
			" on (  (hfp.symbol COLLATE SQL_Latin1_General_CP1_CI_AS) = sc.ticker   ) "
			" where sc.secType = 'F' and sc.idate = %i ", sig[0].date);
	}
	else if(Sflags[0] == 116)
	{
		sprintf(sqlCmd," select hfp.symbol from "
			" ( SELECT DISTINCT(b.symbol) as symbol FROM hfBalancePosition b WHERE  b.pos != 0 "
			" UNION "
			" SELECT DISTINCT(h.symbol) as symbol FROM hfLivePosition h WHERE  h.pos != 0 "
			" ) hfp "
			" join "
			" stockcharacteristics sc "
			" on (  (hfp.symbol COLLATE SQL_Latin1_General_CP1_CI_AS) = sc.ticker   ) "
			" where sc.secType = 'P' and sc.idate = %i ", sig[0].date);
	}
	else if(Sflags[0] == 120)
	{
		sprintf(sqlCmd," select hfp.symbol from "
			" ( SELECT DISTINCT(b.symbol) as symbol FROM hfBalancePosition b WHERE  b.pos != 0 "
			" UNION "
			" SELECT DISTINCT(h.symbol) as symbol FROM hfLivePosition h WHERE  h.pos != 0 "
			" ) hfp "
			" join "
			" stockcharacteristics sc "
			" on (  (hfp.symbol COLLATE SQL_Latin1_General_CP1_CI_AS) = sc.ticker   ) "
			" where sc.secType = 'X' and sc.idate = %i ", sig[0].date);
	}
	// asia
	else if(Sflags[0] == 110) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange = 'T' "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange = 'T' ");
	else if(Sflags[0] == 112) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange = 'H' "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange = 'H' ");
	else if(Sflags[0] == 113) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange = 'S' "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange = 'S' ");
	else if(Sflags[0] == 114) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange IN ('K','Q') "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange IN ('K','Q') ");
	else if(Sflags[0] == 118) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange IN ('G') "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange IN ('G') ");
	else if(Sflags[0] == 119) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange IN ('W') "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange IN ('W') ");
	else if(Sflags[0] == 121) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange IN ('W') "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange IN ('S') ");
	else 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0  "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0  ");

	vector<vector<string> > portSyms;
//EXPER?
	if(!(Sflags[0] == 116 || Sflags[0] == 120))
		odbcHF.ReadTable(sqlCmd,&portSyms);
	map<string,int> portSymMap;
	for(unsigned u=0;u<portSyms.size();u++)
	{
		string s = FirstWord(portSyms[u][0]); 
		portSymMap.insert(pair<string,int>(s,u));
	}		
			
	// assign the inUniverse flag
    vector <int> vo;
	srand( (unsigned)time( NULL ) );   // set seed 
	// distinguish between what I will write to debug and what I will write to prod
	vector<int> inUniv;
	inUniv.resize(nids);

	for(int i=0;i<nids;i++)
	{
		if(writeStcharUniv)
			inUniv[i] = sig[i].inUnivStChar;
		else
			inUniv[i] = sig[i].inUniv;	
	}

	for(int i=0;i<nids;i++)
	{
		if(inUniv[i]>0)
			vo.push_back(i);
		else
		{
			// see if symbol is in our portfolio. 
			map<string,int>::iterator iteru = portSymMap.find( sig[i].ticker );
			if(iteru != portSymMap.end() )
				wts[0].stweight[i].inUniverse = 0;   // if it is, inUniv = 0
			else
				wts[0].stweight[i].inUniverse = -1;
		}

		wts[0].stweight[i].volume     = sig[i].avgdlyvolume;
		wts[0].stweight[i].volatility = sig[i].avdlyvolat;
 		wts[0].stweight[i].close      = sig[i].adjprevclose;
		wts[0].stweight[i].medSprd    = sig[i].medSprd;

	// new on 20070906
		wts[0].stweight[i].exchange = sig[i].exchange;
		wts[0].stweight[i].nFFundRST = sig[i].northRST;
		wts[0].stweight[i].nFFundTRD = sig[i].northTRD;
		wts[0].stweight[i].nFFundBP = sig[i].northBP;
		strcpy(wts[0].stweight[i].exchangeChar,sig[i].exchangeChar.c_str());
		strcpy(wts[0].stweight[i].secType,sig[i].secType.c_str());
	}

	random_shuffle(vo.begin(),vo.end());
 	int nUniv = (int)vo.size();

	if(nUniv == 0)
		return; // situation asrises for TSX on 12/05/06 

	int ngrps = min(NUM_EXPER_GROUPS, nUniv);
	for(int i=0;i<nUniv;i++)
		wts[0].stweight[vo[i]].inUniverse = i%ngrps + 1;
	
	writeOMUSSWtsToDB(udate, Sflags, wts);
	return;
}

void writeWtsToDBNewTMP(Exchange ex, int udate, long* Sflags, int nids, SigC* sig, weights *wts, weights *wts2)
{
	ODBCConnection odbcHF;
	if(Sflags[0] == 101  ||Sflags[0]==115||Sflags[0]==116||Sflags[0]==120)
		odbcHF.Set("hfStock","mercator1","DBacc101");
	else if(Sflags[0]==104 || Sflags[0]==105)
		odbcHF.Set("hfStocktsx","mercator1","DBacc101");
	else if(( Sflags[0]>=106 && Sflags[0]<=109) )
		odbcHF.Set("hfStockEU","mercator1","DBacc101");
	else if(Sflags[0]==110 || Sflags[0]==112 || Sflags[0]==113|| Sflags[0]==114 || Sflags[0]==118 || Sflags[0]==119)
		odbcHF.Set("hfStockasia","mercator1","DBacc101");
	else if(Sflags[0]==117)
		odbcHF.Set("hfStockma","mercator1","DBacc101");
	else if(Sflags[0]==121)
		odbcHF.Set("hfStocksa","mercator1","DBacc101");

	odbcHF.Open();
	char sqlCmd[LARGEBUFFSIZE];
	
	// assign the appropriate ticker to the wts object
	set<string> allTickers;
	if( Sflags[0] == 101 || Sflags[0] == 105 || Sflags[0] == 110)
	{
		for(int i=0;i<nids;i++)   
		{
			string ticker = sig[i].ticker;
			if(binary_search(allTickers.begin(),allTickers.end(),ticker))
				ticker = "";
			strcpy(wts[0].stweight[i].ticker,ticker.c_str());	
			allTickers.insert(ticker);
		}
	}
	else
	{
		for(int i=0;i<nids;i++)   
		{
			string ticker = sig[i].ticker;
			strcpy(wts[0].stweight[i].ticker,ticker.c_str());	
		}
	}

	// figure out which names are in our portfolio but not in the universe
	if(Sflags[0] == 101)
	{
		sprintf(sqlCmd," select hfp.symbol from "
			" ( SELECT DISTINCT(b.symbol) as symbol FROM hfBalancePosition b WHERE  b.pos != 0 "
			" UNION "
			" SELECT DISTINCT(h.symbol) as symbol FROM hfLivePosition h WHERE  h.pos != 0 "
			" ) hfp "
			" join "
			" stockcharacteristics sc "
			" on (  (hfp.symbol COLLATE SQL_Latin1_General_CP1_CI_AS) = sc.ticker   ) "
			" where sc.secType != 'F' and sc.idate = %i ", sig[0].date);
	}
	else if(Sflags[0] == 115)
	{
		sprintf(sqlCmd," select hfp.symbol from "
			" ( SELECT DISTINCT(b.symbol) as symbol FROM hfBalancePosition b WHERE  b.pos != 0 "
			" UNION "
			" SELECT DISTINCT(h.symbol) as symbol FROM hfLivePosition h WHERE  h.pos != 0 "
			" ) hfp "
			" join "
			" stockcharacteristics sc "
			" on (  (hfp.symbol COLLATE SQL_Latin1_General_CP1_CI_AS) = sc.ticker   ) "
			" where sc.secType = 'F' and sc.idate = %i ", sig[0].date);
	}
	else if(Sflags[0] == 116)
	{
		sprintf(sqlCmd," select hfp.symbol from "
			" ( SELECT DISTINCT(b.symbol) as symbol FROM hfBalancePosition b WHERE  b.pos != 0 "
			" UNION "
			" SELECT DISTINCT(h.symbol) as symbol FROM hfLivePosition h WHERE  h.pos != 0 "
			" ) hfp "
			" join "
			" stockcharacteristics sc "
			" on (  (hfp.symbol COLLATE SQL_Latin1_General_CP1_CI_AS) = sc.ticker   ) "
			" where sc.secType = 'P' and sc.idate = %i ", sig[0].date);
	}
	else if(Sflags[0] == 120)
	{
		sprintf(sqlCmd," select hfp.symbol from "
			" ( SELECT DISTINCT(b.symbol) as symbol FROM hfBalancePosition b WHERE  b.pos != 0 "
			" UNION "
			" SELECT DISTINCT(h.symbol) as symbol FROM hfLivePosition h WHERE  h.pos != 0 "
			" ) hfp "
			" join "
			" stockcharacteristics sc "
			" on (  (hfp.symbol COLLATE SQL_Latin1_General_CP1_CI_AS) = sc.ticker   ) "
			" where sc.secType = 'X' and sc.idate = %i ", sig[0].date);
	}
	// asia
	else if(Sflags[0] == 110) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange = 'T' "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange = 'T' ");
	else if(Sflags[0] == 112) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange = 'H' "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange = 'H' ");
	else if(Sflags[0] == 113) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange = 'S' "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange = 'S' ");
	else if(Sflags[0] == 114) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange IN ('K','Q') "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange IN ('K','Q') ");
	else if(Sflags[0] == 118) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange IN ('G') "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange IN ('G') ");
	else if(Sflags[0] == 119) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange IN ('W') "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange IN ('W') ");
	else if(Sflags[0] == 121) 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0 and b.exchange IN ('W') "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0 and h.exchange IN ('S') ");
	else 
		sprintf(sqlCmd," SELECT DISTINCT(b.symbol) FROM hfBalancePosition b WHERE  b.pos != 0  "
				" UNION "
				" SELECT DISTINCT(h.symbol) FROM hfLivePosition h WHERE  h.pos != 0  ");

	vector<vector<string> > portSyms;
//EXPER?
	if(!(Sflags[0] == 116 || Sflags[0] == 120))
		odbcHF.ReadTable(sqlCmd,&portSyms);
	map<string,int> portSymMap;
	for(unsigned u=0;u<portSyms.size();u++)
	{
		string s = FirstWord(portSyms[u][0]); 
		portSymMap.insert(pair<string,int>(s,u));
	}		
			
	// assign the inUniverse flag
    vector <int> vo;
	srand( (unsigned)time( NULL ) );   // set seed 
	// distinguish between what I will write to debug and what I will write to prod
	vector<int> inUniv;
	inUniv.resize(nids);

	for(int i=0;i<nids;i++)
	{
		if(writeStcharUniv)
			inUniv[i] = sig[i].inUnivStChar;
		else
			inUniv[i] = sig[i].inUniv;	
	}

	for(int i=0;i<nids;i++)
	{
		if(inUniv[i]>0)
			vo.push_back(i);
		else
		{
			// see if symbol is in our portfolio. 
			map<string,int>::iterator iteru = portSymMap.find( sig[i].ticker );
			if(iteru != portSymMap.end() )
				wts[0].stweight[i].inUniverse = 0;   // if it is, inUniv = 0
			else
				wts[0].stweight[i].inUniverse = -1;
		}

		wts[0].stweight[i].volume     = sig[i].avgdlyvolume;
		wts[0].stweight[i].volatility = sig[i].avdlyvolat;
 		wts[0].stweight[i].close      = sig[i].adjprevclose;
		wts[0].stweight[i].medSprd    = sig[i].medSprd;

	// new on 20070906
		wts[0].stweight[i].exchange = sig[i].exchange;
		wts[0].stweight[i].nFFundRST = sig[i].northRST;
		wts[0].stweight[i].nFFundTRD = sig[i].northTRD;
		wts[0].stweight[i].nFFundBP = sig[i].northBP;
		strcpy(wts[0].stweight[i].exchangeChar,sig[i].exchangeChar.c_str());
		strcpy(wts[0].stweight[i].secType,sig[i].secType.c_str());
	}

	random_shuffle(vo.begin(),vo.end());
 	int nUniv = (int)vo.size();

	if(nUniv == 0)
		return; // situation asrises for TSX on 12/05/06 

	int ngrps = min(NUM_EXPER_GROUPS, nUniv);
	for(int i=0;i<nUniv;i++)
		wts[0].stweight[vo[i]].inUniverse = i%ngrps + 1;
	
	writeOMUSSWtsToDBTMP(udate, Sflags, wts, wts2);
	return;
}


//////////////////////////  NEW on IO of Signal Files 
void sigFInOut::wSigBinary(const SigC *sig,const int Nids,const string model,const string market,const string dir)   
{
	char fname[BUFFSIZE];
 	sprintf(fname,"%ssig%d%s%s.bin",dir.c_str(),sig[0].date,market.c_str(),model.c_str());
	filename = fname;	
 	sprintf(fname,"%ssig%d%s%s.txt",dir.c_str(),sig[0].date,market.c_str(),model.c_str());
	string textFile = fname;
	
	int sampleTime; 
	if(model=="om")
		sampleTime=OM_BIN_SAMPLE_FREQ;
	else if(model=="ompb")
		sampleTime=2*OM_BIN_SAMPLE_FREQ;
	else
		sampleTime=TM_BIN_SAMPLE_FREQ;
	
	vector<double> sprdRange;
	sprdRange.resize(2);
	sprdRange[1]=OM_TREE_MAX_FIT_SPRD;  // 200
	
	int nVPts=0;   // number of rows that we write; 
	
	for(int i=0;i<Nids;i++)
		for(int j=0;j<sig[0].gpts;j++)
		{
			bool sprdOK = fabs(sig[i].sI[j].sprd) >= sprdRange[0] && fabs(sig[i].sI[j].sprd) < sprdRange[1];
			if(sig[i].sI[j].valid && ((j*GRID_INTERVAL)%sampleTime) == 0 && sprdOK)
				nVPts++;			
		}
	//open file for binary writing
	fstream fsWrite(filename.c_str(),ios::out|ios::binary);
	fsWrite.write((char*)&(nVPts), sizeof(int)); 

	fstream fsWriteTxt(textFile.c_str(),ios::out);
	fsWriteTxt.precision(6);
	fsWriteTxt << "uid" << "\t" << "ticker" << "\t" << "time" << endl; // "\t" << "volume" << "\t" << "price" << endl;

	// write line by line
	int ncols=0;
	if(model == "tm" && nVPts )   
	{
		ncols = 107; 
		fsWrite.write((char*)&(ncols), sizeof(int));

		static const char* labels;
		labels = "time,logVolu,logPrice,logMedSprd," // 3 
				"mret300,mret300L,mret600L,mret1200L,"  // 7
				"m2400L,m4800L,mretONLag0,mretIntraLag1,"  // 11 
				"vm600,vm3600,"  //13 
				"qIWt,qIMax,hilo,TOBqI2,TOBqI3,TOBoff1,TOBoff2,sprd," // 21
				"tar,bmpred,"   // 23 
				"mI600,mI3600,"   // 25 
				"mIIntra,tar5,"   // 27 
				"tar10,tar60,"   // 29 
				"BqRat1,BqRat2,BsRat1,BsRat2," // 33 
		 		"exchange,northRST,northTRD,northBP,"  // 37
				"hiloQAI,medVolat,prevDayVolu,mretOpen,"  //41
				"qIMax2,mretONLag1,mretIntraLag2,vmIntra," //45 
				"ompred,isSecTypeF," // 47
				"intraTar,tar1060Intra,sprdOpen," // 50
				"BqI2,BqI3,Boff1,Boff2,BOffmedVol.01," // 55 
				"fillImb,mret60,BOffmedVol.0025,BOffmedVol.005,tar1060Intra2,"  //60
				"BOffmedVol.02,BOffmedVol.04,BOffmedVol.08,BOffmedVol.16,BOffmedVol.32," // 65
				"BmedSprdqI.25,BmedSprdqI.5,BmedSprdqI1,BmedSprdqI2,BmedSprdqI4,"  //70
				"BmedSprdqI8,BmedSprdqI16," //72
				"omlinpred,totaltar,minTick,logDolVolu,logDolPrice,"// //77
				"hiloLag1Open,hiloLag2Open,hiloLag1Rat,hiloLag2Rat,hiloQAI2,"// //82
				"hiloLag1,hiloLag2,hilo900,bollinger300,bollinger900,"// 87
				"dmret300,dmret600,"// 89
				"isENews,isNews,newsIdx,news6,news7," //94
				"BmedSprdqIWt1,BmedSprdqIWt2,BmedSprdqIWt4,BmedSprdqIWt8,BmedSprdqIWt16," //99
				"target10L,target60L,target40L,vwap900,vwap60,timeFrac,g11"; // 106 // nffactors

		long long int labels_len = strlen(labels) + 1; // 8 bytes on 32 and 64 bit OS for MSDN only; does not include terminating zero so add 1 

		fsWrite.write((char*)&(labels_len), sizeof(labels_len));
		fsWrite.write(labels,labels_len);

		for(int i=0; i<Nids;i++)
			for(int j=0; j < sig[0].gpts; j++)
			{
				bool sprdOK = fabs(sig[i].sI[j].sprd) >= sprdRange[0] && fabs(sig[i].sI[j].sprd) < sprdRange[1];
				if( sig[i].sI[j].valid && ((j*GRID_INTERVAL)%sampleTime) == 0 && sprdOK)
				{
					fsWriteTxt << sig[i].uid << "\t" 
						<< sig[i].ticker << "\t"
						<< sig[i].sI[j].time << endl;
					//	<< sig[i].avgdlyvolume << "\t" 
					//	<< sig[i].sI[j].mqut << endl;
										
					fsWrite.write((char*)(&(sig[i].sI[j].time)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logVolu)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logPrice)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logMedSprd)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].sI[j].sig1[14])), sizeof(float)); //mret300
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[3])), sizeof(float)); //mret300L
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[5])), sizeof(float)); //mret600L
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[6])), sizeof(float)); //mret1200L
					fsWrite.write((char*)(&(sig[i].sI[j].mret2400L)), sizeof(float)); //mret2400L
					fsWrite.write((char*)(&(sig[i].sI[j].mret4800L)), sizeof(float)); //mret4800L
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[7])), sizeof(float)); //mretON
					fsWrite.write((char*)(&(sig[i].mretIntraLag1)), sizeof(float)); //prev day intra day

					fsWrite.write((char*)(&(sig[i].sI[j].voluMom600)), sizeof(float)); //volumom600
					fsWrite.write((char*)(&(sig[i].sI[j].voluMom3600)), sizeof(float)); //volumom3600

					fsWrite.write((char*)(&(sig[i].sI[j].sig10[0])), sizeof(float)); //wtQI
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[1])), sizeof(float)); //maxQI
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[4])), sizeof(float)); //hilo
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[8])), sizeof(float)); //qI2
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[9])), sizeof(float)); //qI3
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[10])), sizeof(float)); //of1
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[11])), sizeof(float)); //of2
					fsWrite.write((char*)(&(sig[i].sI[j].sprd)), sizeof(float)); //sprd moved 
					// 40 min
					float psdbmpred=0;//sig[i].sI[j].pr10+.5*sig[i].sI[j].pr60;
					float psdtar=sig[i].sI[j].target10+.5*sig[i].sI[j].target60; 
					fsWrite.write((char*)(&(psdtar)), sizeof(float)); // tar
					fsWrite.write((char*)(&(psdbmpred)), sizeof(float)); // bmpred

					// 10 min
					fsWrite.write((char*)(&(sig[i].sI[j].mI600)), sizeof(float)); // tar
					fsWrite.write((char*)(&(sig[i].sI[j].mI3600)), sizeof(float)); // bmpred
					fsWrite.write((char*)(&(sig[i].sI[j].mIIntra)), sizeof(float)); // tar
					fsWrite.write((char*)(&(sig[i].sI[j].target5)), sizeof(float)); // tar
					fsWrite.write((char*)(&(sig[i].sI[j].target10)), sizeof(float)); // tar
					psdbmpred=0;//sig[i].sI[j].pr60;
					fsWrite.write((char*)(&(sig[i].sI[j].target60)), sizeof(float)); // tar

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[0])), sizeof(float)); //qutRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[1])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[2])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[3])), sizeof(float)); //sprdRat

					// new inputs 
					fsWrite.write((char*)(&(sig[i].exchange)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].northRST)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].northTRD)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].northBP)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].hiloQAI)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].avdlyvolat)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].prevDayVolume)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].mretOpen)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].quimMax2)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].mretONLag1)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].mretIntraLag2)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].intraVoluMom)), sizeof(float)); //sprdRat

					float ompred=sig[i].sI[j].pr1 + sig[i].sI[j].pr1err + sig[i].sI[j].pr1tree;
					fsWrite.write((char*)(&(ompred)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].isSecTypeF)), sizeof(float)); //47
					fsWrite.write((char*)(&(sig[i].sI[j].targetClose)), sizeof(float)); //sprdRat

					float tar60Intra=sig[i].sI[j].target10+.5*sig[i].sI[j].target60 + .125*sig[i].sI[j].target60Intra; 
					fsWrite.write((char*)(&(tar60Intra)), sizeof(float)); // tarIntra60

//					fsWrite.write((char*)(&(sig[i].sI[j].targetNextClose)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sprdOpen)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[4])), sizeof(float)); //qutRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[5])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[6])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[7])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[8])), sizeof(float)); //sprdRat

					fsWrite.write((char*)(&(sig[i].sI[j].sig1[1])), sizeof(float)); // fillImb
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[2])), sizeof(float)); // mret60
					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[26])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[27])), sizeof(float)); //sprdRat
				
					tar60Intra=sig[i].sI[j].target10+.5*sig[i].sI[j].target60 + .0625*sig[i].sI[j].target60Intra; 
					fsWrite.write((char*)(&(tar60Intra)), sizeof(float)); // tarIntra60 // 60
					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[14])), sizeof(float)); //qutRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[15])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[16])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[17])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[18])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[19])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[20])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[21])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[22])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[23])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[24])), sizeof(float)); //qutRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[25])), sizeof(float)); // qutRat					
		
					float bmpred=sig[i].sI[j].pr1+sig[i].sI[j].pr1err;
					float restar=sig[i].sI[j].target1-bmpred + psdtar; 
					fsWrite.write((char*)(&(bmpred)), sizeof(float)); // bmpred
					fsWrite.write((char*)(&(restar)), sizeof(float)); // restar

					fsWrite.write((char*)(&(sig[i].minTick)), sizeof(float)); //75
					fsWrite.write((char*)(&(sig[i].logDolVolu)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logDolPrice)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].hiloLag1Open)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloLag2Open)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloLag1Rat)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloLag2Rat)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloQAI2)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].sI[j].hiloLag1)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].hiloLag2)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].hilo900)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].bollinger300)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].bollinger900)), sizeof(float)); 
					float dret=0;
					dret= -sig[i].sI[j].mret300 + sig[i].sI[j].etfret300;
					fsWrite.write((char*)(&(dret)), sizeof(float));					
					dret= -sig[i].sI[j].mret600 + sig[i].sI[j].etfret600;
					fsWrite.write((char*)(&(dret)), sizeof(float));		
					float newsI = 0;//float(sig[i].sI[j].isENews);
					fsWrite.write((char*)(&(newsI)), sizeof(float)); 
					newsI = 0;//float(sig[i].sI[j].isNews);
					fsWrite.write((char*)(&(newsI)), sizeof(float)); 
		//			fsWrite.write((char*)(&(sig[i].sI[j].newsIdx)), sizeof(float)); 
					fsWrite.write((char*)(&(newsI)), sizeof(float)); 

					fsWrite.write((char*)(&(newsI)), sizeof(float)); 
					fsWrite.write((char*)(&(newsI)), sizeof(float)); 

//					for(int w=6;w<8;w++)
//						fsWrite.write((char*)(&(sig[i].sI[j].sigNews[w])), sizeof(float)); //sprdRat

					float tmp=0;
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[9])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[10])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[11])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[12])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[13])), sizeof(float)); // qutRat		


					fsWrite.write((char*)(&(sig[i].sI[j].target10L)), sizeof(float)); // 100		
					fsWrite.write((char*)(&(sig[i].sI[j].target60L)), sizeof(float)); // 101		

					tmp = sig[i].sI[j].target10L + .5 * sig[i].sI[j].target60L; 
					fsWrite.write((char*)(&(tmp)), sizeof(float)); //102 
					tmp=0;

					fsWrite.write((char*)(&(tmp)), sizeof(float)); 
					fsWrite.write((char*)(&(tmp)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].timeFrac)), sizeof(float)); 

					fsWrite.write((char*)(&(tmp)), sizeof(float)); //106

				}
			}
	}

	else if( model == "om" && nVPts)
	{
		ncols = 71;
		fsWrite.write((char*)&(ncols), sizeof(int)); 
		static const char* labels;

		labels = "time,sprd,logVolu,logPrice," // 3
			"qI,mret60,TOBoff1,mret300,mret300L," //8
			"restar,bmpred,"  //10
			"sprdDiff100ms,sprdDiff500ms,BsRat1,BsRat2,BqI2,sprdDiff2,Boff1,"  //17
			"exchange,medVolat,hilo,"//20
			"Boff2,BOffmedVol.01,sprdDiff10,sprdDiff60,sprdDiff300,"  // 25
			"qILag5,qILag15,sprdTar2,fillImb,BmedSprdqI1,"  // 30
			"BmedSprdqI2,BmedSprdqI4,spxPspx,spfPspx,qILag30,qILag60," //minTick";  // 36
			"mret5,mret15,mret30,mret120,mret600," // 41
			"hiloQAI,hiloLag1Open,hiloLag1Rat,"//,minTick";  //44
			"hiloLag1,hilo900,bollinger300,bollinger900," // 48
			"dmret5,dqI,lcPlc,spfPlc,rusfPspx,rusfPlc,pssrestar," // 55 
			"psspred,restarL," // 57
			"target1UH,TOBqI2,TOBqI3,TOBoff2," // 61
			"sprdCents,bidSize," // 63
			"askSize,bmpredL,target1L,pssrestarL,psspredL,zero,tsincelastquote"; // 70

		long long int labels_len = strlen(labels)+1; 

		fsWrite.write((char*)&(labels_len), sizeof(labels_len));
		fsWrite.write(labels,labels_len);

		for(int i=0; i < Nids; i++)
			for(int j=0; j < sig[0].gpts; j++)
			{
				bool sprdOK = fabs(sig[i].sI[j].sprd) >= sprdRange[0] && fabs(sig[i].sI[j].sprd) < sprdRange[1];
				if( sig[i].sI[j].valid && ((j*GRID_INTERVAL)%sampleTime) == 0 && sprdOK)
				{
					fsWriteTxt << sig[i].uid << "\t" 
						<< sig[i].ticker << "\t" 
						<< sig[i].sI[j].time << endl; 
					//	<< sig[i].avgdlyvolume << "\t" 
					//	<< sig[i].sI[j].mqut << endl;
					
					fsWrite.write((char*)(&(sig[i].sI[j].time)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sprd)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logVolu)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logPrice)), sizeof(float)); //3

					fsWrite.write((char*)(&(sig[i].sI[j].sig1[0])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[2])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[10])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[14])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[15])), sizeof(float)); //8

					float bmpred=sig[i].sI[j].pr1+sig[i].sI[j].pr1err;
					float restar=sig[i].sI[j].target1-bmpred; 
					fsWrite.write((char*)(&(restar)), sizeof(float)); // restar
					fsWrite.write((char*)(&(bmpred)), sizeof(float)); // bmpred //10

//					fsWrite.write((char*)(&(sig[i].minTick)), sizeof(float)); 	
					fsWrite.write((char*)(&(sig[i].sI[j].sprdDiff100ms)), sizeof(float)); 	
					float tmp = 0;
					fsWrite.write((char*)(&(sig[i].sI[j].sprdDiff500ms)), sizeof(float)); 	//12

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[2])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[3])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[4])), sizeof(float)); 					
					fsWrite.write((char*)(&(sig[i].sI[j].sprdDiff2)), sizeof(float)); // 16

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[6])), sizeof(float)); 						

					fsWrite.write((char*)(&(sig[i].exchange)), sizeof(float)); // exchange
					fsWrite.write((char*)(&(sig[i].avdlyvolat)), sizeof(float)); // volat
					fsWrite.write((char*)(&(sig[i].sI[j].relativeHiLo)), sizeof(float)); //hilo   //20

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[7])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[8])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sprdDiff10)), sizeof(float)); //sprdRat  //23
					fsWrite.write((char*)(&(sig[i].sI[j].sprdDiff60)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sprdDiff300)), sizeof(float)); //sprdRat //25

					fsWrite.write((char*)(&(sig[i].sI[j].qIlag5)), sizeof(float)); //sprdRat			
					fsWrite.write((char*)(&(sig[i].sI[j].qIlag15)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sprdTar2)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[1])), sizeof(float));   //29
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[21])), sizeof(float)); //sprdRat			
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[22])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[23])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[4])), sizeof(float));   //33 spxPspx
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[5])), sizeof(float)); //34 spfPspx
					fsWrite.write((char*)(&(sig[i].sI[j].qIlag30)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].qIlag60)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].sI[j].mret5)), sizeof(float));  // 37 
					fsWrite.write((char*)(&(sig[i].sI[j].mret15)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].mret30)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].mret120)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].mret600)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].hiloQAI)), sizeof(float));   // 42
					fsWrite.write((char*)(&(sig[i].hiloLag1Open)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloLag1Rat)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].hiloLag1)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].hilo900)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].bollinger300)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].bollinger900)), sizeof(float)); // 48

					float dret= -sig[i].sI[j].mret5 + sig[i].sI[j].etfret5; //49
					fsWrite.write((char*)(&(dret)), sizeof(float)); 
				//	dret= -sig[i].sI[j].mret15 + sig[i].sI[j].etfret15;
				//	fsWrite.write((char*)(&(dret)), sizeof(float));		// 50 
					tmp = sig[i].sI[j].sig1[0] - sig[i].sI[j].qImeanLag;
					fsWrite.write((char*)(&(tmp)), sizeof(float));		// 50 
//					dret= -sig[i].sI[j].mret30 + sig[i].sI[j].etfret30;
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[6])), sizeof(float));		// 51			
//					dret= -sig[i].sI[j].mret60 + sig[i].sI[j].etfret60;
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[7])), sizeof(float));		// 52				
//					dret= -sig[i].sI[j].mret120 + sig[i].sI[j].etfret120;
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[12])), sizeof(float));			// 53 	
//					dret= -sig[i].sI[j].mret300 + sig[i].sI[j].etfret300;
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[13])), sizeof(float));   // 54 				
//					dret= -sig[i].sI[j].mret600 + sig[i].sI[j].etfret600;
					tmp=0;

					//EXPER
					float bmpredpss =sig[i].sI[j].pr1PSS;
					float restarpss =sig[i].sI[j].target1-bmpredpss; 
					fsWrite.write((char*)(&(restarpss)), sizeof(float)); // restarpss //55
					fsWrite.write((char*)(&(bmpredpss)), sizeof(float)); // bmpredpss //56

					float bmpredL=sig[i].sI[j].pr1L+sig[i].sI[j].pr1errL; //
					float restarL=sig[i].sI[j].target1L-bmpredL; 
					fsWrite.write((char*)(&(bmpredL)), sizeof(float)); //57

					fsWrite.write((char*)(&(sig[i].sI[j].target1UH)), sizeof(float)); //sprdRat

					fsWrite.write((char*)(&(sig[i].sI[j].sig10[8])), sizeof(float)); //qI2
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[9])), sizeof(float)); //qI3
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[11])), sizeof(float)); //of2  61
					tmp=sig[i].sI[j].ask - sig[i].sI[j].bid;
					fsWrite.write((char*)(&(tmp)), sizeof(float)); //of2  // 62
					fsWrite.write((char*)(&(sig[i].sI[j].asize)), sizeof(float)); //of2
					fsWrite.write((char*)(&(sig[i].sI[j].bsize)), sizeof(float)); // tar

					tmp=0;

					fsWrite.write((char*)(&(restarL)), sizeof(float)); // restarL 65
					fsWrite.write((char*)(&(sig[i].sI[j].target1L)), sizeof(float)); // 66

					//EXPER
					float bmpredpssL =sig[i].sI[j].pr1PSSL;
					float restarpssL =sig[i].sI[j].target1L-bmpredpssL; 
					fsWrite.write((char*)(&(restarpssL)), sizeof(float)); // restarpss //67
					fsWrite.write((char*)(&(bmpredpssL)), sizeof(float)); // bmpredpss //68

					tmp=0;
					fsWrite.write((char*)(&(tmp)), sizeof(float)); // tar  //69
					tmp = float(sig[i].sI[j].tsinceq)/1000.;
					fsWrite.write((char*)(&(tmp)), sizeof(float)); // tar //70
				}
			}
	}

	fsWrite.close();
	return;
}

void CALL_CONVENTION writeFileHeaders ( ofstream * fsWrite, ofstream * fsWriteTxt )
{
		int nVPts = 0; 
		fsWrite[0].write((char*)&(nVPts), sizeof(int)); 

		fsWriteTxt[0].precision(6);
		fsWriteTxt[0] << "uid" << "\t" << "ticker" << "\t" <<"time" << "\t" << "msecs" <<  endl; 

		int ncols = 71;
		fsWrite[0].write((char*)&(ncols), sizeof(int)); 
		static const char* labels;

		labels = "time,sprd,logVolu,logPrice," // 3
			"qI,mret60,TOBoff1,mret300,mret300L," //8
			"restar,bmpred,"  //10
			"sprdDiff100ms,sprdDiff500ms,BsRat1,BsRat2,BqI2,sprdDiff2,Boff1,"  //17
			"exchange,medVolat,hilo,"//20
			"Boff2,BOffmedVol.01,sprdDiff10,sprdDiff60,sprdDiff300,"  // 25
			"qILag5,qILag15,sprdTar2,fillImb,BmedSprdqI1,"  // 30
			"BmedSprdqI2,BmedSprdqI4,spxPspx,spfPspx,qILag30,qILag60," //minTick";  // 36
			"mret5,mret15,mret30,mret120,mret600," // 41
			"hiloQAI,hiloLag1Open,hiloLag1Rat,"//,minTick";  //44
			"hiloLag1,hilo900,bollinger300,bollinger900," // 48
			"dmret5,dqI,lcPlc,spfPlc,rusfPspx,rusfPlc,pssrestar," // 55 
			"psspred,restarL," // 57
			"target1UH,TOBqI2,TOBqI3,TOBoff2," // 61
			"sprdCents,bidSize," // 63
			"askSize,bmpredL,target1L,pssrestarL,psspredL,zero,tsincelastquote"; // 70

		long long int labels_len = strlen(labels)+1; 

		fsWrite[0].write((char*)&(labels_len), sizeof(labels_len));
		fsWrite[0].write(labels,labels_len);

}

int sigFInOut::gSigBinaryFileSize(const int date,const string model,const string market,const string dir,
			int* nrows,int* ncols)
{
	char fname[BUFFSIZE];
	sprintf(fname,"%ssig%d%s%s.bin",dir.c_str(), date,  market.c_str(), model.c_str());
	filename = fname;	
	int ok=0; 
	//open file for binary reading
	fstream fsRead(filename.c_str(),ios::in|ios::binary);
	if( fsRead.is_open() ) //check whether file was opened for reading
	{
		if( !fsRead.eof() )
		{
			fsRead.read((char*)nrows, sizeof(int)); // read number of rows in file 
 			if(fsRead.rdstate()==0)
				++ok;
			fsRead.read((char*)ncols, sizeof(int)); // read number of cols in file 
			if(fsRead.rdstate()==0)
				++ok;
		}
		fsRead.close();
	}
	if(ok<2) {*nrows=0; *ncols=0; ok=0; }
	else ok = 1;
	return(ok);
}

int sigFInOut::gSigBinaryFileSize(const string filename,
			int* nrows,int* ncols)
{
	int ok=0; 
	//open file for binary reading
	fstream fsRead(filename.c_str(),ios::in|ios::binary);
	if( fsRead.is_open() ) //check whether file was opened for reading
	{
		if( !fsRead.eof() )
		{
			fsRead.read((char*)nrows, sizeof(int)); // read number of rows in file 
 			if(fsRead.rdstate()==0)
				++ok;
			fsRead.read((char*)ncols, sizeof(int)); // read number of cols in file 
			if(fsRead.rdstate()==0)
				++ok;
		}
		fsRead.close();
	}
	if(ok<2) {*nrows=0; *ncols=0; ok=0; }
	else ok = 1;
	return(ok);
}

int sigFInOut::rSigBinary(float* sigs, vector<string>& labels, const int nrows,const int ncols,const int date, const string model, const string market, const string dir)
{
	// nsigs depends on whether we are using om or tm 
	char fname[BUFFSIZE];
	sprintf(fname,"%ssig%d%s%s.bin",dir.c_str(), date, market.c_str(),model.c_str());
	filename = fname;	

	int fnrows=0, fncols=0; 
	int ok=0;
	//open file for binary reading
	fstream fsRead(filename.c_str(),ios::in|ios::binary);

	if( fsRead.is_open() ) //check whether file was opened for reading
	{
		if( !fsRead.eof() )
		{
			fsRead.read((char*)&(fnrows), sizeof(int)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
		if( !fsRead.eof() )
		{
			fsRead.read((char*)&(fncols), sizeof(int)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
		if(ok == 2 && fnrows == nrows && fncols == ncols)// && (model == "tm" || model == "ex")) // there are as many rows and cols in the file as we thought
		{
			long long int len = 0;	// long long int -> 64 bit int on 32 and 64 bit windows
			fsRead.read((char*)&len,sizeof(len)); // move file pointer by exactly string length

			vector<char> str;
			str.resize(len);
			fsRead.read(&str[0],len); // move file pointer by exactly string length
			vector<char>::iterator st = str.begin();
			// parse column names 
			labels.clear();

			for ( int i = 0; i < ncols; ++i )
			{
				vector<char>::iterator en = find(st,str.end(),',');
				labels.push_back(string(st,en));

				if ( str.end() != en )
					st = en + 1;
			}
		}		
		if(ok == 2 && fnrows == nrows && fncols == ncols) // there are as many rows and cols in the file as we thought
		{		
			fsRead.read((char*)(sigs), ncols*nrows*sizeof(float)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
	}
	fsRead.close();
	if(ok==3) ok=1;
	else ok=0;
	return(ok);
}

int sigFInOut::rSigBinary(float* sigs, vector<string>& labels, const int nrows,const int ncols,const string filename)
{
	int fnrows=0, fncols=0; 
	int ok=0;
	//open file for binary reading
	fstream fsRead(filename.c_str(),ios::in|ios::binary);

	if( fsRead.is_open() ) //check whether file was opened for reading
	{
		if( !fsRead.eof() )
		{
			fsRead.read((char*)&(fnrows), sizeof(int)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
		if( !fsRead.eof() )
		{
			fsRead.read((char*)&(fncols), sizeof(int)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
		if(ok == 2 && fnrows == nrows && fncols == ncols)// && (model == "tm" || model == "ex")) // there are as many rows and cols in the file as we thought
		{
			long long int len = 0;	// long long int -> 64 bit int on 32 and 64 bit windows
			fsRead.read((char*)&len,sizeof(len)); // move file pointer by exactly string length

			vector<char> str;
			str.resize(len);
			fsRead.read(&str[0],len); // move file pointer by exactly string length
			vector<char>::iterator st = str.begin();
			// parse column names 
			labels.clear();

			for ( int i = 0; i < ncols; ++i )
			{
				vector<char>::iterator en = find(st,str.end(),',');
				labels.push_back(string(st,en));

				if ( str.end() != en )
					st = en + 1;
			}
		}		
		if(ok == 2 && fnrows == nrows && fncols == ncols) // there are as many rows and cols in the file as we thought
		{		
			fsRead.read((char*)(sigs), ncols*nrows*sizeof(float)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
	}
	fsRead.close();
	if(ok==3) ok=1;
	else ok=0;
	return(ok);
}



void sigFInOut::writeSigTxtTB(const SigC *sig, const int Nids, const string model, const string market, int sampleFreq, const string dir)
{
	char fname[BUFFSIZE];
// 	sprintf(fname,"%ssigTB%d%s%s.txt",DEBUG_DIR, sig[0].date,  market.c_str(), model.c_str() );
	sprintf(fname,"%ssigTB%d%s%s.txt",dir.c_str(), sig[0].date,  market.c_str(), model.c_str() );

	filename = fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);

	if(model =="tm")
	{
		fsWrite <<"uid"<<"\t"   //  0    
			<<"ticker"<<"\t"
			<<"time"<<"\t"   //2
			<<"logVolu"<<"\t"
			<<"logPrice"<<"\t"
			<<"logMedSprd"<<"\t"
			<<"mret300"<<"\t"
			<<"mret300L"<<"\t"
			<<"mret600L"<<"\t"
			<<"mret1200L"<<"\t"  
			<<"mret2400L"<<"\t"  //10
			<<"mret4800L"<<"\t"
			<<"mretONLag0"<<"\t"
			<<"mretIntraLag1"<<"\t"
			<<"vm600"<<"\t"
			<<"vm3600"<<"\t"
			<<"qIWt"<<"\t"
			<<"qIMax"<<"\t"
			<<"hilo"<<"\t"
			<<"TOBqI2"<<"\t"   
			<<"TOBqI3"<<"\t"   //20 
			<<"TOBoff1"<<"\t"
			<<"TOBoff2"<<"\t" 
			<<"sprd"<<"\t"   //23 
			<<"target"<<"\t"    // 24 
			<<"uhtarget"<<"\t"
			<<"exchange"<<"\t"    
			<<"northRST"<<"\t"
			<<"northTRD"<<"\t"
			<<"northBP"<<"\t"
			<<"hiloLag1"<<"\t"  //30
			<<"medVolat"<<"\t"
			<<"prevDayVolu"<<"\t"	
			<<"mretOpen"<<"\t"	
			<<"qIMax2"<<"\t"
			<<"mretONLag1" <<"\t"
			<<"mretIntraLag2" <<"\t" 
     			<<"vmIntra" << "\t"
			<<"isSecTypeF" << "\t" 
			<<"sprdOpen" << "\t" 

			<<"BOffmedVol.01"<<"\t"   //40
			<<"BOffmedVol.02"<<"\t"  
			<<"BOffmedVol.04"<<"\t"  
			<<"BOffmedVol.08"<<"\t"  
			<<"BOffmedVol.16"<<"\t"  
			<<"BOffmedVol.32"<<"\t"  
			<<"BqRat1"<<"\t" 
			<<"BqRat2"<<"\t" 
			<<"BsRat1"<<"\t" 
			<<"BsRat2"<<"\t" 

			<<"BqI2"<<"\t"    // 50 
			<<"BqI3"<<"\t"
			<<"Boff1"<<"\t"
			<<"Boff2"<<"\t"
			
			<<"BmedSprdqI.25"<<"\t"   
			<<"BmedSprdqI.5"<<"\t"   
			<<"BmedSprdqI1"<<"\t"   
			<<"BmedSprdqI2"<<"\t"   
			<<"BmedSprdqI4"<<"\t"   
			<<"BmedSprdqI8"<<"\t"   
			<<"BmedSprdqI16"<<"\t"   // 60

			<<"mI600" <<"\t"
			<<"mI3600" <<"\t"						
			<<"mIIntra" << "\t"

			<<"qI" << "\t"
			<<"fillImb" <<"\t"						
			<<"mret60" << "\t"

			<<"target41" << "\t"			
			<<"linpred1" << "\t"
			<<"logDolVolu" << "\t"	
			<<"logDolPrice" << "\t" // 70

			<<"hiloLag1Open" << "\t" // 71 
			<<"hiloLag2Open" << "\t"
			<<"hiloLag1Rat" << "\t"
			<<"hiloLag2Rat" << "\t"
			<<"hiloQAI2" << "\t"
			<<"hiloLag1" << "\t"
			<<"hiloLag2" << "\t"
			<<"hilo900" << "\t"
			<<"bollinger300" <<  "\t"
			<<"bollinger900" <<  "\t" //  endl;  // 80
			<<"dmret300" << "\t" 
			<<"dmret600" << "\t"
			<<"BOffmedVol.0025"<<"\t" 
			<<"BOffmedVol.005" << "\t"
			<<"minTick" << "\t"
			<<"target1";
				
		//if(calcNewsSigs)
		//{
		//	fsWrite << "\t" << "nNews"; 
		//	fsWrite << "\t" << "newsIdx";
		//}
		fsWrite << "\t" << "mocSig";
		fsWrite << "\t" << "BmedSprdqIWt1";
		fsWrite << "\t" << "BmedSprdqIWt2";
		fsWrite << "\t" << "BmedSprdqIWt4";
		fsWrite << "\t" << "BmedSprdqIWt8";
		fsWrite << "\t" << "BmedSprdqIWt16";
		fsWrite << "\t" << "bollinger1800";
		fsWrite << "\t" << "bollinger3600";
		fsWrite << "\t" << "tar5";
		fsWrite << "\t" << "tar10";
		fsWrite << "\t" << "tar10UH";
		fsWrite << endl; 

		for(int i=0; i < Nids; i++)
			for(int j=0; j < sig[0].gpts; j++)
			{
			int normalWrite = 1;
//			if(calcNewsSigs == 1 && sig[i].sI[j].isNews == 0)
//				normalWrite = 0;
				if( sig[i].sI[j].valid && ((j*GRID_INTERVAL)%sampleFreq) == 0 && 
					fabs(sig[i].sI[j].sprd) <OM_TREE_MAX_FIT_SPRD && normalWrite)
				{
					fsWrite	 << sig[i].uid << "\t"
						<< sig[i].ticker << "\t" 
						<< sig[i].sI[j].time	<< "\t" 
						<< sig[i].logVolu			<< "\t" 
						<< sig[i].logPrice			<< "\t"
						<< sig[i].logMedSprd		<< "\t" 
						<< sig[i].sI[j].sig1[14]    << "\t"
						<< sig[i].sI[j].sig10[3]    << "\t"
						<< sig[i].sI[j].sig10[5]	<< "\t"
						<< sig[i].sI[j].sig10[6]	<< "\t"
						<< sig[i].sI[j].mret2400L	<< "\t"
						<< sig[i].sI[j].mret4800L	<< "\t"
						<< sig[i].sI[j].sig10[7]    << "\t"
						<< sig[i].mretIntraLag1  << "\t"
						<< sig[i].sI[j].voluMom600  << "\t"
						<< sig[i].sI[j].voluMom3600 << "\t"  
						<< sig[i].sI[j].sig10[0] << "\t"
						<< sig[i].sI[j].sig10[1] << "\t"
				//		<< sig[i].sI[j].relativeHiLo << "\t" // hilo
						<< sig[i].sI[j].sig10[4] << "\t" // hilo
						<< sig[i].sI[j].sig10[8] << "\t"
						<< sig[i].sI[j].sig10[9] << "\t"
						<< sig[i].sI[j].sig10[10] << "\t"
						<< sig[i].sI[j].sig10[11] << "\t"
						<< sig[i].sI[j].sprd      << "\t";

						float psdtarget=sig[i].sI[j].target10+.5*sig[i].sI[j].target60;
						fsWrite	<< psdtarget  << "\t";
						float psdtargetuh=sig[i].sI[j].target10UH+.5*sig[i].sI[j].target60UH;
						fsWrite	<< psdtargetuh  << "\t";
						fsWrite	<< sig[i].exchange << "\t" 
							<<sig[i].northRST <<"\t"
							<<sig[i].northTRD <<"\t"
							<<sig[i].northBP <<"\t"
							<<sig[i].hiloQAI <<"\t"
							<<sig[i].avdlyvolat <<"\t"
							<<sig[i].prevDayVolume <<"\t"

							<<sig[i].sI[j].mretOpen << "\t"
							<<sig[i].sI[j].quimMax2 << "\t"

							<<sig[i].mretONLag1 <<"\t"
							<<sig[i].mretIntraLag2 <<"\t" 
							<<sig[i].sI[j].intraVoluMom << "\t"
						//	<<sig[i].sI[j].pr1 + sig[i].sI[j].pr1err + sig[i].sI[j].pr1tree << "\t"

							<<sig[i].isSecTypeF << "\t" 
							<<sig[i].sprdOpen <<  "\t" //endl;


						<< sig[i].sI[j].sigBook[8]<< "\t"
						<< sig[i].sI[j].sigBook[14]<< "\t"
						<< sig[i].sI[j].sigBook[15]<< "\t"
						<< sig[i].sI[j].sigBook[16]<< "\t"
						<< sig[i].sI[j].sigBook[17]<< "\t"
						<< sig[i].sI[j].sigBook[18]<< "\t"

						<< sig[i].sI[j].sigBook[0]<< "\t"
						<< sig[i].sI[j].sigBook[1]<< "\t"
						<< sig[i].sI[j].sigBook[2]<< "\t"
						<< sig[i].sI[j].sigBook[3]<< "\t"
						<< sig[i].sI[j].sigBook[4]<< "\t"
						<< sig[i].sI[j].sigBook[5]<< "\t"
						<< sig[i].sI[j].sigBook[6]<< "\t"
						<< sig[i].sI[j].sigBook[7]<< "\t"

						<< sig[i].sI[j].sigBook[19]<< "\t"
						<< sig[i].sI[j].sigBook[20]<< "\t"
						<< sig[i].sI[j].sigBook[21]<< "\t"
						<< sig[i].sI[j].sigBook[22]<< "\t"
						<< sig[i].sI[j].sigBook[23]<< "\t"
						<< sig[i].sI[j].sigBook[24]<< "\t"
						<< sig[i].sI[j].sigBook[25]<< "\t"
						<< sig[i].sI[j].mI600 << "\t"						
						<< sig[i].sI[j].mI3600 << "\t"					
						<< sig[i].sI[j].mIIntra << "\t"

						<< sig[i].sI[j].sig1[0] << "\t"	
						<< sig[i].sI[j].sig1[1] << "\t"						
						<< sig[i].sI[j].sig1[2] << "\t";

						float fulltar=sig[i].sI[j].target1 + psdtarget; 
						float bmpred=sig[i].sI[j].pr1+sig[i].sI[j].pr1err;
				
				fsWrite	<<  fulltar << "\t"						
						<<  bmpred  << "\t" 
	
						<< sig[i].logDolVolu << "\t" 
						<< sig[i].logDolPrice	<< "\t" 

						<< sig[i].hiloLag1Open	<< "\t" 
						<< sig[i].hiloLag2Open	<< "\t" 
						<< sig[i].hiloLag1Rat	<< "\t" 
						<< sig[i].hiloLag2Rat	<< "\t" 
						<< sig[i].hiloQAI2	<< "\t" 

						<< sig[i].sI[j].hiloLag1 << "\t"
						<< sig[i].sI[j].hiloLag2 << "\t"
						<< sig[i].sI[j].hilo900 << "\t"
						<< sig[i].sI[j].bollinger300 <<  "\t"
						<< sig[i].sI[j].bollinger900 <<  "\t"

						<< -sig[i].sI[j].mret300 + sig[i].sI[j].etfret300	 <<	"\t"
//						<< -sig[i].sI[j].mret600 + sig[i].sI[j].etfret600	 <<	 endl;
						<< -sig[i].sI[j].mret600 + sig[i].sI[j].etfret600 <<	"\t"
						<< sig[i].sI[j].sigBook[26]<< "\t"
						<< sig[i].sI[j].sigBook[27] << "\t"
						<< sig[i].minTick	<< "\t" 

						<< sig[i].sI[j].target1;

						//if(calcNewsSigs)
						//{
						//	//for(int w=0;w<9;w++)
						//	//	fsWrite << "\t" << sig[i].sI[j].sigNewsLagged[w]; 
						//	fsWrite << "\t" << sig[i].sI[j].isNews;
						//	fsWrite << "\t" << sig[i].sI[j].newsIdx;
						//}

						fsWrite << "\t" << 0; // sig[i].sI[j].mocSig;
						fsWrite << "\t" << sig[i].sI[j].sigBook[9];
						fsWrite << "\t" << sig[i].sI[j].sigBook[10];
						fsWrite << "\t" << sig[i].sI[j].sigBook[11];
						fsWrite << "\t" << sig[i].sI[j].sigBook[12];
						fsWrite << "\t" << sig[i].sI[j].sigBook[13];
						fsWrite << "\t" << sig[i].sI[j].bollinger1800;
						fsWrite << "\t" << sig[i].sI[j].bollinger3600;
						fsWrite << "\t" <<  sig[i].sI[j].target5;
						fsWrite << "\t" <<  sig[i].sI[j].target10;
						fsWrite << "\t" <<  sig[i].sI[j].target10UH;

						fsWrite << endl; 
			}
		}			
	}

	if( model == "om" )
	{
		fsWrite<<"uid" << "\t" << "ticker" << "\t" << "time"<<"\t"<<"sprd"<<"\t"<<"logVolu"<<  //4
"\t"<<"logPrice"<<"\t"<<"qI"<<"\t"<<"mret60"<< "\t"    //7
<<"TOBoff1"<<"\t"<<"mret300"<<"\t"<<"mret300L"<<"\t"<<"TOBqI2" <<  //11
"\t"<<"TOBqI3"<<"\t"<<"TOBoff2"<<"\t"<<"BqRat1"<<"\t"<<"BqRat2"<<  //15
"\t"<<"BsRat1"<<"\t"<<"BsRat2" <<"\t" <<  "target1" << "\t" << "bmpred" << //19
"\t" << "exchange" << "\t" << "medVolat" << "\t" << "hilo" <<  //22
"\t" << "BqI2" << "\t" << "Boff1" << "\t" << "Boff2" <<			//25
"\t" << "BOffmedVol.01" << "\t" << "BmedSprdqI.5" << "\t" << "BmedSprdqI1" <<		//28	
"\t" << "BmedSprdqI2" << "\t" << "BmedSprdqI4" <<   //30
"\t" << "fillImb" << "\t" << "spxPspx" << "\t"  << "spfPspx" << "\t" << "lcPlc" << //34
"\t" << "spfPlc"  << "\t" << "rusfPspx" << "\t" << "rusfPlc" << //37
"\t" << "logDolVolu" << "\t" <<"logDolPrice" << 	//39
"\t" << "mret5" << "\t" << "mret15" << "\t" << "mret30" << //42
"\t" << "mret120" << "\t"  << "mret600" <<  //44
"\t"<<"hiloQAI" << "\t" << "hiloLag1Open" << "\t" <<"hiloLag1Rat" << //47
"\t" <<"hiloLag1" << "\t" << "hilo900" << "\t" <<"bollinger300" <<  "\t" <<"bollinger900" << //51
"\t" << "dmret5" << "\t" << "dmret15" << "\t" << "dmret30" << "\t" << "dmret60" <<  //55
"\t" << "dmret120" << "\t" << "dmret300" << "\t" << "dmret600" <<  "\t" << "ssECpred" << // 59

"\t" << "sprdDiff100ms" << "\t" << "sprdDiff500ms" << "\t" << "sprdDiff2" <<  "\t" << "sprdDiff10" << // 63
"\t" << "sprdDiff60" << "\t" << "sprdDiff300" << "\t" << "sprdTar100" <<  "\t" << "sprdTar500" << // 67
"\t" << "sprdTar2" << "\t" << "sprdTar10" << "\t" << "sprdTar60" <<  "\t" << "sprdTar300" << //71
"\t" << "sprdCents" << "\t" << "bidSize" << "\t" << "askSize" <<
"\t" << "mretp5" << "\t" << "mret1" << "\t" << "target1sec" << 

"\t" << "psspred" << // 78

"\t" <<  "target1L" << 
"\t" <<  "bmpredL"  <<
"\t" << "psspredL"   <<

"\t" << "sprdTar1" << endl; 


		for(int i=0; i < Nids; i++)
			for(int j=0; j < sig[0].gpts; j++)
				if( sig[i].sI[j].valid  && ((j*GRID_INTERVAL)%sampleFreq) == 0) 
				{
					fsWrite <<  sig[i].uid << "\t"
							<< sig[i].ticker << "\t" 
							<< sig[i].sI[j].time << "\t" //2
							<< sig[i].sI[j].sprd << "\t" //3
							<< sig[i].logVolu  << "\t"   // 4
							<< sig[i].logPrice << "\t";   // 5
					fsWrite << sig[i].sI[j].sig1[0] << "\t"
							<< sig[i].sI[j].sig1[2] << "\t"
							<< sig[i].sI[j].sig1[10] << "\t"
							<< sig[i].sI[j].sig1[14] << "\t"
							<< sig[i].sI[j].sig1[15] << "\t" // 10
							<< sig[i].sI[j].sig1[8] << "\t"
							<< sig[i].sI[j].sig1[9] << "\t"
							<< sig[i].sI[j].sig1[11] << "\t";
					fsWrite << sig[i].sI[j].sigBook[0] << "\t"  // 14
							<< sig[i].sI[j].sigBook[1] << "\t"
							<< sig[i].sI[j].sigBook[2] << "\t"
							<< sig[i].sI[j].sigBook[3] << "\t";   //17
					fsWrite << sig[i].sI[j].target1 << "\t"
							<< sig[i].sI[j].pr1 + sig[i].sI[j].pr1err << "\t"
							<< sig[i].exchange << "\t"   // 20
							<< sig[i].avdlyvolat << "\t"
							<< sig[i].sI[j].relativeHiLo << "\t"  //22
							
							<< sig[i].sI[j].sigBook[4] << "\t"  // 23
							<< sig[i].sI[j].sigBook[6] << "\t"
							<< sig[i].sI[j].sigBook[7] << "\t"
							<< sig[i].sI[j].sigBook[8] << "\t"
							<< sig[i].sI[j].sigBook[20] << "\t"
							<< sig[i].sI[j].sigBook[21] << "\t"
							<< sig[i].sI[j].sigBook[22] << "\t"
							<< sig[i].sI[j].sigBook[23] << 	"\t" // endl; //30

							<< sig[i].sI[j].sig1[1] << "\t"
							<< sig[i].sI[j].sig1[4] << "\t"
							<< sig[i].sI[j].sig1[5] << "\t"
							<< sig[i].sI[j].sig1[6] << "\t" // 34
							<< sig[i].sI[j].sig1[7] << "\t"
							<< sig[i].sI[j].sig1[12] << "\t"
							<< sig[i].sI[j].sig1[13] << "\t" 
							<< sig[i].logDolVolu	 << "\t" 
							<< sig[i].logDolPrice	 <<	"\t"

							<< sig[i].sI[j].mret5	 <<	"\t"  //40
							<< sig[i].sI[j].mret15	 <<	"\t"
							<< sig[i].sI[j].mret30	 <<	"\t"
							<< sig[i].sI[j].mret120	 <<	"\t"
							<< sig[i].sI[j].mret600	 <<	"\t"
							<< sig[i].hiloQAI	 <<	"\t"
							<< sig[i].hiloLag1Open	 <<	"\t"
							<< sig[i].hiloLag1Rat	 <<	"\t"
							<< sig[i].sI[j].hiloLag1	 <<	"\t"
							<< sig[i].sI[j].hilo900	 <<	"\t"
							<< sig[i].sI[j].bollinger300	 <<	"\t" // 50
							<< sig[i].sI[j].bollinger900	 <<	"\t"
							<< -sig[i].sI[j].mret5 + sig[i].sI[j].etfret5	 <<	"\t"
							<< -sig[i].sI[j].mret15 + sig[i].sI[j].etfret15	 <<	"\t"
							<< -sig[i].sI[j].mret30 + sig[i].sI[j].etfret30	 <<	"\t" //54
							<< -sig[i].sI[j].mret60 + sig[i].sI[j].etfret60	 <<	"\t"
							<< -sig[i].sI[j].mret120 + sig[i].sI[j].etfret120	 <<	"\t"
							<< -sig[i].sI[j].mret300 + sig[i].sI[j].etfret300	 <<	"\t"
							<< -sig[i].sI[j].mret600 + sig[i].sI[j].etfret600	 <<	 "\t" 
							<< sig[i].sI[j].pr1err <<  "\t"

							<< sig[i].sI[j].sprdDiff100ms <<  "\t"  // 60
							<< sig[i].sI[j].sprdDiff500ms <<  "\t"  // 61
							<< sig[i].sI[j].sprdDiff2 <<  "\t"      // 62
							<< sig[i].sI[j].sprdDiff10 <<  "\t"     // 63
							<< sig[i].sI[j].sprdDiff60 <<  "\t"     // 64
							<< sig[i].sI[j].sprdDiff300 <<  "\t"    // 65
	
							<< sig[i].sI[j].sprdTar100 <<  "\t"
							<< sig[i].sI[j].sprdTar500 <<  "\t"
							<< sig[i].sI[j].sprdTar2 <<  "\t"
							<< sig[i].sI[j].sprdTar10 <<  "\t"
							<< sig[i].sI[j].sprdTar60 <<  "\t"
							<< sig[i].sI[j].sprdTar300 <<  "\t"
							
							<< sig[i].sI[j].ask - sig[i].sI[j].bid << "\t"   // 72
							<< sig[i].sI[j].bsize <<  "\t"
							<< sig[i].sI[j].asize << "\t"
							
							<< sig[i].sI[j].mretp5 << "\t"  // 75 
							<< sig[i].sI[j].mret1 << "\t"
							<< sig[i].sI[j].target1sec << "\t"
							//EXPER
						
							<< sig[i].sI[j].pr1PSS << "\t"
							<< sig[i].sI[j].target1L << "\t"
							<< sig[i].sI[j].pr1L + sig[i].sI[j].pr1errL << "\t"
							<< sig[i].sI[j].pr1PSSL << "\t"

							<< sig[i].sI[j].sprdTar10 << endl;  // 78
																								
				}
	}
	return;
}

void sigFInOut::writeMatTxt(float** mat, const int nrow, int ncolStart, int ncolEnd, int date, const string model, const string market)
{
	char fname[BUFFSIZE];
 	sprintf(fname,"%sSigMat%d%s%s.txt",DEBUG_DIR, date,  market.c_str(), model.c_str() );
	filename = fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);

	for(int i=ncolStart; i < ncolEnd; i++)
	{
		fsWrite << mat[0][i] << "\t";
		fsWrite << mat[70][i] << "\t";
		fsWrite << mat[72][i] << "\t";
		fsWrite  << endl;	
	}

	return;
}

void sigFInOut::writeMatTxt(float** mat, const int nrow, int ncol, int date, const string model, const string market)
{
	char fname[BUFFSIZE];
 	sprintf(fname,"%sSigMat%d%s%s.txt",DEBUG_DIR, date,  market.c_str(), model.c_str() );
	filename = fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);

	for(int i=0; i < ncol; i++)
	{
		fsWrite << mat[0][i] << "\t";
		fsWrite << mat[70][i] << "\t";
		fsWrite << mat[72][i] << "\t";
		fsWrite  << endl;	
//		for(int j=0; j < nrow; j++)		
//			fsWrite << mat[j][i] << "\t";
//		fsWrite  << endl;	

	}

	//for(int i=0; i < nrow; i++)
	//{
	//	for(int j=0; j < ncol-1; j++)		
	//		fsWrite << mat[i][j] << "\t";
	//	fsWrite << mat[i][ncol-1] << endl;	
	//}


	//fsWrite << "time"	  << "\t" 
	//		<< "sprd"	  << "\t" 
	//		<< "logVolu"  << "\t" 
	//		<< "logPrice" << "\t";
	//
	//// write line by line 
	//if( model == "om" )
	//{
	//	for(int k=0;k<OM_NUM_BASIC_SIG;k++)
	//		fsWrite << "s1." << k << "\t";
	//	fsWrite << "target" << endl; 
	//	for(int i=0; i < nrow; i++)
	//	{
	//		for(int j=0; j < ncol-1; j++)		
	//			fsWrite << mat[i][j] << "\t";
	//		fsWrite << mat[i][ncol-1] << endl;	
	//	}
	//}
	return;
}

void sigFInOut::writeMatTxt(double** mat, const int nrow, int ncol, int date, const string model, const string market)
{
	// usecol[i] = 1 if col i is to be written and zero ow 
	char fname[BUFFSIZE];
 	sprintf(fname,"%sSigMat%d%s%s.txt",DEBUG_DIR, date,  market.c_str(), model.c_str() );
	filename = fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);

/*	fsWrite << "time"	  << "\t" 
			<< "sprd"	  << "\t" 
			<< "logVolu"  << "\t" 
			<< "logPrice" << "\t"; */
	
	// write line by line 
	if( model == "om" )
	{
//		for(int k=0;k<OM_NUM_BASIC_SIG;k++)
//			fsWrite << "s1." << k << "\t";
//		fsWrite << "target" << endl; 
		for(int i=0; i < nrow; i++)
		{
			for(int j=0; j < ncol-1; j++)		
				fsWrite << mat[i][j] << "\t";
			fsWrite << mat[i][ncol-1] << endl;	
		}
	}
	return;
}

void sigFInOut::writePreds(double** mat,const int nrow,int ncol,int date,const string model,const string market)
{
	char fname[BUFFSIZE];
 	sprintf(fname,"%sTarPred%d%s%s.txt",OM_TREE_OUT_DIR, date,  market.c_str(), model.c_str() );
	filename = fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);

	int	sampFreq=2;

	fsWrite << "predbm"	<< "\t" << "predtree" << "\t"  << "target"	<< "\t" << "sprd" <<  endl; 
	if( model == "om" || model == "all")
	{
		for(int i=0; i < nrow; i++)
		{
			int samplePt=i%sampFreq;
			if(samplePt==0)
				fsWrite << mat[i][ncol-2] << "\t" << mat[i][ncol-1] << "\t" << mat[i][ncol-3] << 
					"\t" << mat[i][1] << endl;	
		}
	}
	return;
}

void sigFInOut::writePreds2(double** cor, vector<double> &ev, vector<double> &of,int date,const string model,const string market, const string title)
{
	char fname[BUFFSIZE];
	sprintf(fname,"%sOOS%d%s%s.txt",tmTBCoefDir.c_str(), date,title.c_str(),market.c_str(), model.c_str() );
	filename = fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);

	int ncors=(int)ev.size();
	for(int i=0;i<ncors-1;i++)
		fsWrite <<  "mod" << i << "\t";
	fsWrite <<  "mod" << ncors-1 << endl;
 
	for(int i=0;i<ncors-1;i++)
		fsWrite <<  cor[i+1][0] << "\t";
	fsWrite <<  cor[ncors][0] << endl;

	for(int i=0;i<ncors-1;i++)
		fsWrite <<  ev[i] << "\t";
	fsWrite <<  ev[ncors-1] << endl;

	for(int i=0;i<ncors-1;i++)
		fsWrite <<  of[i] << "\t";
	fsWrite <<  of[ncors-1] << endl;

	return;
}

void sigFInOut::writePredsTrans(MATRIXSHORT *mat,int date,const string model,const string market)
{
	char fname[BUFFSIZE];
	sprintf(fname,"%sTarPred%d%s%s.txt",tmTBCoefDir.c_str(), date, market.c_str(), model.c_str() );
	filename = fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);

	for(int j=0;j<mat->rows-1;j++)	
		fsWrite << mat->rowlabel[j] << "\t";  
	fsWrite << mat->rowlabel[mat->rows-1] << endl;
	for(int i=0; i<mat->cols; i++)
	{
		for(int j=0;j<mat->rows-1;j++)	
			fsWrite << mat->elemF[j][i] << "\t";  
		fsWrite << mat->elemF[mat->rows-1][i] << endl;  
	}
	return;
}

void sigFInOut::readPredsTrans(MATRIXSHORT &mat,int date,const string model,const string market)
{
	char fname[BUFFSIZE];
	sprintf(fname,"%sTarPred%d%s%s.txt",tmTBCoefDir.c_str(), date, market.c_str(), model.c_str() );

	vector<vector<string> > items;
	ReadTable(fname,&items,
		DEFAULT_COMMENTS,DEFAULT_SEPARATORS,DEFAULT_WHITESPACE,10000000);

	int isize=(int)items.size();
	mat.cols=4;
	mat.rows=isize-1; // first row is column labels; skip it

	mat.elemF=fmatcalloc(mat.rows,mat.cols);
	for(int i=0;i<mat.rows;i++)
		for(int j=0;j<mat.cols;j++)
			mat.elemF[i][j]=atof(items[i+1][j].c_str());
	return;
}

void sigFInOut::readPredsTrans(MATRIXSHORT &mat,int date,const string dir,const string model,const string market)
{
	char fname[BUFFSIZE];
 	sprintf(fname,"%sTarPred%d%s%s.txt",dir.c_str(), date, market.c_str(), model.c_str() );

	vector<vector<string> > items;
	ReadTable(fname,&items,
		DEFAULT_COMMENTS,DEFAULT_SEPARATORS,DEFAULT_WHITESPACE,10000000);

	int isize=(int)items.size();
	mat.cols=4;
	mat.rows=isize-1; // first row is column labels; skip it

	mat.elemF=fmatcalloc(mat.rows,mat.cols);
	for(int i=0;i<mat.rows;i++)
		for(int j=0;j<mat.cols;j++)
			mat.elemF[i][j]=atof(items[i+1][j].c_str());

	return;
}

/*
void sigFInOut::readNetNorm(MATRIXSHORT &mat,int date,const string model,const string market,int seed)
{
	char fname[BUFFSIZE];
 	sprintf(fname,"%sTarPred%d%s%s.txt",TREEBOOST_OUT_DIR, date, market.c_str(), model.c_str() );

	vector<vector<string> > items;
	ReadTable(fname,&items,
		DEFAULT_COMMENTS,DEFAULT_SEPARATORS,DEFAULT_WHITESPACE,10000000);

	int isize=(int)items.size();
	mat.cols=4;
	mat.rows=isize-1; // first row is column labels; skip it

	mat.elemF=fmatcalloc(mat.rows,mat.cols);
	for(int i=1;i<mat.rows;i++)
		for(int j=0;j<mat.cols;j++)
			mat.elemF[i][j]=atof(items[i][j].c_str());

	return;
}*/

void writeFile::writeQmeasureColNames()
{
  fsWrite   << "date" << "\t" 
			<< "p1p1" << "\t" 
			<< "p1T1" << "\t" 
			<< "T1T1" << "\t" 

			<< "p1Fp1F" << "\t" 
			<< "p1FT1" << "\t"  

			<< "fpfp" << "\t" 
			<< "fpFT" << "\t" 
			<< "FTFT" << "\t" 

			<< "p10p10" << "\t" 
			<< "p10RT10" << "\t" 
			<< "RT10RT10" << "\t"

			<< "p10Fp10F" << "\t" 
			<< "p10FRT10" << "\t" 
			
			<< "pf10Fpf10F" << "\t" 
			<< "pf10FT10" << "\t" 
			<< "T10T10" << "\t"
												
			<< "p60p60" << "\t" 
			<< "p60RT60" << "\t" 
			<< "RT60RT60" << "\t" 

			<< "p60Fp60F" << "\t" 
			<< "p60FRT60" << "\t" 
			
			<< "p1L" << "\t" 	
			<< "p1U" << "\t" 
			<< "t1L" << "\t" 	
			<< "t1U" << "\t" 

			<< "p1FL" << "\t" 	
			<< "p1FU" << "\t" 
			<< "t1FL" << "\t" 	
			<< "t1FU" << "\t" 

			<< "pfL" << "\t" 	
			<< "pfU" << "\t" 
			<< "tfL" << "\t" 	
			<< "tfU" << "\t" 
			
			<< "p10L" << "\t" 	
			<< "p10U" << "\t" 
			<< "t10L" << "\t" 	
			<< "t10U" << "\t" 

			<< "p10FL" << "\t" 	
			<< "p10FU" << "\t" 
			<< "t10FL" << "\t" 	
			<< "t10FU" << "\t" 			

			<< "p60L" << "\t" 	
			<< "p60U" << "\t" 
			<< "t60L" << "\t" 
			<< "t60U" << "\t"		

			<< "p60FL" << "\t" 	
			<< "p60FU" << "\t" 
			<< "t60FL" << "\t" 	
			<< "t60FU" << "\t" 	
			<< "npts1" << "\t" 	
			<< "npts10" << endl;
		return;
}
void writeFile::writeQmeasure(QmeasureC* q)
{
	fsWrite << q[0].Date << "\t" 
			<< q[0].qcov.p1p1 << "\t" 
			<< q[0].qcov.p1T1 << "\t" 
			<< q[0].qcov.T1T1 << "\t" 
			<< q[0].qcov.p1Fp1F << "\t" 
			<< q[0].qcov.p1FT1 << "\t" 

			<< q[0].qcov.fpfp << "\t" 
			<< q[0].qcov.fpFT << "\t" 
			<< q[0].qcov.FTFT << "\t" 

			<< q[0].qcov.p10p10 << "\t" 
			<< q[0].qcov.p10RT10 << "\t" 
			<< q[0].qcov.RT10RT10 << "\t" 

			<< q[0].qcov.p10Fp10F << "\t" 
			<< q[0].qcov.p10FRT10 << "\t" 
			
			<< q[0].qcov.pf10Fpf10F << "\t" 
			<< q[0].qcov.pf10FT10 << "\t" 
			<< q[0].qcov.T10T10 << "\t" 
		
			<< q[0].qcov.p60p60 << "\t" 
			<< q[0].qcov.p60RT60 << "\t" 
			<< q[0].qcov.RT60RT60 << "\t" 

			<< q[0].qcov.p60Fp60F << "\t" 
			<< q[0].qcov.p60FRT60 << "\t" 

			<< q[0].qev.m1.mP[0] << "\t" 	
			<< q[0].qev.m1.mP[1] << "\t" 
			<< q[0].qev.m1.mT[0] << "\t" 	
			<< q[0].qev.m1.mT[1] << "\t" 
	    
			<< q[0].qev.m1F.mP[0] << "\t" 	
			<< q[0].qev.m1F.mP[1] << "\t" 
			<< q[0].qev.m1F.mT[0] << "\t" 	
			<< q[0].qev.m1F.mT[1] << "\t"
			
			<< q[0].qev.mf.mP[0] << "\t" 	
			<< q[0].qev.mf.mP[1] << "\t" 
			<< q[0].qev.mf.mT[0] << "\t" 	
			<< q[0].qev.mf.mT[1] << "\t" 

			<< q[0].qev.m10.mP[0] << "\t" 	
			<< q[0].qev.m10.mP[1] << "\t" 
			<< q[0].qev.m10.mT[0] << "\t" 	
			<< q[0].qev.m10.mT[1] << "\t" 
			
			<< q[0].qev.m10F.mP[0] << "\t" 	
			<< q[0].qev.m10F.mP[1] << "\t" 
			<< q[0].qev.m10F.mT[0] << "\t" 	
			<< q[0].qev.m10F.mT[1] << "\t" 
			
			<< q[0].qev.mIntra.mP[0] << "\t" 	
			<< q[0].qev.mIntra.mP[1] << "\t" 
			<< q[0].qev.mIntra.mT[0] << "\t" 	
			<< q[0].qev.mIntra.mT[1] << "\t" 

			<< q[0].qev.mIntraF.mP[0] << "\t" 	
			<< q[0].qev.mIntraF.mP[1] << "\t" 
			<< q[0].qev.mIntraF.mT[0] << "\t" 	
			<< q[0].qev.mIntraF.mT[1] << "\t" 

			<< q[0].nPts1 << "\t"
			<< q[0].nPts10 << endl;
		return;
}

void writeFile::startLog(string log)
{
	qtnow=CurrentTime();
	fsWrite << "time" << "\t" << qtnow << endl;	
	fsWrite << "TM_ERR_SAMPLE_FREQ" << "\t" << TM_ERR_SAMPLE_FREQ << endl;

	fsWrite << "OM_TREE_FIT_DAYS" << "\t" << OM_TREE_FIT_DAYS << endl;
//	fsWrite << "OM_TREE_NUM_SIG" << "\t" <<   OM_TREE_NUM_SIG << endl;
	fsWrite << "TREE_MIN_PTS_NODE" << "\t" << TREE_MIN_PTS_NODE << endl;
	fsWrite << "TREE_MAX_LEVELS" << "\t" << TREE_MAX_LEVELS << endl;
	fsWrite << "TREE_MAX_NODES" << "\t" << TREE_MAX_NODES << endl;
//	fsWrite << "omTBCoefDir" << "\t" << omTBCoefDir << endl;

//	fsWrite << "OM_TREE_WRITE_BIN_SIGS" << "\t" <<   writeBinSigs << endl;
	fsWrite << "OM_TREE_MODEL" << "\t" << OM_TREE_MODEL << endl;

//	fsWrite << "OM_BIN_SIG_DIR" << "\t" <<  OM_BIN_SIG_DIR << endl;
	fsWrite << "OM_BIN_SAMPLE_FREQ" << "\t" << OM_BIN_SAMPLE_FREQ << endl;
	fsWrite << "TM_BIN_SAMPLE_FREQ" << "\t" << TM_BIN_SAMPLE_FREQ << endl;

//	fsWrite << "pTB_NumFitDays" << "\t" <<  pTB_NumFitDays << endl;
	fsWrite << "TM_TREEBOOST_MODEL" << "\t" <<  TM_TREEBOOST_MODEL<< endl;
	fsWrite << "TREEBOOST_SHRINK" << "\t" <<  TREEBOOST_SHRINK << endl;
	fsWrite << "TREEBOOST_MAX_NODES" << "\t" <<  TREEBOOST_MAX_NODES << endl;
//	fsWrite << "pTB_NumTrees" << "\t" <<  pTB_NumTrees << endl;
//	fsWrite << "pTB_NumSigs" << "\t" <<  pTB_NumSigs << endl;
//	fsWrite << "TM_WRITE_BIN_SIGS" << "\t" <<  writeBinSigs << endl;
//	fsWrite << "TM_BIN_SIG_DIR" << "\t" <<  TM_BIN_SIG_DIR << endl;
  
	fsWrite << "MIN_PRED_SPRD" << "\t" << 	MIN_PRED_SPRD << endl;
	fsWrite << "MAX_PRED_SPRD" << "\t" << 	MAX_PRED_SPRD << endl;
	fsWrite << "TM_MAX_FIT_SPRD" << "\t" <<   TM_MAX_FIT_SPRD << endl;    
	fsWrite << "TM_ERR_MAX_FIT_SPRD" << "\t" <<   TM_ERR_MAX_FIT_SPRD << endl;
	fsWrite << "OM_TREE_MAX_FIT_SPRD" << "\t" << OM_TREE_MAX_FIT_SPRD << endl;

	fsWrite << "DO_OM_EV" << "\t" << DO_OM_EV << endl;     
	fsWrite << "DO_TM_EV" << "\t" << DO_TM_EV << endl;
	fsWrite << "DO_SM_EV" << "\t" << DO_SM_EV << endl;

	fsWrite << "GRID_INTERVAL" << "\t" << GRID_INTERVAL << endl;
//	fsWrite << "GPTS" << "\t" << GPTS << endl;
	fsWrite << "USE_MIRROR_DATA" << "\t" << USE_MIRROR_DATA << endl;
	fsWrite << "OM_FIT_DAYS" << "\t" << OM_FIT_DAYS << endl;
	fsWrite << "FAC_FIT_DAYS" << "\t" << FAC_FIT_DAYS << endl;
	fsWrite << "TM_FIT_DAYS" << "\t" << TM_FIT_DAYS << endl;
	fsWrite << "DEBUG_DIR" << "\t" << DEBUG_DIR << endl;
	return;
}
void writeFile::writeLog(string log)
{
	qtnow=CurrentTime();
	fsWrite << log << "\t" << (qtnow-qtstart).Days()*86400 << endl;	
}

void writeFile::writeLog(string log, float diagnos)
{
	qtnow=CurrentTime();
	fsWrite << log << "\t" << diagnos <<  "\t" << (qtnow-qtstart).Days()*86400 <<endl;	
}
void writeFile::writeLog(string log, int diagnos)
{
	qtnow=CurrentTime();
	fsWrite << log << "\t" << diagnos << "\t" << (qtnow-qtstart).Days()*86400 << endl;	
}
void writeFile::writeLog(string log, long* sflags, int n)
{
	fsWrite << log << "\t" <<  endl;
	for(int i=0;i<n;i++)
		fsWrite << i << "\t" << sflags[i] << endl;
}

void CALL_CONVENTION writeTickData()
{
/*	QuoteBinInfo *quotes;
	int nQuotes = 0;
	TradeBinInfo *trades;
	int nTrades = 0;
	Exchange ex("US");

	char sqlCmd[LARGEBUFFSIZE];
	ODBCConnection eqData("equityData","mercator1","DBacc101");
	sprintf(sqlCmd,"SELECT * FROM tickDataSourcesMirror ");  // for S interfaces use Mirror
	vector<vector<string> >   tDSources;
	eqData.ReadTable(sqlCmd,&tDSources);
	int ntDSources = (int)tDSources.size();

	int np = 0, nq = 0;
	int msecsOpen=ROUND(ex.OpenTime().Days()*86400000.);
	for(int n=0; n < *nsyms; n++)
	{
	//	for(QuoteTime qt=startTime;qt<endTime;qt=ex.NextClose(qt))
		for(int i=0; i<*ndts;i++ )
		{	int idate=dts[i];
		
			// figure out where stock data is 
			int tdataidx = -1;
			for(int m=0; m< ntDSources; m++)
				if(idate >= atof(tDSources[m][0].c_str()) )
					tdataidx++;

			if(tdataidx == -1)
				continue;
		
			string tdataDir;
			tdataDir = tDSources[tdataidx][1];
			TickBinAcc tba(tdataDir);		
	
			tba.GetQuotes(sym[n],idate,&quotes,&nQuotes);
			tba.GetTrades(sym[n],idate,&trades,&nTrades);

			for(int j=0;j<nTrades;j++)
			{	tdate[np + j] = idate;
				ttime[np + j] =0.001*(trades[j].msecs - msecsOpen);
				tradeprice[np + j]	= trades[j].price;
				tradevolume[np + j] = trades[j].qty;
			}
			np += nTrades; 

			for(int j=0;j<nQuotes;j++)
			{
				qdate[nq + j] = idate;
				qtime[nq + j] = 0.001*(quotes[j].msecs - msecsOpen);
				bid[nq + j]	= quotes[j].bid;
				ask[nq + j] = quotes[j].ask;
				bidsize[nq + j]	= quotes[j].bidSize;
				asksize[nq + j] = quotes[j].askSize;
			}
			nq += nQuotes; 

			// free memory
			if(quotes)
				delete quotes;
			if(trades)
				delete trades;
		}
	}
	*/
}

void sigFInOut::writeSigTxt(const SigC *sig, const int Nids, const string model, const string market, int sampleFreq)
{
	char fname[BUFFSIZE];
 	sprintf(fname,"%ssig%d%s%s.txt",DEBUG_DIR, sig[0].date,  market.c_str(), model.c_str() );
	filename = fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);
	if(model == "om")
		fsWrite<<"uid"<<"\t"<<"ticker"<<"\t"<<"time"<<"\t"<<"sprd"<<"\t"<<"logMedSprd"<<"\t"<<"logVolu"<< "\t"<<"logPrice"<<"\t"<<"volat"<<"\t";
	
	if(model =="tm")
	{
		fsWrite 
			<<"uid"<<"\t"
			<<"ticker"<<"\t"
			<<"time"<<"\t"
			<<"logVolu"<<"\t"
			<<"logPrice"<<"\t"
			<<"logMedSprd"<<"\t"
			<<"volatility"<<"\t"
			<<"mret300"<<"\t"
			<<"mret300L"<<"\t"
			<<"mret600L"<<"\t"
			<<"mret1200L"<<"\t"
			<<"mret2400L"<<"\t"
			<<"mret4800L"<<"\t"
			<<"mretON"<<"\t"
			<<"mretIntra"<<"\t"
			<<"vm600"<<"\t"
			<<"vm3600"<<"\t"
			<<"wtQI"<<"\t"
			<<"maxQI"<<"\t"
			<<"hilo"<<"\t"
			<<"qI2"<<"\t"
			<<"qI3"<<"\t"
			<<"off1"<<"\t"
			<<"off2"<<"\t"
			<<"sprd"<<"\t"
			<<"target"<<"\t"
			<<"uhtarget"<<"\t"
			<<"qRat1"<<"\t" 
			<<"qRat2"<<"\t" 
			<<"sRat1"<<"\t" 
			<<"sRat2"<< endl;

		for(int i=0; i < Nids; i++)
			for(int j=0; j < sig[0].gpts; j++)
				if( sig[i].sI[j].valid && ((j*GRID_INTERVAL)%sampleFreq) == 0 && fabs(sig[i].sI[j].sprd) <OM_TREE_MAX_FIT_SPRD) 
				{
					fsWrite 
						<< sig[i].uid       	    << "\t"
						<< sig[i].ticker       	    << "\t"
						<< sig[i].sI[j].time		<< "\t" 
						<< sig[i].logVolu			<< "\t" 
						<< sig[i].logPrice			<< "\t"
						<< sig[i].logMedSprd		<< "\t" 
						<< sig[i].avdlyvolat		<< "\t" 

						<< sig[i].sI[j].sig1[14]    << "\t"
						<< sig[i].sI[j].sig10[3]    << "\t"
						<< sig[i].sI[j].sig10[5]	<< "\t"
						<< sig[i].sI[j].sig10[6]	<< "\t"
						<< sig[i].sI[j].mret2400L	<< "\t"
						<< sig[i].sI[j].mret4800L	<< "\t"
						<< sig[i].sI[j].sig10[7]    << "\t"
						<< sig[i].mretIntraLag1  << "\t"

						<< sig[i].sI[j].voluMom600  << "\t"
						<< sig[i].sI[j].voluMom3600 << "\t"  

						<< sig[i].sI[j].sig10[0] << "\t"
						<< sig[i].sI[j].sig10[1] << "\t"
						<< sig[i].sI[j].sig10[4] << "\t"
						<< sig[i].sI[j].sig10[8] << "\t"
						<< sig[i].sI[j].sig10[9] << "\t"
						<< sig[i].sI[j].sig10[10] << "\t"
						<< sig[i].sI[j].sig10[11] << "\t"
						<< sig[i].sI[j].sprd      << "\t";

						float psdtarget=sig[i].sI[j].target10+.5*sig[i].sI[j].target60;
						fsWrite	<< psdtarget  << "\t";
						float psdtargetuh=sig[i].sI[j].target10UH+.5*sig[i].sI[j].target60UH;
						fsWrite	<< psdtargetuh  << "\t";

						for(int u=0;u<3;u++)
							fsWrite	<< sig[i].sI[j].sigBook[u]   << "\t";

						fsWrite << sig[i].sI[j].sigBook[3] << endl;
				}			
	}

	if( model == "om" )
	{
		for(int k=0;k<OM_NUM_BASIC_SIG;k++)
			fsWrite << "s1." << k << "\t";
		fsWrite << "target1" << "\t";
		fsWrite << "pred1" << "\t"; 
		fsWrite << "pred1err" << "\t" << "exchange"  << endl; 

		for(int i=0; i < Nids; i++)
			for(int j=0; j < sig[0].gpts; j++)
				if( sig[i].sI[j].valid  && ((j*GRID_INTERVAL)%sampleFreq) == 0)
				{
					fsWrite << sig[i].uid << "\t"
							<< sig[i].ticker << "\t"
							<< sig[i].sI[j].time <<"\t" // not normalized. normalize in S
							<< sig[i].sI[j].sprd << "\t" 
							<< sig[i].logMedSprd << "\t"
							<< sig[i].logVolu  << "\t" 
							<< sig[i].logPrice << "\t"
							<< sig[i].avdlyvolat   << "\t";
					for(int k=0;k<OM_NUM_BASIC_SIG;k++)
						fsWrite << sig[i].sI[j].sig1[k] << "\t";
					fsWrite << sig[i].sI[j].target1 << "\t";
					fsWrite << sig[i].sI[j].pr1 << "\t";
					fsWrite << sig[i].sI[j].pr1err << "\t";
					fsWrite << sig[i].exchange << endl; 
				}
	}

	// om tree signals 
	if( model == "omtb" )
	{
		fsWrite 
			<<"time"       <<"\t"
			<<"sprd"       <<"\t"
			<<"logVolu"    <<"\t"
			<<"logPrice"   <<"\t"
			<<"qutImb"     <<"\t"
			<<"mret60"     <<"\t"
			<<"qutImb1"    <<"\t"
			<<"mret300"    <<"\t"
			<<"mret300L"   <<"\t"
			<<"target"     <<"\t"
			<<"bmpred"     <<"\t"
			<<"ticker"     <<"\t" 
			<<"uid"        <<endl;	

		for(int i=0; i < Nids; i++)
			for(int j=0; j < sig[0].gpts; j++)
				if( sig[i].sI[j].valid  && ((j*GRID_INTERVAL)%WRITE_SAMPLE_TIME_OM) == 0)
				{
					fsWrite 
							<< sig[i].sI[j].time     <<"\t" 
							<< sig[i].sI[j].sprd     << "\t" 
							<< sig[i].logVolu        << "\t" 
							<< sig[i].logPrice       << "\t"
						    << sig[i].sI[j].sig1[0]  << "\t"
						    << sig[i].sI[j].sig1[2]  << "\t"
						    << sig[i].sI[j].sig1[10] << "\t"
						    << sig[i].sI[j].sig1[14] << "\t"
						    << sig[i].sI[j].sig1[15] << "\t"

							<< sig[i].sI[j].target1  << "\t"
					        << sig[i].sI[j].pr1 + sig[i].sI[j].pr1err << "\t"
							<< sig[i].ticker << "\t" 
							<< sig[i].uid << endl;
				}
	}
	return;
}

/*
	// 40 min bm model inputs 
	idx		name			bin		txt		offset
	m[0]	time			0		2		i+2
	m[1]	logVolu			1		3		i+2
	m[2]	logPrice		2		4		i+2
	m[3]	logMedSprd		3		5		i+2
	m[4]	mret300			4		6		i+2
	m[5]	mret300L		5		7		i+2
	m[6]	mret600L		6		8		i+2
	m[7]	mret1200L		7		9		i+2
	m[8]	mret2400L		8		10		i+2
	m[9]	mret4800L		9		11		i+2

	m[10]	mretONLag0		10		12		i+2
	m[11]	mretIntraLag1	11		13		i+2
	m[12]	vm600			12		14		i+2
	m[13]	vm3600			13		15		i+2
	m[14]	qIWt			14		16		i+2
	m[15]	qIMax			15		17		i+2
	m[16]	hilo			16		18		i+2
	m[17]	TOBqI2			17		19		i+2
	m[18]	TOBqI3			18		20		i+2
	m[19]	TOBoff1			19		21		i+2
	m[20]	TOBoff2			20		22		i+2
	m[21]	sprd			21		23		i+2

	m[22]	exchange		34		26		i+4
	m[23]	northRST		35		27		i+4		
	m[24]	northTRD		36		28		i+4
	m[25]	northBP			37		29		i+4
	m[26]	hiloQAI			38		30		i+4
	m[27]	medVolat		39		31		i+4
	m[28]	prevDayVolu		40		32		i+4
	m[29]	mretOpen		41		33		i+4
	m[30]	qIMax2			42		34		i+4											
	m[31]	mretONLag1		43		35		i+4
	m[32]	mretIntraLag2	44		36		i+4
	m[33]	vmIntra			45		37		i+4
	m[34]	isSecTypeF		47		38		i+4
	m[35]	sprdOpen		50		39		i+4
	m[36]	BOffmedVol.01	55		40		i+4				
	m[37]	BOffmedVol.02	61		41		i+4
	m[38]	BOffmedVol.04	62		42		i+4
	m[39]	BOffmedVol.08	63		43		i+4
	m[40]	BOffmedVol.16	64		44		i+4
	m[41]	BOffmedVol.32	65		45		i+4
	m[42]	BqRat1			30		46		i+4					
	m[43]	BqRat2			31		47		i+4
	m[44]	BsRat1			32		48		i+4
	m[45]	BsRat2			33		49		i+4
	m[46]	BqI2			51		50		i+4
	m[47]	BqI3			52		51		i+4
	m[48]	Boff1			53		52		i+4
	m[49]	Boff2			54		53		i+4
	m[50]	BmedSprdqI.25	66		54		i+4
	m[51]	BmedSprdqI.5	67		55		i+4
	m[52]	BmedSprdqI1		68		56		i+4
	m[53]	BmedSprdqI2		69		57		i+4
	m[54]	BmedSprdqI4		70		58		i+4
	m[55]	BmedSprdqI8		71		59		i+4
	m[56]	BmedSprdqI16	72		60		i+4
	m[57]	mI600			24		61		i+4
	m[58]	mI3600			25		62		i+4
	m[59]	mIIntra			26		63		i+4

	m[60]	hiloLag1Open	78		71		i+11
	m[61]	hiloLag2Open	79		72		i+11
	m[62]	hiloLag1Rat		80		73		i+11
	m[63]	hiloLag2Rat		81		74		i+11
	m[64]	hiloQAI2		82		75		i+11
	m[65]	hiloLag1		83		76		i+11
	m[66]	hiloLag2		84		77		i+11
	m[67]	hilo900			85		78		i+11
	m[68]	bollinger300	86		79		i+11
	m[69]	bollinger900	87		80		i+11

*/