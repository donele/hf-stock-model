#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>
#include <process.h>
//#include "HFTrees.h"
#include <sstream>

using namespace std;

//*****************************************************//
//        Trade Data for MI analysis                   //
//*****************************************************//

//void binTrdData::getTradedTickers()
//{
//	char sqlCmd[LARGEBUFFSIZE];
//	ODBCConnection odbcHF("hfstock","mercator1","DBacc101");
//
//	int minSymLen = 0, maxSymLen = 3;
//	if(market == "O")
//	{
//		minSymLen = 3;
//		maxSymLen = 5;
//	}
//	else if(market == "U")
//	{
//		minSymLen = 0;
//		maxSymLen = 5;
//	}
//
//	sprintf(sqlCmd, "SELECT	DISTINCT symbol "
//		"FROM  hfOrderEvents  "
//		"WHERE idate = %d AND eventType = 2 AND LEN(symbol) > %d AND LEN(symbol) <= %d "
//		"order by symbol", trdDate, minSymLen, maxSymLen);
//
//	vector<vector<string> > trTickers;
//	odbcHF.ReadTable(sqlCmd,&trTickers);
//	if(trTickers.size()==0)
//		return;
//
//	tickers.resize(trTickers.size());
//	for(int i=0;i<(int)tickers.size();i++)
//	{
//		tickers[i]=FirstWord(trTickers[i][0]);
//		tickerIdxMap[tickers[i]]=i; 
//	}
//	return;
//}

//void binTrdData::alloctrdVolumBins()
//{
//	nBins = (60*6.5)/MITimeSteps;
//	nLags = MI_NLags;
//	trdVolumBins.cols=nBins;
//	trdVolumBins.rows=(int)tickers.size();
//	trdVolumBins.elemF = fmatcalloc((int)tickers.size(),nBins);
//
//	target.cols=nBins;
//	target.rows=(int)tickers.size();
//	target.elemF = fmatcalloc((int)tickers.size(),nBins);
//
//	sigSigCov.resize(nLags);
//	sigTarCov.resize(nLags);
//}
//
//void binTrdData::getTradeData(vector<vector<string> > &trades)
//{
//	char sqlCmd[LARGEBUFFSIZE];
//	ODBCConnection odbcHF("hfstock","mercator1","DBacc101");
//
//	int minSymLen = 0, maxSymLen = 3;
//	if(market == "O")
//	{
//		minSymLen = 3;
//		maxSymLen = 5;
//	}
//	else if(market == "U")
//	{
//		minSymLen = 0;
//		maxSymLen = 5;
//	}
//
//	sprintf(sqlCmd, "SELECT	symbol, eventMsecs, side, qty "
//		"FROM  hfOrderEvents  " // with ( index(IX_hfOrderEvents_1) ) "
//		"WHERE idate = %d AND eventType = 2 AND "
//		"LEN(symbol) > %d AND LEN(symbol) <= %d ", trdDate, minSymLen, maxSymLen);
//
//	odbcHF.ReadTable(sqlCmd,&trades);
//	return;
//}
//
//void binTrdData::binTrdVolume(vector<vector<string> > &trades)
//{
//	Exchange ex("US");
//	int msecsOpen=ROUND(ex.OpenTime().Days()*86400000.);
//
//	for(int i=0;i<(int)trades.size();i++)
//	{
//		string tick=FirstWord(trades[i][0]);
//		int idx=-1;		
//		map<string,int>::iterator iter = tickerIdxMap.find(tick);
//				if(iter != tickerIdxMap.end() )
//					idx = iter->second;
//		
//		if(idx > -1)
//		{
//			// find the right bin 
//			int msec = atoi(trades[i][1].c_str()) - msecsOpen;
//			float min = (float(msec)/1000)/60;
//			int vbin = min/MITimeSteps;
//			int vsign=1;
//			if( FirstWord(trades[i][2]) != "B" )
//				vsign=-1;
//
//			if(vbin >= 0 && vbin < nBins)
//				trdVolumBins.elemF[idx][vbin] += vsign * atoi(trades[i][3].c_str());
//		}
//	}
//
//	// take the signed SQRT
//	for(int i=0;i<trdVolumBins.rows;i++)
//		for(int j=0;j<trdVolumBins.cols;j++)
//		{
//			if(	trdVolumBins.elemF[i][j] == 0 ) 
//				;
//			else if(trdVolumBins.elemF[i][j] > 0)
//				trdVolumBins.elemF[i][j] =  sqrt(trdVolumBins.elemF[i][j]);
//			else 
//				trdVolumBins.elemF[i][j] =  -sqrt(-trdVolumBins.elemF[i][j]);
//		}
//
//	return;
//}

void initPredTar(predTar &t)
{
	t.pr1=0;
	t.pr1err=0;
	t.pr1tree=0;
	t.pr40=0;
	t.prMI=0;
	t.tar1=0;
	t.tar40=0;
	t.tarMI=0;
	t.trdMI=0;
	t.ticker="";
	t.time=0;
	t.uid="";
	t.valid=0;
}


//void binTrdData::getTarget(const SigC* const sig,const int nids)
//{
//	pT.resize(trdVolumBins.rows*nBins);
//	for(int i=0;i<(int)pT.size();i++)
//		initPredTar(pT[i]);
//
//	map<string,int> sigTickerIdxMap;
//	for(int i=0;i<nids;i++)
//		sigTickerIdxMap[sig[i].ticker]=i; 
//	int timeStep=0;
//	timeStep=(60*MITimeSteps)/GRID_INTERVAL;
//
//	// get tm tree info 
////	int modelNum=6; // ptb
//	int modelNum=10100; // ptb
//	int nthreads=1; int cattar=0;
//
////	TreeBoost tB40(pTBCoefDir,pTBCoefDir,pTB_NumSigs,pTB_NumTrees,TREEBOOST_SHRINK,
////		TREEBOOST_MAX_NODES,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNum,nthreads,cattar);
//	TreeBoost tB40(us40PTBCoef,us40PTBCoef,us40PTBNumSigs,us40PTBNumTrees,TREEBOOST_SHRINK,
//		TREEBOOST_MAX_NODES,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNum,nthreads,cattar);
//	tB40.dI.market = market;
//	vector<int> modelDts;
//	tB40.getModelDates(modelDts);
//	if(modelDts.size()==0)
//		return;
//	tB40.dI.uDate = tB40.getModelDate(modelDts,sig[0].date);
//	if(tB40.dI.uDate==0)
//		return;
//	tB40.readFile();  
//
//	// get om tree info 
////	TreeBoost tB1(omTBCoefDir,omTBCoefDir,OM_TREE_NUM_SIG,1,1,
////		TREE_MAX_NODES,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,1,nthreads,cattar);
//modelNum=1010; // ptb
//	TreeBoost tB1(us1TCoef,us1TCoef,us1TNumSigs,1,1,
//		TREE_MAX_NODES,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNum,nthreads,cattar);
//	tB1.dI.market = market;
//	vector<int> modelDts1;
//	tB1.getModelDates(modelDts1);
//	if(modelDts1.size()==0)
//		return;
//	tB1.dI.uDate = tB1.getModelDate(modelDts1,sig[0].date);
//	if(tB1.dI.uDate==0)
//		return;
//	tB1.readFile();
//
//	vector<double> inputs10;
//	vector<double> inputs1;
//	inputs10.resize(tB40.nSigs);
//	inputs1.resize(tB1.nSigs);
//	for(int i=0;i<trdVolumBins.rows;i++)
//	{
//		// see if there is a match
//		int k=-1;	
//		map<string,int>::iterator iter = sigTickerIdxMap.find(tickers[i]);
//		if(iter != sigTickerIdxMap.end() )
//		{
//			k = iter->second;			
//			for(int j=0;j<nBins;j++)
//			{
//				pT[i*nBins+j].ticker=tickers[i];
//				pT[i*nBins+j].uid=sig[k].uid;
//		
//				int timeIdx= (j+1)*timeStep; 
//				if(sig[k].sI[timeIdx].valid)
//				{
//					pT[i*nBins+j].valid=1;
//					pT[i*nBins+j].time = 120*(j+1);				
//					// 40 min BM 
//					float ttarget = sig[k].sI[timeIdx].target10 + .5*sig[k].sI[timeIdx].target60; 
//					pT[i*nBins+j].tar40 = ttarget;
//					// 40 min treeBoost pred 
//					inputs10[0] = sig[k].sI[timeIdx].time;
//					inputs10[1] = sig[k].logVolu;
//					inputs10[2] = sig[k].logPrice;
//					inputs10[3] = sig[k].logMedSprd;
//					inputs10[4] = sig[k].sI[timeIdx].sig1[14];
//					inputs10[5] = sig[k].sI[timeIdx].sig10[3];
//					inputs10[6] = sig[k].sI[timeIdx].sig10[5];
//					inputs10[7] = sig[k].sI[timeIdx].sig10[6];
//					inputs10[8] = sig[k].sI[timeIdx].mret2400L;
//					inputs10[9] = sig[k].sI[timeIdx].mret4800L;
//					inputs10[10] =sig[k].sI[timeIdx].sig10[7];
//					inputs10[11] =sig[k].mretIntraLag1;
//					inputs10[12] =sig[k].sI[timeIdx].voluMom600;
//					inputs10[13] =sig[k].sI[timeIdx].voluMom3600;
//					inputs10[14] =sig[k].sI[timeIdx].sig10[0]; //wtQI
//					inputs10[15] =sig[k].sI[timeIdx].sig10[1]; //maxQI
//					inputs10[16] =sig[k].sI[timeIdx].sig10[4]; //hilo
//					inputs10[17] =sig[k].sI[timeIdx].sig10[8]; //qI2
//					inputs10[18] =sig[k].sI[timeIdx].sig10[9];  //qI3
//					inputs10[19] =sig[k].sI[timeIdx].sig10[10]; //of1
//					inputs10[20] =sig[k].sI[timeIdx].sig10[11]; //of2
//					inputs10[21] =sig[k].sI[timeIdx].sprd;     // sprd 
//
//					inputs10[22] =sig[k].exchange;
//					inputs10[23] =sig[k].northRST;
//					inputs10[24] =sig[k].northTRD;
//					inputs10[25] =sig[k].northBP;
//					inputs10[26] =sig[k].hiloQAI; 
//					inputs10[27] =sig[k].avdlyvolat; 
//					inputs10[28] =sig[k].prevDayVolume; 
//					inputs10[29] =sig[k].sI[timeIdx].mretOpen; 
//					inputs10[30] =sig[k].sI[timeIdx].quimMax2;  
//					inputs10[31] =sig[k].mretONLag1; 
//					inputs10[32] =sig[k].mretIntraLag2; 
//					inputs10[33] =sig[k].sI[timeIdx].intraVoluMom;     
//					inputs10[34] =sig[k].isSecTypeF;     				
//					inputs10[35] =sig[k].sprdOpen;      
//
//					float tbpred40 = tB40.getPreds(tB40.nTrees,inputs10);
////					ttarget -= tbpred40;
//					pT[i*nBins+j].pr40 = tbpred40;		
//					//1 min BM target and prediction
//
//					ttarget += sig[k].sI[timeIdx].target1; 
//					ttarget	-= sig[k].sI[timeIdx].pr1 + sig[k].sI[timeIdx].pr1err;
//					pT[i*nBins+j].tar1 = sig[k].sI[timeIdx].target1;
//					pT[i*nBins+j].pr1 = sig[k].sI[timeIdx].pr1;
//					pT[i*nBins+j].pr1err = sig[k].sI[timeIdx].pr1err;
//
//					// 1 min tree model 
//					inputs1[0] = sig[k].sI[timeIdx].time;
//					inputs1[1] = sig[k].sI[timeIdx].sprd;
//					inputs1[2] = sig[k].logVolu;
//					inputs1[3] = sig[k].logPrice;
//					inputs1[4] = sig[k].sI[timeIdx].sig1[0];
//					inputs1[5] = sig[k].sI[timeIdx].sig1[2];
//					inputs1[6] = sig[k].sI[timeIdx].sig1[10];
//					inputs1[7] = sig[k].sI[timeIdx].sig1[14];
//					inputs1[8] = sig[k].sI[timeIdx].sig1[15];
//					inputs1[9] = sig[k].exchange;
//					inputs1[10]= sig[k].avdlyvolat;
//					inputs1[11]= sig[k].sI[timeIdx].relativeHiLo;	
//
//					float tbpred1 = tB1.getPreds(tB1.nTrees,inputs1);
//					ttarget -= tbpred1;
//					pT[i*nBins+j].pr1tree = tbpred1;
//
//					target.elemF[i][j]=ttarget;
//					pT[i*nBins+j].tarMI = ttarget;
//				}
//			}
//		}
//	}
//
//
///*	char fname[BUFFSIZE];
//	sprintf(fname, "e:\\unhedg.txt" );
//	fstream fsWrite(fname,ios::out);
//	for(int i=0;i<trdVolumBins.rows;i++)
//	{
//		
//		fsWrite << pT[i*nBins].ticker << "\t";
//		for(int j=0;j<nBins;j++)
//			fsWrite <<  pT[i*nBins+j].pr40 << "\t";
//		fsWrite << endl;
//	} */
//
//	// hedge the fourty minute tree boost
//	if(mIHedgepTB)
//	{
//		HedgeC hedge;
//		hedge.Set(sig[0].date, trdVolumBins.rows, nBins, pT); 
//		hedge.hedgepTB(nBins,pT);
//	}
//	
///*	sprintf(fname, "e:\\hedg.txt" );
//	fstream fsWrite2(fname,ios::out);
//
//	for(int i=0;i<trdVolumBins.rows;i++)
//	{
//		fsWrite2 << pT[i*nBins].ticker << "\t";
//		for(int j=0;j<nBins;j++)
//			fsWrite2 <<  pT[i*nBins+j].pr40 << "\t";
//		fsWrite2 << endl;
//	} */
//
//	for(int i=0;i<trdVolumBins.rows;i++)
//	{
//		// see if there is a match
//		int k=-1;	
//		map<string,int>::iterator iter = sigTickerIdxMap.find(tickers[i]);
//		if(iter != sigTickerIdxMap.end() )
//		{
//			k = iter->second;			
//			for(int j=0;j<nBins;j++)
//			{
//					target.elemF[i][j] -= pT[i*nBins+j].pr40;
//					pT[i*nBins+j].tarMI -= pT[i*nBins+j].pr40;
//			}
//		}
//	}
//
//	tB40.deleteTrees();	
//	tB1.deleteTrees();
//}


// need to write these out because we need to get the targets and the predictions
//void binTrdData::writeBinTrdVolume()
//{
//	// write to file 
//	string testFileDir = "e:\\hfs\\MI\\testFiles\\";
//	char fname[BUFFSIZE];
//	sprintf(fname,"%strdVol%d%s.txt",testFileDir.c_str(),trdDate, market.c_str());
//	fstream fsTrd(fname,ios::out);
//
//	fsTrd << "ticker" << "\t" << "bin" << "\t" << "sqrtVolume" << "\t" << "target" << endl;
//	for(int i=0;i<(int)tickers.size();i++)
//	{
//		for(int j=0;j<trdVolumBins.cols;j++)
//		{
////pT[i*nBins+j].trdMI	= trdVolumBins.elemF[i][j];
//			fsTrd << tickers[i] << "\t"		
//				<< j << "\t"
//				<< trdVolumBins.elemF[i][j] << "\t"
//				<< target.elemF[i][j] << endl;
//		}
//	}
//
//
//}
//
//void binTrdData::calcCovs()
//{
//	for(int i=0;i<trdVolumBins.rows;i++)
//		for(int j=0;j<nBins;j++)
//			for(int k=j; k>=0 && k > j-nLags; k--)
//			{
//				sigSigCov[j-k]+=trdVolumBins.elemF[i][k]*trdVolumBins.elemF[i][j];
//				sigTarCov[j-k]+=trdVolumBins.elemF[i][k]*target.elemF[i][j];
//			}
//}
//
//void binTrdData::writeCovs()
//{
//	fstream fs(fname,ios::out);
//	for(int i=0;i<nLags;i++)
//		fs<<sigSigCov[i]<<"\t";
//	fs<<endl;
//	for(int i=0;i<nLags;i++)
//		fs<<sigTarCov[i]<<"\t";
//	fs<<endl;
//}
//
//int binTrdData::covsExist()
//{
//	int ok=0; 
//	fstream fsRead(fname,ios::in);
//	if( fsRead.is_open() && fsRead.good() ) //check whether file was opened for reading
//		++ok;
//	fsRead.close();
//	return(ok); 
//}
//
//void binTrdData::doMICalcs(const SigC* const sig,const int nids)
//{
//	// get tickers that traded on udate
//	getTradedTickers();
//	if(tickers.size()==0)
//		return;
//
//	// alloc memory for 2 min volume bins 
//	alloctrdVolumBins();
//	
//	// get trades 
//	vector<vector<string> > trades;
//	getTradeData(trades);
//	if(trades.size()==0)
//		return;
//
//	// calc binned volume
//	binTrdVolume(trades);
//	
//	// get target
//	getTarget(sig,nids);
//
//	// write results to a file 
//	calcCovs();
//	writeCovs();
//}
//
//void binTrdData::calcFilter()
//{
//	filter.resize(MI_NLags);
//
//	vector<int> modelDts;
////	string allFiles = "cov*N";  // get NY cov dts; assume NASD also exists
//	string allFiles = "cov*U";  // get NY cov dts; assume NASD also exists
//	allFiles = allFiles + ".txt";
//	allFiles=covDir+allFiles;
//	vector<string> fileNames=GetFiles(allFiles);
//	for(unsigned u=0;u<fileNames.size();++u)
//	{
//		int mdt=atoi(fileNames[u].substr(3,8).c_str());	
//		if(mdt < trdDate)
//			modelDts.push_back(mdt);	
//	}	
//	
//	sort(modelDts.begin(),modelDts.end(), std::greater<int>() ); 
//	
//	if(modelDts.size() >= MI_FitDays)
//		modelDts.resize(MI_FitDays);
//	else   // don't calculate filter if we don't have 70 days
//		return;
//
//	vector<double> voluVoluCov(MI_NLags);
//
//	// read in covs for each of the days
//	for(int i=0;i<(int)modelDts.size();i++)
//	{
//		std::stringstream ss;
//		std::string strDate;
//		ss << modelDts[i];
//		ss >> strDate;
//			
////		for(int k=0;k<2;k++)
//		{
////			string mkt = "O";
////			if(k==1)
////				mkt="N";
//			string mkt = "U";  // new 
//			string fileName = "cov";
//			fileName = fileName + strDate + mkt + ".txt";
//			fileName = covDir + fileName;
//
//			vector<vector<string> > items;
//			ReadTable(fileName,&items);
//			int isize=(int)items.size();
//			if(isize!=2)
//				continue;
//
//			for(int j=0;j<MI_NLags;j++)
//			{
//				voluVoluCov[j]+=atof(items[0][j].c_str());
//				filter[j]+=atof(items[1][j].c_str());
//			}
//		}
//	}
//
//	// make a usual cov object and stick it into the 
//	double **scov = dmatcalloc(MI_NLags, MI_NLags);
//	for(int i=0;i<MI_NLags;i++)
//		for(int j=0;j<=i;j++)
//			scov[i][j]=scov[j][i]=voluVoluCov[i-j];
//
//	getWtsFromCov(scov,MI_NLags,&(filter[0]));
//	dmatfree(scov,MI_NLags);
//
//}
//
//void binTrdData::writeFilter()
//{
//	if(filter.size()==0)
//		return;
//	if(filter[0]==0)
//		return;
//
//	ODBCConnection odbcHFWrite;	
//	if(writeToDebug)
//		odbcHFWrite.Set("hfDebug","mercator1","DBacc101");
//	else
//		odbcHFWrite.Set("hfStock","mercator1","DBacc101");
//	odbcHFWrite.Open();
//	char sqlCmd[LARGEBUFFSIZE];
//
//	// delete table 
//	if(mIHedgepTB)
//		sprintf(sqlCmd,"delete from mIFilter40Hedged where idate=%d ", trdDate);
//	else
//		sprintf(sqlCmd,"delete from mIFilter40 where idate=%d ", trdDate);
//	odbcHFWrite.ExecDirect(sqlCmd);
//	
//	if(mIHedgepTB)
//		for(int n=0;n<MI_NLags;++n)
//		{	
//			sprintf(sqlCmd,"insert into mIFilter40Hedged (idate, idx, mIFilt)"
//				"VALUES (%d,%d,%f)",trdDate,n, filter[n]);
//			odbcHFWrite.ExecDirect(sqlCmd); 
//		}
//	else
//		for(int n=0;n<MI_NLags;++n)
//		{	
//			sprintf(sqlCmd,"insert into mIFilter40 (idate, idx, mIFilt)"
//				"VALUES (%d,%d,%f)",trdDate,n, filter[n]);
//			odbcHFWrite.ExecDirect(sqlCmd); 
//		}
//}
//
//void binTrdData::readFilter(int date)
//{
//	ODBCConnection odbcHFRead;	
//	odbcHFRead.Set("hfStock","mercator1","DBacc101");
//	odbcHFRead.Open();
//	char sqlCmd[LARGEBUFFSIZE];
//
//	vector<vector<string> > filt;
//	if(mIHedgepTB)
//		sprintf(sqlCmd, "SELECT	mIFilt "
//			"FROM  mIFilter40Hedged "
//			"WHERE idate = (select max(idate) from mIFilter40 where idate <= %d ) "
//			"order by idx ", date);
//	else
//		sprintf(sqlCmd, "SELECT	mIFilt "
//			"FROM  mIFilter40 "
//			"WHERE idate = (select max(idate) from mIFilter40 where idate <= %d ) "
//			"order by idx ", date);
//	odbcHFRead.ReadTable(sqlCmd,&filt);
//
//	if(filt.size()!=MI_NLags)
//		return;
//	if(filter.size()==0)
//		filter.resize(MI_NLags);	
//	
//	for(int i=0;i<(int)filt.size();i++)
//		filter[i]=atof(filt[i][0].c_str());
//	
//}
//
//// get preds on the trade data that we have already parsed: every 2 minutes 
//void binTrdData::getPreds()
//{
//	if(trdVolumBins.rows == 0 || trdVolumBins.cols == 0)
//		return;
//
//	pred.cols=trdVolumBins.cols;
//	pred.rows=trdVolumBins.rows;
//	pred.elemF = fmatcalloc(pred.rows,pred.cols);
//
//	for(int i=0;i<trdVolumBins.rows;i++)
//		for(int j=0;j<trdVolumBins.cols;j++)
//			for(int k=0;k<MI_NLags && k<=j;k++)
//				pred.elemF[i][j] += filter[k]*trdVolumBins.elemF[i][j-k];		
//}
//
//void binTrdData::writePreds()
//{
//	char fname[BUFFSIZE];
///*	sprintf(fname,"%sMIPred%d%s.txt",covDir.c_str(),trdDate, market.c_str());
//	fstream fsWrite(fname,ios::out);
//
//	for(int i=0;i<pred.rows;i++)
//	{	
//		for(int j=0;j<pred.cols;j++)
//		{
//			fsWrite << tickers[i] <<  "\t"
//			<< (j+1)*120 << "\t" 
//			<< pred.elemF[i][j] << endl;	
//		}
//	} */
//	if(pred.rows != trdVolumBins.rows || trdVolumBins.rows <= 0)
//		return; 
//	for(int i=0;i<(int)tickers.size();i++)
//		for(int j=0;j<trdVolumBins.cols;j++)
//		{
//			pT[i*nBins+j].trdMI	= trdVolumBins.elemF[i][j];
//			pT[i*nBins+j].prMI	= pred.elemF[i][j];
//		}
//
//	// the full suite of preds 
//	string testFileDir = "e:\\hfs\\MI\\testFiles\\";
//	sprintf(fname,"%spT%d%s.txt",testFileDir.c_str(),trdDate, market.c_str());
//	fstream fspT(fname,ios::out);
//
//	fspT << "uid" << "\t" << "time" << "\t" << "sqrtVolume" << "\t" << "mItar" << "\t" << "prMI" << "\t" 
//		<< "pr1" << "\t" << "pr1err" << "\t" << "pr1tree" << "\t" << "tar1" << "\t" 
//		<< "pr40" << "\t" << "tar40" << "\t" << "valid" << endl;
//	for(int i=0;i<(int)(int)pT.size();i++)
//	{
//		fspT << pT[i].uid << "\t" 
//			<< pT[i].time << "\t" 
//			<< pT[i].trdMI << "\t" 
//			<< pT[i].tarMI << "\t"
//			<< pT[i].prMI << "\t"
//			<< pT[i].pr1 << "\t" 
//			<< pT[i].pr1err << "\t" 
//			<< pT[i].pr1tree << "\t" 
//			<< pT[i].tar1 << "\t" 
//			<< pT[i].pr40 << "\t" 
//			<< pT[i].tar40 << "\t" 
//			<< pT[i].valid << endl;
//	}
//
//
//
//}


void CALL_CONVENTION Shftrades(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags)        
{                                     									 				   													 
	//Exchange ex("US"); 
	//int idate = *udate;
	//while(idate <= *lastTestDate)
	//{
	//binTrdData trds(idate,Sflags[0]);   // declaration
	//trds.calcFilter();
	//trds.writeFilter();
	//QuoteTime iDate(idate,120000,"ET");    // fit date; date of tick data, signals etc  
	//idate=(int)ex.NextOpen(iDate).Date();
	//}
	

/*
	// check if covs exist
	int ok = trds.covsExist();

	// test calc filter 
//	trds.calcFilter();

//	trds.writeFilter(); 

	// get tickers that traded on udate
	trds.getTradedTickers();
	if(trds.tickers.size()==0)
		return;

	// alloc memory for 2 min volume bins 
	trds.alloctrdVolumBins();
	
	// get trades 
	vector<vector<string> > trades;
	trds.getTradeData(trades);
	if(trades.size()==0)
		return;

	// calc binned volume
	trds.binTrdVolume(trades);
	
	// write results to a file 
	trds.calcCovs();
	trds.writeCovs();
*/
	return;
}

//#undef MITimeSteps   



///////////////////////////////////////////////////////


void calcMISigs::getDBTable()
{
	char sqlCmd[LARGEBUFFSIZE];
	if(model==101||model==115||model==116||model==120)
	{
		sprintf(sqlCmd, "SELECT	* from hfOrdersArchive order by switchDate asc ");

		vector<vector<string> > dbLoc;
		odbc.ReadTable(sqlCmd,&dbLoc);
		int ntDBLoc = (int)dbLoc.size();

		int dbidx = -1; 
		for(int i=0; i< ntDBLoc; i++)
		{
			if(iDate >= atof(dbLoc[i][0].c_str()))
				dbidx++;
		}
		if(dbidx == -1)
			return;

		dbTable = (string)"[" + dbLoc[dbidx][1] + (string)"]." + dbLoc[dbidx][2] +(string)".dbo.hfOrderEvents"; 
		dbTableO = (string)"[" + dbLoc[dbidx][1] + (string)"]." + dbLoc[dbidx][2] +(string)".dbo.hfOrders"; 
	}
	else
	{
		dbTable = "hfOrderEvents"; 
		dbTableO = "hfOrders"; 
	}


}

void calcMISigs::getTradedTickers()
{
	char sqlCmd[LARGEBUFFSIZE];

	if(model == 101 || model == 105 ||  model == 115 || model == 116|| model == 120) // canada and US
	{
		sprintf(sqlCmd, "SELECT	DISTINCT symbol "
			"FROM  %s  "
			"WHERE idate = %d AND eventType = 2  "
			"order by symbol",  dbTable.c_str() , iDate);
	}
	else if(model == 107 || model == 109 || model == 117 || model == 118 || model == 119)
	{
		sprintf(sqlCmd, "SELECT	DISTINCT exchange || ':' || symbol "
			"FROM  %s  "
			"WHERE idate = %d AND eventType = 2  "
			"and exchange IN  %s "
			, dbTable.c_str(),iDate,exList.c_str());
	}
	else
	{
		sprintf(sqlCmd, "SELECT	DISTINCT symbol "
			"FROM  %s  "
			"WHERE idate = %d AND eventType = 2  "
 			"and exchange IN  %s "
			,dbTable.c_str(), iDate,exList.c_str());
	}

	vector<vector<string> > trTickers;
	odbc.ReadTable(sqlCmd,&trTickers);
	if(trTickers.size()==0)
		return;

	tickers.resize(trTickers.size());
	for(int i=0;i<(int)tickers.size();i++)
	{
		tickers[i]=FirstWord(trTickers[i][0]);
		tickerIdxMap[tickers[i]]=i; 
	}

	// orders
	if(model == 101 || model == 105 || model == 115 || model == 116|| model == 120) // canada and US
	{
		sprintf(sqlCmd, "SELECT	DISTINCT symbol "
			"FROM  %s  "
			"WHERE idate = %d   "
			"order by symbol",  dbTableO.c_str() , iDate);
	}
	else if(model == 107 || model == 109 || model == 117 || model == 118 || model == 119)
	{
		sprintf(sqlCmd, "SELECT	DISTINCT exchange || ':' || symbol "
			"FROM  %s  "
			"WHERE idate = %d "
			"and exchange IN  %s "
			, dbTableO.c_str(),iDate,exList.c_str());
	}
	else
	{
		sprintf(sqlCmd, "SELECT	DISTINCT symbol "
			"FROM  %s  "
			"WHERE idate = %d  "
			"and exchange IN  %s "
			,  dbTableO.c_str(),iDate,exList.c_str());
	}

	vector<vector<string> > orTickers;
	odbc.ReadTable(sqlCmd,&orTickers);
	if(orTickers.size()==0)
		return;

	tickersO.resize(orTickers.size());
	for(int i=0;i<(int)tickersO.size();i++)
	{
		tickersO[i]=FirstWord(orTickers[i][0]);
		tickerIdxMapO[tickersO[i]]=i; 
	}
	return;
}

void calcMISigs::alloctrdVolumBins()
{
	trdVolumBins.cols=nBins;
	trdVolumBins.rows=(int)tickers.size();
	trdVolumBins.elemF = fmatcalloc((int)tickers.size(),nBins);

	ordVolumBins.cols=nBins;
	ordVolumBins.rows=(int)tickersO.size();
	ordVolumBins.elemF = fmatcalloc((int)tickersO.size(),nBins);
}

void calcMISigs::getTradeData(vector<vector<string> > &trades,vector<vector<string> > &orders)
{
	char sqlCmd[LARGEBUFFSIZE];

	if(model == 101 || model == 105 || model == 115 || model == 116 || model == 120) // canada and US
	{
		sprintf(sqlCmd, "SELECT	symbol, eventMsecs, side, qty "
			"FROM   %s " 
			"WHERE idate = %d AND eventType = 2 ",  dbTable.c_str(), iDate);
	}
	else if(model == 107 || model == 109 || model == 117 || model == 118 || model == 119)
	{
		sprintf(sqlCmd, "SELECT	exchange || ':' || symbol, eventMsecs, side, qty "
			"FROM   %s " 
			"WHERE idate = %d AND eventType = 2 "
			"and exchange IN %s "
			,dbTable.c_str(), iDate, exList.c_str());
	}
	else
	{
		sprintf(sqlCmd, "SELECT	symbol, eventMsecs, side, qty "
			"FROM   %s " 
			"WHERE idate = %d AND eventType = 2 "
			"and exchange in %s "
			, dbTable.c_str(), iDate, exList.c_str());
	}

	odbc.ReadTable(sqlCmd,&trades);

	if(model == 101 || model == 105 || model == 116) // canada and US
	{
		sprintf(sqlCmd, "SELECT	symbol, orderMsecs, side, qty "
			"FROM   %s " 
			"WHERE idate = %d  ",  dbTableO.c_str(), iDate);
	}
	else if(model == 107||model == 109||model == 117||model == 118|| model == 119)
	{
		sprintf(sqlCmd, "SELECT	exchange || ':' || symbol, orderMsecs, side, qty "
			"FROM   %s " 
			"WHERE idate = %d "
			"and exchange = %s "
			,dbTableO.c_str(),iDate, exList.c_str());
	}
	else
	{
		sprintf(sqlCmd, "SELECT	symbol, orderMsecs, side, qty "
			"FROM   %s " 
			"WHERE idate = %d "
			"and exchange = %s "
			, dbTableO.c_str(),iDate,exList.c_str());
	}
//	odbc.ReadTable(sqlCmd,&orders);
	return;
}

void calcMISigs::binTrdVolume(vector<vector<string> > &trades, vector<vector<string> > &orders)
{
	int msecsOpen=ROUND(ex.OpenTime().Days()*86400000.);
	if(model == 112 && iDate < 20110307)
		msecsOpen += 1800000; 

	int binInterval = GRID_INTERVAL/mIBinsPerSampleTime;

	for(int i=0;i<(int)trades.size();i++)
	{
		string tick=FirstWord(trades[i][0]);
		int idx=-1;		
		map<string,int>::iterator iter = tickerIdxMap.find(tick);
				if(iter != tickerIdxMap.end() )
					idx = iter->second;
		
		if(idx > -1)
		{
			// find the right bin 
			int msec = atoi(trades[i][1].c_str()) - msecsOpen;
			float sec = (float(msec)/1000);

		int vbin = sec/binInterval + 1;
			int vsign=1;
			if( FirstWord(trades[i][2]) != "B" )
				vsign=-1;

			if(vbin >= 0 && vbin < nBins)
				trdVolumBins.elemF[idx][vbin] += vsign * atoi(trades[i][3].c_str());
			
		}
	}

	for(int i=0;i<(int)orders.size();i++)
	{
		string tick=FirstWord(orders[i][0]);
		int idx=-1;		
		map<string,int>::iterator iter = tickerIdxMapO.find(tick);
				if(iter != tickerIdxMapO.end() )
					idx = iter->second;
		
		if(idx > -1)
		{
			// find the right bin 
			int msec = atoi(orders[i][1].c_str()) - msecsOpen;
			float sec = (float(msec)/1000);
//	int vbin = sec/GRID_INTERVAL + 1;
int vbin = sec/binInterval + 1;
			int vsign=1;
			if( FirstWord(orders[i][2]) != "B" )
				vsign=-1;

			if(vbin >= 0 && vbin < nBins)
				ordVolumBins.elemF[idx][vbin] += vsign * atoi(orders[i][3].c_str());
			
		}
	}

	return;
}


void calcMISigs::getMISigs(const SigC* const sig,const int nids)
{
	if(nids<1)
		return;
	int L10= 600/GRID_INTERVAL,L60=3600/GRID_INTERVAL;
	int L1 = 60/GRID_INTERVAL,L2 = 120/GRID_INTERVAL;

	int n1sec=sig[0].n1sec;
	float f600  = float(n1sec-1)/600;
	float f3600 = float(n1sec-1)/3600;

	int gpts = sig[0].gpts;
	if(gpts < 1)
		return;

	for(int i=0;i<nids;i++)
	{
		string tick = sig[i].ticker;
		if(model==107||model==108||model==117)
			tick = sig[i].primExTicker;

		//trades 
		int idx = 0;
		map<string,int>::iterator iter = tickerIdxMap.find(tick);
		vector<float> volumeLast30Sec;
		volumeLast30Sec.resize(gpts);

		if(iter != tickerIdxMap.end() )
		{
			idx = iter->second;
//			for(int j=1; j<nBins; j++)
			for(int j=1; j<gpts; j++)
			{
				int w=(j-1)*mIBinsPerSampleTime;
				for(int k=1;k<=mIBinsPerSampleTime;k++)
					volumeLast30Sec[j]+= trdVolumBins.elemF[idx][w+k];
	
				//sig[i].sI[j].mI600   = sig[i].sI[j-1].mI600   + trdVolumBins.elemF[idx][j];
				//sig[i].sI[j].mI3600  = sig[i].sI[j-1].mI3600  + trdVolumBins.elemF[idx][j];
				//sig[i].sI[j].mIIntra = sig[i].sI[j-1].mIIntra + trdVolumBins.elemF[idx][j];

				//if(j>L10)
				//	sig[i].sI[j].mI600 -= trdVolumBins.elemF[idx][j-L10];

				//if(j>L60)
				//	sig[i].sI[j].mI3600 -= trdVolumBins.elemF[idx][j-L60];

				sig[i].sI[j].mI5  = trdVolumBins.elemF[idx][w+6];
				sig[i].sI[j].mI15 = trdVolumBins.elemF[idx][w+4] + trdVolumBins.elemF[idx][w+5] + sig[i].sI[j].mI5;
				sig[i].sI[j].mI30 = volumeLast30Sec[j];
				sig[i].sI[j].mI60  = sig[i].sI[j-1].mI60  +  volumeLast30Sec[j];
				sig[i].sI[j].mI120 = sig[i].sI[j-1].mI120 +  volumeLast30Sec[j];

				sig[i].sI[j].mI600   = sig[i].sI[j-1].mI600   + volumeLast30Sec[j];
				sig[i].sI[j].mI3600  = sig[i].sI[j-1].mI3600  + volumeLast30Sec[j];
				sig[i].sI[j].mIIntra = sig[i].sI[j-1].mIIntra + volumeLast30Sec[j];

				if(j>L1)
					sig[i].sI[j].mI60 -= volumeLast30Sec[j-L1];

				if(j>L2)
					sig[i].sI[j].mI120 -= volumeLast30Sec[j-L2];

				if(j>L10)
					sig[i].sI[j].mI600 -= volumeLast30Sec[j-L10];

				if(j>L60)
					sig[i].sI[j].mI3600 -= volumeLast30Sec[j-L60];
			}
		}

		// orders
//		map<string,int>::iterator iterO = tickerIdxMapO.find(tick);
//		if(iterO != tickerIdxMapO.end() )
//		{
//			idx = iterO->second;
//			for(int j=1; j<nBins; j++)
//			{
//				
//				sig[i].sI[j].mI600S   = sig[i].sI[j-1].mI600S   + ordVolumBins.elemF[idx][j];
//				sig[i].sI[j].mI3600S  = sig[i].sI[j-1].mI3600S  + ordVolumBins.elemF[idx][j];
//				sig[i].sI[j].mIIntraS = sig[i].sI[j-1].mIIntraS + ordVolumBins.elemF[idx][j];

//				if(j>L10)
//					sig[i].sI[j].mI600S -= ordVolumBins.elemF[idx][j-L10];

//				if(j>L60)
//					sig[i].sI[j].mI3600S -= ordVolumBins.elemF[idx][j-L60];
//			}
//		}

		// set mI = 0 for t < T

		for(int j=1;j<=L1;j++)
		{
			sig[i].sI[j].mI60 = 0;
		}
		for(int j=1;j<=L2;j++)
		{
			sig[i].sI[j].mI120 = 0;
		}
		for(int j=1;j<=L10;j++)
		{
			sig[i].sI[j].mI600 = 0;
		}
		for(int j=1;j<=L60;j++)
		{
			sig[i].sI[j].mI3600 = 0;
		}

		// normalize
		if(sig[i].avgdlyvolume>0)
		{
//			for(int j=1; j<nBins; j++)
			for(int j=1; j<gpts; j++)
			{
				float scaleFact = float((n1sec-1))/(j*GRID_INTERVAL);

				sig[i].sI[j].mI5  = sig[i].sI[j].mI5/sig[i].avgdlyvolume;
				sig[i].sI[j].mI15  = sig[i].sI[j].mI15/sig[i].avgdlyvolume;
				sig[i].sI[j].mI30  = sig[i].sI[j].mI30/sig[i].avgdlyvolume;
				sig[i].sI[j].mI60  = sig[i].sI[j].mI60/sig[i].avgdlyvolume;
				sig[i].sI[j].mI120  = sig[i].sI[j].mI120/sig[i].avgdlyvolume;

				sig[i].sI[j].mI600  = f600*sig[i].sI[j].mI600/sig[i].avgdlyvolume;
				sig[i].sI[j].mI3600 = f3600*sig[i].sI[j].mI3600/sig[i].avgdlyvolume;
				sig[i].sI[j].mIIntra= scaleFact*sig[i].sI[j].mIIntra/sig[i].avgdlyvolume;
			}
		}
		
	}
	return;
}

void calcMISigs::doMICalcs(const SigC* const sig,const int nids)
{
	getDBTable();

	// get tickers that traded on udate
	getTradedTickers();
	if(tickers.size()==0)
		return;

	// alloc memory for volume bins 
	alloctrdVolumBins();
	
	// get trades 
	vector<vector<string> > trades;
	vector<vector<string> > orders;
	getTradeData(trades,orders);
	if(trades.size()==0)
		return;

	// calc binned volume
	binTrdVolume(trades,orders);
	
	// get calc mI sigs 
	getMISigs(sig,nids);
}