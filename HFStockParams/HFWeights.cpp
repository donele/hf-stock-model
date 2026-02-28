#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;

void CALL_CONVENTION initWeights(weights* wts, long* useOm, long* useTm, long* useSm)
{
	for(int i=0;i<NUM_TIME_SLICES;i++) 
	{
		for(int j=0;j<OM_NUM_SIG;j++) 
			wts[0].weight1[i][j]=0;		
	}

	for(int i=0;i<wts[0].nsyms;i++)
	{
		wts[0].stweight[i].inUniverse = 0;
		wts[0].stweight[i].close = wts[0].stweight[i].volume =wts[0].stweight[i].volatility = 
			wts[0].stweight[i].medSprd = 0;
		wts[0].stweight[i].adj = 1.;

		wts[0].stweight[i].exchange=wts[0].stweight[i].nFFundRST=wts[0].stweight[i].nFFundTRD=
			wts[0].stweight[i].nFFundBP=0;

		for(int j=0;j<OM_NUM_ERR_SIG;j++)
			wts[0].stweight[i].omweight[j]=0;
	} 

	if(DOPSS)
		for(int i=0;i<wts[0].nsyms;i++)
		{
			wts[0].stweight2[i].inUniverse = 0;
			wts[0].stweight2[i].close = wts[0].stweight2[i].volume =wts[0].stweight2[i].volatility = 
				wts[0].stweight2[i].medSprd = 0;
			wts[0].stweight2[i].adj = 1.;

			wts[0].stweight2[i].exchange=wts[0].stweight2[i].nFFundRST=wts[0].stweight2[i].nFFundTRD=
				wts[0].stweight2[i].nFFundBP=0;

			for(int j=0;j<OM_NUM_ERR_SIG;j++)
				wts[0].stweight2[i].omweight[j]=0;
		} 

	for(int i=0;i<OM_NUM_SIG;i++)
		wts[0].useSig1[i]=useOm[i];
	
	for(int i=0;i<OM_NUM_ERR_SIG;i++)   // 9/20/05
		wts[0].useSig1Err[i]=useOm[i+OM_NUM_SIG];
	
	wts[0].valid1Err =0;      
	wts[0].valid1 =0;  
	wts[0].validF =0; 
	wts[0].valid10=0; 
	wts[0].valid10Err=0; 
	wts[0].valid60=0;
	wts[0].valid60Err=0;

	wts[0].valid1PSS=0;
	
	return;
}

void CALL_CONVENTION reinitWeights(weights* wts)
{
	for(int i=0; i<NUM_TIME_SLICES; i++) 
	{
		for(int j=0; j<OM_NUM_SIG; j++) 
			wts[0].weight1[i][j]=0;
	}

	for(int i=0;i<wts[0].nsyms;i++)
	{
		wts[0].stweight[i].inUniverse = 0;
		for(int j=0;j<OM_NUM_ERR_SIG;j++)
			wts[0].stweight[i].omweight[j]=0;
	} 

	if(DOPSS)
		for(int i=0;i<wts[0].nsyms;i++)
		{
			wts[0].stweight2[i].inUniverse = 0;
			for(int j=0;j<OM_NUM_ERR_SIG;j++)
				wts[0].stweight2[i].omweight[j]=0;
		} 

	wts[0].valid1=0; 
	wts[0].valid1Err=0;  	
	wts[0].validF=0; 
	wts[0].valid10=0;
	wts[0].valid10Err=0; 
	wts[0].valid60=0;
	wts[0].valid60Err=0;

	wts[0].valid1PSS=0;
	return;
}

void getWts(dynCoVar* cov, int nsigs, int *useSig, int *valid, int whichRhs, double *rhs, double *avgSigs, int subtractAvg)  
{	 
	// add up all the interday covs 
	int i, j, k;
	if(cov[0].npts < 1)
		return;

	double **scov;
	scov  = dmatcalloc(nsigs, nsigs);

	int ic=0;
/*	if(subtractAvg)
	{
		for(j=0;j<nsigs;j++)   // cov.cov = sum(s[i]*s[j]). We therefore need to subtract sum(s[i])*sum(s[j])/N rather than sum(s[i])*sum(s[j])/N^2
		{	
			avgSigs[j] = cov[0].meanSig[j]/cov[0].npts;
			if(whichRhs==1)
				rhs[j]  = cov[0].rhs[j] - cov[0].meanTar[0]*avgSigs[j];
			else
				rhs[j]  = cov[0].rhs2[j]- cov[0].meanTar[1]*avgSigs[j];
			for(k =0;k<=j;k++) 
			{
				scov[j][k]  = scov[k][j]  = cov[0].cov[ic] - avgSigs[j]*cov[0].meanSig[k];
				++ic;
			}
		}
	}
	else 
	{
*/		for(j=0;j<nsigs;j++)
		{	
			if(whichRhs==1)
				rhs[j]  = cov[0].rhs[j];
			else
				rhs[j]  = cov[0].rhs2[j];
			for(k =0;k<=j;k++) 
			{
				scov[j][k]  = scov[k][j]  = cov[0].cov[ic];
				++ic;
			}
		}
//	}
	
	// add something to the diagonal to reduce overfitting
	double ridgeReg=ADD_TO_DIAG;
	ridgeReg *= 20./GRID_INTERVAL;
//	if(nsigs==RBF_N_CENTERS)
//		ridgeReg = ADD_TO_DIAG;
	for(i=0;i<nsigs;i++)
	{
		scov[i][i]+=ridgeReg;
	}
	// just select the signals that we care about
	for(i=0;i<nsigs;i++)
	{
		if(useSig[i]==0)
		{
			rhs[i]=0.;
			for(j=0;j<nsigs;j++)
				scov[i][j] = scov[j][i] = 0.;
			scov[i][i]=1.;
		}
	}
	
	// check that no diagonal term is zero; if it is, set it to 1
	// the only way this happens is if sig[i] is identically zero
	for(i=0;i<nsigs;i++)
	{
		if(scov[i][i]==0)
			scov[i][i]=1;
	}

	// calc weights 
	double det;
		int* idx;
		idx = (int *)calloc(nsigs,sizeof(int));
		ludcmp(scov,nsigs,idx,&det);
		if(det==0.)
		{
			ERROR_HANDLER("Coefficient Matrix is Singular",EL_WARNING);
			for(i=0;i<nsigs;i++)
				rhs[i]=-100;
		}
		if(det!=0.)
		{
			lubksb(scov,nsigs,idx,rhs);
			*valid = 1;
		}	
		free(idx); 	

	dmatfree(scov,nsigs); 
	return;
}


void CALL_CONVENTION getWtsFromCov(double** scov, int nrows, double *rhs)  
{	 
	double det;
	vector<int> idx(nrows);
	ludcmp(scov,nrows,&(idx[0]),&det);
	if(det==0.)
	{
		ERROR_HANDLER("Coefficient Matrix is Singular",EL_WARNING);
		for(int i=0;i<nrows;i++)
			rhs[i]=0;
	}
	else
		lubksb(scov,nrows,&(idx[0]),rhs);

	return;
}


void CALL_CONVENTION calcWeights(weights *wts, int dtIdx, dynCoVar *omCov, dynCoVar *omUnivCov, int model,dynCoVar *omCovPSS)
{
	// reset wts to zero but do not change the nids or the useSig flags 
	reinitWeights(wts);

	double dummyAvg;
	// calc 1 min wts 
	if( dtIdx >= OM_FIT_DAYS-1 )
		for(int i=0;i<NUM_TIME_SLICES;i++)
		{
			getWts(&omUnivCov[i], OM_NUM_SIG, wts[0].useSig1, &wts[0].valid1, 1, wts[0].weight1[i], &dummyAvg, 0);
		}
	
	// calc 1 min error wts
	double totsecs = OM_FIT_DAYS * 60 * 60 * 6.5;
	if(model==110)
		totsecs = OM_FIT_DAYS * 60 * 60 * 4.5;
	if(model==112 || model == 130)
		totsecs = OM_FIT_DAYS * 60 * 60 * 4.0;
	if(model==118)
		totsecs = OM_FIT_DAYS * 60 * 60 * 6.5;

	double oklim =  MIN_PER_CALC_WTS * (totsecs) / GRID_INTERVAL;
// new on 20080825 
	if(model==110 || model==112|| model==118 || model==130)
		oklim=.5*oklim;
	int enofpts  = floor(oklim);
	if( dtIdx >= 2*OM_FIT_DAYS-1 )
		for(int i=0;i<wts[0].nsyms;i++)
		{
			if(omCov[i].npts >= enofpts)    // ensure that we have enough data points to fit properly 
				getWts(&omCov[i], OM_NUM_ERR_SIG, wts[0].useSig1Err, &wts[0].valid1Err, 1, wts[0].stweight[i].omweight, &dummyAvg, 0);
		}

	if( dtIdx >= 2*OM_FIT_DAYS-1 && DOPSS )
		for(int i=0;i<wts[0].nsyms;i++)
		{
			if(omCovPSS[i].npts >= enofpts)    // ensure that we have enough data points to fit properly 
				getWts(&omCovPSS[i], OM_NUM_ERR_SIG, wts[0].useSig1Err, &wts[0].valid1PSS, 1, wts[0].stweight2[i].omweight, &dummyAvg, 0);
		}
	return; 
}


void CALL_CONVENTION readWeights(weights *wts)
{
	// reset wts to zero but do not change the nids or the useSig flags 
	reinitWeights(wts);
	// get 1 min wts 
	
		map<int,int> tobOKmap;
		vector<vector<string> > tobOK;

	return; 
}




//int Preds::getParamsOKDate(int date, string market)
//{
//	ODBCConnection hfstock;
//	char sqlCmd[LARGEBUFFSIZE]; 
//
//	if(market=="U" || market == "F")
//		hfstock.Set("hfstock","mercator1","DBacc101");
//	else if(market=="J")
//		hfstock.Set("hfstockTsx","mercator1","DBacc101");
//	else if(market=="L"||market=="P"||market=="A"||market=="F")
//		hfstock.Set("hfStockEU","mercator1","DBacc101");
//	else if(market=="E") // euronext ---> take to be same as "P"
//		hfstock.Set("hfStockEU","mercator1","DBacc101");
//	hfstock.Open();
//
//	sprintf(sqlCmd,"SELECT max(idate) from stockparamsOK where idate <= %d AND paramsgoodtogo = 1 ",
//			   date);
//
//	vector<vector<string> >   okDts;
//	hfstock.ReadTable(sqlCmd,&okDts);
//	int nOkDts = (int)okDts.size();	
//
//	int tdate=0;
//	if(nOkDts==1)
//		tdate=atoi(okDts[0][0].c_str());
//
//	return tdate;
//}
//
//void Preds::getPreds(SigC *sigc, int nids, string market)
//{
//	// get date
//	int idate = getParamsOKDate(sigc[0].date,"U"); 
//	// read params table 
//	ODBCConnection hfstock;
//	char sqlCmd[LARGEBUFFSIZE]; 
//
//	if(market=="U")
//		hfstock.Set("hfstock","mercator1","DBacc101");
//	else if(market=="J")
//		hfstock.Set("hfstockTsx","mercator1","DBacc101");
//	else if(market=="L"||market=="P"||market=="A"||market=="F")
//		hfstock.Set("hfStockEU","mercator1","DBacc101");
//	else if(market=="E") // euronext ---> take to be same as "P"
//		hfstock.Set("hfStockEU","mercator1","DBacc101");
//	hfstock.Open();
//
//	// loop through grid points
//	int timeFac =  ceil( float(sigc[0].gpts-1)/NUM_TIME_SLICES ); 
//	int prevTimeIdx=-1;
//	map<string,int> tickerMap;
//	for(int k=0;k<sigc[0].gpts;k++)
//	{
//		// check if first k in time period and then get params at relevant time 	
//		int timeIdx =  k/timeFac;	
//		if(timeIdx>prevTimeIdx)
//		{
//			int itime = timeIdx*60*30;		
//			sprintf(sqlCmd,"SELECT * from stockparams1bysymbol where idate = %d AND  itime = %d order by symbol asc", idate, itime);
//			sprintf(sqlCmd,"SELECT symbol,qutImb,fillImb,ret,hilo,retMkt,retFut,lowcapIdx,lowcapFut,qutImb1,qutImb2,midOff1,midOff2,russIdx,russLowcap,mret300,mret300lag from stockparams1bysymbol where idate = %d AND  itime = %d order by symbol asc", idate, itime);
//			
//			
//			hfstock.ReadTable(sqlCmd,&wts);
//			sprintf(sqlCmd,"SELECT symbol,qutImb,fillImb,ret,hilo,retMkt,retFut,lowcapIdx,lowcapFut,qutImb1,qutImb2,midOff1,midOff2,russIdx,russLowcap,mret300,mret300lag from stockparams1bysymbolsprd where idate = %d AND  itime = %d order by symbol asc", idate, itime);
//			hfstock.ReadTable(sqlCmd,&sprdwts);	
//
//			int nsyms = (int) wts.size();
//			if(nsyms != sprdwts.size())
//				cout << "Problem in Weights::getWts" << endl;
//			tickerMap.clear();
//			for(int u=0;u<nsyms;u++)
//			{
//				string ticker = FirstWord(wts[u][0].c_str());
//				tickerMap[ticker]=u; 
//			}
//
//		}
//		prevTimeIdx=timeIdx;
//		
//		// loop through nids
//		for(int i=0;i<nids;i++)
//		{
//			if(sigc[i].sI[k].valid==0)
//				continue;
//			int idx; 
//			map<string,int>::const_iterator iteru = tickerMap.find( sigc[i].ticker );
//			if(iteru != tickerMap.end() )
//				idx = iteru->second;
//			else
//				continue;
//
//			float pred=0;
//			for(int j=0;j<OM_NUM_BASIC_SIG;j++)
//			{
//				float wt=0,swt=0;
//				wt=atof(wts[idx][j+1].c_str());
//				swt=atof(sprdwts[idx][j+1].c_str());
//				pred+=sigc[i].sI[k].sig1[j]*(wt+sigc[i].sI[k].absSprd*swt);
//			}
//			sigc[i].sI[k].pr1=pred;
//			sigc[i].sI[k].pr1err=0;
//		}
//	}
//}
//
