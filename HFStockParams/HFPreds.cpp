#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;


void QmeasureC::initQm(int date, int dtidx)
{
	qcov.p1p1 = qcov.p1T1 = qcov.T1T1 = qcov.p1Fp1F = qcov.p1FT1 = 0;
	qcov.fpfp = qcov.fpFT = qcov.FTFT = 0;
	qcov.p10p10 = qcov.p10RT10 = qcov.RT10RT10 = qcov.p10Fp10F = qcov.p10FRT10 = 0;
	qcov.pf10FT10 = qcov.pf10Fpf10F = qcov.T10T10 = 0;
	qcov.p60p60 = qcov.p60RT60 = qcov.RT60RT60 = qcov.p60Fp60F = qcov.p60FRT60 = 0;	
 
	for(int i =0; i<2; i++)
	{
		qev.m1.mP[i] = qev.m1.mT[i] = 0;
		qev.m1F.mP[i] = qev.m1F.mT[i] = 0;
		qev.mf.mP[i] = qev.mf.mT[i] = 0;
		qev.m10.mP[i] = qev.m10.mT[i] = 0;
		qev.m10F.mP[i] = qev.m10F.mT[i] = 0;
		qev.mIntra.mP[i] = qev.mIntra.mT[i] = 0;
		qev.mIntraF.mP[i] = qev.mIntraF.mT[i] = 0;
	}
   	Date = date;
	dtIdx = dtidx;
	nPts1  = 0;
	nPts10 = 0;
	binSize1 = 0;
	binSize10 = 0;
	minSprd=0;   // defaults
	maxSprd=MIN_PRED_SPRD;
	return;
}

void QmeasureC::getQmCov(SigC *sig, int Nids)
{
	// First, do the OOS correlations 
	double mp1,mT1,mp1err,mfp,mFT, mrp10, mRT10, mrp60, mRT60, mT10, mp10; 
	mp1=mT1=mp1err=mfp=mFT= mrp10= mRT10= mrp60= mRT60= mT10= mp10=0; 

	for(int i=0;i<Nids;i++)
	{
//		for(int k=0;k<GPTS;k++)
		for(int k=0;k<sig[0].gpts;k++)
		{
			if( sig[i].sI[k].valid == 0 || fabs(sig[i].sI[k].sprd) > maxSprd || fabs(sig[i].sI[k].sprd) < minSprd ) // This is coupled with doEV; the loops must be the same
			continue;

			qcov.p1p1     += sig[i].sI[k].pr1 * sig[i].sI[k].pr1;
			qcov.p1T1     += sig[i].sI[k].pr1 * sig[i].sI[k].target1;		
			qcov.T1T1     += sig[i].sI[k].target1 * sig[i].sI[k].target1;	
		
			qcov.p1Fp1F   += (sig[i].sI[k].pr1 + sig[i].sI[k].pr1err)*(sig[i].sI[k].pr1 + sig[i].sI[k].pr1err);
			qcov.p1FT1	 += (sig[i].sI[k].pr1 + sig[i].sI[k].pr1err)*sig[i].sI[k].target1;

//			qcov.fpfp     += sig[i].sI[k].prF * sig[i].sI[k].prF;
//			qcov.fpFT	 += sig[i].sI[k].prF * sig[i].sI[k].targetF;
			qcov.FTFT	 += sig[i].sI[k].targetF * sig[i].sI[k].targetF;

			int samplePt =(k*GRID_INTERVAL)%TM_ERR_SAMPLE_FREQ;
			if(samplePt==0)
			{
//				qcov.p10p10   += sig[i].sI[k].pr10 * sig[i].sI[k].pr10;
//				qcov.p10RT10  += sig[i].sI[k].pr10 * sig[i].sI[k].target10;
				qcov.RT10RT10 += sig[i].sI[k].target10 * sig[i].sI[k].target10; 

//				qcov.p10Fp10F += (sig[i].sI[k].pr10 + sig[i].sI[k].pr10err) * ( sig[i].sI[k].pr10 +  sig[i].sI[k].pr10err) ;
//				qcov.p10FRT10 += (sig[i].sI[k].pr10 + sig[i].sI[k].pr10err) * sig[i].sI[k].target10; 
	
//				qcov.pf10Fpf10F += (sig[i].sI[k].pr10 + sig[i].sI[k].pr10err + sig[i].sI[k].prF) * ( sig[i].sI[k].pr10 +  sig[i].sI[k].pr10err + sig[i].sI[k].prF) ;
//				qcov.pf10FT10	+= (sig[i].sI[k].pr10 + sig[i].sI[k].pr10err + sig[i].sI[k].prF) * sig[i].sI[k].target10UH;
 				qcov.T10T10		+=  sig[i].sI[k].target10UH * sig[i].sI[k].target10UH;

//				qcov.p60p60  	+= sig[i].sI[k].pr60 * sig[i].sI[k].pr60;
//				qcov.p60RT60	+= sig[i].sI[k].pr60 * sig[i].sI[k].target60;
				qcov.RT60RT60	+= sig[i].sI[k].target60 * sig[i].sI[k].target60;

//				qcov.p60Fp60F += (sig[i].sI[k].pr60 + sig[i].sI[k].pr60err) * ( sig[i].sI[k].pr60 +  sig[i].sI[k].pr60err) ;
//				qcov.p60FRT60 += (sig[i].sI[k].pr60 + sig[i].sI[k].pr60err) * sig[i].sI[k].target60;
				++nPts10;
			}
			++nPts1;
		}
	}
	return;
}

void QmeasureC::getQmEv(SigC *sig, int Nids )
{
	int nCleanPreds1 = nPts1;
	binSize1 = (int)(EV_BIN_QUANT * nCleanPreds1);
	int nCleanPreds10 = nPts10;
	binSize10 = (int)(EV_BIN_QUANT * nCleanPreds10);

	if(DO_OM_EV  && dtIdx >= 2*OM_FIT_DAYS && nCleanPreds1 > 1)
	{
		doEV(sig, Nids,  binSize1, nCleanPreds1, "om", qev.m1.mP, qev.m1.mT);
		doEV(sig, Nids,  binSize1, nCleanPreds1, "omfull", qev.m1F.mP, qev.m1F.mT);
		doEV(sig, Nids,  binSize1, nCleanPreds1, "fac", qev.mf.mP, qev.mf.mT);
	}
	if(DO_TM_EV  && dtIdx >= TM_FIT_DAYS && nCleanPreds10 > 1 )
	{
		doEV(sig, Nids,  binSize10, nCleanPreds10, "tm", qev.m10.mP, qev.m10.mT); // resid tm pred;  uh tm tar 
		doEV(sig, Nids,  binSize10, nCleanPreds10, "tmfull",  qev.m10F.mP, qev.m10F.mT);
	}
	if(DO_SM_EV  && dtIdx >= TM_FIT_DAYS && nCleanPreds10 > 1 )
	{
		doEV(sig, Nids,  binSize10, nCleanPreds10, "sm", qev.mIntra.mP, qev.mIntra.mT);
		doEV(sig, Nids,  binSize10, nCleanPreds10, "smfull", qev.mIntraF.mP, qev.mIntraF.mT);
	}
	return;
}

void QmeasureC::doEV( SigC* sig, int Nids, int binSize, int nCleanPreds, string what, float* predBin, float* tarBin)
{
	vector <float> vPreds;     // universal 1 min
	vector <float> vTars;
	vPreds.resize(nCleanPreds);
	vTars.resize(nCleanPreds);

	predBin[0]=predBin[1]=tarBin[0]=tarBin[1]=0;

	int m = 0;
	for(int i=0;i<Nids;i++)
	{
//		for(int k=0;k<GPTS;k++)
		for(int k=0;k<sig[0].gpts;k++)
		{
			if( sig[i].sI[k].valid == 0 || fabs(sig[i].sI[k].sprd) > maxSprd || fabs(sig[i].sI[k].sprd) < minSprd ) // This is coupled with doEV; the loops must be the same
			continue;
			int samplePt =(k*GRID_INTERVAL)%TM_ERR_SAMPLE_FREQ;

				if(what == "om")
				{
					vPreds[m] = sig[i].sI[k].pr1;
					vTars[m]  = sig[i].sI[k].target1;
				}
				else if(what == "omfull")
				{
					vPreds[m] = sig[i].sI[k].pr1 + sig[i].sI[k].pr1err;
					vTars[m]  = sig[i].sI[k].target1;
				}
				else if(what == "fac")
				{
					vPreds[m] = 0;//sig[i].sI[k].prF;
					vTars[m]  = sig[i].sI[k].targetF;
				}
				else if(what == "tm" && samplePt==0)
				{
					vPreds[m] = 0;//sig[i].sI[k].pr10;
					vTars[m]  = sig[i].sI[k].target10;
				}
				else if(what == "tmfull" && samplePt==0)  // should this be the hedged or unhedged tar?
				{
					vPreds[m] = 0;//sig[i].sI[k].pr10 + sig[i].sI[k].pr10err;
					vTars[m]  = sig[i].sI[k].target10;
				}
				else if(what == "tmfullUH" && samplePt==0)
				{
					vPreds[m] = 0;//sig[i].sI[k].pr10 + sig[i].sI[k].prF + sig[i].sI[k].pr10err;
					vTars[m]  = sig[i].sI[k].target10UH;
				}
				else if(what == "tmrescaled" && samplePt==0)
				{
					vPreds[m] = 0;//sig[i].sI[k].pr10err;
					vTars[m]  = sig[i].sI[k].target10UH;
				}
				else if(what == "sm" && samplePt==0)
				{
					vPreds[m] = 0;//sig[i].sI[k].pr60;
					vTars[m]  = sig[i].sI[k].target60;
				}
				else if(what == "smfull" && samplePt==0)  // should this be the hedged or unhedged tar?
				{
					vPreds[m] = 0;// sig[i].sI[k].pr60 + sig[i].sI[k].pr60err;
					vTars[m]  = sig[i].sI[k].target60;
				}
				else
					continue;

				m++;
	
			}
		}

		vector <long> vIdxO; 
		vIdxO.resize(nCleanPreds); 
	
		// get indices in order from smallest to largest
		NrcwrapIndexxFloat((long)vIdxO.size(), &(vPreds[0]), &(vIdxO[0]),1);

		// compute the means in the bins
		if(binSize < nCleanPreds && binSize > 0)
		{
			for(int i=0;i<binSize;i++)
			{
				predBin[0]+= vPreds[vIdxO[i]];
				predBin[1]+= vPreds[vIdxO[vIdxO.size()-1-i]];
				tarBin[0] += vTars[vIdxO[i]];
				tarBin[1] += vTars[vIdxO[vIdxO.size()-1-i]];
			}	

			predBin[0] = predBin[0]/binSize;
			predBin[1] = predBin[1]/binSize;
			tarBin[0]  = tarBin[0] /binSize;
			tarBin[1]  = tarBin[1] /binSize;
		}
		return;
}


//// NEW 
/*
void writeQ(QmeasureC* q, int ndts, int isNY)
{
	char fsigs[BUFFSIZE];

	sprintf(fsigs,"%sOOS%d%s.txt",DEBUG_DIR,isNY,q[0].what.c_str());
	fstream fpred(fsigs,ios::out);
	fpred.precision(8);
 		
	fpred   << "date" << "\t" 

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

			<< "npts" << endl;

	for(int i=0;i<ndts;i++)
	{
	  fpred << q[i].Date << "\t" 

			<< q[i].qcov.p1p1 << "\t" 
			<< q[i].qcov.p1T1 << "\t" 
			<< q[i].qcov.T1T1 << "\t" 
			<< q[i].qcov.p1Fp1F << "\t" 
			<< q[i].qcov.p1FT1 << "\t" 

			<< q[i].qcov.fpfp << "\t" 
			<< q[i].qcov.fpFT << "\t" 
			<< q[i].qcov.FTFT << "\t" 

			<< q[i].qcov.p10p10 << "\t" 
			<< q[i].qcov.p10RT10 << "\t" 
			<< q[i].qcov.RT10RT10 << "\t" 

			<< q[i].qcov.p10Fp10F << "\t" 
			<< q[i].qcov.p10FRT10 << "\t" 
			
			<< q[i].qcov.pf10Fpf10F << "\t" 
			<< q[i].qcov.pf10FT10 << "\t" 
			<< q[i].qcov.T10T10 << "\t" 
		
			<< q[i].qcov.p60p60 << "\t" 
			<< q[i].qcov.p60RT60 << "\t" 
			<< q[i].qcov.RT60RT60 << "\t" 

			<< q[i].qcov.p60Fp60F << "\t" 
			<< q[i].qcov.p60FRT60 << "\t" 

			<< q[i].qev.m1.mP[0] << "\t" 	
			<< q[i].qev.m1.mP[1] << "\t" 
			<< q[i].qev.m1.mT[0] << "\t" 	
			<< q[i].qev.m1.mT[1] << "\t" 
	    
			<< q[i].qev.m1F.mP[0] << "\t" 	
			<< q[i].qev.m1F.mP[1] << "\t" 
			<< q[i].qev.m1F.mT[0] << "\t" 	
			<< q[i].qev.m1F.mT[1] << "\t"
			
			<< q[i].qev.mf.mP[0] << "\t" 	
			<< q[i].qev.mf.mP[1] << "\t" 
			<< q[i].qev.mf.mT[0] << "\t" 	
			<< q[i].qev.mf.mT[1] << "\t" 

			<< q[i].qev.m10.mP[0] << "\t" 	
			<< q[i].qev.m10.mP[1] << "\t" 
			<< q[i].qev.m10.mT[0] << "\t" 	
			<< q[i].qev.m10.mT[1] << "\t" 
			
			<< q[i].qev.m10F.mP[0] << "\t" 	
			<< q[i].qev.m10F.mP[1] << "\t" 
			<< q[i].qev.m10F.mT[0] << "\t" 	
			<< q[i].qev.m10F.mT[1] << "\t" 
			
			<< q[i].qev.mIntra.mP[0] << "\t" 	
			<< q[i].qev.mIntra.mP[1] << "\t" 
			<< q[i].qev.mIntra.mT[0] << "\t" 	
			<< q[i].qev.mIntra.mT[1] << "\t" 

			<< q[i].qev.mIntraF.mP[0] << "\t" 	
			<< q[i].qev.mIntraF.mP[1] << "\t" 
			<< q[i].qev.mIntraF.mT[0] << "\t" 	
			<< q[i].qev.mIntraF.mT[1] << "\t" 

			<< q[i].nPts << endl;
	}
	return;
}
*/

