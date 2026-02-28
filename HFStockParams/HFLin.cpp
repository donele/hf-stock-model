#include "precompile.h"
#include "HFStockParams.h"
//#include "HFTrees.h"
#include <algorithm>
#include <process.h>

using namespace std;

#define LIN_NORM_DATES 20
class linMod
{
	public:
		string statsDir,outDir;

		int nSigs;   

		double err;  // numerical value of penalty function
		double reg;  // numerical value of regularization part of penalty func; 0 when regB and regW=0

		dataHandler  dI;  // conatins info on where data is stored, date ranges etc
		MATRIXSHORT dataFit;  // the fit data
		MATRIXSHORT dataNorm; // the normalization data (prior to fitData)
		MATRIXSHORT dataTest; // the OOS test data
		MATRIXSHORT dataAux;  // oos data

		vector<double> mean;

		double** covSigSig;
		vector<double>  covSigTar;
		vector<int>  useSig;

		vector<double> normMean;  // mean and stdev of normData
		vector<double> normStdev;

		vector<double> wts;	 // vector containing all the wts

		double oosCor;
		vector<double> rmsPreds;

		linMod(void){}; // initializer
		linMod(string statdir, string outdir, int nsigs); // initializer
		void Init(string statdir,string outdir,int nsigs); // initializer

		void getData(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,int imarket);
		void alterTarget(MATRIXSHORT &data,long *Sflags);
		void normalizeData();
		void deleteData();
		void getSignalDataByDate(int udate,string binmodel,string bindir,int imarket);
		void deleteSignalDataByDate();

		void readWtsFromDB(long* Sflags);


		void calcCovs(MATRIXSHORT &data);
		void linMod::setUseSig(string statdir,string outdir,int nsigs);
		void calcWts();

		void getPreds(MATRIXSHORT &data, vector<float> &pred);

 
		double oos(MATRIXSHORT &data);// simple OOS cor to monitor runs
		void inSample(MATRIXSHORT &data);// simple in sample to monitor runs

		~linMod(){ 
			dmatfree(covSigSig,nSigs);
			return;}  
};


void linMod::readWtsFromDB(long* Sflags)
{
	ODBCConnection odbcHFRead;	
	if(Sflags[0]==101 || Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120)
	{
		if(Sflags[6])
			odbcHFRead.Set("hfDebug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStock","mercator1","DBacc101");
	}
	//else if(Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120)
	//{
	//	if(Sflags[6])
	//		odbcHFRead.Set("hfDebug","mercator1","DBacc101");
	//	else
	//		odbcHFRead.Set("hfStock","mercator1","DBacc101");
	//}
	else if(Sflags[0] ==105) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStockTsx_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStocktsx","mercator1","DBacc101");
	}
	else if((Sflags[0]>=106 && Sflags[0]<=109) ) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStockEU_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStockEU","mercator1","DBacc101");
	}
	else if(Sflags[0]==110 || Sflags[0]==112|| Sflags[0]==113|| Sflags[0]==114 || Sflags[0]==118 || Sflags[0]==119) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStockasia_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStockasia","mercator1","DBacc101");
	}
	else if(Sflags[0]==117) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStockma_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStockma","mercator1","DBacc101");
	}
	else if(Sflags[0]==121) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStocksa_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStocksa","mercator1","DBacc101");
	}
	odbcHFRead.Open();
//	char sqlCmd[LARGEBUFFSIZE];
	
//	// delete table 
//	if(Sflags[0] == 101 || Sflags[0]==105) 
//	{
//		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d ",udate);
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d ",udate);
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from hfUniverse where idate=%d ",udate);
//		odbcHFWrite.ExecDirect(sqlCmd);
//	}	
//	else if( (Sflags[6] == 1) && ( Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120) ) 
//	{
////      NEVER delete because this is to the US prod db
//		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d ",udate);
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d ",udate);
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from hfUniverse where idate=%d ",udate);
//		odbcHFWrite.ExecDirect(sqlCmd);
//	}	
//	else if(Sflags[0]==108 || Sflags[0]==110 || Sflags[0]==112|| Sflags[0]==113|| Sflags[0]==117
//		|| Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121) 
//	{
//		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and exchange = '%s' ",udate, wts[0].market.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and exchange = '%s' ",udate,wts[0].market.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and exchange = '%s'",udate,wts[0].market.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//	}
//	else if(Sflags[0]==107) 
//	{
//		string mkt;
//		mkt = " exchange IN ('A','B','F','I','P','Z','X','C','W','Y','M','D','O','L')  ";
//
//		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and ( %s ) ",udate, mkt.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and ( %s ) ",udate, mkt.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and ( %s ) ",udate, mkt.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//	}
//	else if(Sflags[0]==114) 
//	{
//		string mkt;
//		mkt = " exchange IN ('K','Q')  ";
//
//		sprintf(sqlCmd,"delete from stockParams1bySymbol where idate=%d and ( %s ) ",udate, mkt.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where idate=%d and ( %s ) ",udate, mkt.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//
//		sprintf(sqlCmd,"delete from hfUniverse where idate=%d and ( %s ) ",udate, mkt.c_str());
//		odbcHFWrite.ExecDirect(sqlCmd);
//	}
//
//	// added for LSE/euronext etc 
//	vector<int> timeSliceStart;
//	timeSliceStart.push_back(0);
//	int timeFac =  ceil( float(wts[0].gpts-1)/NUM_TIME_SLICES );
//	int tgrp=0;
//	for(int z=0;z<wts[0].gpts-1;z++)
//	{
//		int timeGrp = z/timeFac;
//		if(timeGrp>tgrp)
//		{
//			tgrp++;
//			timeSliceStart.push_back(30*z);
//		}
//	}
//	if(timeSliceStart.size()!=NUM_TIME_SLICES )
//		cout << "problem in HFWrite: timeSliceStart isn't correct length" << endl;
//
//	for(int n=0;n<wts[0].nsyms;++n)
//	{	
//		//if(Sflags[0]==116)
//		//{
//		//	sprintf(sqlCmd,"delete from stockParams1bySymbol where symbol = '%s' and idate = %d ",
//		//		wts[0].stweight[n].ticker,(int)udate);
//		//	odbcHFWrite.ExecDirect(sqlCmd); 
//		//	sprintf(sqlCmd,"delete from stockParams1bySymbolSprd where symbol = '%s' and idate = %d ",
//		//		wts[0].stweight[n].ticker,(int)udate);
//		//	odbcHFWrite.ExecDirect(sqlCmd); 
//		//	sprintf(sqlCmd,"delete from hfUniverse where symbol = '%s' and idate = %d ",
//		//		wts[0].stweight[n].ticker,(int)udate);
//		//	odbcHFWrite.ExecDirect(sqlCmd); 
//		//}
//
//		if(wts[0].stweight[n].omweight[2] <= -100)
//			continue; 
//		if(Sflags[0] != 110 && Sflags[0]!= 112 && Sflags[0]!= 118) // new on 20080826
//		{
//			if(wts[0].stweight[n].omweight[2] <= -100 || wts[0].stweight[n].omweight[0] == 0) 
//				continue; 
//		}
//
//		if(wts[0].stweight[n].volume <= 1 || wts[0].stweight[n].close <= MIN_PRICE ||
//				wts[0].stweight[n].volatility <= 0.00001 || wts[0].stweight[n].medSprd <= .00001)
//			continue;
//		if( strcmp(wts[0].stweight[n].ticker,"")==0)
//			continue;
//
//		double logV = log10(wts[0].stweight[n].volume);
//		double logS = log10(wts[0].stweight[n].close);
//
//		for(int u=0;u<NUM_TIME_SLICES;u++)
//		{
//			for(int i=0;i<OM_NUM_BASIC_SIG;i++)
//			{
//				omwts[i] =  wts[0].weight1[u][i]  + logV * wts[0].weight1[u][i+osV] + 
//							logS * wts[0].weight1[u][i+osS]; 
//			
//				// to which must be added the stock specific correction
//
//if(Sflags[0] != 110 && Sflags[0]!= 112 && Sflags[0]!= 118) // new on 20080826 
//				omwts[i] +=	wts[0].stweight[n].omweight[i];
//else{
//	if(wts[0].valid1Err) // new on 20080826 
//omwts[i] +=	wts[0].stweight[n].omweight[i];
//}
//			}
//
//			int inUniv=wts[0].stweight[n].inUniverse;
//
//			if(Sflags[0]==101||Sflags[0]==115||Sflags[0]==116||Sflags[0]==120)
//				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime, idate,qutImb,fillImb,ret,hilo,retMkt,retFut,lowcapIdx,lowcapFut,inUniverse,qutImb1,qutImb2, midOff1,midOff2, russIdx, russLowcap, mret300, mret300lag) "
//					"VALUES ('%s',%d, %d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
//					wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
//					omwts[2],omwts[3],omwts[4],omwts[5],omwts[6], omwts[7], 
//					wts[0].stweight[n].inUniverse, omwts[8], omwts[9], 
//					omwts[10], omwts[11], omwts[12], omwts[13], omwts[14], omwts[15]);
//			else if(Sflags[0]==105)
//				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime,idate,qutImb,fillImb,ret,hilo,tsxPtsx,sxfPtsx,volatility,volume,inUniverse,qutImb1,qutImb2,midOff1,midOff2,close_,mret300,mret300lag,medSprd) "
//					"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
//					wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
//					omwts[2],omwts[3],omwts[4],omwts[5], 
//					wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
//					inUniv, omwts[8], omwts[9], omwts[10], omwts[11],
//					wts[0].stweight[n].close,omwts[14], omwts[15],wts[0].stweight[n].medSprd);
//			else if( (Sflags[0]>=106 && Sflags[0]<=113) || Sflags[0] == 114 || Sflags[0] == 117 || Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121)
//				sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime,idate,qutImb,fillImb,ret,hilo,euxPeux,volatility,volume,inUniverse,close_,qutImb1,qutImb2, midOff1,midOff2,mret300,mret300lag,medSprd,exchange) "
//					"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f,'%s')",
//					wts[0].stweight[n].ticker,timeSliceStart[u],(int)udate,omwts[0],omwts[1],
//					omwts[2],omwts[3],omwts[4], 
//					wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
//					inUniv, wts[0].stweight[n].close,omwts[8], omwts[9], omwts[10], omwts[11],
//					omwts[14], omwts[15],wts[0].stweight[n].medSprd,wts[0].stweight[n].exchangeChar);
//
//			odbcHFWrite.ExecDirect(sqlCmd); 
//
//			// write hfUniverse
//			if(u==0)
//			{
//				sprintf(sqlCmd,"insert into hfUniverse (idate,symbol,inUniverse,exchange,volatility,volume,close_,medsprd,nFFundRST,nFFundTRD,nFFundBP,secType) "
//					"VALUES (%d,'%s',%d,'%s',%f,%f,%f,%f,%f,%f,%f,'%s')",
//					(int)udate,wts[0].stweight[n].ticker,wts[0].stweight[n].inUniverse,wts[0].stweight[n].exchangeChar,
//					wts[0].stweight[n].volatility,wts[0].stweight[n].volume, wts[0].stweight[n].close, 
//					wts[0].stweight[n].medSprd, wts[0].stweight[n].nFFundRST,wts[0].stweight[n].nFFundTRD,wts[0].stweight[n].nFFundBP,
//					wts[0].stweight[n].secType); 
//				odbcHFWrite.ExecDirect(sqlCmd); 
//			}
//
//			if(nsigg > 3 )  // write sprd weights  
//			{
//				for(int i=0;i<OM_NUM_BASIC_SIG;i++)
//					omwts[i] = wts[0].weight1[u][i+osSprd];
//
//				if(Sflags[0]==101||Sflags[0]==115||Sflags[0]==116||Sflags[0]==120)
//					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime, idate,qutImb,fillImb,ret,hilo,retMkt,retFut,lowcapIdx,lowcapFut,inUniverse,qutImb1,qutImb2,midOff1,midOff2, russIdx, russLowcap, mret300, mret300lag) "
//						"VALUES ('%s',%d, %d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f)",
//						wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
//						omwts[2],omwts[3],omwts[4],omwts[5],omwts[6], omwts[7], 
//						wts[0].stweight[n].inUniverse, omwts[8], omwts[9], 
//						omwts[10], omwts[11], omwts[12], omwts[13], omwts[14], omwts[15]);
//				else if(Sflags[0]==105)			
//					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime,idate,qutImb,fillImb,ret,hilo,tsxPtsx,sxfPtsx,volatility,volume,inUniverse,qutImb1,qutImb2,midOff1,midOff2,close_,mret300,mret300lag) "
//						"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f)",
//						wts[0].stweight[n].ticker,u*60*30,(int)udate,omwts[0],omwts[1],
//						omwts[2],omwts[3],omwts[4],omwts[5], 
//						wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
//						inUniv,omwts[8], omwts[9], omwts[10],omwts[11], 
//						wts[0].stweight[n].close,omwts[14], omwts[15]);
//				else if((Sflags[0]>=107 && Sflags[0]<=113) || Sflags[0] == 114 || Sflags[0] == 117 || Sflags[0]==118 || Sflags[0]==119 || Sflags[0]==121)			
//					sprintf(sqlCmd,"insert into stockParams1bySymbolSprd (symbol,itime,idate,qutImb,fillImb,ret,hilo,euxPeux,volatility,volume,inUniverse,close_,qutImb1,qutImb2,midOff1,midOff2,mret300,mret300lag,exchange) "
//						"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,'%s')",
//						wts[0].stweight[n].ticker,timeSliceStart[u],(int)udate,omwts[0],omwts[1],
//						omwts[2],omwts[3],omwts[4],
//						wts[0].stweight[n].volatility,wts[0].stweight[n].volume,
//						inUniv, wts[0].stweight[n].close,omwts[8], omwts[9], omwts[10], omwts[11],
//						omwts[14], omwts[15],wts[0].stweight[n].exchangeChar);
//
//				odbcHFWrite.ExecDirect(sqlCmd); 
//			}
//		}
// 	}
	return;
};


linMod::linMod(string statdir,string outdir,int nsigs) // initialize some values; alloc some memory
{
	Init(statdir,outdir,nsigs);
	return;
}

void linMod::Init(string statdir,string outdir,int nsigs) 
{
	statsDir=statdir;
	outDir=outdir;
	nSigs=nsigs;
	err=0;
	reg=0;
	wts.resize(nsigs);
	useSig.resize(nsigs);
	for(int i=0;i<nSigs;i++)
		useSig[i]=1;

	mean.resize(nsigs+1);
	covSigSig=dmatcalloc(nsigs,nsigs);
	covSigTar.resize(nsigs);
	oosCor=0;
	rmsPreds.resize(nsigs);

	dI.initMatrixShort(dataFit);
	dI.initMatrixShort(dataTest);
	dI.initMatrixShort(dataNorm);
	dI.initMatrixShort(dataAux);

	return;
}

void linMod::setUseSig(string statdir,string outdir,int nsigs) 
{
//	useSig[0]=0;
//	useSig[

	return;
}

void linMod::getData(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,int imarket)
{
	dI.getDataDirs(binmodel,bindir,"linMod",imarket);
vector<long> SflagsTmp;
SflagsTmp.resize(30);
dI.selectDataRows(nSigs,SflagsTmp);

	if(binmodel == "vol")
	{
		// read in the already normalized data 
//		string tfile=bindir+"pool24_msdst_0_578_fitvar.txt";
		string tfile=bindir+"pool24_hl_0_578_fitvar.txt";
		dI.totFitPts=dI.getDataTransposeAscii(dataFit,nSigs,tfile);
//		tfile=bindir+"pool24_msdst_579_888_fitvar.txt";
		tfile=bindir+"pool24_hl_579_888_fitvar.txt";
		dI.totTestPts=dI.getDataTransposeAscii(dataTest,nSigs,tfile);
		dI.selectDataRowsAux(4,SflagsTmp);
		dI.getDataTransposeAscii(dataAux,dI.nAuxCols-1,tfile);
	}
	else if(binmodel!="opt")
	{
		dI.getFitDates(udate,nfitdays);
//		dI.getNormDates(LIN_NORM_DATES);
		dI.getTestDates(lasttestdate);

		dI.totFitPts=dI.getNRowsData(dI.fitDates);
		dI.totTestPts=dI.getNRowsData(dI.testDates);
//		dI.totNormPts=dI.getNRowsData(dI.normDates);

		dI.getData(dataFit,nSigs,dI.totFitPts,dI.fitDates);

		dI.getData(dataTest,nSigs,dI.totTestPts,dI.testDates);
		dI.selectDataRowsAux(4,SflagsTmp);
		dI.getDataTranspose(dataAux,dI.nAuxCols-1,dI.totTestPts,dI.testDates,dI.saux);
//		dI.getData(dataNorm,nSigs,dI.totNormPts,dI.normDates);
	}
//	else
//	{
//		dI.getFitDatesOpt(udate,nfitdays);
//	dI.getNormDatesOpt(LIN_NORM_DATES); // ad-hoc
//		dI.getTestDatesOpt(lasttestdate);
//		dI.totFitPts =dI.getNRowsDataOpt(dI.fitDates);
//		dI.totTestPts=dI.getNRowsDataOpt(dI.testDates);
//		dI.totNormPts=dI.getNRowsDataOpt(dI.normDates);
////		dI.getDataOpt(dataFit,nSigs,dI.totFitPts,dI.fitDates);
//		
////		dI.getDataOpt(dataTest,nSigs,dI.totTestPts,dI.testDates);
////		dI.getDataOpt(dataNorm,nSigs,dI.totNormPts,dI.normDates);
//	}
}

void linMod::getSignalDataByDate(int udate,string binmodel,string bindir,int imarket)
{
	dI.getDataDirs(binmodel,bindir,"nNet",imarket);
vector<long> SflagsTmp;
SflagsTmp.resize(30);
dI.selectDataRows(nSigs,SflagsTmp);

	dI.testDates.resize(1);
	dI.testDates[0]=udate;
	if(binmodel!="opt")
	{
		dI.totTestPts=dI.getNRowsData(dI.testDates);
		if(dI.totTestPts>0)
			dI.getData(dataTest,nSigs,dI.totTestPts,dI.testDates);
	}
	else
	{
//		dI.totTestPts=dI.getNRowsDataOpt(dI.testDates);
		if(dI.totTestPts>0)
		{
//			dI.getDataOpt(dataTest,nSigs,dI.totTestPts,dI.testDates);
		}
	}
}

void linMod::normalizeData()
{
 	normMean.resize(dataNorm.cols);
	normStdev.resize(dataNorm.cols);

	for(int i=0;i<dataNorm.rows;i++)
		for(int j=0;j<(int)normMean.size();j++)
			normMean[j]+=dataNorm.elemF[i][j];

	for(int j=0;j<(int)normMean.size();j++)
			normMean[j]/=dataNorm.rows;

	for(int i=0;i<dataNorm.rows;i++)
		for(int j=0;j<(int)normStdev.size();j++)
			normStdev[j]+=(dataNorm.elemF[i][j] - normMean[j])*(dataNorm.elemF[i][j]-normMean[j]);

	for(int j=0;j<(int)normStdev.size();j++)
			normStdev[j]= sqrt(normStdev[j]/dataNorm.rows);

// DON"T NORMALIZE THE TARGET - IT'S POINTLESS
normMean[nSigs] =0;
normStdev[nSigs]=1.;

	for(int i=0;i<dataFit.rows;i++)
		for(int j=0;j<(int)normMean.size();j++)
			dataFit.elemF[i][j] = (dataFit.elemF[i][j] - normMean[j])/normStdev[j];

	for(int i=0;i<dataTest.rows;i++)
		for(int j=0;j<(int)normMean.size();j++)
			dataTest.elemF[i][j] = (dataTest.elemF[i][j] - normMean[j])/normStdev[j];

	char fname[300];
	sprintf(fname,"%sNetNormWts%d%s%s.txt",statsDir.c_str(),dI.uDate,dI.market.c_str(),dI.binModel.c_str());
	fstream fsWrite(fname,ios::out);
	fsWrite.precision(6);
	for(int k=0;k<nSigs;k++)
		fsWrite << "sig" << k << "\t";
	fsWrite << "tar" << endl;

	for(int k=0;k<nSigs;k++)
		fsWrite  << normMean[k] << "\t";
	fsWrite << normMean[nSigs] << endl;
	
	for(int k=0;k<nSigs;k++)
		fsWrite  << normStdev[k] << "\t";
	fsWrite << normStdev[nSigs] << endl;

	return;
}

void linMod::deleteData()
{
	dI.freeData(dataFit);
	dI.freeData(dataNorm);
	dI.freeData(dataTest);
}

void linMod::deleteSignalDataByDate()
{
	dI.freeData(dataTest);
}

void linMod::calcCovs(MATRIXSHORT &data)
{
	int isTranspose=0;
	if(data.rows == nSigs+1)
		isTranspose=1;
	
	if(isTranspose==0)
	{
		if(data.cols != nSigs+1 || data.rows <= 0)
			return;
		// mean of sigs and tar

		for(int i=0;i<(int)mean.size();i++)
		{
			for(int m=0;m<data.rows;m++)
				mean[i]+=data.elemF[m][i];

			mean[i]/=data.rows;
		}

		// covSigSig
		for(int i=0;i<nSigs;i++)
			for(int j=0;j<=i;j++)
			{
				for(int m=0;m<data.rows;m++)
					covSigSig[i][j]+=data.elemF[m][i]*data.elemF[m][j];

				covSigSig[i][j]/=data.rows;
				covSigSig[i][j]-=mean[i]*mean[j];
				covSigSig[j][i] =covSigSig[i][j];
			}

		// covSigTar
		for(int i=0;i<nSigs;i++)
		{
			for(int m=0;m<data.rows;m++)
				covSigTar[i]+=data.elemF[m][i]*data.elemF[m][nSigs];

			covSigTar[i]/=data.rows;
			covSigTar[i]-=mean[i]*mean[nSigs];
		}
	}
	else
	{
		if(data.rows != nSigs+1 || data.cols <= 0)
			return;
		for(int i=0;i<(int)mean.size();i++)
		{
			for(int m=0;m<data.cols;m++)
				mean[i]+=data.elemF[i][m];
			mean[i]/=data.cols;
		}

		// covSigSig
		for(int i=0;i<nSigs;i++)
			for(int j=0;j<=i;j++)
			{
				for(int m=0;m<data.cols;m++)
					covSigSig[i][j]+=data.elemF[i][m]*data.elemF[j][m];
				covSigSig[i][j]/=data.cols;
				covSigSig[i][j]-=mean[i]*mean[j];
				covSigSig[j][i] =covSigSig[i][j];
			}

		// covSigTar
		for(int i=0;i<nSigs;i++)
		{
			for(int m=0;m<data.cols;m++)
				covSigTar[i]+=data.elemF[i][m]*data.elemF[nSigs][m];
			covSigTar[i]/=data.cols;
			covSigTar[i]-=mean[i]*mean[nSigs];
		}
	}

	return;
}
void linMod::calcWts()
{
	// copy covSigTar to wts where it wil be overwritten
	for(unsigned int i=0;i<wts.size();i++)
		wts[i]=covSigTar[i];

	// get rid of inputs that we don't want
	for(int i=0;i<nSigs;i++)
	{
		if(useSig[i]==0)
		{
			wts[i]=0.;
			for( int j=0;j<nSigs;j++)
				covSigSig[i][j] = covSigSig[j][i] = 0.;
			covSigSig[i][i]=1.;
		}
	}

	double det;
	int* idx;
	idx = (int *)calloc(nSigs,sizeof(int));
	ludcmp(covSigSig,nSigs,idx,&det);
	if(det==0.)
	{
		ERROR_HANDLER("Coefficient Matrix is Singular",EL_WARNING);
		for(int i=0;i<nSigs;i++)
			covSigTar[i]=-100;
	}
	if(det!=0.)
		lubksb(covSigSig,nSigs,idx,&(wts[0]));
	free(idx); 	
}

void linMod::getPreds(MATRIXSHORT &data, vector<float> &pred)
{
	if(pred.size()==data.rows)
		for(int i=0;i<(int)pred.size();i++)
			for(int j=0;j<nSigs;j++)
			{
				pred[i]+=wts[j]*(data.elemF[i][j]-mean[j]); 
				dataAux.elemF[2][i]=pred[i];  // fill in dataAux // is [2][i] right?
			}
	else if(pred.size()==data.cols)
		for(int i=0;i<(int)pred.size();i++)
		{
			for(int j=0;j<nSigs;j++)
				pred[i]+= wts[j]*(data.elemF[j][i]-mean[j]);
			pred[i]+= mean[nSigs];
			dataAux.elemF[2][i]=pred[i];  // fill in dataAux 
		}
}

void linMod::inSample(MATRIXSHORT &data)
{
	//if(data.cols == nSigs+1)
	//{
	//	for(int i=0;i<nSigs;i++)
	//	{
	//		for(int m=0;m<data.rows;m++)
	//		{
	//			double predi = wts[i]*(data.elemF[m][i]-mean[i]);		
	//			rmsPreds[i]+= predi*predi;
	//		}
	//		rmsPreds[i]=sqrt(rmsPreds[i]/data.rows);
	//	}	
	//}
	//else 
	//if(data.rows == nSigs+1)
	//{
	//	for(int i=0;i<nSigs;i++)
	//	{
	//		for(int m=0;m<data.rows;m++)
	//		{
	//			double predi = wts[i]*(data.elemF[m][i]-mean[i]);		
	//			rmsPreds[i]+= predi*predi;
	//		}
	//		rmsPreds[i]=sqrt(rmsPreds[i]/data.rows);
	//	}	
	//}
}

double linMod::oos(MATRIXSHORT &data)
{
	double ft=0,tt=0,ff=0,f=0,t=0;
	vector<float> preds;
	int nobs=data.rows;
	if(data.rows==nSigs+1)
		nobs=data.cols;
	preds.resize(nobs);
	getPreds(data,preds);
	if(nobs==data.rows)
		for(int i=0;i<nobs;i++)
		{
			f+=preds[i];
			t+=data.elemF[i][nSigs];
			ff+=preds[i]*preds[i];
			tt+=data.elemF[i][nSigs]*data.elemF[i][nSigs];
			ft+=data.elemF[i][nSigs]*preds[i];
		} 
	else
		for(int i=0;i<nobs;i++)
		{
			f+=preds[i];
			t+=data.elemF[nSigs][i];
			ff+=preds[i]*preds[i];
			tt+=data.elemF[nSigs][i]*data.elemF[nSigs][i];
			ft+=data.elemF[nSigs][i]*preds[i];
		} 
//	double mtmy = t*f/nobs;
	tt -= t*(t/nobs);
	ff -= f*(f/nobs);
	ft -= t*(f/nobs);
	double cor=0;
	if(tt>0 && ff>0)
		cor=ft/sqrt(tt*ff);
	return cor;
}

#define N_LIN_SIGS 20
void CALL_CONVENTION Shflin(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags)        
{                                     									 				   													 
	string statDir;
	string outDir;
	int numSig;
	int nFitDays;
	string model;
	string sigDir;
	int nthreads=1;
	int cattar=0;

	if(Sflags[11]==2000) // testing lowfreq options 
	{
		numSig=12; // 4 are new book
		statDir="e:\\hfs\\lowFreqVol\\linStatDir\\";
		outDir = statDir;
		nFitDays =0;
		model="vol";
		sigDir = "e:\\hfs\\lowFreqVol\\sigs\\";
		nthreads=4;
		cattar = 0;
	}

	linMod lm(statDir,outDir,numSig);

	lm.getData((int)(*udate),(int)(*lastTestDate),(int)(*ndts),model,sigDir,(int)Sflags[0]);
	if(lm.dI.totFitPts==0) return;

	lm.calcCovs(lm.dataFit);
	lm.calcWts();
	lm.oosCor = lm.oos(lm.dataTest);
	lm.inSample(lm.dataTest);

	// write wts and RMS
	char fout[BUFFSIZE];
	sprintf(fout,"%sLMwts%d%d.txt",statDir.c_str(),*udate,Sflags[0]);
	fstream fsWriteW(fout,ios::out);
	for(int i=0;i<(int)lm.wts.size();i++)
		fsWriteW << i << "\t";
	fsWriteW  << endl;
	for(int i=0;i<(int)lm.wts.size();i++)
		fsWriteW << lm.wts[i] << "\t";
	fsWriteW << endl;
	for(int i=0;i<(int)lm.rmsPreds.size();i++)
		fsWriteW << lm.rmsPreds[i] << "\t";
	fsWriteW  << endl;

	// do EV and OF
	sprintf(fout,"%soos%d%d.txt",statDir.c_str(),*udate,Sflags[0]);
	fstream fsWrite(fout,ios::out);
	fsWrite.precision(6);
	fsWrite << "date" << "\t" << "sprd" << "\t" << "cbm" << "\t"<< "ctb" << "\t"<< "ebm" << "\t"<< 
		"etb" << "\t"<< "ofbm" << "\t"<< "oftb" << "\t"<< "npts" << "\t"<< "nTrees" << endl;

//	statsObject stats;
	//if(1) // do by sprd 
	//{
	//	dataObject dataa(4), datat(4),dataw(4);
	//	int sprdRow = 3;
	//	dataa.dH.selectBySprd(lm.dataAux,true,sprdRow,0,2000,dataa.mat);
	//	datat.dH.selectBySprd(lm.dataAux,true,sprdRow,0,20,datat.mat);
	//  	dataw.dH.selectBySprd(lm.dataAux,true,sprdRow,20,100,dataw.mat);
	//	stats.summary(dataa);
	//	stats.summary(datat);
	//	stats.summary(dataw);

	//// write summary stats: total; tight wide 
	//	int z=0;
	//	int u=0;
	//	int testDates[1];
	//	testDates[0]=*lastTestDate;
	//	fsWrite << testDates[u] << "\t" << "a" << "\t" << dataa.cor[1][0] << "\t"<< dataa.cor[2][0]<< "\t" << 
	//		dataa.ev[1] << "\t"<< dataa.ev[2] << "\t"<< dataa.of[1] << "\t"<< dataa.of[2] << "\t"<< dataa.mat.rows <<"\t"<< z*treeStep << endl;
	//	fsWrite << testDates[u] << "\t" << "t" << "\t" << datat.cor[1][0] << "\t"<< datat.cor[2][0]<< "\t" << 
	//		datat.ev[1] << "\t"<< datat.ev[2] << "\t"<< datat.of[1] << "\t"<< datat.of[2] << "\t"<< datat.mat.rows <<"\t"<< z*treeStep <<endl;
	//	fsWrite << testDates[u] << "\t" << "w" << "\t" << dataw.cor[1][0] << "\t"<< dataw.cor[2][0]<< "\t" << 
	//		dataw.ev[1] << "\t"<< dataw.ev[2] << "\t"<< dataw.of[1] << "\t"<< dataw.of[2] << "\t"<< dataw.mat.rows <<"\t"<< z*treeStep <<endl;


	//}


	lm.deleteData();
	return;
}

#undef LIN_NORM_DATES