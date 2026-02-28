#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;

void getGlobalSigs(int* dts, gSig* gsig, tsmodel* tso)
{
	hfData*** idxdat;
	int numTS=0; 
	if(tso[0].market == "U" || tso[0].market == "F" || tso[0].market == "P" || tso[0].market == "X")
		numTS=4;
	else if(tso[0].market == "J")
	{
		if(useCommodJ==0)	
			numTS=2; 
		else
			numTS=5;
	}
	else if(tso[0].market == "K" &&  useKFUTS)
		numTS = 2; 
	else
		numTS=1; 

	int ndts=1;
	idxdat = callochfDataTensor(numTS,ndts,tso[0].n1sec);
	int gPts = gsig[0].gPts;
	if(tso[0].market == "U" || tso[0].market == "F" || tso[0].market == "P" || tso[0].market == "X")
	{
		getIdxReturns(dts,ndts,idxdat[0],"SPX_RET",tso[0].n1sec); 
		getIdxReturns(dts,ndts,idxdat[1],"ES_RET",tso[0].n1sec); 	
		getIdxReturns(dts,ndts,idxdat[2],"LCX_RET",tso[0].n1sec); 	
		getIdxReturns(dts,ndts,idxdat[3],"ER2_RET",tso[0].n1sec);
	
		// check for a minimum number of trades???
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].spxPspx[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
					gsig[0].spfPspx[i] +=idxdat[1][0][GRID_INTERVAL*i-j].x*tso[1].filt0[j];
					gsig[0].lcPlc[i]   +=idxdat[2][0][GRID_INTERVAL*i-j].x*tso[2].filt0[j];
					gsig[0].rusfPspx[i]+=idxdat[3][0][GRID_INTERVAL*i-j].x*tso[4].filt0[j];
					gsig[0].lcPlc5[i]  +=idxdat[2][0][GRID_INTERVAL*i-j].x*tso[6].filt0[j];
				}
			for(int j=0;j<tso[3].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].spfPlc[i] +=idxdat[1][0][GRID_INTERVAL*i-j].x*tso[3].filt0[j];
					gsig[0].rusfPlc[i]+=idxdat[3][0][GRID_INTERVAL*i-j].x*tso[5].filt0[j];
				}
		}
	}
	else if(tso[0].market == "J")
	{
		getIdxReturns(dts,ndts,idxdat[0],"TSX_RET",tso[0].n1sec); 
		getIdxReturns(dts,ndts,idxdat[1],"SXF_RET",tso[0].n1sec); 
		if(useCommodJ)
		{
			getIdxReturns(dts,ndts,idxdat[2],"USO_RET",tso[0].n1sec); 
			getIdxReturns(dts,ndts,idxdat[3],"GLD_RET",tso[0].n1sec); 
			getIdxReturns(dts,ndts,idxdat[4],"TLT_RET",tso[0].n1sec); 
		}

		// check for a minimum number of trades???
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].tsxPtsx[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
					gsig[0].sxfPtsx[i] +=idxdat[1][0][GRID_INTERVAL*i-j].x*tso[1].filt0[j];
					if(useCommodJ)
					{
						float filt=exp(-j/87.);
						gsig[0].oil[i]	   +=idxdat[2][0][GRID_INTERVAL*i-j].x*filt;
						gsig[0].gold[i]    +=idxdat[3][0][GRID_INTERVAL*i-j].x*filt;
						gsig[0].longrate[i]+=idxdat[4][0][GRID_INTERVAL*i-j].x*filt;
					}
				}
		}
	}
	else if( (tso[0].market=="E" || (tso[0].market.length()==2 && tso[0].market.substr(0,1)=="E")) ) // && !useEUFUTURES 
	{
		getIdxReturns(dts,ndts,idxdat[0],"PANEU_RET",tso[0].n1sec); 
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].euxPeux[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
	}
	//else if( useEUFUTURES && (tso[0].market=="E" || (tso[0].market.length()==2 && tso[0].market.substr(0,1)=="E")))
	//{
	//	getIdxReturns(dts,ndts,idxdat[0],"PANEU_RET",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[1],"E5_FUT",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[2],"EA_FUT",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[3],"EB_FUT",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[4],"EP_FUT",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[5],"EF_FUT",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[6],"EL_FUT",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[7],"ED_FUT",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[8],"EM_FUT",tso[0].n1sec); 
	//	getIdxReturns(dts,ndts,idxdat[9],"EZ_FUT",tso[0].n1sec); 
	//
	//	for(int i=1;i<gPts;i++)
	//	{
	//		for(int j=0;j<tso[0].filtlen;j++)
	//			if(GRID_INTERVAL*i >= j)
	//			{
	//				gsig[0].euxPeux[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
	//		/*		gsig[0].e5fPeux[i] +=idxdat[1][0][GRID_INTERVAL*i-j].x*tso[1].filt0[j];
	//				gsig[0].eafPeax[i] +=idxdat[2][0][GRID_INTERVAL*i-j].x*tso[2].filt0[j];
	//				gsig[0].ebfPebx[i] +=idxdat[3][0][GRID_INTERVAL*i-j].x*tso[3].filt0[j];
	//				gsig[0].epfPepx[i] +=idxdat[4][0][GRID_INTERVAL*i-j].x*tso[4].filt0[j];
	//				gsig[0].effPefx[i] +=idxdat[5][0][GRID_INTERVAL*i-j].x*tso[5].filt0[j];
	//				gsig[0].elfPelx[i] +=idxdat[6][0][GRID_INTERVAL*i-j].x*tso[6].filt0[j];
	//				gsig[0].edfPedx[i] +=idxdat[7][0][GRID_INTERVAL*i-j].x*tso[7].filt0[j];
	//				gsig[0].emfPemx[i] +=idxdat[8][0][GRID_INTERVAL*i-j].x*tso[8].filt0[j];
	//				gsig[0].ezfPezx[i] +=idxdat[9][0][GRID_INTERVAL*i-j].x*tso[9].filt0[j];*/
	//			}
	//	}
	//}
	else if(tso[0].market=="T")
	{
		getIdxReturns(dts,ndts,idxdat[0],"T_RET",tso[0].n1sec); 
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].tsexPtsex[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
	}
	else if(tso[0].market=="H")
	{
		getIdxReturns(dts,ndts,idxdat[0],"H_RET",tso[0].n1sec); 
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].hkxPhkx[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
	}
	else if(tso[0].market=="S")
	{
		getIdxReturns(dts,ndts,idxdat[0],"S_RET",tso[0].n1sec); 
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].auxPaux[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
	}
	else if(tso[0].market == "K")
	{
//		getIdxReturns(dts,ndts,idxdat[0],"K_RET",tso[0].n1sec); 
//		getIdxReturns(dts,ndts,idxdat[1],"Q_RET",tso[0].n1sec); 
//		getIdxReturns(dts,ndts,idxdat[2],"KR_RET",tso[0].n1sec); 
		getIdxReturns(dts,ndts,idxdat[0],"KR_RET",tso[0].n1sec); 
		if(useKFUTS)
			getIdxReturns(dts,ndts,idxdat[1],"AK_FUT",tso[0].n1sec); 

		// check for a minimum number of trades???
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
//					gsig[0].ksxPksx[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
//					gsig[0].qsxPqsx[i] +=idxdat[1][0][GRID_INTERVAL*i-j].x*tso[1].filt0[j];
//					gsig[0].kqsxPkqsx[i] +=idxdat[2][0][GRID_INTERVAL*i-j].x*tso[2].filt0[j];
					gsig[0].kqsxPkqsx[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
		if(useKFUTS)
		{
			for(int i=1;i<gPts;i++)
			{
				for(int j=0;j<tso[0].filtlen;j++)
					if(GRID_INTERVAL*i >= j)
					{
						gsig[0].kqsfPkqsx[i] +=idxdat[1][0][GRID_INTERVAL*i-j].x*tso[1].filt0[j];
					}
			}
		}

	}
	else if(tso[0].market=="MJ")
	{
		getIdxReturns(dts,ndts,idxdat[0],"J_RET",tso[0].n1sec); 
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].jnbPjnb[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
	}
	else if(tso[0].market=="G")
	{
		getIdxReturns(dts,ndts,idxdat[0],"G_RET",tso[0].n1sec); 
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].sgxPsgx[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
	}
	else if(tso[0].market=="W")
	{
		getIdxReturns(dts,ndts,idxdat[0],"W_RET",tso[0].n1sec); 
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].twxPtwx[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
	}
	else if(tso[0].market=="SS")
	{
		getIdxReturns(dts,ndts,idxdat[0],"SS_RET",tso[0].n1sec); 
		for(int i=1;i<gPts;i++)
		{
			for(int j=0;j<tso[0].filtlen;j++)
				if(GRID_INTERVAL*i >= j)
				{
					gsig[0].brxPbrx[i] +=idxdat[0][0][GRID_INTERVAL*i-j].x*tso[0].filt0[j];
				}
		}
	}
	freehfDataTensor(idxdat, numTS, ndts, tso[0].n1sec);
	return;
}

void  SigC::getSignals(gSig* gsig,int model)
{
	int ON = 900/GRID_INTERVAL;
	int L1=60/GRID_INTERVAL,L5 = 300/GRID_INTERVAL,L10= 600/GRID_INTERVAL,L20= 1200/GRID_INTERVAL;
	int L40=2400/GRID_INTERVAL,L60=3600/GRID_INTERVAL,L80=4800/GRID_INTERVAL,L160=9600/GRID_INTERVAL;
	int L120=7200/GRID_INTERVAL;

	float fVolM600  = float(n1sec-1)/TM_VOLU_MOM_LB_1;
	float fVolM3600 = float(n1sec-1)/TM_VOLU_MOM_LB_2;

	double qutSizeAdj=.01; // using the new TSX nbbo, starting 10/7/09 

	double onret3 = 0;
	if(sI[ON].validq && adjprevclose > 0)
		onret3 = BASIS_PTS * (sI[ON].mqut/adjprevclose - 1);

	double effOpen = 0;
	if(sI[ON].validq)
		effOpen = sI[ON].mqut;

	if(dayok)
	{
		logVolu  = log10(avgdlyvolume);	
		logPrice = log10(adjprevclose);
		logMedSprd = log10(medSprd);

		if(model == 107 || model == 109)
		{
			// testing for EU
			logDolVolu = log10(avgdlyvolume*fxRate*adjprevclose);
			logDolPrice = log10(fxRate*adjprevclose);
		}

		if(avgdlyvolume > 0)
			prevDayVolume  = prevDayVolume/avgdlyvolume;
	}

	int startLunch=0;
	int endLunch=0;
	if( model==110)
	{
		startLunch = 7200; 
		if(date >= 20111121)
			startLunch = 9000;
		endLunch = 12600;
	}
	if( model==112)
	{
		startLunch = 9000; 
		endLunch = 12600;
		if(date < 20110307)
			endLunch = 16200;
		else if( date >= 20110307 && date < 20120305)
			endLunch = 14400;		
	}

	for(int k=0;k<gpts;k++)
	{
		if(avgdlyvolume <= 0 || avdlyvolat <= 0 )
		{
			sI[k].validq = 0;  
			sI[k].validt = 0;
		}
		// changed this on 20100908 from > 105 to 
		if( (smodel > 109 && (smodel != 115 &&  smodel != 116 &&  smodel != 120)) && (sI[k].bid >= sI[k].ask))
			sI[k].validq = 0;  // don't allow crossed sprds outside of NA and Europe  

		// data after 4PM is not valid for HK 
		if(smodel == 112 && date < 20110307 && k >= 720)
			sI[k].validq = 0;   

		sI[k].bsize *= qutSizeAdj;
		sI[k].asize *= qutSizeAdj;

		if(sI[k].validq && sI[k].validt && dayok && inUniv)
			sI[k].valid = 1;


		//EXPER changed on 10/4/12
		if( model==110 && (k*GRID_INTERVAL >= startLunch)  &&  (k*GRID_INTERVAL <= endLunch) )
			sI[k].valid = sI[k].validq = sI[k].validt = 0;
		else if( (model==112 || model == 130) && (k*GRID_INTERVAL >= startLunch)  &&  (k*GRID_INTERVAL <= endLunch) )
			sI[k].valid = sI[k].validq = sI[k].validt = 0;
		else if( model==118 && (k*GRID_INTERVAL >= 12600)  &&  (k*GRID_INTERVAL <= 18000) )
			sI[k].valid = sI[k].validq = sI[k].validt = 0;

// EXPER new 20121113 ; deal with different end times for europe stock markets 
		if( model==107 && k*GRID_INTERVAL >= 28500)
		{
			if( exchangeChar == "C" && k*GRID_INTERVAL >= 28500) // Copenhagen closes at 15:55
				sI[k].valid = sI[k].validq = sI[k].validt = 0; 
			else if( (exchangeChar == "O" ||  exchangeChar == "X"  ||  exchangeChar == "Z" ) && k*GRID_INTERVAL >= 30000) // Oslo, Zurich, and Virtx close at 16:20
				sI[k].valid = sI[k].validq = sI[k].validt = 0;
			else if( (exchangeChar == "M" ||  exchangeChar == "W"  ||  exchangeChar == "Y" ) && k*GRID_INTERVAL >= 30300) 
				sI[k].valid = sI[k].validq = sI[k].validt = 0;
		}

		// mret300 clip
		sI[k].sig10[2] = sI[k].mret300;
		if( fabs(sI[k].sig10[2]) > TM_RET300_SIG_CLIP )
			sI[k].sig10[2] = TM_RET300_SIG_CLIP * sI[k].sig10[2]/fabs(sI[k].sig10[2]);
			
		sI[k].sig1[14] = sI[k].sig10[2];

	// mret300L 
		if(k>L5)
			sI[k].sig10[3] = sI[k-L5].mret300;
		if( fabs(sI[k].sig10[3]) > TM_RET300_SIG_CLIP )
			sI[k].sig10[3] = TM_RET300_SIG_CLIP * sI[k].sig10[3]/fabs(sI[k].sig10[3]);

		sI[k].sig1[15] = sI[k].sig10[3];			

		// mret 600 lagged 600 
		if(k>L10)
			sI[k].sig10[5] = sI[k-L10].mret600; // ok since, unlike, sig[2], no nonlinear transform
		if(fabs(sI[k].sig10[5]) > maxRet)
			sI[k].sig10[5] = maxRet*sI[k].sig10[5]/fabs(sI[k].sig10[5]); 						

		// mret 1200 lagged 1200
		if(k>L20)
			sI[k].sig10[6] = sI[k-L20].mret1200; 
 		if(fabs(sI[k].sig10[6]) > maxRet)
			sI[k].sig10[6] = maxRet*sI[k].sig10[6]/fabs(sI[k].sig10[6]); 

		// mret 2400 lagged 2400
		if(k>L40)
			sI[k].mret2400L = sI[k-L40].mret2400;
		if(fabs(sI[k].mret2400L) > maxRet)
			sI[k].mret2400L = maxRet*sI[k].mret2400L/fabs(sI[k].mret2400L); 
	
		// mret 4800 lagged 4800
		if(k>L80)
			sI[k].mret4800L = sI[k-L80].mret4800;
 		if(fabs(sI[k].mret4800L) > maxRet)
			sI[k].mret4800L = maxRet*sI[k].mret4800L/fabs(sI[k].mret4800L); 

		if(k > 0 && firstMidQt > 0)
			sI[k].mretOpen = BASIS_PTS*(sI[k].mqut/firstMidQt-1);
		if(fabs(sI[k].mretOpen) > maxRet)
			sI[k].mretOpen = maxRet*sI[k].mretOpen/fabs(sI[k].mretOpen); 
		
		// qutImbWt
		if(sI[k].validq && sI[k].tsinceq  < 1000 * MAX_QTWT_LAG)
		{
			sI[k].sig10[0] = ((double)(sI[k].bsize - sI[k].asize))/(sI[k].bsize + sI[k].asize);
			sI[k].sig10[0] *= sqrt(max(sI[k].bsize, sI[k].asize)/avgdlyvolume);
		}

		// qutImbMax
		if(sI[k].validq && sI[k].tsinceq  < 1000 * MAX_QTMAX_LAG )
		{
			sI[k].sig10[1] = ((double)(sI[k].maxbsize - sI[k].maxasize))/(sI[k].maxbsize + sI[k].maxasize);
		}

		// qutImbMax2
		if(sI[k].validq && sI[k].tsinceq  < 1000 * MAX_QTMAX_LAG2 )
		{
			sI[k].quimMax2 = ((double)(sI[k].maxbsize2 - sI[k].maxasize2))/(sI[k].maxbsize2 + sI[k].maxasize2);
		}

		//scale hilo by vol: this should not be used anywhere 
		sI[k].sig10[4] *= avdlyvolat;
			sI[k].sig10[4]=sI[k].relativeHiLo;

		// the on signal
		if(k < ON && sI[k].validq && adjprevclose > 0)
			sI[k].sig10[7] = BASIS_PTS * ( sI[k].mqut /adjprevclose - 1);
		if(k >= ON)
			sI[k].sig10[7] = onret3;	
		if( fabs(sI[k].sig10[7]) > maxRet)
			sI[k].sig10[7] = maxRet * sI[k].sig10[7]/fabs(sI[k].sig10[7]);

		// the volume momentum signals
		if(k > L10)
		{
			if(avgdlyvolume > 0)
				sI[k].voluMom600  = sI[k].voluMom600*fVolM600/avgdlyvolume;
		}
		if(k>L60)
		{
			if(avgdlyvolume > 0)
				sI[k].voluMom3600 = sI[k].voluMom3600*fVolM3600/avgdlyvolume;
		}
		if(k>0)
		{
			float scaleFact = float((n1sec-1))/(k*GRID_INTERVAL);
			if(avgdlyvolume > 0 )
				sI[k].intraVoluMom = sI[k].intraVoluMom*scaleFact/avgdlyvolume;
		}
	
		// if data is not valid, set signals and target to zero; (so nonsense does not enter hedge)
		if( sI[k].validq  + sI[k].validt < 2 )
		{
			for(int n=0;n<TM_NUM_BASIC_SIG;n++)
				sI[k].sig10[n]=0.;
			sI[k].target10 = 0.;
			sI[k].target60 = 0.;
			sI[k].targetF = 0.; 
//			sI[k].sigF = 0.;
		}

		// one minute signals 
		if (sI[k].validq && sI[k].tsinceq  < 1000 * OM_STALE_QUT)
			sI[k].sig1[0] = ((float)(sI[k].bsize - sI[k].asize))/(sI[k].bsize + sI[k].asize);

		// fillImb (sig1[1]) and hilo (sig1[3]) done earlier
		// signals mret300 (sig1[14]) and mret300Lag (sig1[15]) are calculated above
			sI[k].sig1[3] = sI[k].relativeHiLo;

		if(sI[k].validq)
			sI[k].sig1[2] = sI[k].mret60;
		if ( fabs(sI[k].sig1[2]) > OM_MAX_CLIP  )
			sI[k].sig1[2] = OM_MAX_CLIP * sI[k].sig1[2]/fabs(sI[k].sig1[2]);

		if(model == 101 || model == 115 || model == 116 || model == 120) // US  
		{
			sI[k].sig1[4]  =  gsig[0].spxPspx[k];
			sI[k].sig1[5]  =  gsig[0].spfPspx[k];
			sI[k].sig1[6]  =  gsig[0].lcPlc[k];
			sI[k].sig1[7]  =  gsig[0].spfPlc[k];
			sI[k].sig1[12] =  gsig[0].rusfPspx[k];
			sI[k].sig1[13] =  gsig[0].rusfPlc[k];
		}
		else if(model == 105)
		{
			sI[k].sig1[4]  =  gsig[0].tsxPtsx[k];
			sI[k].sig1[5]  =  gsig[0].sxfPtsx[k];
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			if(useCommodJ)
			{
				sI[k].sig1[6]  =  gsig[0].oil[k];
				sI[k].sig1[7]  =  gsig[0].gold[k];
				sI[k].sig1[12] =  gsig[0].longrate[k];
				//cout << k << endl;
				//cout << sI[k].sig1[6]<< endl;
				//cout << sI[k].sig1[7]<< endl;
				//cout << sI[k].sig1[12]<< endl;
			}
			sI[k].sig1[13] =  0;
		}
		else if( (model>=106 && model<=109)  )
		{
			sI[k].sig1[4]  =  gsig[0].euxPeux[k];
			sI[k].sig1[5]  =  0;
			sI[k].sig1[6]  =  0;
	
		/*	if(useEUFUTURES)
			{
				sI[k].sig1[5]  =  gsig[0].e5fPeux[k];;
				sI[k].sig1[6]  =  0;
			}*/
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		else if(model==110 )
		{
			sI[k].sig1[4]  =  gsig[0].tsexPtsex[k];
			sI[k].sig1[5]  =  0;
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		else if(model==112 || model == 130)
		{
			sI[k].sig1[4]  =  gsig[0].hkxPhkx[k];
			sI[k].sig1[5]  =  0;
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		else if(model==113 )
		{
			sI[k].sig1[4]  =  gsig[0].auxPaux[k];
			sI[k].sig1[5]  =  0;
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		else if(model==114 )
		{
			sI[k].sig1[4]  =  gsig[0].kqsxPkqsx[k];//gsig[0].ksxPksx[k];
			sI[k].sig1[5]  =  0;//gsig[0].qsxPqsx[k];
			if(useKFUTS)
				sI[k].sig1[5]  =  gsig[0].kqsfPkqsx[k];
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		else if(model==117)
		{
			sI[k].sig1[4]  =  gsig[0].jnbPjnb[k];
			sI[k].sig1[5]  =  0;
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		else if(model==118)
		{
			sI[k].sig1[4]  =  gsig[0].sgxPsgx[k];
			sI[k].sig1[5]  =  0;
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		else if(model==119)
		{
			sI[k].sig1[4]  =  gsig[0].twxPtwx[k];
			sI[k].sig1[5]  =  0;
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		else if(model==121)
		{
			sI[k].sig1[4]  =  gsig[0].brxPbrx[k];
			sI[k].sig1[5]  =  0;
			sI[k].sig1[6]  =  0;
			sI[k].sig1[7]  =  0;
			sI[k].sig1[12] =  0;
			sI[k].sig1[13] =  0;
		}
		if(dayok)
		{
			sI[k].absSprd  = fabs(sI[k].sprd);
			if(sI[k].absSprd  > MULTI_LIN_SPRD_CLIP)
				sI[k].absSprd = MULTI_LIN_SPRD_CLIP;	
		}
	}	// end of loop over k

   return;
}

// MM
void CALL_CONVENTION calcBookDepthSigsMO(int nBidLevels,const OrderData** bidSide, 
     int nAskLevels,const OrderData** askSide, 
     double midPrice, double spreadOff, double dailyVolume,
     unsigned nSigs,const double* volumeFrac, double *signals)
{     
	if(nSigs==0)
       return;

	memset((void*)signals,0,nSigs*sizeof(double));
	int totBidSize=0,totAskSize=0,bidLevel=0,askLevel=0;
	
	for ( unsigned sig = 0; sig < nSigs; ++sig )
	{
		int ms = (int)(volumeFrac[sig]*dailyVolume);

		for ( ; (bidLevel < nBidLevels) && (totBidSize < ms); ++bidLevel )
		{ totBidSize += bidSide[bidLevel]->size; }
		
		for( ; (askLevel < nAskLevels) && (totAskSize < ms); ++askLevel )
		{ totAskSize += askSide[askLevel]->size; }

        if( bidLevel >= nBidLevels || askLevel >= nAskLevels )
		{ break; }

        double bid1 = bidSide[bidLevel]->RealPrice();
		double ask1 = askSide[askLevel]->RealPrice();
		double sprd1 = ask1-bid1;
		double mid1 = 0.5*(ask1 + bid1);
		sprd1 = (sprd1 > minSprdOff) ? sprd1 : minSprdOff;
		signals[sig] = (mid1 / midPrice-1.) * (spreadOff / sprd1);
	}
}

void CALL_CONVENTION calcBookDepthSigsQI(int nBidLevels,const OrderData** bidSide,
     int nAskLevels,const  OrderData** askSide,
	 double midPrice,double medSprd,
     unsigned nSigs,const double* bins,double *signals,double *vsignals,double dailyVolume)
{     
	if(nSigs==0)
		return;
	memset((void*)signals,0,nSigs*sizeof(double));
	memset((void*)vsignals,0,nSigs*sizeof(double));

	int bidLevel=0,askLevel=0;
	double totBidSize=0,totAskSize=0;
	for(unsigned sig=0;sig<nSigs;++sig)
	{   
		double bidLmt=midPrice -bins[sig]*medSprd;
		double askLmt=midPrice +bins[sig]*medSprd;
        for(;bidLevel<nBidLevels && bidSide[bidLevel]->RealPrice() >=bidLmt;++bidLevel)
           totBidSize+=bidSide[bidLevel]->size;
		for(;askLevel<nAskLevels && askSide[askLevel]->RealPrice() <=askLmt;++askLevel)
           totAskSize+=askSide[askLevel]->size;
		if(totBidSize + totAskSize>0)
		{
			signals[sig]= (totBidSize - totAskSize)/(double)(totBidSize + totAskSize);
			if(dailyVolume>0)
				vsignals[sig]= signals[sig]*(max(totBidSize,totAskSize)/dailyVolume);
		}
      }
}

void SigC::getTOBSigs(Exchange& ex,const ExCoding& exCoding,TickTobAcc& tta)
{

	//tta.LoadData(ticker,date, true);  // NEW. eliminates MM ids 
	tta.LoadData(primExTicker,date); // , true);  // NEW. eliminates MM ids 

	tta.StartIterate();				  // start walking through the data
	int msecsStart=9.5*3600000; //start at 9:30 am ET  
	int msecsRoll=GRID_INTERVAL*1000;

	if(smodel==107||smodel==109)
		msecsStart = LSE_OPEN_MSECS;
	//if(market=="T" || market=="K")
	//	msecsStart = tseOpenMSecs;
	//if(market=="H")
	//	msecsStart = hkOpenMSecs;
	//if(market=="S")
	//	msecsStart = auOpenMSecs;

	for(int i=1; i<gpts; i++)
	{
		tta.RollForward(msecsStart+i*msecsRoll - 1);//go to a specific time (does not go backwards)
		tta.MakeBook(INT_MAX);

		// don't bother to calculate anything if point is not valid; default is zero
		if(sI[i].validq + sI[i].validt < 2)
			continue;

		//extract the "order book"
		//it comes as two arrays of pointers to QuoteBinInfo, 
		//one array is the bid side the other is the ask side
		//CAUTION:
		//(i) The ask and askSize of the bid side of the book are meaningless, ignore bidSide[u]->ask!
		//(ii) Do not ever try to change or delete the content of *(bidSide[u]). That is why the 
		//		arrays are defined as const 

		const QuoteBinInfo *bidSide[N_BOOK_LEVELS],*askSide[N_BOOK_LEVELS];
		int nBidSide,nAskSide;
		tta.BidSide(bidSide,&nBidSide,N_BOOK_LEVELS);
		tta.AskSide(askSide,&nAskSide,N_BOOK_LEVELS);
		//after this, you can rely on nBidSide==nAskSide

		double inputs[2*N_BOOK_LEVELS-1];// array for the input signals
		memset((void*)inputs,0,(2*N_BOOK_LEVELS-1)*sizeof(double));
		//set the signals to 0
		double sprdi[N_BOOK_LEVELS]; sprdi[0]=sprdi[1]=sprdi[2]=0;

		if(nBidSide>0)
		{	
			// if NBBO not close to inside TOB continue 
			if( fabs( askSide[0]->ask - sI[i].ask) > MIN_TOB_NBBO_DIF ) 
				continue;
			if( fabs( bidSide[0]->bid - sI[i].bid) > MIN_TOB_NBBO_DIF ) 
				continue;
			
			// if inside TOB sprd is too wide, continue 
			double midPrice = 0.5*(askSide[0]->ask + bidSide[0]->bid);

			double spreadOff=(askSide[0]->ask - bidSide[0]->bid);
			spreadOff = max(minSprdOff, spreadOff);
			double spreadper = spreadOff;
			if(midPrice>0)
				spreadper = BASIS_PTS * spreadOff/midPrice;
			if( fabs(spreadper) > SKIP_QT ||  midPrice <= MIN_PRICE)  // added on 1/6/2005 
				continue;

//			double spreadOff = max(.01, spread);
//			double spreadOff = max(minSprdOff, spread);

//// write files for comparison with BOOK
//{
//for(unsigned u=0;u<markets.size();++u)
//{     
//const QuoteInfo* tobMarket=tta.GetCurrentMarket(markets[u],&exCoding);
//if(tobMarket!=NULL)//CAUTION: pointer will be NULL, if market does not quote
//	fsWrite << i << "\t" << markets[u] << "\t" << tobMarket->Info() << endl;
//}
//QuoteInfo tobMarket;
//tta.GetCurrentNBBO(&tobMarket);
//fsWrite << i << "\t" << "MERG" << "\t" << tobMarket.Info() << endl;
//}
 
			// loop over three levels
			for(int x=0;x<nBidSide;++x)
			{	
				double qtSize = askSide[x]->askSize + bidSide[x]->bidSize;
				double midX=0.5*(askSide[x]->ask + bidSide[x]->bid);
				double spreadX=askSide[x]->ask - bidSide[x]->bid;
			//	double spreadOffX = max(.01, spreadX);
				double spreadOffX = max(minSprdOff, spreadX);		
			
				double spreadOffXper;
				spreadOffXper = BASIS_PTS * spreadOffX/midPrice;
				// if the sprd is too wide continue (slightly redundant)
				if(spreadOffXper > SKIP_QT || midX <= MIN_PRICE)
					continue; 

				if(askSide[x]->askSize > 0 && bidSide[x]->bidSize > 0)
				{	
					double quimX=(bidSide[x]->bidSize - askSide[x]->askSize)/qtSize;
					inputs[2*x]=quimX;//quote imbalance
					if(x>0 && spreadX > 0)
						inputs[2*x-1]=(midX/midPrice-1.)*(spreadOff/spreadOffX);
				}
			}
		}

  		inputs[1] =BASIS_PTS *  inputs[1];		
		inputs[3] =BASIS_PTS *  inputs[3];

		sI[i].sig1[8]  = sI[i].sig10[8]  = inputs[2];      
		sI[i].sig1[9]  = sI[i].sig10[9]  = inputs[4];	
		sI[i].sig1[10] = sI[i].sig10[10] = inputs[1];		
		sI[i].sig1[11] = sI[i].sig10[11] = inputs[3];
		sI[i].tobOK = 1; // added on 11/26/07
	}
	return;
}

// NEW CA 
void SigC::getBookSigs(vector<OrderBkAcc<OrderData>> &obav, string market)//,const ExCoding& exCoding,TickTobAcc& tta)
{
	int nbooks = int(obav.size());
	for(int s=0;s<nbooks;s++)
		obav[s].LoadData(ticker,date);

	int msecsStart = 9.5*3600000;

	int msecsRoll=GRID_INTERVAL*1000;
	const unsigned nVolFrac=6;
	double bookDepthMO[nVolFrac]={0,0,0,0,0,0};
	const unsigned nSprdBins=7;
	double bookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	double vBookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	const double volumeFrac[nVolFrac]={0.01,0.02,0.04,0.08,0.16,0.32};
	const double sprdBins[nSprdBins]={0.25,0.5,1.,2.,4.,8.,16.};

	for(int i=1; i<gpts; i++)
	{
		int msecs=msecsStart+i*msecsRoll - 1;

		for(int s=0;s<nbooks;s++)
			obav[s].RollForward(msecs);

 		if(sI[i].validq + sI[i].validt < 2)
			continue; 

		++nOKPts; 

		OrderBk<OrderData> mergedBook(obav[0]);
		for(int s=1;s<nbooks;s++)
			mergedBook.MergeIn(obav[s]);

		//extract the merged book up to level 3
		const int maxLevels=1000;

		const OrderData *bidSide[maxLevels];
		const OrderData *askSide[maxLevels];
		int nBidSide=0,nAskSide=0;
		mergedBook.GetBidSideBook(maxLevels,bidSide,&nBidSide);
		mergedBook.GetAskSideBook(maxLevels,askSide,&nAskSide);     

		int nLevels=nBidSide<nAskSide?nBidSide:nAskSide;
		if(nLevels < 2)
			continue; 

		double inputs[maxBookSigs];// array for the input signals
		memset((void*)inputs,0,(maxBookSigs)*sizeof(double));
		//set the signals to 0
		double sprdi[N_BOOK_LEVELS]; sprdi[0]=sprdi[1]=sprdi[2]=0;
		double sizeratMax = 20;
		// if NBBO not close to inside TOB continue 

		if( fabs( askSide[0]->RealPrice() - sI[i].ask) > MIN_TOB_NBBO_DIF ) 
			continue;
		if( fabs( bidSide[0]->RealPrice() - sI[i].bid) > MIN_TOB_NBBO_DIF ) 
			continue;
		++nOKBkPts; 

//		// if inside sprd is too wide, continue 
		double midPrice = 0.5*(askSide[0]->RealPrice() + bidSide[0]->RealPrice());

		double spreadOff=askSide[0]->RealPrice() - bidSide[0]->RealPrice();
		spreadOff = max(minSprdOff, spreadOff);

		double bbboSize = askSide[0]->size + bidSide[0]->size;
		if(bbboSize <= 0)
			continue; 
		double spreadper = spreadOff;

		if(midPrice>0)
			spreadper = BASIS_PTS * spreadOff/midPrice;

		if( fabs(spreadper) > SKIP_QT ||  midPrice <= MIN_PRICE)  // added on 1/6/2005 
			continue;
		
		float pmedmedSprd= medSprd*midPrice;
		calcBookDepthSigsMO(nLevels,bidSide,nLevels,askSide,midPrice,spreadOff,avgdlyvolume,nVolFrac,volumeFrac,bookDepthMO);
		calcBookDepthSigsQI(nLevels,bidSide,nLevels,askSide,midPrice,pmedmedSprd,nSprdBins,sprdBins,bookDepthQI,vBookDepthQI,avgdlyvolume);

		sI[i].sigBook[8]=bookDepthMO[0];
		sI[i].sigBook[14]=bookDepthMO[1];
		sI[i].sigBook[15]=bookDepthMO[2];
		sI[i].sigBook[16]=bookDepthMO[3];
		sI[i].sigBook[17]=bookDepthMO[4];
		sI[i].sigBook[18]=bookDepthMO[5];

		sI[i].sigBook[19]=bookDepthQI[0];
		sI[i].sigBook[20]=bookDepthQI[1];
		sI[i].sigBook[21]=bookDepthQI[2];
		sI[i].sigBook[22]=bookDepthQI[3];
		sI[i].sigBook[23]=bookDepthQI[4];
		sI[i].sigBook[24]=bookDepthQI[5];
		sI[i].sigBook[25]=bookDepthQI[6];

		sI[i].sigBook[9]=vBookDepthQI[0];
		sI[i].sigBook[10]=vBookDepthQI[1];
		sI[i].sigBook[11]=vBookDepthQI[2];
		sI[i].sigBook[12]=vBookDepthQI[3];
		sI[i].sigBook[13]=vBookDepthQI[4];
		sI[i].sigBook[26]=vBookDepthQI[5];
		sI[i].sigBook[27]=vBookDepthQI[6];

//		// loop over levels 
		int nLevelsUsed = min(nLevels, N_BOOK_LEVELS);
		for(int x=0;x<nLevelsUsed;++x)
		{	
			double qtSize = askSide[x]->size + bidSide[x]->size;
			double midX=0.5*(askSide[x]->RealPrice() + bidSide[x]->RealPrice());
			double spreadX=askSide[x]->RealPrice() - bidSide[x]->RealPrice();
//			double spreadOffX = max(.01, spreadX);	
			double spreadOffX = max(minSprdOff, spreadX);	

			double spreadOffXper;
			spreadOffXper = BASIS_PTS * spreadOffX/midPrice;
			// if the sprd is too wide continue (slightly redundant)
			if(spreadOffXper > SKIP_QT || midX <= MIN_PRICE)
				continue; 

			if(askSide[x]->size > 0 && bidSide[x]->size > 0)
			{	
				double quimX=((double)bidSide[x]->size - (double)askSide[x]->size)/qtSize;
				inputs[4*x]=quimX;//quote imbalance
				if(x>0 && spreadX > 0)
				{
					inputs[4*x-3]=BASIS_PTS * (midX/midPrice-1.)*(spreadOff/spreadOffX); // offset
					inputs[4*x-2]=qtSize/bbboSize;   // qutRat
					if(sizeratMax > 0.0 && inputs[4*x-2] >  sizeratMax) inputs[4*x-2]=sizeratMax;
					inputs[4*x-1]=spreadOff/spreadX;
				}
			}
		}
		sI[i].sigBook[0] = inputs[2];	 //  qutRat
		sI[i].sigBook[1] = inputs[6];    //  qutRat
		sI[i].sigBook[2] = inputs[3];	 //  sprdRat
		sI[i].sigBook[3] = inputs[7];    //  sprdRat
		sI[i].sigBook[4] = inputs[4];    //  qutImb   
		sI[i].sigBook[5] = inputs[8];	 //  qutImb
		sI[i].sigBook[6] = inputs[1];	 //  offset
		sI[i].sigBook[7] = inputs[5];    //  offset
	}
	return;

}

// map<string,OrderBkAcc<OrderData> > obaMap;
// new europe and asia (necessary for ECNS
void SigC::getBookSigs(map<string,OrderBkAcc<OrderData> > &obaMap, int model, vector<string> &mkts) 
{
	int nbooks = int(mkts.size());
	if(nbooks <= 0)
		return;
	for(int s=0;s<nbooks;s++)
	{
		obaMap[mkts[s]].LoadData(primExTicker,date);
		obaMap[mkts[s]].StartIterate(); // is this call necessary?
	}

	int msecsStart = 9.5*3600000;
	if(model==107||model==109)
		msecsStart = LSE_OPEN_MSECS;
	else if(model==110 || model==114 || model==117 || model==118 || model==119)
		msecsStart = tseOpenMSecs;
	else if(model==112 )
		msecsStart = hkOpenMSecs;
	else if(model==113)
		msecsStart = auOpenMSecs;

	int msecsRoll=GRID_INTERVAL*1000;

	const int maxLevels=1000;
	int maxNLevels=maxLevels;

	const unsigned nVolFrac=6;
	double bookDepthMO[nVolFrac]={0,0,0,0,0,0};
	const unsigned nSprdBins=7;
	double bookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	double vBookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	const double volumeFrac[nVolFrac]={0.01,0.02,0.04,0.08,0.16,0.32};
	const double sprdBins[nSprdBins]={0.25,0.5,1.,2.,4.,8.,16.};

	for(int i=1; i<gpts; i++)
	{
		int msecs=msecsStart+i*msecsRoll - 1;
		for(int s=0;s<nbooks;s++)
			obaMap[mkts[s]].RollForward(msecs);

//if(primExTicker == "C:COLOB" && i*30==15000)
//{
//	int junk=0;
//}

		if(sI[i].validq + sI[i].validt < 2)
			continue; 

		OrderBk<OrderData> obk(obaMap[mkts[0]]);
		for(int s=1;s<nbooks;s++)
			obk.MergeIn(obaMap[mkts[s]]);
	
		const OrderData *bidSide[maxLevels];
		const OrderData *askSide[maxLevels];
		int nBidSide=0,nAskSide=0;
		obk.GetBidSideBook(maxLevels,bidSide,&nBidSide);
		obk.GetAskSideBook(maxLevels,askSide,&nAskSide);     

		int nLevels=nBidSide<nAskSide?nBidSide:nAskSide;//only consider the lesser number of price levels on either side
		if(nLevels < 2)
			continue; 

		nLevels = min(nLevels, maxNLevels); 

		double inputs[maxBookSigs];// array for the input signals
		memset((void*)inputs,0,(maxBookSigs)*sizeof(double));
		//set the signals to 0
		double sprdi[N_BOOK_LEVELS]; sprdi[0]=sprdi[1]=sprdi[2]=0;
		double sizeratMax = 20;
		// if NBBO not close to inside TOB continue 
		if( fabs( askSide[0]->RealPrice() - sI[i].ask) > MIN_TOB_NBBO_DIF ) 
			continue;
		if( fabs( bidSide[0]->RealPrice() - sI[i].bid) > MIN_TOB_NBBO_DIF ) 
			continue;
		
		// if inside sprd is too wide, continue 
		double midPrice = 0.5*(askSide[0]->RealPrice() + bidSide[0]->RealPrice());

		double spreadOff=askSide[0]->RealPrice() - bidSide[0]->RealPrice();
		spreadOff = max(minSprdOff, spreadOff);

		double bbboSize = askSide[0]->size + bidSide[0]->size;
		if(bbboSize <= 0)
			continue; 
		double spreadper = spreadOff;
		if(midPrice>0)
			spreadper = BASIS_PTS * spreadOff/midPrice;
		if( fabs(spreadper) > SKIP_QT ||  midPrice <= MIN_PRICE)  // added on 1/6/2005 
			continue;

		float pmedmedSprd= medSprd*midPrice;
		calcBookDepthSigsMO(nLevels,bidSide,nLevels,askSide,midPrice,spreadOff,avgdlyvolume,nVolFrac,volumeFrac,bookDepthMO);
		calcBookDepthSigsQI(nLevels,bidSide,nLevels,askSide,midPrice,pmedmedSprd,nSprdBins,sprdBins,bookDepthQI,vBookDepthQI,avgdlyvolume);

		sI[i].sigBook[8]=bookDepthMO[0];
		sI[i].sigBook[14]=bookDepthMO[1];
		sI[i].sigBook[15]=bookDepthMO[2];
		sI[i].sigBook[16]=bookDepthMO[3];
		sI[i].sigBook[17]=bookDepthMO[4];
		sI[i].sigBook[18]=bookDepthMO[5];

		sI[i].sigBook[19]=bookDepthQI[0];
		sI[i].sigBook[20]=bookDepthQI[1];
		sI[i].sigBook[21]=bookDepthQI[2];
		sI[i].sigBook[22]=bookDepthQI[3];
		sI[i].sigBook[23]=bookDepthQI[4];
		sI[i].sigBook[24]=bookDepthQI[5];
		sI[i].sigBook[25]=bookDepthQI[6];

		sI[i].sigBook[9]=vBookDepthQI[0];
		sI[i].sigBook[10]=vBookDepthQI[1];
		sI[i].sigBook[11]=vBookDepthQI[2];
		sI[i].sigBook[12]=vBookDepthQI[3];
		sI[i].sigBook[13]=vBookDepthQI[4];
		sI[i].sigBook[26]=vBookDepthQI[5];
		sI[i].sigBook[27]=vBookDepthQI[6];

		// loop over levels 
		int nLevelsUsed = min(nLevels, N_BOOK_LEVELS);
		for(int x=0;x<nLevelsUsed;++x)
		{	
			double qtSize = askSide[x]->size + bidSide[x]->size;
			double midX=0.5*(askSide[x]->RealPrice() + bidSide[x]->RealPrice());
			double spreadX=askSide[x]->RealPrice() - bidSide[x]->RealPrice();
			double spreadOffX = max(minSprdOff, spreadX);		
		
			double spreadOffXper;
			spreadOffXper = BASIS_PTS * spreadOffX/midPrice;
			// if the sprd is too wide continue (slightly redundant)
			if(spreadOffXper > SKIP_QT || midX <= MIN_PRICE)
				continue; 

			if(askSide[x]->size > 0 && bidSide[x]->size > 0)
			{	
				double quimX=((double)bidSide[x]->size - (double)askSide[x]->size)/qtSize;
				inputs[4*x]=quimX;//quote imbalance
				if(x>0 && spreadX > 0)
				{
				//	inputs[2*x-1]=(midX/midPrice-1.)*(spreadOff/spreadOffX);
					inputs[4*x-3]=BASIS_PTS * (midX/midPrice-1.)*(spreadOff/spreadOffX); // offset
				//  if(offsetMax  > 0.0 && inputs[4*x-3] >  offsetMax) inputs[4*x-3]= offsetMax;
				//  if(offsetMax  > 0.0 && inputs[4*x-3] < -offsetMax) inputs[4*x-3]=-offsetMax;
					inputs[4*x-2]=qtSize/bbboSize;   // qutRat
		if(sizeratMax > 0.0 && inputs[4*x-2] >  sizeratMax) inputs[4*x-2]=sizeratMax;
					inputs[4*x-1]=spreadOff/spreadX;
				}
			}
		}

		sI[i].sigBook[0] = inputs[2];	 //  qutRat
		sI[i].sigBook[1] = inputs[6];    //  qutRat
		sI[i].sigBook[2] = inputs[3];	 //  sprdRat
		sI[i].sigBook[3] = inputs[7];    //  sprdRat
		sI[i].sigBook[4] = inputs[4];    //  qutImb   
		sI[i].sigBook[5] = inputs[8];	 //  qutImb
		sI[i].sigBook[6] = inputs[1];	 //  offset
		sI[i].sigBook[7] = inputs[5];    //  offset
	}
	return;
}

// Europe, Asia, etc : old style 
void SigC::getBookSigs(OrderBkAcc<OrderData>& obk,  string market) 
{
	obk.LoadData(primExTicker,date);
	obk.StartIterate();

	int msecsStart = 9.5*3600000;
	if(market=="E")
		msecsStart = LSE_OPEN_MSECS;
	if(market=="T" || market=="K" || market == "G" || market == "W")
		msecsStart = tseOpenMSecs;
	if(market=="H")
		msecsStart = hkOpenMSecs;
	if(market=="S")
		msecsStart = auOpenMSecs;
	if(market=="MJ")
		msecsStart = zaOpenMSecs;
	if(market=="SS")
		msecsStart = brOpenMSecs;

	if(market == "H" && date >= 20110307)
			msecsStart -= 1800000; 
				
	int msecsRoll=GRID_INTERVAL*1000;

	const int maxLevels=1000;
	int maxNLevels=maxLevels;

	const unsigned nVolFrac=6;
	double bookDepthMO[nVolFrac]={0,0,0,0,0,0};
	const unsigned nSprdBins=7;
	double bookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	double vBookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	const double volumeFrac[nVolFrac]={0.01,0.02,0.04,0.08,0.16,0.32};
	const double sprdBins[nSprdBins]={0.25,0.5,1.,2.,4.,8.,16.};

	for(int i=1; i<gpts; i++)
	{
		obk.RollForward(msecsStart+i*msecsRoll - 1);//go to a specific time (does not go backwards)
	
		if(sI[i].validq + sI[i].validt < 2)
			continue; 

		const OrderData *bidSide[maxLevels];
		const OrderData *askSide[maxLevels];
		int nBidSide=0,nAskSide=0;
		obk.GetBidSideBook(maxLevels,bidSide,&nBidSide);
		obk.GetAskSideBook(maxLevels,askSide,&nAskSide);     

		int nLevels=nBidSide<nAskSide?nBidSide:nAskSide;//only consider the lesser number of price levels on either side
		if(nLevels < 2)
			continue; 

		nLevels = min(nLevels, maxNLevels); 

		double inputs[maxBookSigs];// array for the input signals
		memset((void*)inputs,0,(maxBookSigs)*sizeof(double));
		//set the signals to 0
		double sprdi[N_BOOK_LEVELS]; sprdi[0]=sprdi[1]=sprdi[2]=0;
		double sizeratMax = 20;
		// if NBBO not close to inside TOB continue 
		if( fabs( askSide[0]->RealPrice() - sI[i].ask) > MIN_TOB_NBBO_DIF ) 
			continue;
		if( fabs( bidSide[0]->RealPrice() - sI[i].bid) > MIN_TOB_NBBO_DIF ) 
			continue;
		
		// if inside sprd is too wide, continue 
		double midPrice = 0.5*(askSide[0]->RealPrice() + bidSide[0]->RealPrice());

		double spreadOff=askSide[0]->RealPrice() - bidSide[0]->RealPrice();
		spreadOff = max(minSprdOff, spreadOff);

		double bbboSize = askSide[0]->size + bidSide[0]->size;
		if(bbboSize <= 0)
			continue; 
		double spreadper = spreadOff;
		if(midPrice>0)
			spreadper = BASIS_PTS * spreadOff/midPrice;
		if( fabs(spreadper) > SKIP_QT ||  midPrice <= MIN_PRICE)  // added on 1/6/2005 
			continue;

		float pmedmedSprd= medSprd*midPrice;
		calcBookDepthSigsMO(nLevels,bidSide,nLevels,askSide,midPrice,spreadOff,avgdlyvolume,nVolFrac,volumeFrac,bookDepthMO);
		calcBookDepthSigsQI(nLevels,bidSide,nLevels,askSide,midPrice,pmedmedSprd,nSprdBins,sprdBins,bookDepthQI,vBookDepthQI,avgdlyvolume);

		sI[i].sigBook[8]=bookDepthMO[0];
		sI[i].sigBook[14]=bookDepthMO[1];
		sI[i].sigBook[15]=bookDepthMO[2];
		sI[i].sigBook[16]=bookDepthMO[3];
		sI[i].sigBook[17]=bookDepthMO[4];
		sI[i].sigBook[18]=bookDepthMO[5];

		sI[i].sigBook[19]=bookDepthQI[0];
		sI[i].sigBook[20]=bookDepthQI[1];
		sI[i].sigBook[21]=bookDepthQI[2];
		sI[i].sigBook[22]=bookDepthQI[3];
		sI[i].sigBook[23]=bookDepthQI[4];
		sI[i].sigBook[24]=bookDepthQI[5];
		sI[i].sigBook[25]=bookDepthQI[6];

		sI[i].sigBook[9]=vBookDepthQI[0];
		sI[i].sigBook[10]=vBookDepthQI[1];
		sI[i].sigBook[11]=vBookDepthQI[2];
		sI[i].sigBook[12]=vBookDepthQI[3];
		sI[i].sigBook[13]=vBookDepthQI[4];
		sI[i].sigBook[26]=vBookDepthQI[5];
		sI[i].sigBook[27]=vBookDepthQI[6];

		// loop over levels 
		int nLevelsUsed = min(nLevels, N_BOOK_LEVELS);
		for(int x=0;x<nLevelsUsed;++x)
		{	
			double qtSize = askSide[x]->size + bidSide[x]->size;
			double midX=0.5*(askSide[x]->RealPrice() + bidSide[x]->RealPrice());
			double spreadX=askSide[x]->RealPrice() - bidSide[x]->RealPrice();
			double spreadOffX = max(minSprdOff, spreadX);		
		
			double spreadOffXper;
			spreadOffXper = BASIS_PTS * spreadOffX/midPrice;
			// if the sprd is too wide continue (slightly redundant)
			if(spreadOffXper > SKIP_QT || midX <= MIN_PRICE)
				continue; 

			if(askSide[x]->size > 0 && bidSide[x]->size > 0)
			{	
				double quimX=((double)bidSide[x]->size - (double)askSide[x]->size)/qtSize;
				inputs[4*x]=quimX;//quote imbalance
				if(x>0 && spreadX > 0)
				{
				//	inputs[2*x-1]=(midX/midPrice-1.)*(spreadOff/spreadOffX);
					inputs[4*x-3]=BASIS_PTS * (midX/midPrice-1.)*(spreadOff/spreadOffX); // offset
				//  if(offsetMax  > 0.0 && inputs[4*x-3] >  offsetMax) inputs[4*x-3]= offsetMax;
				//  if(offsetMax  > 0.0 && inputs[4*x-3] < -offsetMax) inputs[4*x-3]=-offsetMax;
					inputs[4*x-2]=qtSize/bbboSize;   // qutRat
		if(sizeratMax > 0.0 && inputs[4*x-2] >  sizeratMax) inputs[4*x-2]=sizeratMax;
					inputs[4*x-1]=spreadOff/spreadX;
				}
			}
		}

		sI[i].sigBook[0] = inputs[2];	 //  qutRat
		sI[i].sigBook[1] = inputs[6];    //  qutRat
		sI[i].sigBook[2] = inputs[3];	 //  sprdRat
		sI[i].sigBook[3] = inputs[7];    //  sprdRat
		sI[i].sigBook[4] = inputs[4];    //  qutImb   
		sI[i].sigBook[5] = inputs[8];	 //  qutImb
		sI[i].sigBook[6] = inputs[1];	 //  offset
		sI[i].sigBook[7] = inputs[5];    //  offset
	}
	return;
}

// US 
void SigC::getBookSigsUS(vector<OrderBkAcc<OrderData>> &obav, string market) 
{
	int nbooks = int(obav.size());
	for(int s=0;s<nbooks;s++)
		obav[s].LoadData(ticker,date);

	int msecsStart = 9.5*3600000;

	int msecsRoll=GRID_INTERVAL*1000;
	const unsigned nVolFrac=6;
	double bookDepthMO[nVolFrac]={0,0,0,0,0,0};
	const unsigned nSprdBins=7;
	double bookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	double vBookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	const double volumeFrac[nVolFrac]={0.01,0.02,0.04,0.08,0.16,0.32};
	const double sprdBins[nSprdBins]={0.25,0.5,1.,2.,4.,8.,16.};

	for(int i=1; i<gpts; i++)
	{
		int msecs=msecsStart+i*msecsRoll - 1;

		for(int s=0;s<nbooks;s++)
			obav[s].RollForward(msecs);

 		if(sI[i].validq + sI[i].validt < 2)
			continue; 

		++nOKPts; 
		int maxLevelsMerge=100;
		OrderBk<OrderData> mergedBook;
		for(int s=0;s<nbooks;s++)
			mergedBook.MergeIn(obav[s],maxLevelsMerge);

		if(sI[i].tobOK==0)
			continue; 
		++nOKTOBPts;

		//extract the merged book up to level 3
		const int maxLevels=1000;

		const OrderData *bidSide[maxLevels];
		const OrderData *askSide[maxLevels];
		int nBidSide=0,nAskSide=0;
		mergedBook.GetBidSideBook(maxLevels,bidSide,&nBidSide);
		mergedBook.GetAskSideBook(maxLevels,askSide,&nAskSide);     

		int nLevels=nBidSide<nAskSide?nBidSide:nAskSide;//only consider the lesser number of price levels on either side
		if(nLevels < 2)
			continue; 

		double inputs[maxBookSigs];// array for the input signals
		memset((void*)inputs,0,(maxBookSigs)*sizeof(double));
		//set the signals to 0
		double sprdi[N_BOOK_LEVELS]; sprdi[0]=sprdi[1]=sprdi[2]=0;
	double sizeratMax = 20;
		// if NBBO not close to inside TOB continue 

	if( fabs( askSide[0]->RealPrice() - sI[i].ask) > MIN_TOB_NBBO_DIF ) 
		continue;
	if( fabs( bidSide[0]->RealPrice() - sI[i].bid) > MIN_TOB_NBBO_DIF ) 
		continue;
	++nOKBkPts; 
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

//		// if inside sprd is too wide, continue 
		double midPrice = 0.5*(askSide[0]->RealPrice() + bidSide[0]->RealPrice());

		double spreadOff=askSide[0]->RealPrice() - bidSide[0]->RealPrice();
		spreadOff = max(minSprdOff, spreadOff);

		double bbboSize = askSide[0]->size + bidSide[0]->size;
		if(bbboSize <= 0)
			continue; 
		double spreadper = spreadOff;

		if(midPrice>0)
			spreadper = BASIS_PTS * spreadOff/midPrice;

		if( fabs(spreadper) > SKIP_QT ||  midPrice <= MIN_PRICE)  // added on 1/6/2005 
			continue;
		
		float pmedmedSprd= medSprd*midPrice;
		calcBookDepthSigsMO(nLevels,bidSide,nLevels,askSide,midPrice,spreadOff,avgdlyvolume,nVolFrac,volumeFrac,bookDepthMO);
		calcBookDepthSigsQI(nLevels,bidSide,nLevels,askSide,midPrice,pmedmedSprd,nSprdBins,sprdBins,bookDepthQI,vBookDepthQI,avgdlyvolume);

		sI[i].sigBook[8]=bookDepthMO[0];
		sI[i].sigBook[14]=bookDepthMO[1];
		sI[i].sigBook[15]=bookDepthMO[2];
		sI[i].sigBook[16]=bookDepthMO[3];
		sI[i].sigBook[17]=bookDepthMO[4];
		sI[i].sigBook[18]=bookDepthMO[5];

		sI[i].sigBook[19]=bookDepthQI[0];
		sI[i].sigBook[20]=bookDepthQI[1];
		sI[i].sigBook[21]=bookDepthQI[2];
		sI[i].sigBook[22]=bookDepthQI[3];
		sI[i].sigBook[23]=bookDepthQI[4];
		sI[i].sigBook[24]=bookDepthQI[5];
		sI[i].sigBook[25]=bookDepthQI[6];

		sI[i].sigBook[9]=vBookDepthQI[2];
		sI[i].sigBook[10]=vBookDepthQI[3];
		sI[i].sigBook[11]=vBookDepthQI[4];
		sI[i].sigBook[12]=vBookDepthQI[5];
		sI[i].sigBook[13]=vBookDepthQI[6];
		sI[i].sigBook[26]=vBookDepthQI[0];
		sI[i].sigBook[27]=vBookDepthQI[1];

		// GET EXCHANGE SPECIFIC INPUTS
//		vector<QuoteInfo> bookBBO;
//		vector<double>	bookSprd;
//		vector<double>	bookMid;
//		bookBBO.resize(nbooks);
//		bookSprd.resize(nbooks);
//		bookMid.resize(nbooks);
//		int nABEINsigs=9;
//		for(int s=0;s<nbooks;s++)
//		{
//			int nABEINCount=s*nABEINsigs;
//			obav[s].GetCurrentTOB(&(bookBBO[s]));
//			bookSprd[s]=max(bookBBO[s].ask-bookBBO[s].bid,minSprdOff);
//			bookMid[s]=.5*(bookBBO[s].ask+bookBBO[s].bid);
//
//			if(bookBBO[s].bid==0)
//				continue;
//
////			if(bookSprd[s] <  .05 * bookMid[s])	
////				sI[i].sigBookABEIN[nABEINCount]=(bookMid[s]/midPrice-1)*spreadOff/bookSprd[s];
//
//			const OrderData *bidSide[maxLevels];
//			const OrderData *askSide[maxLevels];
//			int nBidSide=0,nAskSide=0;
//			obav[s].GetBidSideBook(maxLevels,bidSide,&nBidSide);
//			obav[s].GetAskSideBook(maxLevels,askSide,&nAskSide);     
//
//			int nLevels=nBidSide<nAskSide?nBidSide:nAskSide;//only consider the lesser number of price levels on either side
//			if(nLevels < 2)
//				continue; 
//
//			calcBookDepthSigsMO(nLevels,bidSide,nLevels,askSide,midPrice,spreadOff,avgdlyvolume,nVolFrac,volumeFrac,bookDepthMO);
//			calcBookDepthSigsQI(nLevels,bidSide,nLevels,askSide,midPrice,pmedmedSprd,nSprdBins,sprdBins,bookDepthQI);
//	
//			sI[i].sigBookABEIN[nABEINCount]=bookDepthMO[0];
//			sI[i].sigBookABEIN[nABEINCount+1]=bookDepthMO[1];
//			sI[i].sigBookABEIN[nABEINCount+2]=bookDepthMO[2];
//			sI[i].sigBookABEIN[nABEINCount+3]=bookDepthMO[3];
//			sI[i].sigBookABEIN[nABEINCount+4]=bookDepthMO[4];
//			sI[i].sigBookABEIN[nABEINCount+5]=bookDepthMO[5];
//
//			sI[i].sigBookABEIN[nABEINCount+6]=bookDepthQI[3];
//			sI[i].sigBookABEIN[nABEINCount+7]=bookDepthQI[4];
//			sI[i].sigBookABEIN[nABEINCount+8]=bookDepthQI[5];
//			sI[i].sigBookABEIN[nABEINCount+9]=bookDepthQI[6];
//		}

		// loop over levels 
		int nLevelsUsed = min(nLevels, N_BOOK_LEVELS);
		for(int x=0;x<nLevelsUsed;++x)
		{	
			double qtSize = askSide[x]->size + bidSide[x]->size;
			double midX=0.5*(askSide[x]->RealPrice() + bidSide[x]->RealPrice());
			double spreadX=askSide[x]->RealPrice() - bidSide[x]->RealPrice();
//			double spreadOffX = max(.01, spreadX);	
			double spreadOffX = max(minSprdOff, spreadX);	

			double spreadOffXper;
			spreadOffXper = BASIS_PTS * spreadOffX/midPrice;
			// if the sprd is too wide continue (slightly redundant)
			if(spreadOffXper > SKIP_QT || midX <= MIN_PRICE)
				continue; 

			if(askSide[x]->size > 0 && bidSide[x]->size > 0)
			{	
				double quimX=((double)bidSide[x]->size - (double)askSide[x]->size)/qtSize;
				inputs[4*x]=quimX;//quote imbalance
				if(x>0 && spreadX > 0)
				{
					inputs[4*x-3]=BASIS_PTS * (midX/midPrice-1.)*(spreadOff/spreadOffX); // offset
					inputs[4*x-2]=qtSize/bbboSize;   // qutRat
		if(sizeratMax > 0.0 && inputs[4*x-2] >  sizeratMax) inputs[4*x-2]=sizeratMax;
//					inputs[4*x-1]=spread/spreadX;
					inputs[4*x-1]=spreadOff/spreadX;
				}
			}
		}
		sI[i].sigBook[0] = inputs[2];	 //  qutRat
		sI[i].sigBook[1] = inputs[6];    //  qutRat
		sI[i].sigBook[2] = inputs[3];	 //  sprdRat
		sI[i].sigBook[3] = inputs[7];    //  sprdRat
		sI[i].sigBook[4] = inputs[4];    //  qutImb   
		sI[i].sigBook[5] = inputs[8];	 //  qutImb
		sI[i].sigBook[6] = inputs[1];	 //  offset
		sI[i].sigBook[7] = inputs[5];    //  offset
	}
	return;
}


void  SigC::getSI(Exchange ex, QuoteBinInfo *quotes, int nQuotes, TradeBinInfo *trades, 
					int nTrades)
{
	// get hilo signal
	getTrdSI(ex, trades, nTrades); 
	// get mid quotes 
	getQutSI(ex, quotes, nQuotes);  

	// calculate filImb signals (need both trades and quotes)
	int msecsOpen=ROUND(ex.OpenTime().Days()*86400000.);
//	int msecsClose=ROUND(ex.CloseTime().Days()*86400000.);

	//HK adjust 
	string tmp; 
	tmp = ex.Label();
	if(tmp == "HK" && date < 20110307)
	{
		msecsOpen += 1800000;
	}

	int qtIdx = 1;
	for (int i=1;i<gpts;i++)
	{
		// filImb
		// was there a trade in the last 60 seconds? if yes, there is a signal: otherwise no signal (set signal to zero?)
		double mid, sprd;
		if ( (sI[i].tsincet  < 1000 * OM_STALE_TRD)  &&  sI[i].validt && sI[i].validq  )
		{
			// search for quote PRIORQUTIME seconds PRIOR to the trade
			while ( (qtIdx < nQuotes)  && ((quotes[qtIdx].msecs-msecsOpen) < (sI[i].tlastt - 1000*OM_PRIORQUTIME) )    ) 
				qtIdx++;
			if ( quotes[qtIdx-1].ask > quotes[qtIdx-1].bid && quotes[qtIdx-1].msecs-msecsOpen < (sI[i].tlastt - 1000*OM_PRIORQUTIME ))
			{
				mid = .5 * ( quotes[qtIdx-1].bid + quotes[qtIdx-1].ask);
				if( mid >= MIN_PRICE ) 
				{
					sprd = BASIS_PTS * (quotes[qtIdx-1].ask - quotes[qtIdx-1].bid) / mid; 
					if( sprd <= SKIP_QT ) 
						sI[i].sig1[1] = 2.*(sI[i].ltrade - mid ) / (quotes[qtIdx-1].ask - quotes[qtIdx-1].bid);
				} 
			}
		}
		// what happens if there are no quotes for some time? need to think about this...
		// what should we do in the case that this signal is bigger than one (so tha the trade price was outside of the 
		// bid ask? either set it to zero or set it to abs 1. 
		// it makes more sense to me to set it to abs 1
		if (fabs(sI[i].sig1[1]) > OM_FILL_IMB_CLIP) sI[i].sig1[1] = OM_FILL_IMB_CLIP * sI[i].sig1[1]/fabs(sI[i].sig1[1]);
	}
	// get Targets 
	getTargets(ex,quotes,nQuotes);    
	return;
}

void SigC::getTargets(Exchange ex, QuoteBinInfo *quotes, int nQuotes)
{
	SigC tsig1, tsig10;
	tsig1.allocSI(gpts,n1sec);
	tsig10.allocSI(gpts,n1sec);
	int openMsecs=ex.OpenTime().Days()*86400000;
	tsig1.date = tsig10.date = date;

	// EXPER 
	SigC tsig10L;
	tsig10L.allocSI(gpts,n1sec);
	tsig10L.date = date;

	//HK adjust 
	string tmp; 
	tmp = ex.Label();
	if(tmp == "HK" && date < 20110307)
	{
		openMsecs += 1800000;
	}

	// lag the quotes by mspecs->gOffSet seconds
	// 1 MIN
		int tlag = OM_TARGET_OFFSET*1000+0.5;
		int tnQuotes = 0;   // need to drop quotes after the close
		while ( (tnQuotes < nQuotes) && ((quotes[tnQuotes].msecs-openMsecs)*0.001 < n1sec-1) ) 
		{
			quotes[tnQuotes].msecs = quotes[tnQuotes].msecs - tlag;
			++tnQuotes;
		}

		// 	get the quote sigs for the lagged quotes
		tsig1.getQutSI(ex, quotes, tnQuotes);

		// add the offset back to the quotes 
		for(int i=0;i<tnQuotes;i++)
			quotes[i].msecs = quotes[i].msecs + tlag;

	// 10 MIN 
		tlag = TM_TARGET_OFFSET*1000+0.5;
		tnQuotes = 0;   // need to drop quotes after the close 
		while ( (tnQuotes < nQuotes) && ((quotes[tnQuotes].msecs-openMsecs)*0.001 < n1sec-1) ) 
		{
			quotes[tnQuotes].msecs = quotes[tnQuotes].msecs - tlag;
			++tnQuotes;
		}

	// 	get the quote sigs for the lagged quotes
		tsig10.getQutSI(ex, quotes, tnQuotes);

		// add the offset back to the quotes 
		for(int i=0;i<tnQuotes;i++)
			quotes[i].msecs = quotes[i].msecs + tlag;

	// EXPER: new longer horizon   
		int AULAG = 720; 
		tlag = AULAG*1000+0.5;
		tnQuotes = 0;   // need to drop quotes after the close 
		while ( (tnQuotes < nQuotes) && ((quotes[tnQuotes].msecs-openMsecs)*0.001 < n1sec-1) ) 
		{
			quotes[tnQuotes].msecs = quotes[tnQuotes].msecs - tlag;
			++tnQuotes;
		}

	// 	get the quote sigs for the lagged quotes
		tsig10L.getQutSI(ex, quotes, tnQuotes);

		// add the offset back to the quotes 
		for(int i=0;i<tnQuotes;i++)
			quotes[i].msecs = quotes[i].msecs + tlag;


	int L1=60/GRID_INTERVAL, L5= 300/GRID_INTERVAL, L10= 600/GRID_INTERVAL;
	//EXPER
	int L12 = 720/GRID_INTERVAL;

	int L60;
//	if(gi.mkt)
		L60 = TM_TARGET_60/GRID_INTERVAL;    // 20051215 : make NASD and NY hori the same 
//	else 
//		L60 = TM_TARGET_390/GRID_INTERVAL;  
	int L_CLOSE = (n1sec-1)/GRID_INTERVAL;

	int ki, kf;
	for(int i=1;i<gpts;i++)
	{	
		kf=min(i+L1, gpts-1);   // 1 Min
		ki=i;
		if(tsig1.sI[ki].validq && tsig1.sI[kf].validq)
			sI[i].target1  = BASIS_PTS * (tsig1.sI[kf].mqut/tsig1.sI[ki].mqut - 1);
//EXPER
		kf=min(i+L12, gpts-1);   // 1 Min L
		ki=i;
		if(tsig1.sI[ki].validq && tsig1.sI[kf].validq)
			sI[i].target1L  = BASIS_PTS * (tsig1.sI[kf].mqut/tsig1.sI[ki].mqut - 1);

		// sprd 60
		if(sI[ki].validq && sI[kf].validq)
			sI[i].sprdTar60  = sI[kf].sprdCents - sI[ki].sprdCents;
			
		kf=min(i+L5, gpts-1);    // Factor
		ki=i;
		if(tsig10.sI[ki].validq && tsig10.sI[kf].validq)
			sI[i].targetF  = BASIS_PTS * (tsig10.sI[kf].mqut/tsig10.sI[ki].mqut - 1);

		kf=min(i+L5, gpts-1);    // 5 Min
		ki=i;
		if(tsig10.sI[ki].validq && tsig10.sI[kf].validq)
			sI[i].target5  = BASIS_PTS * (tsig10.sI[kf].mqut/tsig10.sI[ki].mqut - 1);

		// sprd 300
		if(sI[ki].validq && sI[kf].validq)
			sI[i].sprdTar300  = sI[kf].sprdCents - sI[ki].sprdCents;

		kf=min(i+L10, gpts-1);    // 10 Min
		ki=i;
		if(tsig10.sI[ki].validq && tsig10.sI[kf].validq)
			sI[i].target10  = BASIS_PTS * (tsig10.sI[kf].mqut/tsig10.sI[ki].mqut - 1);
//EXPER
		kf=min(i+L10, gpts-1);    // 10 MinL
		ki=i;
		if(tsig10L.sI[ki].validq && tsig10L.sI[kf].validq)
			sI[i].target10L  = BASIS_PTS * (tsig10L.sI[kf].mqut/tsig10L.sI[ki].mqut - 1);

		kf=min(i+L10+L60, gpts -1); // 10->70 Min
		ki=min(i+L10, gpts -1);
		if(tsig10.sI[ki].validq && tsig10.sI[kf].validq)
			sI[i].target60  = BASIS_PTS * (tsig10.sI[kf].mqut/tsig10.sI[ki].mqut - 1);
//EXPER
		kf=min(i+L10+L60, gpts -1); // 10->70 MinL
		ki=min(i+L10, gpts -1);
		if(tsig10L.sI[ki].validq && tsig10L.sI[kf].validq)
			sI[i].target60L  = BASIS_PTS * (tsig10L.sI[kf].mqut/tsig10L.sI[ki].mqut - 1);

		kf=min(i+L_CLOSE, gpts -1); // 70->Close 
		ki=min(i+L10+L60, gpts -1);
		if(tsig10.sI[ki].validq && tsig10.sI[kf].validq)
			sI[i].target60Intra  = BASIS_PTS * (tsig10.sI[kf].mqut/tsig10.sI[ki].mqut - 1);

		kf=min(i+L_CLOSE, gpts-1);    // to close
		ki=i;
		if(tsig10.sI[ki].validq && tsig10.sI[kf].validq)
		{
			sI[i].targetClose  = BASIS_PTS * (tsig10.sI[kf].mqut/tsig10.sI[ki].mqut - 1);
			sI[i].targetNextClose  = sI[i].targetClose + closeNextCloseRet;
		}
	}
	
	// make the last grid point not valid 
	sI[gpts-1].validq = sI[gpts-1].validt = 0;

	// clip target
	for(int i=0;i<gpts;i++)
	{
		// new on 20110916 EXPER
		if ( fabs(sI[i].target1) > OM_MAX_CLIP )
			sI[i].target1 = OM_MAX_CLIP  * sI[i].target1/fabs(sI[i].target1);	
//EXPER
		if ( fabs(sI[i].target1L) > TM_TARGET_CLIP )
			sI[i].target1L = TM_TARGET_CLIP  * sI[i].target1L/fabs(sI[i].target1L);	

		if ( fabs(sI[i].target5) > TM_TARGET_CLIP )
			sI[i].target5 = TM_TARGET_CLIP  * sI[i].target5/fabs(sI[i].target5);

		if ( fabs(sI[i].target10) > TM_TARGET_CLIP )
			sI[i].target10 = TM_TARGET_CLIP  * sI[i].target10/fabs(sI[i].target10);
//EXPER	
		if ( fabs(sI[i].target10L) > TM_TARGET_CLIP )
			sI[i].target10L = TM_TARGET_CLIP  * sI[i].target10L/fabs(sI[i].target10L);

		if ( fabs(sI[i].target60) > TM_TARGET_60_CLIP )
			sI[i].target60 = TM_TARGET_60_CLIP  * sI[i].target60/fabs(sI[i].target60);		
//EXPER	
		if ( fabs(sI[i].target60L) > TM_TARGET_60_CLIP )
			sI[i].target60L = TM_TARGET_60_CLIP  * sI[i].target60L/fabs(sI[i].target60L);		

		if ( fabs(sI[i].targetClose) > TM_TARGET_60_CLIP )
			sI[i].targetClose = TM_TARGET_60_CLIP  * sI[i].targetClose/fabs(sI[i].targetClose);	

		if ( fabs(sI[i].targetNextClose) > TM_TARGET_60_CLIP )
			sI[i].targetNextClose = TM_TARGET_60_CLIP  * sI[i].targetNextClose/fabs(sI[i].targetNextClose);	

		if ( fabs(sI[i].targetF) > TM_TARGET_CLIP )
			sI[i].targetF = TM_TARGET_CLIP  * sI[i].targetF/fabs(sI[i].targetF); 

		// sprd targets 
		
	sI[i].target1UH=sI[i].target1;
	sI[i].target10UH=sI[i].target10;
	sI[i].target60UH=sI[i].target60;

	sI[i].target10LUH=sI[i].target10;
	sI[i].target60LUH=sI[i].target60;

	}
	return;
}

void SigC::getTrdSI(Exchange ex, TradeBinInfo *trades, int nTrades)
{
	double  high, low;
	int L15=900/GRID_INTERVAL;
	int openMsecs=ex.OpenTime().Days()*86400000;
//	int closeMsecs=ex.CloseTime().Days()*86400000;
	
	//HK Adjust because of change in open
	string tmp; 
	tmp = ex.Label();
	if(tmp == "HK" && date < 20110307)
	{
		openMsecs += 1800000;
	}

	sI[0].sig10[4] = 0.;   // hilo
	sI[0].sig1[3] = 0.;

	vector<int> trdVolu;
	trdVolu.resize(gpts);

	vector<float> sumTrdPrcI; // in GRID interval
	sumTrdPrcI.resize(gpts);
	vector<int> nTrdsI; // in GRID interval
	nTrdsI.resize(gpts);

	vector<float> sumTrdPrc300; // in 300 sec interval
	sumTrdPrc300.resize(gpts);
	vector<int> sumNTrds300; // in 300 sec interval
	sumNTrds300.resize(gpts);

	vector<float> sumTrdPrc900; // in last 15 mins
	sumTrdPrc900.resize(gpts);
	vector<float> sumNTrds900; // in last 15 mins
	sumNTrds900.resize(gpts);

	vector<float> sumTrdPrc1800; // in last 15 mins
	sumTrdPrc1800.resize(gpts);
	vector<float> sumNTrds1800; // in last 15 mins
	sumNTrds1800.resize(gpts);

	vector<float> sumTrdPrc3600; // in last 15 mins
	sumTrdPrc3600.resize(gpts);
	vector<float> sumNTrds3600; // in last 15 mins
	sumNTrds3600.resize(gpts);

	vector<float> sumTrdPrcD; // from open
	sumTrdPrcD.resize(gpts);
	vector<float> sumNTrdsD; // from open
	sumNTrdsD.resize(gpts);

	int timeIdx = 0;
	// skip over trades that occur before the open
	while ( (trades[timeIdx].msecs-openMsecs)*0.001 <= 0 )
	{
		++timeIdx;
		if (timeIdx >= nTrades ) break;
	}

	high = trades[timeIdx].price;   
	low  = trades[timeIdx].price;
	float high900 = high;
	float low900 = low;
	float hiLoD900=0;
	int idxStart = timeIdx;

	int newTrades = 0;
	// loop through all the grid points
	for(int i=1; i<gpts; i++)
	{
		newTrades = 0;
		while((timeIdx<nTrades) && ((trades[timeIdx].msecs-openMsecs)*0.001<i*GRID_INTERVAL)) 
		{
			if( trades[timeIdx].price >= high)
			{
				high = trades[timeIdx].price;  
			}
			if( trades[timeIdx].price <= low ) 
			{
				low  = trades[timeIdx].price;
			}

			trdVolu[i]+=trades[timeIdx].qty;
			++newTrades;
			++nTrdsI[i];
			sumTrdPrcI[i]+=trades[timeIdx].price;

			++timeIdx;  
			if (timeIdx >= nTrades ) break;
		}
		if(i == L15)
		{
			high900 = high;
			low900  = low;
			if(high900+low900>0)
				hiLoD900=BASIS_PTS*(high900-low900)/(high900+low900);
		}
		if (newTrades == 0)
		{
			sI[i].ltrade = sI[i-1].ltrade;
			sI[i].sig10[4] = sI[i-1].sig10[4];
			sI[i].sig1[3] = sI[i-1].sig1[3];
			sI[i].tsincet = sI[i-1].tsincet + 1000*GRID_INTERVAL;
			sI[i].validt = sI[i-1].validt;
			sI[i].tlastt = sI[i-1].tlastt;
			sI[i].relativeHiLo = sI[i-1].relativeHiLo;
			sI[i].hilo900 = sI[i-1].hilo900;
			sI[i].hiloLag1 = sI[i-1].hiloLag1;
			sI[i].hiloLag2 = sI[i-1].hiloLag2;
		}
		else
		{
			sI[i].ltrade = trades[timeIdx-1].price;
			sI[i].tsincet = i * GRID_INTERVAL*1000 - (trades[timeIdx-1].msecs-openMsecs);
			sI[i].tlastt = trades[timeIdx-1].msecs-openMsecs;
			
			double hiLoD=0;
			if(high+low>0)
				hiLoD=BASIS_PTS*(high-low)/(high+low);
			if(trades[timeIdx-1].price >= high - OM_HILO_TOL  && timeIdx - 1 != idxStart && hiLoD > minHiLoD ) 
			{
				sI[i].sig10[4] = 1.;
				sI[i].sig1[3] = 1.;
			}
			if(trades[timeIdx-1].price <= low + OM_HILO_TOL && timeIdx - 1 != idxStart && hiLoD > minHiLoD )   
			{
				sI[i].sig10[4] = -1.;
				sI[i].sig1[3] = -1.;
			}
			if(hiLoD > minHiLoD)
				sI[i].relativeHiLo = (2*trades[timeIdx-1].price - high - low)/(high-low);

			double hiLoDL1=0;
			if(hiLag1+loLag1>0)
				hiLoDL1=BASIS_PTS*(hiLag1-loLag1)/(hiLag1+loLag1);
			if(hiLoDL1>minHiLoD)
				sI[i].hiloLag1 = (2*trades[timeIdx-1].price - hiLag1 - loLag1)/(hiLag1-loLag1);

			double hiLoDL2=0;
			if(hiLag2+loLag2>0)
				hiLoDL2=BASIS_PTS*(hiLag2-loLag2)/(hiLag2+loLag2);
			if(hiLoDL2>minHiLoD)
				sI[i].hiloLag2 = (2*trades[timeIdx-1].price - hiLag2 - loLag2)/(hiLag2-loLag2);

			if(hiLoD900 > minHiLoD)
				sI[i].hilo900 = (2*trades[timeIdx-1].price - high900 - low900)/(high900-low900);

			sI[i].validt = 1;
		}
	}
	// calculate volume momentum signals
	int L10=TM_VOLU_MOM_LB_1/GRID_INTERVAL;
	for(int i=1;i<=L10;i++)
		sI[i].voluMom600 = sI[i-1].voluMom600 + trdVolu[i];
	for(int i=L10+1;i<gpts;i++)
		sI[i].voluMom600 = sI[i-1].voluMom600 + trdVolu[i] - trdVolu[i-L10];

	int L60=TM_VOLU_MOM_LB_2/GRID_INTERVAL;	
	for(int i=1;i<=L60;i++)
		sI[i].voluMom3600 = sI[i-1].voluMom3600 + trdVolu[i];
	for(int i=L60+1;i<gpts;i++)
		sI[i].voluMom3600 = sI[i-1].voluMom3600 + trdVolu[i] - trdVolu[i-L60];

	for(int i=1;i<gpts;i++)
		sI[i].intraVoluMom = sI[i-1].intraVoluMom + trdVolu[i];

	// set vol mom = 0 for t < T
	for(int i=1;i<=L10;i++)
		sI[i].voluMom600 = 0;
	for(int i=1;i<=L60;i++)
		sI[i].voluMom3600 = 0;

	// calculate bollinger
	int L1 = 60/GRID_INTERVAL;
	int L5 = 300/GRID_INTERVAL;
	int L30 = 1800/GRID_INTERVAL;
	for(int i=1;i<=L1;i++)
	{
		sumTrdPrc300[i]  = sumTrdPrc300[i-1]  + sumTrdPrcI[i];
		sumNTrds300[i]   = sumNTrds300[i-1]   + nTrdsI[i];

		sumTrdPrc900[i]  = sumTrdPrc900[i-1]  + sumTrdPrcI[i];
		sumNTrds900[i]   = sumNTrds900[i-1]   + nTrdsI[i];

		sumTrdPrc1800[i]  = sumTrdPrc1800[i-1]  + sumTrdPrcI[i];
		sumNTrds1800[i]   = sumNTrds1800[i-1]   + nTrdsI[i];

		sumTrdPrc3600[i]  = sumTrdPrc3600[i-1]  + sumTrdPrcI[i];
		sumNTrds3600[i]   = sumNTrds3600[i-1]   + nTrdsI[i];

		sumTrdPrcD[i]  = sumTrdPrcD[i-1]  + sumTrdPrcI[i];
		sumNTrdsD[i]   = sumNTrdsD[i-1]   + nTrdsI[i];
	}
	for(int i=L1+1;i<=L5;i++)
	{
		sumTrdPrc300[i]  = sumTrdPrc300[i-1]  + sumTrdPrcI[i];
		sumNTrds300[i]   = sumNTrds300[i-1]   + nTrdsI[i];

		sumTrdPrc900[i]  = sumTrdPrc900[i-1]  + sumTrdPrcI[i];
		sumNTrds900[i]   = sumNTrds900[i-1]   + nTrdsI[i];

		sumTrdPrc1800[i]  = sumTrdPrc1800[i-1]  + sumTrdPrcI[i];
		sumNTrds1800[i]   = sumNTrds1800[i-1]   + nTrdsI[i];

		sumTrdPrc3600[i]  = sumTrdPrc3600[i-1]  + sumTrdPrcI[i];
		sumNTrds3600[i]   = sumNTrds3600[i-1]   + nTrdsI[i];

		sumTrdPrcD[i]  = sumTrdPrcD[i-1]  + sumTrdPrcI[i];
		sumNTrdsD[i]   = sumNTrdsD[i-1]   + nTrdsI[i];

	}
	for(int i=L5+1;i<=L15;i++)
	{
		sumTrdPrc300[i]  = sumTrdPrc300[i-1]  + sumTrdPrcI[i]- sumTrdPrcI[i-L5];
		sumNTrds300[i]   = sumNTrds300[i-1]   + nTrdsI[i]- nTrdsI[i-L5];

		sumTrdPrc900[i]  = sumTrdPrc900[i-1]  + sumTrdPrcI[i];
		sumNTrds900[i]   = sumNTrds900[i-1]   + nTrdsI[i];

		sumTrdPrc1800[i]  = sumTrdPrc1800[i-1]  + sumTrdPrcI[i];
		sumNTrds1800[i]   = sumNTrds1800[i-1]   + nTrdsI[i];

		sumTrdPrc3600[i]  = sumTrdPrc3600[i-1]  + sumTrdPrcI[i];
		sumNTrds3600[i]   = sumNTrds3600[i-1]   + nTrdsI[i];

		sumTrdPrcD[i]  = sumTrdPrcD[i-1]  + sumTrdPrcI[i];
		sumNTrdsD[i]   = sumNTrdsD[i-1]   + nTrdsI[i];

	}
	for(int i=L15+1;i<=L30;i++)
	{
		sumTrdPrc300[i]  = sumTrdPrc300[i-1]  + sumTrdPrcI[i]  - sumTrdPrcI[i-L5];
		sumNTrds300[i]   = sumNTrds300[i-1]   + nTrdsI[i]      - nTrdsI[i-L5];

		sumTrdPrc900[i]  = sumTrdPrc900[i-1]  + sumTrdPrcI[i]  - sumTrdPrcI[i-L15];
		sumNTrds900[i]   = sumNTrds900[i-1]   + nTrdsI[i]      - nTrdsI[i-L15];

		sumTrdPrc1800[i]  = sumTrdPrc1800[i-1]  + sumTrdPrcI[i];
		sumNTrds1800[i]   = sumNTrds1800[i-1]   + nTrdsI[i];

		sumTrdPrc3600[i]  = sumTrdPrc3600[i-1]  + sumTrdPrcI[i];
		sumNTrds3600[i]   = sumNTrds3600[i-1]   + nTrdsI[i];

		sumTrdPrcD[i]  = sumTrdPrcD[i-1]  + sumTrdPrcI[i];
		sumNTrdsD[i]   = sumNTrdsD[i-1]   + nTrdsI[i];
	}
	for(int i=L30+1;i<=L60;i++)
	{
		sumTrdPrc300[i]  = sumTrdPrc300[i-1]  + sumTrdPrcI[i]  - sumTrdPrcI[i-L5];
		sumNTrds300[i]   = sumNTrds300[i-1]   + nTrdsI[i]      - nTrdsI[i-L5];

		sumTrdPrc900[i]  = sumTrdPrc900[i-1]  + sumTrdPrcI[i]  - sumTrdPrcI[i-L15];
		sumNTrds900[i]   = sumNTrds900[i-1]   + nTrdsI[i]      - nTrdsI[i-L15];

		sumTrdPrc1800[i]  = sumTrdPrc1800[i-1]  + sumTrdPrcI[i] - sumTrdPrcI[i-L30];
		sumNTrds1800[i]   = sumNTrds1800[i-1]   + nTrdsI[i]- nTrdsI[i-L30];

		sumTrdPrc3600[i]  = sumTrdPrc3600[i-1]  + sumTrdPrcI[i];
		sumNTrds3600[i]   = sumNTrds3600[i-1]   + nTrdsI[i];

		sumTrdPrcD[i]  = sumTrdPrcD[i-1]  + sumTrdPrcI[i];
		sumNTrdsD[i]   = sumNTrdsD[i-1]   + nTrdsI[i];
	}
	for(int i=L60+1;i<gpts;i++)
	{
		sumTrdPrc300[i]  = sumTrdPrc300[i-1]  + sumTrdPrcI[i]  - sumTrdPrcI[i-L5];
		sumNTrds300[i]   = sumNTrds300[i-1]   + nTrdsI[i]      - nTrdsI[i-L5];

		sumTrdPrc900[i]  = sumTrdPrc900[i-1]  + sumTrdPrcI[i]  - sumTrdPrcI[i-L15];
		sumNTrds900[i]   = sumNTrds900[i-1]   + nTrdsI[i]      - nTrdsI[i-L15];

		sumTrdPrc1800[i]  = sumTrdPrc1800[i-1]  + sumTrdPrcI[i] - sumTrdPrcI[i-L30];
		sumNTrds1800[i]   = sumNTrds1800[i-1]   + nTrdsI[i]- nTrdsI[i-L30];

		sumTrdPrc3600[i]  = sumTrdPrc3600[i-1]  + sumTrdPrcI[i]- sumTrdPrcI[i-L60];
		sumNTrds3600[i]   = sumNTrds3600[i-1]   + nTrdsI[i]- nTrdsI[i-L60];

		sumTrdPrcD[i]  = sumTrdPrcD[i-1]  + sumTrdPrcI[i];
		sumNTrdsD[i]   = sumNTrdsD[i-1]   + nTrdsI[i];
	}

	for(int i=1;i<gpts;i++)
	{
		if(sumNTrds300[i]>0)
			sumTrdPrc300[i]  /= sumNTrds300[i];	
		if(sumNTrds900[i]>0)
			sumTrdPrc900[i]  /= sumNTrds900[i];
		if(sumNTrds1800[i]>0)
			sumTrdPrc1800[i]  /= sumNTrds1800[i];
		if(sumNTrds3600[i]>0)
			sumTrdPrc3600[i]  /= sumNTrds3600[i];
		if(sumNTrdsD[i] > 0)
			sumTrdPrcD[i]  /= sumNTrdsD[i];
	}

	for(int i=L5;i<gpts;i++)
	{	
		if(sumNTrds300[i]>9 && sumTrdPrcD[i] > 0 )
			sI[i].bollinger300 = sumTrdPrc300[i]/sumTrdPrcD[i] - 1;
	}
	for(int i=L15;i<gpts;i++)
	{	
		if(sumNTrds900[i]>9 && sumTrdPrcD[i] > 0 )
			sI[i].bollinger900 = sumTrdPrc900[i]/sumTrdPrcD[i] - 1;
	}
	for(int i=L30;i<gpts;i++)
	{	
		if(sumNTrds1800[i]>9 && sumTrdPrcD[i] > 0 )
			sI[i].bollinger1800 = sumTrdPrc1800[i]/sumTrdPrcD[i] - 1;
	}
	for(int i=L60;i<gpts;i++)
	{	
		if(sumNTrds3600[i]>9 && sumTrdPrcD[i] > 0 )
			sI[i].bollinger3600 = sumTrdPrc3600[i]/sumTrdPrcD[i] - 1;
	}
	return;
}

void SigC::getETFRets(Exchange ex, ReturnData *etfTrades, int nEtfTrades)
{
	if(nEtfTrades != 4680)
		return;
	
	vector<double> uret;
	uret.resize(nEtfTrades);
	for(int w=0;w<nEtfTrades;w++)
		uret[w]=etfTrades[w].ret;

	int L5s = 1; 
	int L15s = 3;
	int L30s = 6;
	int L60s = 12;
	int L120s = 24;
	int L300s = 60;
	int L600s = 120;
	
	// calculate lagged rets
	int ke=0,ks=0;
	for(int i=1; i<gpts; i++)
	{
		ke=6*i-1;

		ks=max(ke-L5s,0);
		if(1+uret[ks] > 0.001)
			sI[i].etfret5 = BASIS_PTS* ( (1+uret[ke])/(1+uret[ks]) - 1 );
	
		ks=max(ke-L15s,0);
		if(1+uret[ks] > 0.001)
			sI[i].etfret15 = BASIS_PTS* ( (1+uret[ke])/(1+uret[ks]) - 1 );
	
		ks=max(ke-L30s,0);
		if(1+uret[ks] > 0.001)
			sI[i].etfret30 = BASIS_PTS* ( (1+uret[ke])/(1+uret[ks]) - 1 );

		ks=max(ke-L60s,0);
		if(1+uret[ks] > 0.001)
			sI[i].etfret60 = BASIS_PTS* ( (1+uret[ke])/(1+uret[ks]) - 1 );

		ks=max(ke-L120s,0);
		if(1+uret[ks] > 0.001)
			sI[i].etfret120 = BASIS_PTS* ( (1+uret[ke])/(1+uret[ks]) - 1 );

		ks=max(ke-L300s,0);
		if(1+uret[ks] > 0.001)
			sI[i].etfret300 = BASIS_PTS* ( (1+uret[ke])/(1+uret[ks]) - 1 );

		ks=max(ke-L600s,0);
		if(1+uret[ks] > 0.001)
			sI[i].etfret600 = BASIS_PTS* ( (1+uret[ke])/(1+uret[ks]) - 1 );
	}

	return;
}

void SigC::getNewsQutSI(Exchange &ex, QuoteBinInfo *quotes, int nQuotes)
{
//	int openMsecs=ex.OpenTime().Days()*86400000;
//	int closeMsecs=ex.CloseTime().Days()*86400000;
//
//	int L1=60/GRID_INTERVAL,L5=300/GRID_INTERVAL,L10=600/GRID_INTERVAL,L20= 1200/GRID_INTERVAL;
//	int L40=2400/GRID_INTERVAL,L80=4800/GRID_INTERVAL;
//
//	int Lp5   =30/GRID_INTERVAL;
//	int L2    =120/GRID_INTERVAL;
//
//	int timeIdx = 0;
//	// skip over quotes that occur before the open
//	int startMS = -61000; 
//	while ( (quotes[timeIdx].msecs-openMsecs)*0.001 <= startMS )
//	{
//		++timeIdx;
//		if (timeIdx >= nQuotes ) break;
//	}
////
//	// loop through all the grid points
//	int newQuotes;
//
//	vector<double> newsIdx;
//	newsIdx.resize(gpts);
//
//	double totNewsIdx=0;
//	double relevanceCutOff = .75; // .75;
//	int nENews = 0;
//	int nNews = 0;
//	for(int i=1; i<gpts; i++)
//	{
//		newQuotes = 0;
//		while((timeIdx<nQuotes) && ((quotes[timeIdx].msecs-openMsecs)*0.001<i*GRID_INTERVAL)) 
//		{
//			// check relevance 
//			float rel = float(int(quotes[timeIdx].bidEx))/100;
//			int cat = int(quotes[timeIdx].askEx);
//		
//			if(	rel	>= relevanceCutOff )
//			{
//				++newQuotes;
//				totNewsIdx += rel * (quotes[timeIdx].bidSize - 50);
//				++nNews;
//				if(cat >= 66 && cat <= 68)
//					++nENews;
//			}
//			++timeIdx;
//		}
//		// two possibilities: no quotes in interval, or some quotes
//		if (newQuotes == 0)
//		{
//			newsIdx[i]=newsIdx[i-1];
//		}
//		else if (timeIdx <= nQuotes) 
//		{
//			newsIdx[i] = totNewsIdx;
//		}
//
//		sI[i].newsIdx = newsIdx[i];
//		sI[i].isENews = nENews; 
//		sI[i].isNews = nNews;
//		cout <<  newsIdx[i] << "\t"; 
//	
//		int K;
//		int K1;
//		if(sI[i].validq > 0)
//		{
//			K=K1=max(i-Lp5,0);
//			K=max(K,firstQtGpt);
//			if(i > K && K >= firstQtGpt && sI[K].validq)
//				sI[i].sigNews[0]  = (newsIdx[i] - newsIdx[K]);
//
//			K=max(i-L1,0);
//			K=max(K,firstQtGpt);
//			if(i > K && K > firstQtGpt && sI[K].validq)
//				sI[i].sigNews[1]  = (newsIdx[i] - newsIdx[K]);
//
//			K=max(i-L2,0);
//			K=max(K,firstQtGpt);
//			if(i > K && K > firstQtGpt && sI[K].validq)
//				sI[i].sigNews[2] = (newsIdx[i] - newsIdx[K]);
//
//			K=max(i-L5,0);
//			K=max(K,firstQtGpt);
//			if(i > K && K > firstQtGpt && sI[K].validq)
//				sI[i].sigNews[3] = (newsIdx[i] - newsIdx[K]);
//
//			K=max(i-L10,0);
//			K=max(K,firstQtGpt);
//			if(i > K && K > firstQtGpt && sI[K].validq)
//				sI[i].sigNews[4] = (newsIdx[i] - newsIdx[K]);
//
//			K=max(i-L20,0);
//			K=max(K,firstQtGpt);
//			if(i > K && K > firstQtGpt && sI[K].validq)
//				sI[i].sigNews[5] = (newsIdx[i] - newsIdx[K]);
//	
//			K=max(i-L40,0);
//			K=max(K,firstQtGpt);
//			if(i > K && K > firstQtGpt && sI[K].validq)
//				sI[i].sigNews[6] = (newsIdx[i] - newsIdx[K]);
//						
//			K=max(i-L80,0);
//			K=max(K,firstQtGpt);
//			if(i > K && K > firstQtGpt && sI[K].validq)
//				sI[i].sigNews[7] = (newsIdx[i] - newsIdx[K]);
//		}
//
//	}
//	 
	return;	
}

void SigC::getMOCQutSI(Exchange &ex, QuoteBinInfo *quotes, int nQuotes)
{
	//int openMsecs=ex.OpenTime().Days()*86400000;
	//int closeMsecs=ex.CloseTime().Days()*86400000;

	//int timeIdx = 0;
	//int startMS = 0; 
	//while ( (quotes[timeIdx].msecs-openMsecs)*0.001 <= startMS )
	//{
	//	++timeIdx;
	//	if (timeIdx >= nQuotes ) break;
	//}

	//// loop through all the grid points
	//int isMOC = 0;
	//int bidSize = 0;
	//int askSize = 0;
	//int firsti = 0;
	//for(int i=1; i<gpts; i++)
	//{
	//	while( (timeIdx<nQuotes) && ((quotes[timeIdx].msecs-openMsecs)*0.001<i*GRID_INTERVAL) && !isMOC) 
	//	{
	//		bidSize = int(quotes[timeIdx].bidSize);
	//		askSize = int(quotes[timeIdx].askSize);
	//		if(askSize + bidSize)
	//		{
	//			isMOC = 1;
	//			firsti = i;
	//			sI[i].mocSig = bidSize+askSize;
	//			if(askSize > 0)
	//				sI[i].mocSig *= -1;
	//			if(avgdlyvolume>0)
	//				sI[i].mocSig /= avgdlyvolume;
	//			else
	//				sI[i].mocSig = 0; 
	//		}
	//		++timeIdx;
	//	}
	//	// two possibilities: no quotes in interval, or some quotes
	//	if (isMOC == 0)
	//	{
	//		sI[i].mocSig =0;
	//	}
	//	else if (timeIdx <= nQuotes) 
	//	{
	//		sI[i].mocSig = sI[firsti].mocSig;
	//	}
	//
	//}
	// 
	return;	
}

void SigC::getQutSI(Exchange ex, QuoteBinInfo *quotes, int nQuotes)
{
 	int openMsecs=ex.OpenTime().Days()*86400000;
//	int closeMsecs=ex.CloseTime().Days()*86400000;
	//HK Adjust because of change in open
	string tmp; 
	tmp = ex.Label();
	if(tmp == "HK" && date < 20110307)
	{
		openMsecs += 1800000;
	}

	int ** mba = 0;
	int n=4;
	mba = imatcalloc(n,gpts);
	
	int L1=60/GRID_INTERVAL,L5=300/GRID_INTERVAL,L10=600/GRID_INTERVAL,L20= 1200/GRID_INTERVAL;
	int L40=2400/GRID_INTERVAL,L80=4800/GRID_INTERVAL;
	int nInts = MAX_QTMAX_LAG/ GRID_INTERVAL;  // should be integer divison
	int dT = MAX_QTMAX_LAG % GRID_INTERVAL;  // we need to keep track of this so that we can get the 
	// maximum in the last 200 seconds or whatever MAX_QTMAX lag is; the problem is that 200 is not evenly divisible by 30

	// integer
	int Lp5   =30/GRID_INTERVAL;
	int L2    =120/GRID_INTERVAL;

	int nInts2 = MAX_QTMAX_LAG2/GRID_INTERVAL;  // should be integer divison
	int dT2 = MAX_QTMAX_LAG2 % GRID_INTERVAL;  // we need to keep track of this so that we can get the 

	int timeIdx = 0;
	// skip over quotes that occur before the open
	while ( (quotes[timeIdx].msecs-openMsecs)*0.001 <= 0 )
	{
		++timeIdx;
		if (timeIdx >= nQuotes ) break;
	}
	int firstPosIdx = timeIdx;

	// loop through all the grid points
	int newQuotes;
	int maxBid, maxAsk;
	int dmaxBid, dmaxAsk;  // the max bid and max ask in the preceeding fifty seconds; need when gridstep < TMSP_MAX_QTMAX_LAG

	vector<double> midm5;
	vector<double> sprdm5;
	vector<int> validm5;
	midm5.resize(gpts);
	sprdm5.resize(gpts);
	validm5.resize(gpts);

	vector<double> midm15;
	vector<double> sprdm15;
	vector<int> validm15;
	midm15.resize(gpts);
	sprdm15.resize(gpts);
	validm15.resize(gpts);

//	spread prediction variables (ms = millisecond; s = second)  
//	vector<double> sprd100ms;
//	vector<int> valid100ms;
//	sprd100ms.resize(gpts);
//	valid100ms.resize(gpts);

	//vector<double> midmp5;
	//midmp5.resize(gpts);
	//vector<double> sprd500ms;
	//vector<int> valid500ms;
	//sprd500ms.resize(gpts);
	//valid500ms.resize(gpts);

	//vector<double> midm1;
	//midm1.resize(gpts);
	//vector<double> sprd1;
	//vector<int> valid1;
	//sprd1.resize(gpts);
	//valid1.resize(gpts);

	//vector<double> sprd2;
	//vector<int> valid2;
	//sprd2.resize(gpts);
	//valid2.resize(gpts);

	//vector<double> sprd10;
	//vector<int> valid10;
	//sprd10.resize(gpts);
	//valid10.resize(gpts);

	//vector<int> valid20;
	//valid20.resize(gpts);

	//vector<int> valid28;
	//valid28.resize(gpts);

	//vector<double> midm29;
	//midm29.resize(gpts);
	//vector<int> valid29;
	//valid29.resize(gpts);

	//vector<int> valid29500;
	//valid29500.resize(gpts);

	//vector<int> valid29900;
	//valid29900.resize(gpts);

	int checkFirstQt=1;
	for(int i=1; i<gpts; i++)
	{
		newQuotes = 0;
		maxBid = maxAsk = 0;
		dmaxBid = dmaxAsk =0;
		int timeIdxm5 = timeIdx;
		int timeIdxm15 = timeIdx;
		//// srpd prediction
		//int timeIdxm100ms = timeIdx;
		//int timeIdxm500ms = timeIdx;
		//int timeIdxm1 = timeIdx;
		//int timeIdxm2 = timeIdx;
		//int timeIdxm10 = timeIdx;

		//// for sprd targets 
		//int timeIdxm20 = timeIdx;
		//int timeIdxm28 = timeIdx;
		//int timeIdxm29 = timeIdx;
		//int timeIdxm29p5 = timeIdx;
		//int timeIdxm29p9 = timeIdx;

		while((timeIdx<nQuotes) && ((quotes[timeIdx].msecs-openMsecs)*0.001<i*GRID_INTERVAL)) 
		{
			++newQuotes;
			if(checkFirstQt)
			{
				if (quotes[timeIdx].ask > 0 && quotes[timeIdx].bid > 0 )
				{
					float midqt = .5*(quotes[timeIdx].ask+quotes[timeIdx].bid);
					float sprd = BASIS_PTS * (quotes[timeIdx].ask-quotes[timeIdx].bid)/midqt;
					if(sprd <= SKIP_QT && sprd >= 0) // require a reasonably tight spread
					{
						firstMidQt=.5*(quotes[timeIdx].ask+quotes[timeIdx].bid);
						firstQtGpt=i;
						checkFirstQt=0;
						sprdOpen=sprd;
						firstMidSprd = quotes[timeIdx].ask-quotes[timeIdx].bid; 
					}
				}
			}

			if( (quotes[timeIdx].msecs-openMsecs)*0.001 >= i * GRID_INTERVAL - MAX_QTMAX_LAG) 
			{
				if (quotes[timeIdx].bidSize > maxBid ) maxBid = quotes[timeIdx].bidSize;
				if (quotes[timeIdx].askSize > maxAsk ) maxAsk = quotes[timeIdx].askSize;			
				if( (quotes[timeIdx].msecs-openMsecs)*0.001 >= i * GRID_INTERVAL - dT ) 
				{
					if (quotes[timeIdx].bidSize > dmaxBid ) dmaxBid = quotes[timeIdx].bidSize;
					if (quotes[timeIdx].askSize > dmaxAsk ) dmaxAsk = quotes[timeIdx].askSize;
				}
			}

			if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 5)
				++timeIdxm5;
			if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 15)
				++timeIdxm15;
			
			//// for sprd
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - .1)
			//	++timeIdxm100ms;
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - .5)
			//	++timeIdxm500ms;
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 1)
			//	++timeIdxm1;
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 2)
			//	++timeIdxm2;
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 10)
			//	++timeIdxm10;
			//
			//// for sprd targets 
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 20)
			//	++timeIdxm20;
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 28)
			//	++timeIdxm28;
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 29)
			//	++timeIdxm29;
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 29.5)
			//	++timeIdxm29p5;
			//if((quotes[timeIdx].msecs-openMsecs)*0.001 < i * GRID_INTERVAL - 29.9)
			//	++timeIdxm29p9;

			++timeIdx;
		}
		// two possibilities: no quotes in interval, or some quotes
		if (newQuotes == 0)
		{
			sI[i].mqut = sI[i-1].mqut;
			sI[i].sprd = sI[i-1].sprd;
			sI[i].sprdCents = sI[i-1].sprdCents;

			sI[i].bid = sI[i-1].bid;
			sI[i].ask = sI[i-1].ask;

			sI[i].bsize = sI[i-1].bsize;
			sI[i].asize = sI[i-1].asize;

			sI[i].tsinceq = sI[i-1].tsinceq + GRID_INTERVAL*1000;
			sI[i].tlastq = sI[i-1].tlastq;
			sI[i].validq = sI[i-1].validq;

			// FEN LAGGED BOOK
			float tmpQI = 0;
			if(sI[i].validq)
				tmpQI = (sI[i-1].bsize - sI[i-1].asize)/(sI[i-1].bsize + sI[i-1].asize);
			sI[i].qIlag5 = tmpQI; 
			sI[i].qIlag15 = tmpQI; 
		 
			midm5[i]=sI[i].mqut;
			sprdm5[i]=sI[i].sprd;
			validm5[i]=sI[i].validq;

			midm15[i]=sI[i].mqut;
			sprdm15[i]=sI[i].sprd;
			validm15[i]=sI[i].validq;

			// sprd stuff 
//			sprd100ms[i]=sI[i].ask - sI[i].bid;
//			valid100ms[i]=sI[i].validq;

//			midmp5[i]=sI[i].mqut;
//			sprd500ms[i]=sI[i].ask - sI[i].bid;
//			valid500ms[i]=sI[i].validq;

//			midm1[i]=sI[i].mqut;
//			sprd1[i]=sI[i].ask - sI[i].bid;
//			valid1[i]=sI[i].validq;

//			sprd2[i]=sI[i].ask - sI[i].bid;
//			valid2[i]=sI[i].validq;

//			sprd10[i]=sI[i].ask - sI[i].bid;
//			valid10[i]=sI[i].validq;

//			sI[i].sprdCentsLag20 = sI[i].ask - sI[i].bid;
//			valid20[i]=sI[i].validq;
			
//			sI[i].sprdCentsLag28 =sI[i].ask - sI[i].bid;
//			valid28[i]=sI[i].validq;

//			midm29[i]=sI[i].mqut;
//			sI[i].sprdCentsLag29 =sI[i].ask - sI[i].bid;
//			valid29[i]=sI[i].validq;
			
//			sI[i].sprdCentsLag29p5 = sI[i].ask - sI[i].bid;
//			valid29500[i]=sI[i].validq;
			
//			sI[i].sprdCentsLag29p9  = sI[i].ask - sI[i].bid;
//			valid29900[i]=sI[i].validq;
		}
		else if (timeIdx <= nQuotes) 
		{
			sI[i].mqut = .5 * (quotes[timeIdx-1].ask + quotes[timeIdx-1].bid);
						
			if(sI[i].mqut > 0)
				sI[i].sprd = BASIS_PTS * (quotes[timeIdx-1].ask-quotes[timeIdx-1].bid)/sI[i].mqut;

			sI[i].ask = quotes[timeIdx-1].ask;
			sI[i].bid = quotes[timeIdx-1].bid;

			sI[i].sprdCents = sI[i].ask-sI[i].bid;
			
			sI[i].bsize = quotes[timeIdx-1].bidSize;
			sI[i].asize = quotes[timeIdx-1].askSize;
		
			sI[i].tsinceq =	i * GRID_INTERVAL *1000 - (quotes[timeIdx-1].msecs-openMsecs);
			sI[i].tlastq = (quotes[timeIdx-1].msecs-openMsecs);
			sI[i].validq = 1;

			midm5[i]=sI[i-1].mqut;
			validm5[i] = sI[i-1].validq;
			if(timeIdxm5>0 && (timeIdxm5 > firstPosIdx) )
			{
				validm5[i] = 1;
				int tmpTIdx = timeIdxm5-1;
				midm5[i]=.5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);
				if(midm5[i] > 0)
					sprdm5[i] = BASIS_PTS * (quotes[tmpTIdx].ask-quotes[tmpTIdx].bid)/midm5[i];
				if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
					validm5[i] = 0;
				if( fabs(sprdm5[i]) > SKIP_QT || midm5[i] <= MIN_PRICE || firstMidQt == 0)  // spread needs to be narrow and price needs to be positive 
					validm5[i] = 0;
				//FEN LAGGED QI
				if(validm5[i])
					sI[i].qIlag5 = float((quotes[tmpTIdx].bidSize - quotes[tmpTIdx].askSize))/(quotes[tmpTIdx].bidSize + quotes[tmpTIdx].askSize);

			}
			midm15[i]=sI[i-1].mqut;
			validm15[i] = sI[i-1].validq;
			if(timeIdxm15>0 && (timeIdxm15 > firstPosIdx) )
			{
				validm15[i] = 1;
				midm15[i]=.5 * (quotes[timeIdxm15-1].ask + quotes[timeIdxm15-1].bid);
				if(midm15[i] > 0)
					sprdm15[i] = BASIS_PTS * (quotes[timeIdxm15-1].ask-quotes[timeIdxm15-1].bid)/midm15[i];
				if( (quotes[timeIdxm15-1].bidSize <= 0 || quotes[timeIdxm15-1].askSize <= 0)   )    
					validm15[i] = 0;
				if( fabs(sprdm15[i]) > SKIP_QT || midm15[i] <= MIN_PRICE || firstMidQt == 0)  // spread needs to be narrow and price needs to be positive 
					validm15[i] = 0;
				//FEN LAGGED QI
				if(validm15[i])
					sI[i].qIlag15 = float((quotes[timeIdxm15-1].bidSize - quotes[timeIdxm15-1].askSize))/(quotes[timeIdxm15-1].bidSize + quotes[timeIdxm15-1].askSize);
			}
			// sprd inputs
			//valid100ms[i] = sI[i-1].validq;
			//sprd100ms[i] = sI[i-1].sprdCents;
			//if(timeIdxm100ms>0)
			//{
			//	valid100ms[i] = 1;
			//	int tmpTIdx = timeIdxm100ms-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);

			//	sprd100ms[i] = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sprd100ms[i]/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid100ms[i] = 0;

			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid100ms[i] = 0;
			//}
			//midmp5[i]=sI[i-1].mqut;		
			//valid500ms[i] = sI[i-1].validq;
			//sprd500ms[i] = sI[i-1].sprdCents;
			//if(timeIdxm500ms>0)
			//{
			//	valid500ms[i] = 1;
			//	int tmpTIdx = timeIdxm500ms-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);
			//	midmp5[i] = tmpMid; 

			//	sprd500ms[i] = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sprd500ms[i]/tmpMid;
			//
			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid500ms[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid500ms[i] = 0;
			//}
			//midm1[i]=sI[i-1].mqut;	
			//valid1[i] = sI[i-1].validq;
			//sprd1[i] = sI[i-1].sprdCents;
			//if(timeIdxm1>0)
			//{
			//	valid1[i] = 1;
			//	int tmpTIdx = timeIdxm1-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);
			//	midm1[i]=tmpMid;

			//	sprd1[i] = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sprd1[i]/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid1[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid1[i] = 0;
			//}
//			valid2[i] = sI[i-1].validq;
//			sprd2[i] = sI[i-1].sprdCents;
			//if(timeIdxm2>0)
			//{
			//	valid2[i] = 1;
			//	int tmpTIdx = timeIdxm2-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);

			//	sprd2[i] = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sprd2[i]/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid2[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid2[i] = 0;
			//}
//			valid10[i] = sI[i-1].validq;
//			sprd10[i] = sI[i-1].sprdCents;
//			if(timeIdxm10>0)
			//{
			//	valid10[i] = 1;
			//	int tmpTIdx = timeIdxm10-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);

			//	sprd10[i] = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sprd10[i]/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid10[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid10[i] = 0;
			//}

			// sprd target info 
			//valid20[i] = sI[i-1].validq;
			//sI[i].sprdCentsLag20 = sI[i-1].sprdCents;
			//if(timeIdxm20>0)
			//{
			//	valid20[i] = 1;
			//	int tmpTIdx = timeIdxm20-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);

			//	sI[i].sprdCentsLag20 = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sI[i].sprdCentsLag20/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid20[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid20[i] = 0;
			//}
			//valid28[i] = sI[i-1].validq;
			//sI[i].sprdCentsLag28 = sI[i-1].sprdCents;
			//if(timeIdxm28>0)
			//{
			//	valid28[i] = 1;
			//	int tmpTIdx = timeIdxm28-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);

			//	sI[i].sprdCentsLag28 = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sI[i].sprdCentsLag28/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid28[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid28[i] = 0;
			//}
			//midm29[i] = sI[i-1].mqut;
			//valid29[i] = sI[i-1].validq;
			//sI[i].sprdCentsLag29 = sI[i-1].sprdCents;
			//if(timeIdxm29>0)
			//{
			//	valid29[i] = 1;
			//	int tmpTIdx = timeIdxm29-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);
			//	midm29[i] = tmpMid;

			//	sI[i].sprdCentsLag29 = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sI[i].sprdCentsLag29/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid29[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid29[i] = 0;
			//}
			//valid29500[i] = sI[i-1].validq;
			//sI[i].sprdCentsLag29p5 = sI[i-1].sprdCents;
			//if(timeIdxm29p5>0)
			//{
			//	valid29500[i] = 1;
			//	int tmpTIdx = timeIdxm29p5-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);

			//	sI[i].sprdCentsLag29p5 = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sI[i].sprdCentsLag29p5/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid29500[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid29500[i] = 0;
			//}
			//valid29900[i] = sI[i-1].validq;
			//sI[i].sprdCentsLag29p9 = sI[i-1].sprdCents;
			//if(timeIdxm29p9>0)
			//{
			//	valid29900[i] = 1;
			//	int tmpTIdx = timeIdxm29p9-1;
			//	float tmpSprd = 1000;
			//	float tmpMid = .5 * (quotes[tmpTIdx].ask + quotes[tmpTIdx].bid);

			//	sI[i].sprdCentsLag29p9 = quotes[tmpTIdx].ask-quotes[tmpTIdx].bid;
			//	if(tmpMid > 0)
			//		tmpSprd = BASIS_PTS*sI[i].sprdCentsLag29p9/tmpMid;

			//	if( (quotes[tmpTIdx].bidSize <= 0 || quotes[tmpTIdx].askSize <= 0)   )    
			//		valid29900[i] = 0;
			//	if(fabs(tmpSprd) > SKIP_QT || firstMidQt == 0 || tmpMid <= MIN_PRICE)  // spread needs to be narrow and price needs to be positive 
			//		valid29900[i] = 0;
			//}
		}

		mba[0][i]=maxBid;
		mba[1][i]=maxAsk;
		mba[2][i]=dmaxBid;
		mba[3][i]=dmaxAsk;
	
		if( (sI[i].bsize <= 0 || sI[i].asize <= 0)   )    // 4/25/2005
			sI[i].validq = 0;
		if( fabs(sI[i].sprd) > SKIP_QT || sI[i].mqut <= MIN_PRICE || firstMidQt == 0)  // spread needs to be narrow and price needs to be positive 
			sI[i].validq = 0;
	
		int K;
		int K1;
		if(sI[i].validq > 0)
		{
//			if(i >= firstQtGpt && valid500ms[i])
//				sI[i].mretp5  = BASIS_PTS * (sI[i].mqut/midmp5[i] - 1);

//			if(i >= firstQtGpt && valid1[i])
//				sI[i].mret1  = BASIS_PTS * (sI[i].mqut/midm1[i] - 1);

			if(i >= firstQtGpt && validm5[i])
				sI[i].mret5  = BASIS_PTS * (sI[i].mqut/midm5[i] - 1);

			if(i >= firstQtGpt && validm15[i])
				sI[i].mret15  = BASIS_PTS * (sI[i].mqut/midm15[i] - 1);

			// sprd 
//			if(i >= firstQtGpt && valid100ms[i])
//				sI[i].sprdDiff100ms  = sI[i].sprdCents - sprd100ms[i];
//			if(i >= firstQtGpt && valid500ms[i])
//				sI[i].sprdDiff500ms  = sI[i].sprdCents - sprd500ms[i];
//			if(i >= firstQtGpt && valid1[i])
//				sI[i].sprdDiff1  = sI[i].sprdCents - sprd1[i];
//			if(i >= firstQtGpt && valid2[i])
//				sI[i].sprdDiff2  = sI[i].sprdCents - sprd2[i];
//			if(i >= firstQtGpt && valid10[i])
//				sI[i].sprdDiff10  = sI[i].sprdCents - sprd10[i];

			// sprd target
			{
//				if(i-1 >= firstQtGpt && valid29900[i] && sI[i-1].validq)
//					sI[i-1].sprdTar100  = sI[i].sprdCentsLag29p9 - sI[i-1].sprdCents;

//				if(i-1 >= firstQtGpt && valid29500[i] && sI[i-1].validq)
//					sI[i-1].sprdTar500  = sI[i].sprdCentsLag29p5 - sI[i-1].sprdCents;

				//if(i-1 >= firstQtGpt && valid29[i] && sI[i-1].validq)
				//{
				//	sI[i-1].sprdTar1  = sI[i].sprdCentsLag29 - sI[i-1].sprdCents;
				//	if( sI[i-1].mqut != 0)
				//		sI[i-1].target1sec  = BASIS_PTS * (midm29[i] - sI[i-1].mqut)/sI[i-1].mqut;
				//}
				//if(i-1 >= firstQtGpt && valid28[i] && sI[i-1].validq)
				//	sI[i-1].sprdTar2  = sI[i].sprdCentsLag28 - sI[i-1].sprdCents;

				//if(i-1 >= firstQtGpt && valid20[i] && sI[i-1].validq)
				//	sI[i-1].sprdTar10  = sI[i].sprdCentsLag20 - sI[i-1].sprdCents;
			}

			K=K1=max(i-Lp5,0);
			K=max(K,firstQtGpt);
			if(i > K && K >= firstQtGpt && sI[K].validq)
			{
				sI[i].mret30  = BASIS_PTS * (sI[i].mqut/sI[K].mqut - 1);
				sI[i].qIlag30 = float((sI[K].bsize - sI[K].asize))/(sI[K].bsize + sI[K].asize);
			}

			K=max(i-L1,0);
			K=max(K,firstQtGpt);
			if(i > K && K > firstQtGpt && sI[K].validq)
			{
				sI[i].mret60  = BASIS_PTS * (sI[i].mqut/sI[K].mqut - 1);
				sI[i].sprdDiff60  = sI[i].sprdCents - sI[K].sprdCents;
				sI[i].qIlag60 = float(sI[K].bsize - sI[K].asize)/(sI[K].bsize + sI[K].asize);
			}
			else if(i > K && K == firstQtGpt)
			{
				sI[i].mret60  = BASIS_PTS * (sI[i].mqut/firstMidQt - 1);
				sI[i].sprdDiff60  = sI[i].sprdCents - firstMidSprd;			
			}

			// FEN MEAN SIG
			sI[i].qImeanLag = .25*(sI[i].qIlag60 + sI[i].qIlag30 + sI[i].qIlag15 + sI[i].qIlag5);

			K=max(i-L2,0);
			K=max(K,firstQtGpt);
			if(i > K && K > firstQtGpt && sI[K].validq)
				sI[i].mret120 = BASIS_PTS * (sI[i].mqut/sI[K].mqut - 1);
			else if(i > K && K == firstQtGpt)
				sI[i].mret120  = BASIS_PTS * (sI[i].mqut/firstMidQt - 1);	

			K=max(i-L5,0);
			K=max(K,firstQtGpt);
			if(i > K && K > firstQtGpt && sI[K].validq)
			{
				sI[i].mret300 = BASIS_PTS * (sI[i].mqut/sI[K].mqut - 1);
				sI[i].sprdDiff300  = sI[i].sprdCents - sI[K].sprdCents;			
			}
			else if(i > K && K == firstQtGpt)
			{
				sI[i].mret300  = BASIS_PTS * (sI[i].mqut/firstMidQt - 1);
				sI[i].sprdDiff300  = sI[i].sprdCents - firstMidSprd;	
			}

			K=max(i-L10,0);
			K=max(K,firstQtGpt);
			if(i > K && K > firstQtGpt && sI[K].validq)
				sI[i].mret600 = BASIS_PTS * (sI[i].mqut/sI[K].mqut - 1);
			else if(i > K && K == firstQtGpt)
				sI[i].mret600  = BASIS_PTS * (sI[i].mqut/firstMidQt - 1);

			K=max(i-L20,0);
			K=max(K,firstQtGpt);
			if(i > K && K > firstQtGpt && sI[K].validq)
				sI[i].mret1200 = BASIS_PTS * (sI[i].mqut/sI[K].mqut - 1);
			else if(i > K && K == firstQtGpt)
				sI[i].mret1200  = BASIS_PTS * (sI[i].mqut/firstMidQt - 1);
		
			K=max(i-L40,0);
			K=max(K,firstQtGpt);
			if(i > K && K > firstQtGpt && sI[K].validq)
				sI[i].mret2400 = BASIS_PTS * (sI[i].mqut/sI[K].mqut - 1);
			else if(i > K && K == firstQtGpt)
				sI[i].mret2400  = BASIS_PTS * (sI[i].mqut/firstMidQt - 1);
						
			K=max(i-L80,0);
			K=max(K,firstQtGpt);
			if(i > K && K > firstQtGpt && sI[K].validq)
				sI[i].mret4800 = BASIS_PTS * (sI[i].mqut/sI[K].mqut - 1);
			else if(i > K && K == firstQtGpt)
				sI[i].mret4800  = BASIS_PTS * (sI[i].mqut/firstMidQt - 1);
			
		}
// 20121126 : Jedong proposes dropping this restriction
		//EXPER 
//		if ( fabs(sI[i].mret60) > OM_MAX_RET )  
//			sI[i].validq = 0;
	}
	 
	// finally, need to get the max in the interval
	int maxa,maxb;
	int endj,j;
	int maxa2,maxb2;
	int endj2;
	for(int i=1; i<gpts; i++)
	{
		endj = min(nInts, i); 
		maxb=mba[2][i-endj];
		maxa=mba[3][i-endj];

		endj2 = min(nInts2, i); 
		maxb2=0;
		maxa2=0; // because dT2 = 0

		for(j=0;j<endj;j++)
		{
			if(mba[0][i-j] > maxb)
				maxb = mba[0][i-j];
			if(mba[1][i-j] > maxa)
				maxa = mba[1][i-j];	
		}	
		for(j=0;j<endj2;j++)
		{
			if(mba[0][i-j] > maxb2)
				maxb2 = mba[0][i-j];
			if(mba[1][i-j] > maxa2)
				maxa2 = mba[1][i-j];	
		}	
		sI[i].maxbsize = maxb;
		sI[i].maxasize = maxa;
		sI[i].maxbsize2 = maxb2;
		sI[i].maxasize2 = maxa2;
	}
		
	imatfree(mba,n); 
	return;
}

void SigC::allocSI(int gPts, int n1Sec)
{
	gpts=gPts;
	n1sec=n1Sec;
	sI = new StateInfo[gpts];
	initSig();	
}

void SigC::initSig()
{
	ticker = "";
	// don't init smodel or uid or research; these are always assigned and never changed
    date = 0;
	avgdlyvolume = avdlyvolat = medSprd = 0;
	logPrice = logVolu = adjprevclose=logMedSprd=0;

	exchange=0;
	northRST=0;
	northTRD=0;  
	northBP=0;
	hiloQAI=0;
	firstMidQt=0;
	firstQtGpt=0;

	firstMidSprd = 0; 

	prevDayVolume=prevDayVolat=0;
	closeNextCloseRet=0;
	fxRate=1;
	logDolVolu=0;
	logDolPrice=0;
	minTick=_minTickDefault;
	minPriceIncr=_minTickDefault;

	hiloLag1Open = 0;
	hiloLag2Open = 0;
	hiloLag1Rat = 0;
	hiloLag2Rat = 0;
	hiloQAI2 = 0;
	hiLag1 = loLag1 = hiLag2 = loLag2 = 0;

	sprdOpen=0;
	isSecTypeF=0;
	secType="";

	dayok = inUniv = inUnivStChar = 0;

	nOKPts=0; 
	nOKTOBPts=0;
	nOKBkPts=0;

	initSI(); 
	return;
}

void SigC::initSI()
{
	for(int k=0;k<gpts;k++)
	{
		sI[k].time = k*GRID_INTERVAL;
		sI[k].timeFrac = sI[k].time/n1sec;
		sI[k].mqut = sI[k].sprd = 0.;
		sI[k].bid = sI[k].ask = 0 ;
		sI[k].bsize = sI[k].asize = 0 ;
		sI[k].maxbsize = sI[k].maxasize = 0;
		sI[k].maxbsize2 = sI[k].maxasize2 = 0;
		sI[k].absSprd =  0;

		sI[k].mret60 = sI[k].mret300 = sI[k].mret600 = sI[k].mret1200 = 0; // sI[k].onret = 0;
		
		sI[k].mret2400=sI[k].mret4800=0;
		sI[k].mret2400L=sI[k].mret4800L=0;
		sI[k].voluMom600=sI[k].voluMom3600=0;
		sI[k].mretOpen=0;

		sI[k].mretp5 = sI[k].mret1 = sI[k].mret5=sI[k].mret15=sI[k].mret30=sI[k].mret120=0;

		sI[k].etfret5=sI[k].etfret15=sI[k].etfret30=sI[k].etfret60=0;
		sI[k].etfret120=sI[k].etfret300=sI[k].etfret600=0;

		sI[k].quimMax2=0;
		sI[k].intraVoluMom = sI[k].relativeHiLo=0;

		sI[k].mI600=sI[k].mI3600=sI[k].mIIntra=0.;
		sI[k].mI5=sI[k].mI15=sI[k].mI30=sI[k].mI60=sI[k].mI120=sI[k].mI300=0; 

		sI[k].hiloLag1 = sI[k].hiloLag2 = sI[k].hilo900 = 0;
		sI[k].bollinger300 = sI[k].bollinger900 = sI[k].bollinger1800 = sI[k].bollinger3600= 0;

		sI[k].qIlag5 = sI[k].qIlag15 = sI[k].qIlag30 = sI[k].qIlag60 = 0; 
		sI[k].qImeanLag = 0; 

		sI[k].tsinceq = sI[k].tsincet = 0;
		sI[k].ltrade = 0.;
		
		sI[k].tlastq = sI[k].tlastt = 0;
		sI[k].validq = sI[k].validt = 0;
		sI[k].valid = 0;
		sI[k].tobOK=0;
		
		sI[k].target1sec = 0; 
		sI[k].target1 = sI[k].target10 = sI[k].target60 = sI[k].targetF =0;
		sI[k].target10UH = sI[k].target60UH = 0;
		sI[k].target60Intra = 0; 

		sI[k].target1L = sI[k].target10L = sI[k].target60L = 0;
		sI[k].target10LUH = sI[k].target60LUH = 0;

		sI[k].target5 = sI[k].target5UH =0;

		sI[k].target10Err = 0;
		sI[k].targetClose=sI[k].targetNextClose=0;

		// sI[k].sigF = 0.;
		for(int j=0;j<OM_NUM_BASIC_SIG;j++) 
			sI[k].sig1[j]=0.; 
		for(int j=0;j<TM_NUM_BASIC_SIG;j++) 
			sI[k].sig10[j]=0.; //sI[5] = 10 min lagged 10 min; sI[6] = 20 min lagged 20 min; sI[7] = ON
		for(int j=0;j<maxBookSigs;j++) 
			sI[k].sigBook[j]=0.; 

		// sprd signals 
		sI[k].sprdDiff100ms = sI[k].sprdDiff500ms = sI[k].sprdDiff1 = sI[k].sprdDiff2 = 0; 
		sI[k].sprdDiff10 = sI[k].sprdDiff60 = sI[k].sprdDiff300 = 0; 
		sI[k].sprdCents = 0; 

		// for sprd targets 
		// useful for intermediate calcs 
		sI[k].sprdCentsLag20 = sI[k].sprdCentsLag28 = sI[k].sprdCentsLag29 = sI[k].sprdCentsLag29p5 = sI[k].sprdCentsLag29p9 = 0;

		sI[k].sprdTar100 = sI[k].sprdTar500 = sI[k].sprdTar1 = sI[k].sprdTar2 = sI[k].sprdTar10 = sI[k].sprdTar60 = 0;
		sI[k].sprdTar300 = 0; 

		sI[k].isEQMinTick = sI[k].isGTMinTick = sI[k].isLTMinTick; 

		sI[k].pr1  = sI[k].pr1err  = sI[k].pr1tree = sI[k].pr1PSS = 0;
		sI[k].pr1L  = sI[k].pr1errL = sI[k].pr1PSSL = 0;

	}
	return;
};

// SLIM
//void SigSlimC::initSig()
//{
//	ticker = "";
//	// don't init smodel or uid or research; these are always assigned and never changed
//    date = 0;
//	avgdlyvolume = avdlyvolat = medSprd = 0;
//	logPrice = logVolu = adjprevclose=logMedSprd=0;
//
//	exchange=0;
//	northRST=0;
//	northTRD=0;  
//	northBP=0;
//	hiloQAI=0;
//	firstMidQt=0;
//	firstQtGpt=0;
//
//	prevDayVolume=prevDayVolat=0;
//	closeNextCloseRet=0;
//	fxRate=1;
//	logDolVolu=0;
//	logDolPrice=0;
////	minTick=0;
//
//	sprdOpen=0;
//	isSecTypeF=0;
//	secType="";
//
//	dayok = inUniv = inUnivStChar = 0;
//
//	nOKPts=0; 
//	nOKTOBPts=0;
//	nOKBkPts=0;
//
//	initSI(); 
//	return;
//}

//void SigSlimC::initSI()
//{
//	for(int k=0;k<gpts;k++)
//	{
//		sI[k].time = k*GRID_INTERVAL; 
//		sI[k].mqut = sI[k].sprd = 0.;
//		sI[k].bid = sI[k].ask = 0 ;
//		sI[k].absSprd =  0;
//
//		sI[k].mret60 = sI[k].mret300 = sI[k].mret600 = sI[k].mret1200 = 0; // sI[k].onret = 0;
//		
//		sI[k].mret2400=sI[k].mret4800=0;
//		sI[k].mret2400L=sI[k].mret4800L=0;
//		sI[k].voluMom600=sI[k].voluMom3600=0;
//		sI[k].mretOpen=0;
//	
//
//		sI[k].tsinceq = sI[k].tsincet = 0;
//		sI[k].ltrade = 0.;
//		
//		sI[k].tlastq = sI[k].tlastt = 0;
//		sI[k].validq = sI[k].validt = 0;
//		sI[k].valid = 0;
//		sI[k].tobOK=0;
//		
//		sI[k].target1 = sI[k].target10 = sI[k].target60 =0;
//		sI[k].target10UH = sI[k].target60UH = 0;
//	
//		sI[k].targetClose=sI[k].targetNextClose=0;
//
//
//	}
//	return;
//};


void SigC::initPredictors( int k)
{
	p.gptOK = 0;

	if(sI[k].validq && sI[k].validt && dayok)
		p.gptOK=1;
	for(int i=0;i<OM_NUM_SIG;i++)
		p.om[i]=0;
	for(int i=0;i<OM_NUM_ERR_SIG;i++)
		p.omErr[i]=0;

	p.tar1 = p.tar1Err = 0; 
	p.tarF = 0; 
	p.tar5 = 0;
	p.tar10 = p.tar10Err = 0;
	p.tarIntra = p.tarIntraErr = p.tar60Intra = 0;
	p.tarClose = p.tarNextClose = 0;

	p.tar1L = p.tar10L = p.tarIntraL = 0.;

	return;
}

void SigC::getPredictors(int k)
{
	if(p.gptOK)
	{
		for(int i=0;i<OM_NUM_BASIC_SIG;i++ )
		{
			p.om[i] = sI[k].sig1[i];
			p.om[i+OM_NUM_BASIC_SIG]   = logVolu  * sI[k].sig1[i];
			p.om[i+2*OM_NUM_BASIC_SIG] = logPrice * sI[k].sig1[i];
			p.om[i+3*OM_NUM_BASIC_SIG] = sI[k].absSprd  * sI[k].sig1[i];
		}
		for(int i=0;i<OM_NUM_ERR_SIG;i++)
			p.omErr[i] = sI[k].sig1[i];
	
		p.tar1 = sI[k].target1;
		p.tarF = sI[k].targetF; 
		p.tar5 = sI[k].target5;
		p.tar10 = sI[k].target10;
		p.tarIntra = sI[k].target60;
		p.tar60Intra = sI[k].target60Intra;

		p.tarClose=sI[k].targetClose;
		p.tarNextClose=sI[k].targetNextClose;

		// EXPER 
		p.tar1L = sI[k].target1L;
		p.tar10L = sI[k].target10L;
		p.tarIntraL = sI[k].target60L;

	}
	return; 
}


void SigC::getPredictions(int k, int i, int timeIdx, weights* wts)
{
	// k and i are used only to get the indices right for weights and sig
	int j;
	if ( p.gptOK ) 
	{
		if(wts[0].valid1)
			for(j=0;j<OM_NUM_SIG;j++)
				sI[k].pr1 +=  wts[0].weight1[timeIdx][j] * p.om[j]; 	 

		if(wts[0].valid1Err)
			for(j=0;j<OM_NUM_ERR_SIG;j++)
				sI[k].pr1err += wts[0].stweight[i].omweight[j] * p.omErr[j];
		//EXPER
		if(wts[0].valid1PSS && DOPSS)
			for(j=0;j<OM_NUM_ERR_SIG;j++)
				sI[k].pr1PSS += wts[0].stweight2[i].omweight[j] * p.omErr[j];

	}
	return; 
}

void SigC::getPredictionsL(int k, int i, int timeIdx, weights* wts)
{
	// k and i are used only to get the indices right for weights and sig
	int j;
	if ( p.gptOK ) 
	{
		if(wts[0].valid1)
			for(j=0;j<OM_NUM_SIG;j++)
				sI[k].pr1L +=  wts[0].weight1[timeIdx][j] * p.om[j]; 	 

		if(wts[0].valid1Err)
			for(j=0;j<OM_NUM_ERR_SIG;j++)
				sI[k].pr1errL += wts[0].stweight[i].omweight[j] * p.omErr[j];
		//EXPER
		if(wts[0].valid1PSS && DOPSS)
			for(j=0;j<OM_NUM_ERR_SIG;j++)
				sI[k].pr1PSSL += wts[0].stweight2[i].omweight[j] * p.omErr[j];

	}
	return; 
}



void SigC::getErrorTargets(int k)
{
	if( p.gptOK) 
	{
		p.tar1Err     = p.tar1 - sI[k].pr1; 
		p.tar10Err    = p.tar10;// - sI[k].pr10; 	
		p.tarIntraErr = p.tarIntra;// - sI[k].pr60;
		sI[k].target10Err = p.tar10Err;  // set all the hedged signals 
		sI[k].target5  = p.tar5;   
		sI[k].target10  = p.tar10;   
		sI[k].target60  = p.tarIntra;
		sI[k].target60Intra  = p.tar60Intra;

		sI[k].targetClose = p.tarClose;
		sI[k].targetNextClose = p.tarNextClose;

		//EXPER
		p.tar1ErrL     = p.tar1L - sI[k].pr1L; 
		sI[k].target10L  = p.tar10L;   
		sI[k].target60L  = p.tarIntraL;
	}
	return; 
}

void getOMTreePreds(const SigC* const sig,const int nids)
{
	// get om tree info 
	int nthreads=1;
	int cattar=1;
//	TreeBoost tB1NASD(us1TCoef,us1TCoef,OM_TREE_NUM_SIG,1,1,
//		TREE_MAX_NODES,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,1,nthreads,cattar);
	TreeBoost tB1NASD(us1TCoef,us1TCoef,us1TNumSigs,1,1,
		TREE_MAX_NODES,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,1,nthreads,cattar);
//	TreeBoost tB1NY(omTBCoefDir,omTBCoefDir,OM_TREE_NUM_SIG,1,1,
//		TREE_MAX_NODES,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,1,nthreads,cattar);
	TreeBoost tB1NY(us1TCoef,us1TCoef,us1TNumSigs,1,1,
		TREE_MAX_NODES,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,1,nthreads,cattar);

	tB1NASD.dI.market = "O";
	tB1NY.dI.market = "N";
	vector<int> modelDts1NASD;
	tB1NASD.getModelDates(modelDts1NASD);
	vector<int> modelDts1NY;
	tB1NY.getModelDates(modelDts1NY);
	if(modelDts1NASD.size()==0 || modelDts1NY.size()==0)
		return;
	tB1NY.dI.uDate = tB1NY.getModelDate(modelDts1NY,sig[0].date);
	if(tB1NY.dI.uDate==0)
		return;
	tB1NY.readFile();
	tB1NASD.dI.uDate = tB1NASD.getModelDate(modelDts1NASD,sig[0].date);
	if(tB1NASD.dI.uDate==0)
		return;
	tB1NASD.readFile();

	vector<double> inputs1;
	inputs1.resize(tB1NY.nSigs);
	for(int u=0;u<nids;u++)
	{
		for(int i=0;i<sig[0].gpts;i++)
		{
			if(sig[u].sI[i].valid)
			{
				// 1 min tree model 
				inputs1[0] = sig[u].sI[i].time;
				inputs1[1] = sig[u].sI[i].sprd;
				inputs1[2] = sig[u].logVolu;
				inputs1[3] = sig[u].logPrice;
				inputs1[4] = sig[u].sI[i].sig1[0];
				inputs1[5] = sig[u].sI[i].sig1[2];
				inputs1[6] = sig[u].sI[i].sig1[10];
				inputs1[7] = sig[u].sI[i].sig1[14];
				inputs1[8] = sig[u].sI[i].sig1[15];
				if(sig[u].exchange==1)
					sig[u].sI[i].pr1tree = tB1NY.getPreds(tB1NY.nTrees,inputs1);
				else
					sig[u].sI[i].pr1tree = tB1NASD.getPreds(tB1NASD.nTrees,inputs1);
				}
		}
	}
}

void getCrossCorSigs(SigC* sig,const int nids,int idate)
{

//	vector<std::string> uidVect;
//	double** covMat=NULL;
//
//	int nInUniv=0;
//
//	for(int i=0;i<nids;i++)
//	{
//		if(sig[i].inUnivStChar==1)
//			++nInUniv;
//		for(int k=0;k<sig[0].gpts;k++)
//			for(int j=0;j<N_SIG_CROSS;j++)
//				sig[i].sI[k].sigCross[j]=0;
//	}
//	//loads the most up-to-date covariance matrix calculated with data 
//	//BEFORE idate, so it can be used on idate
//	LoadTRMatrix(idate,"\\\\smrc-chi-mrct14\\f\\crcls\\eu",&uidVect,&covMat);
////	
//	cout << uidVect.size() << endl;
//
//	int dimCov = (int) uidVect.size(); 
//	vector<float> diag;
//	diag.resize(dimCov); 
//	for(int i=0;i<dimCov;i++)
//	{
//		diag[i]=covMat[i][i];
//		covMat[i][i]=0;
//	}
//
//	map<string,int> uidMap;
//	for(int i=0;i<dimCov;i++)
//		uidMap[uidVect[i]]=i;
//
//	// new faster way to find rows in matrix
//	vector<int> idxVect;
//	idxVect.resize(nids);
//	for(int i=0;i<nids;i++)
//	{	int idx=lower_bound(uidVect.begin(),uidVect.end(),sig[i].uid)-uidVect.begin();
//		if(idx>=uidVect.size()||uidVect[idx]!=sig[i].uid)
//			idx=-1;
//		idxVect[i]=idx;
//	}
//
//	for(int i=0;i<nids;i++)
//	{
//		int u=0,v=0;
//		// new faster way 
//		u=idxVect[i];
//		if(u<0)
//			continue;
////		old way -> slower 
////		map<string,int>::const_iterator iteruI = uidMap.find(sig[i].uid);
////		if(iteruI != uidMap.end() )
////			u = iteruI->second;
////		else
////			continue;
//
//		// find everything else that is in the universe
//		for(int j=0;j<nids;j++)
//		{
//			if(sig[j].inUniv==0)
//				continue;
//
//			int v=idxVect[j];
//			if(v<0)
//				continue;
//			//map<string,int>::const_iterator iteruJ = uidMap.find(sig[j].uid);
//			//if(iteruJ != uidMap.end() )
//			//	v = iteruJ->second;
//			//else
//			//	continue;
//
//			for(int k=0;k<sig[0].gpts;k++)
//			{
//				if(sig[j].sI[k].validq)
//				{
//					sig[i].sI[k].sigCross[0] +=	covMat[u][v]* sig[j].sI[k].sig1[2]; //mret60
//					sig[i].sI[k].sigCross[1] += covMat[u][v]* sig[j].sI[k].sig10[2]; //mret300
//					sig[i].sI[k].sigCross[2] +=	covMat[u][v]* sig[j].sI[k].sig10[3]; //mret300L
//					sig[i].sI[k].sigCross[3] +=	covMat[u][v]* sig[j].sI[k].relativeHiLo; //mret300L
//
//
//				} // vaild
//			} // k loop
//		} // j loop
//
//		if(nInUniv>0)
//		{	
//			for(int k=0;k<sig[0].gpts;k++)
//			{
//				for(int u=0;u<N_SIG_CROSS;u++)
//					sig[i].sI[k].sigCross[u]/= nInUniv;
//			}
//		}
//
//	}  // i loop
//
//
//	if(covMat!=NULL)
//	{	//covMat[u][v] with u,v<uidVect.size() is the covariance between
//		//stocks uniqueIDs uidVect[u] and uidVect[v].
//		//Data is avaialable between 20080101 and 20080902.
//		//The diagonal elements are NOT 0.
//		cout << uidVect.size() << endl;
//		cout << covMat[0][0] << endl;
//		cout << covMat[1][0] << endl;	
//		cout << covMat[0][1] << endl;
//		cout << covMat[1][1] << endl;
//	//	for(int z=0 ; z < uidVect.size() ; z++)
//	//		for(int w=z ; w < uidVect.size() ; w++)
//	//			cout << z << "\t" << w << "\t" << covMat[z][w] << endl;
//
//		dmatfree(covMat,(int)uidVect.size());
//	}
//	else
//		cout << "load matrix failed" << endl;
	return;
}


void CALL_CONVENTION AnalyzeTickSize(TickSeries<QuoteInfo>& series,double* tickSize,double* minPriceIncr,double* price)
{	
	*tickSize=*price=0.;
	*minPriceIncr=1.E20;
	if(series.NTicks()<10)
		return;


	double baseFact=1.;

	bool baseIsGood=false;
	for(baseFact=1.;baseFact<1.5E6;baseFact*=10)
	{	QuoteInfo qi;
		series.StartRead();
		int nTrials=0;
		baseIsGood=true;
		double maxPrice=UINT_MAX*0.99/baseFact;

		while(series.Read(&qi)&&baseIsGood)
		{	double prFact=qi.bid*baseFact;
			double offs=fabs(ROUND(prFact)-prFact);
			if(offs>0.015&&qi.bid<maxPrice)
				baseIsGood=false;
			++nTrials;
			prFact=qi.ask*baseFact;
			offs=fabs(ROUND(prFact)-prFact);
			if(offs>0.015&&qi.ask<maxPrice)
				baseIsGood=false;
			++nTrials;

			if(nTrials>500)
				break;
		}

		if(baseIsGood)
			break;
	}
	if(!baseIsGood)
		return;
	
	double maxPrice=UINT_MAX*0.99/baseFact;
	map<unsigned,unsigned> priceHisto;
	QuoteInfo qi;
	//memset((void*)&qi,0,sizeof(QuoteInfo));
	series.StartRead();
	while(series.Read(&qi))
	{	if(qi.bid<maxPrice&&qi.bid>0.)
		{	unsigned iBid=(unsigned)(qi.bid*baseFact+0.5);
			++priceHisto[iBid];
		}
		if(qi.ask<maxPrice&&qi.ask>0.)
		{	unsigned iAsk=(unsigned)(qi.ask*baseFact+0.5);
			++priceHisto[iAsk];
		}
	}

	if(priceHisto.size()<8)
		return;

	int cumul=0;
	for(map<unsigned,unsigned>::iterator it=priceHisto.begin();it!=priceHisto.end();++it)
	{	cumul+=it->second;
		it->second=cumul;
	}

	vector<unsigned> iPrices,primeFacts;
	LinRegress lr;
	unsigned last=0,lastPrice=0;
	int minIncr=INT_MAX;
	for(map<unsigned,unsigned>::iterator it=priceHisto.begin();it!=priceHisto.end();++it)		
	{	if(it->second>=0.05*cumul&&last<=0.95*cumul)
		{	iPrices.push_back(it->first);	
			lr.AddPoint(it->first,it->first);
			if(lastPrice>0&&it->first>lastPrice)
			{	int incr=it->first-lastPrice;
				if(incr>0&&incr<minIncr)
					minIncr=incr;
			}
			lastPrice=it->first;
		}
		last=it->second;
	}

	unsigned fact=1;
	if(iPrices.size()>=2)
	{	FindCommPrimeFact(iPrices,&primeFacts);
		for(unsigned u=0;u<primeFacts.size();++u)
			fact*=primeFacts[u];
		*tickSize=fact/baseFact;
	}
	*price=ROUND(lr.MeanX())/baseFact;
	*minPriceIncr=minIncr/baseFact;
}

