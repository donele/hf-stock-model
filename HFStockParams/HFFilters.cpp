#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;

void OMgetFilters(int* dts, int ndts, tsmodel* tso)
{
	// have filters for each filter date, which uses data up to but not including the filter date
	for(int i=0;i<ACF_MAX_FILT_LEN;i++)
	{
		tso[0].filt0[i]=0.;
		tso[0].filt1[i]=0.;	
		tso[0].filt2[i]=0.;			
	}

	OMgetFilterWeights(dts,ndts,tso);

	//  check that the filters are ok and set them to zero if they're not
	if(tso[0].filt0[0] < -99 || tso[0].filt1[0] < -99 || tso[0].filt1[0] < -99)
		for(int i=0;i<ACF_MAX_FILT_LEN;i++)
		{
			tso[0].filt0[i]=0.;
			tso[0].filt1[i]=0.;	
			tso[0].filt2[i]=0.;			
		}
	return;
}

void OMcalcTsCovs(int* dts, int ndts, tsCov **cov, tsmodel mod)
{	
	// calculate the optimal filter using spxfut one second returns to predict the one minute ahead spx cash
	int i, j, k, npts = 0, m, n;  
	int numTs = mod.numTs;
	int acfpts = mod.filtlen + mod.hori + mod.horioffset;
	int n1sec=mod.n1sec; // number of 1 second returns in trading day + 1

	// make data holders and fill them
	hfData*** idxdat;
	idxdat = callochfDataTensor(numTs,ndts,n1sec);

	for(i=0;i<numTs;i++)
		getIdxReturns(dts,ndts,idxdat[i],mod.tsNames[i],n1sec);

	// initialize cov
	for(i=0;i<numTs;i++)
		for(j=0;j<numTs;j++)
			for(k=0;k<acfpts;k++)
				cov[i][j].cov[k] = 0.;
	
	// compute acv
	double* meanTs;
	int* numPts;
	int** numCorPts;
	numCorPts = imatcalloc(numTs, numTs);
	meanTs = (double *)calloc(numTs, sizeof(double));
	numPts = (int *) calloc(numTs, sizeof(int));
	for(i=0;i<numTs;i++) 
	{
		meanTs[i] = 0.;
		numPts[i] = 0;
	}
	
	for(int day=0;day<ndts;day++)
	{
		for(i=SKIP_ACF_SECS;i<n1sec;i++)
		{
			for(k=0;k<numTs;k++)
				if(idxdat[k][day][i].ok >= 1 )
				{
					meanTs[k] += idxdat[k][day][i].x;
					numPts[k]++; 
				}
		
			for(j=0; (j < acfpts) && (i + j < n1sec);j++)
			{
				for(m=0;m<numTs;m++)
					for(n=0;n<numTs;n++)
						if( idxdat[m][day][i].ok >= 1 && idxdat[n][day][i+j].ok >= 1)
						{
							if(j == 0)
								numCorPts[m][n]++;
							cov[m][n].cov[j]  +=  idxdat[m][day][i].x * idxdat[n][day][i+j].x;
						}
			}
			
		}
	}

	// normalize
	for(i=0;i<numTs;i++)
		meanTs[i] = meanTs[i]/numPts[i];

	for(j=0;j<acfpts;j++)
	{
		for(m=0;m<numTs;m++)
			for(n=0;n<numTs;n++)
			//	cov[m][n].cov[j] = cov[m][n].cov[j]/numCorPts[m][n] - meanTs[m]*meanTs[n];
				cov[m][n].cov[j] = cov[m][n].cov[j]/numCorPts[m][n];  
			// for idx filters, we're better off setting the mean to zero rather than trying to estimate it
	
	}

	// calc correlations
	double *vol;
	vol = (double *)calloc(numTs, sizeof(double));
	for(i=0;i<numTs;i++)
		vol[i] = sqrt(cov[i][i].cov[0]);
	for(j=0;j<acfpts;j++)
	{
		for(m=0;m<numTs;m++)
			for(n=0;n<numTs;n++)
				cov[m][n].cor[j] = cov[m][n].cov[j]/(vol[m] * vol[n]);
	}

	free(vol);
	free(meanTs);
	imatfree(numCorPts, numTs);
	freehfDataTensor(idxdat, numTs, ndts, n1sec);
	return; 
}

void OMfitAcf(tsCov* cov, tsmodel mod, double precision)
{
	int i;
	int acfpts = mod.filtlen + mod.hori + mod.horioffset;

	// fit the acf 
	FitParams fpa; 
 	fpa.nPts = mod.fitlength;
	
	double* xValues;
	double* yValues;
	xValues =(double *)calloc(fpa.nPts, sizeof(double));
	yValues =(double *)calloc(fpa.nPts, sizeof(double));	

	fpa.xValues = xValues;
	fpa.yValues = yValues;
	for(i=0;i<fpa.nPts;i++) 
	{
		fpa.xValues[i] = i+1;
		fpa.yValues[i] = cov[0].cor[i+1];
	}

	double fret;
	if(cov[0].func == "exp")
	{
		Powell(cov[0].p,2,precision,&fret,ExpFitError,(const void*)&fpa);
		for(i=1;i<acfpts;i++)
			cov[0].corfit[i] = cov[0].p[0] * exp(-cov[0].p[1]* i);

	}
	if(cov[0].func == "gausstail")
	{
		Powell(cov[0].p,3,precision,&fret,GaussTailFitError,(const void*)&fpa);
		for(i=1;i<acfpts;i++)
			cov[0].corfit[i] = gaussTail(i,cov[0].p);
	}
	if(cov[0].func == "powgausstail")
	{
	//	p[0]=.01*acf[0];p[1]=.01;
		Powell(cov[0].p,3,1.E-16,&fret,PowGuassTailFitError,(const void*)&fpa);
		for(i=1;i<acfpts;i++)
			cov[0].corfit[i] = powGaussTail(i,cov[0].p);
	}
	if(cov[0].func == "powerlaw")
	{
		Powell(cov[0].p,3,precision,&fret,PowerLawFitError,(const void*)&fpa);
		for(i=1;i<acfpts;i++)
			cov[0].corfit[i] = cov[0].p[0] / pow(i + fabs(cov[0].p[1]), cov[0].p[2]);
	}
	if(cov[0].func == "powexp")
	{
		Powell(cov[0].p,3,precision,&fret,PowExpFitError,(const void*)&fpa);
		for(i=1;i<acfpts;i++)
			cov[0].corfit[i] = cov[0].p[0] * pow((double)i, cov[0].p[2]) * exp(-cov[0].p[1]* i);
	}
	if(cov[0].func == "emp")
	{
		for(i=1;i<acfpts;i++)
			cov[0].corfit[i] = cov[0].cor[i];
	}
	if(cov[0].func == "emptrunc")
	{
		for(i=1;i<EMP_TRUNC;i++)
			cov[0].corfit[i] = cov[0].cor[i];
		for(i=EMP_TRUNC;i<acfpts;i++)
			cov[0].corfit[i] = 0.;
	}

	cov[0].corfit[0] = cov[0].cor[0];			

	// get the fitted cov
	double fact = cov[0].cov[0]/cov[0].cor[0];
	for(i=0;i<acfpts;i++)
		cov[0].covfit[i] = fact * cov[0].corfit[i];
	
	free(xValues);
	free(yValues);
	return;
}

void OMcalcUniVarFilter(tsCov** cov, double** acv, double* rhs, tsmodel* mod)
{
	int i,j;
	int filtlen = mod->filtlen;
	// two cases : a ~ a or a ~ b

	// fill in the various pieces
	for(i=0;i<filtlen;i++)
		for(j=0;j<filtlen;j++)
		{
			if ( mod->nfilts == mod->numTs )   // a ~ a 
				acv[i][j]=cov[0][0].covfit[abs(i-j)]; 
			else   // a ~ b
				acv[i][j]=cov[1][1].covfit[abs(i-j)]; 
		}
	
	int lag;
	for(i=0;i<filtlen;i++)
	{
		rhs[i]=0.;
		for(j=0;j<mod->hori;j++) 
		{
			lag = i + j + 1 + mod->horioffset;
			if ( mod->nfilts == mod->numTs )   // a ~ a 
				rhs[i] += cov[0][0].covfit[lag]; 
			else  // a ~ b  
				rhs[i] += cov[1][0].covfit[lag];   
		}
	}

	// invert the matrix 
	double det;
	int* idx;
	idx=(int*)calloc(filtlen,sizeof(int));
	ludcmp(acv,filtlen,idx,&det);
	if(det==0.)
	{
		ERROR_HANDLER("Coefficient Matrix is Singular",EL_WARNING);
		for(i=0;i<filtlen;i++)
			rhs[i]=-100;
	}
	if(det!=0.)
		lubksb(acv,filtlen,idx,rhs);	
	
	for(i=0;i<filtlen;i++)
		mod->filt0[i] = rhs[i];
	
	free(idx);
	return; 
}

void OMcalcBiVarFilter(tsCov** cov, double** acv, double* rhs, tsmodel* mod)
{
	int i,j;
	int filtlen = mod->filtlen;

	// fill in the various pieces 
	for(i=0;i<filtlen;i++)
		for(j=0;j<filtlen;j++)
		{
			acv[i][j]=cov[0][0].covfit[abs(i-j)]; // cash-cash (symmetric)
			acv[i+filtlen][j+filtlen]=cov[1][1].covfit[abs(i-j)]; // fut-fut (symmmetric)

			if(j>i) // fut-cash
				acv[i][j+filtlen]=cov[1][0].covfit[j-i];  
			else // cash-fut 
				acv[i][j+filtlen]=cov[0][1].covfit[i-j];  
			
			if(j>i) // cash fut
				acv[i+filtlen][j]=cov[0][1].covfit[j-i];  
			else // fut-cash 
				acv[i+filtlen][j]=cov[1][0].covfit[i-j];
		}

	int lag;
	for(i=0;i<filtlen;i++)
	{
		rhs[i]=0.;
		rhs[i+filtlen]=0.;
		for(j=0;j<filtlen;j++) 
		{
			lag = i + j + 1 + mod->horioffset;
			rhs[i] += cov[0][0].covfit[lag]; // cash-fut
			rhs[i+filtlen] +=cov[1][0].covfit[lag]; // fut-cash		
		}
	}

	// invert the matrix 
	double det;
	int* idx;
	idx=(int*)calloc(2*filtlen,sizeof(int));
	ludcmp(acv,2*filtlen,idx,&det);
	if(det==0.)
	{
		ERROR_HANDLER("Coefficient Matrix is Singular",EL_WARNING);
		for(i=0;i<2*filtlen;i++)
			rhs[i]=-100;
	}
	if(det!=0.)
		lubksb(acv, 2 * filtlen,idx,rhs);	
	
	for(i=0;i<filtlen;i++)
	{
		mod->filt0[i] = rhs[i];
		mod->filt1[i] = rhs[i+filtlen];
	}
		
	free(idx);
	return; 
}

void OMcalcMultiVarFilter(tsCov** cov, tsmodel* mod)
{
	// assume we are calculating a bivariate filter
	// first need to make one large matrix
        
	int nfilts = mod->nfilts; 
	double **acv;
	acv = dmatcalloc(nfilts*mod[0].filtlen, nfilts*mod[0].filtlen);
	double*  rhs; 
	rhs = (double *)calloc(nfilts*mod[0].filtlen, sizeof(double));

	if(nfilts == 1)
		OMcalcUniVarFilter(cov, acv, rhs, mod);

	if(nfilts == 2)
		OMcalcBiVarFilter(cov, acv, rhs, mod); 

	free(rhs);
	dmatfree(acv,mod[0].filtlen);			
	return; 
}

void OMgetFilterWeights(int* dts, int ndts,tsmodel* mod)
	{
	int i,j;
	int acfpts = mod->filtlen + mod->hori + mod->horioffset;

	tsCov** cov;
	int numTs = mod->numTs;
	cov = (tsCov **)calloc(numTs, sizeof(tsCov*));
	for(i=0;i<numTs;i++)
		cov[i]=(tsCov *)calloc(numTs, sizeof(tsCov));

	// calculate the covariances
	OMcalcTsCovs(dts, ndts, cov, mod[0]);
	
	// fit them
	if ( mod[0].fit == 0 )
	{
		for(i=0;i<numTs;i++)
			for(j=0;j<numTs;j++)
				cov[i][j].func = "emp";
	}
	else 
	{
		for(i=0;i<numTs;i++)
			for(j=0;j<numTs;j++)
			{
				cov[i][j].func = "powexp";
				cov[i][j].p[0] = 1.;
				cov[i][j].p[1] = .03;
				cov[i][j].p[2] = 1.;
			}
//	cov[1][1].func = "exptrunc";
	}

	// "fit" the acf
	double precision = 1.E-16;
	for(i=0;i<numTs;i++)
			for(j=0;j<numTs;j++)
				OMfitAcf(&(cov[i][j]), mod[0], precision);
	
	// write everything to a file
	string ftsCov = DEBUG_DIR + (string)"tscovs.txt";
	fstream  fstsCov(ftsCov.c_str(),ios::out);
	string names[4];
	names[0] = "spxcc"; names[1] = "spxcf"; names[2] = "spxfc", names[3] = "spxff";
 
	writeTSCovs(fstsCov, cov, acfpts, mod[0]);	
	
	// get bivariate filters 
	OMcalcMultiVarFilter(cov, mod);

	for(i=0;i<numTs;i++)
		free(cov[i]);
	free(cov);

	return;
	}

void initFilters(tsmodel* tso, string market, int n1sec)
{
	if(market=="U" || market == "F" || market == "P"|| market == "X") // US
	{
		//  spx predicting spx 
//		tso[0].country = country;
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "SPX_RET";
		tso[0].filtlen = SHORT_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;

		//  spf predicting spx
		tso[1].market = market;
		tso[1].n1sec = n1sec;
		tso[1].numTs = 2;
		tso[1].nfilts = 1;
		tso[1].tsNames[0] = "SPX_RET";
		tso[1].tsNames[1] = "ES_RET";
		tso[1].filtlen = SHORT_FILT_LEN;
		tso[1].fit=0;
		tso[1].fitlength=0;
		tso[1].hori = OM_ACF_HORI;
		tso[1].horioffset = OM_ACF_HORI_OFFSET;

		//  lowcap predicting lowcap
		tso[2].market = market;
		tso[2].n1sec = n1sec;
		tso[2].numTs = 1;
		tso[2].nfilts = 1;
		tso[2].tsNames[0] = "LCX_RET";
		tso[2].filtlen = SHORT_FILT_LEN;
		tso[2].fit=0;
		tso[2].fitlength=0;
		tso[2].hori = OM_ACF_HORI;
		tso[2].horioffset = OM_ACF_HORI_OFFSET;

		//  spf predicting lowcap
		tso[3].market = market;
		tso[3].n1sec = n1sec;
		tso[3].numTs = 2;
		tso[3].nfilts = 1;
		tso[3].tsNames[0] = "LCX_RET";
		tso[3].tsNames[1] = "ES_RET";
		tso[3].filtlen = LONG_FILT_LEN;
		tso[3].fit=0;
		tso[3].fitlength=0;
		tso[3].hori = OM_ACF_HORI;
		tso[3].horioffset = OM_ACF_HORI_OFFSET;

		//  russell predicting spx
		tso[4].market = market;
		tso[4].n1sec = n1sec;
		tso[4].numTs = 2;
		tso[4].nfilts = 1;
		tso[4].tsNames[0] = "SPX_RET";
		tso[4].tsNames[1] = "ER2_RET";
		tso[4].filtlen = SHORT_FILT_LEN;
		tso[4].fit=0;
		tso[4].fitlength=0;
		tso[4].hori = OM_ACF_HORI;
		tso[4].horioffset = OM_ACF_HORI_OFFSET;

		//  russell predicting lowcap
		tso[5].market = market;
		tso[5].n1sec = n1sec;
		tso[5].numTs = 2;
		tso[5].nfilts = 1;
		tso[5].tsNames[0] = "LCX_RET";
		tso[5].tsNames[1] = "ER2_RET";
		tso[5].filtlen = LONG_FILT_LEN;
		tso[5].fit=0;
		tso[5].fitlength=0;
		tso[5].hori = OM_ACF_HORI;
		tso[5].horioffset = OM_ACF_HORI_OFFSET;

		//  lowcap predicting lowcap 5
		tso[6].market = market;
		tso[6].n1sec = n1sec;
		tso[6].numTs = 1;
		tso[6].nfilts = 1;
		tso[6].tsNames[0] = "LCX_RET";
		tso[6].filtlen = SHORT_FILT_LEN;
		tso[6].fit=0;
		tso[6].fitlength=0;
		tso[6].hori = TM_ACF_HORI;
		tso[6].horioffset = TM_ACF_HORI_OFFSET;
	}
	else if(market=="J") // Canada
	{
		//  tsx predicting tsx 
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "TSX_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;

		//  sxf predicting tsx
		tso[1].market = market;
		tso[1].n1sec = n1sec;
		tso[1].numTs = 2;
		tso[1].nfilts = 1;
		tso[1].tsNames[0] = "TSX_RET";
		tso[1].tsNames[1] = "SXF_RET";
		tso[1].filtlen = LONG_FILT_LEN;
		tso[1].fit=0;
		tso[1].fitlength=0;
		tso[1].hori = OM_ACF_HORI;
		tso[1].horioffset = OM_ACF_HORI_OFFSET;
	}
	else if( (market=="E" || (market.length()==2 && market.substr(0,1) == "E" )) )// && !useEUFUTURES )
	{
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "PANEU_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;
	}

	//else if((market=="E" || (market.length()==2 && market.substr(0,1) == "E" )) && useEUFUTURES )
	//{
	//	tso[0].market = market;
	//	tso[0].n1sec = n1sec;
	//	tso[0].numTs = 1;
	//	tso[0].nfilts = 1;
	//	tso[0].tsNames[0] = "PANEU_RET";
	//	tso[0].filtlen = LONG_FILT_LEN;
	//	tso[0].fit=0;
	//	tso[0].fitlength=0;
	//	tso[0].hori = OM_ACF_HORI;
	//	tso[0].horioffset = OM_ACF_HORI_OFFSET;

	//	for(int z=1;z<10;z++)
	//	{
	//		tso[z].market = market;
	//		tso[z].n1sec = n1sec;
	//		tso[z].numTs = 2;
	//		tso[z].nfilts = 1;
	//		tso[z].filtlen = LONG_FILT_LEN;
	//		tso[z].fit=0;
	//		tso[z].fitlength=0;
	//		tso[z].hori = OM_ACF_HORI;
	//		tso[z].horioffset = OM_ACF_HORI_OFFSET;
	//	}

	//	tso[1].tsNames[0] = "PANEU_RET";
	//	tso[1].tsNames[1] = "E5_FUT";

	//	tso[2].tsNames[0] = "A_RET";
	//	tso[2].tsNames[1] = "EA_FUT";

	//	tso[3].tsNames[0] = "B_RET";
	//	tso[3].tsNames[1] = "EB_FUT";

	//	tso[4].tsNames[0] = "P_RET";
	//	tso[4].tsNames[1] = "EP_FUT";

	//	tso[5].tsNames[0] = "F_RET";
	//	tso[5].tsNames[1] = "EF_FUT";
	//
	//	tso[6].tsNames[0] = "L_RET";
	//	tso[6].tsNames[1] = "EL_FUT";

	//	tso[7].tsNames[0] = "D_RET";
	//	tso[7].tsNames[1] = "ED_FUT";

	//	tso[8].tsNames[0] = "M_RET";
	//	tso[8].tsNames[1] = "EM_FUT";

	//	tso[9].tsNames[0] = "Z_RET";
	//	tso[9].tsNames[1] = "EZ_FUT";
	//}
	else if(market=="T") // Japan
	{
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "T_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;
	}
	else if(market=="H") // HK
	{
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "H_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;
	}
	else if(market=="S") // Sydney
	{
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "S_RET";
		tso[0].filtlen =   LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;
	}
	else if(market=="K") // Korea
	{
		//  kqxs predicting kqsx
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "KR_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;

		if(useKFUTS)
		{
		//  sxf predicting tsx
			tso[1].market = market;
			tso[1].n1sec = n1sec;
			tso[1].numTs = 2;
			tso[1].nfilts = 1;
			tso[1].tsNames[0] = "KR_RET";
			tso[1].tsNames[1] = "AK_FUT";
			tso[1].filtlen = LONG_FILT_LEN;
			tso[1].fit=0;
			tso[1].fitlength=0;
			tso[1].hori = OM_ACF_HORI;
			tso[1].horioffset = OM_ACF_HORI_OFFSET;
		}
	}
	else if(market=="MJ") // South Africa
	{
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "J_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;
	}
	else if(market=="G") // Singapore
	{
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "G_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;
	}
	else if(market=="W") // Taiwan
	{
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "W_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;
	}
	else if(market=="SS") // BRAZIL
	{
		tso[0].market = market;
		tso[0].n1sec = n1sec;
		tso[0].numTs = 1;
		tso[0].nfilts = 1;
		tso[0].tsNames[0] = "SS_RET";
		tso[0].filtlen = LONG_FILT_LEN;
		tso[0].fit=0;
		tso[0].fitlength=0;
		tso[0].hori = OM_ACF_HORI;
		tso[0].horioffset = OM_ACF_HORI_OFFSET;
	}

	return;
}

void CALL_CONVENTION  calcFiltersAndGsigs(int udt,         // get the filters that will be used on day n
				 int readFilters, // read the filters from a db if possible
				 int writetodb,   // 0 = no; 2 = debug; 1 = prod; 3 = both
				 gSig *gsig,
				 int fillgSig,  // fill the gsig
				 ExchangeInfo ei,
				 int n1sec      // number of seconds in trading day + 1
  				 )
{
	// this function gets the filters to be used on date udt 
	// possibly fills the structure gsig 
	// and possibly writes the filters to a db 

	int filtersOK=0;
	int nFilters=0;

	ODBCConnection odbcHFD; // read valid dates etc from here
	tsmodel* tso;

	if(ei.model==101 || ei.model==115 || ei.model==116 || ei.model==120) // US
	{
		tso=(tsmodel *)calloc(NUM_FILTERS, sizeof(tsmodel));
		nFilters=NUM_FILTERS;
		odbcHFD.Set("hfStock","mercator1","DBacc101");
	}
	else if(ei.model==105) //CA
	{
		tso=(tsmodel *)calloc(TSX_nFilters, sizeof(tsmodel));
		nFilters=TSX_nFilters;
		odbcHFD.Set("hfStockTsx","mercator1","DBacc101");
	}
	else if(ei.model==107 || ei.model==109) //Europe
	{
		nFilters=EU_nFilters;
//		if(useEUFUTURES)
//			nFilters = 10; 
		tso=(tsmodel *)calloc(nFilters, sizeof(tsmodel));
		odbcHFD.Set("hfStockEU","mercator1","DBacc101");
	}
	else if(ei.model==110 || ei.model==112 || ei.model==113 || ei.model==114 || ei.model==118 || ei.model==119
		|| ei.model==130 ) // Asia
	{
		nFilters=EU_nFilters;
		if(ei.model==114 && useKFUTS)
		{
			nFilters=EU_nFilters+1;		
		}
		tso=(tsmodel *)calloc(nFilters, sizeof(tsmodel));
		odbcHFD.Set("hfStockAsia","mercator1","DBacc101");		
	}
	else if(ei.model==117) // Africa
	{
		nFilters=EU_nFilters;		
		tso=(tsmodel *)calloc(nFilters, sizeof(tsmodel));
		odbcHFD.Set("hfStockMA","mercator1","DBacc101");
	}
	else if(ei.model==121) // Brazil
	{
		nFilters=EU_nFilters;		
		tso=(tsmodel *)calloc(nFilters, sizeof(tsmodel));
		odbcHFD.Set("hfStocksa","mercator1","DBacc101");
	}
	else 
		return;
	initFilters(&(tso[0]),ei.market2,n1sec);
	odbcHFD.Open();
	char sqlCmd[LARGEBUFFSIZE];

	if(readFilters)
	{
		// see if we have all NUM_FILTERS filters on the day in question
		//if(ei.market != "T" && ei.market!= "H" && ei.market != "S" && ei.market != "K" && ei.market != "G" && ei.market != "W")
		//	sprintf(sqlCmd,"SELECT numOKFilts FROM hfFiltersOK where idate = %d", udt);
		//else	
		//	sprintf(sqlCmd,"SELECT numOKFilts FROM hfFiltersOK where idate = %d and exchange = '%s' ", udt, ei.market.c_str());
		if(ei.market2 == "T" || ei.market2 == "H" || ei.market2 == "S" || ei.market2 == "K" 
			|| ei.market2 == "G" || ei.market2 == "W" || ei.market2 == "SS")
			sprintf(sqlCmd,"SELECT numOKFilts FROM hfFiltersOK where idate = %d and exchange = '%s' ", udt, ei.market.c_str());
		else
			sprintf(sqlCmd,"SELECT numOKFilts FROM hfFiltersOK where idate = %d", udt);


		vector<vector<string> >  filtsOK;
		odbcHFD.ReadTable(sqlCmd,&filtsOK);

		int sfiltsOK = (int)filtsOK.size(); // first check size
		int nOKFilters=0;
		if(sfiltsOK==1)
			nOKFilters = (int)atoi(filtsOK[0][0].c_str());
		if(nOKFilters==nFilters) 
			filtersOK = 1;
		
		if(filtersOK)
		{
			// read the short filters 
			sprintf(sqlCmd,"SELECT idate, idx, spxpspx, spfpspx, rusfpspx, lcplc, lcplc5 FROM hfFilters100 where idate = %d order by idx asc", udt);
			vector<vector<string> >  sfilters;
			if(ei.model == 101 || ei.model == 115 || ei.model == 116 || ei.model == 120)
				odbcHFD.ReadTable(sqlCmd,&sfilters);
			
			// read the long filters
			if(ei.model == 101 || ei.model == 115 || ei.model == 116 || ei.model == 120)
			{
				sprintf(sqlCmd,"SELECT * FROM hfFilters300 where idate = %d order by idx asc", udt);
			}
			else if(ei.market2=="J")
			{
				sprintf(sqlCmd,"SELECT idate,idx,tsxptsx,sxfptsx FROM hfFilters300 where idate = %d order by idx asc", udt);
			}
			else if(ei.timeZone == "GMT")
			{
				sprintf(sqlCmd,"SELECT idate, idx, euxpeux FROM hfFilters300 where idate = %d order by idx asc", udt);
			}
			else if(ei.market2=="T"||ei.market2=="S"||ei.market2=="H")
			{
				sprintf(sqlCmd,"SELECT idate, idx,tsexptsex, hkxphkx, auxpaux FROM hfFilters300 where idate = %d order by idx asc", udt);
			}
			else if(ei.market2=="K")
			{
				sprintf(sqlCmd,"SELECT idate,idx,kqsxpkqsx FROM hfFilters300 where idate = %d order by idx asc", udt);
			}
			else if(ei.market2=="MJ")
			{
				sprintf(sqlCmd,"SELECT idate,idx, jnbpjnb FROM hfFilters300 where idate = %d order by idx asc", udt);
			}
			else if(ei.market2=="G")
			{
				sprintf(sqlCmd,"SELECT idate,idx, sgxpsgx FROM hfFilters300 where idate = %d order by idx asc", udt);
			}
			else if(ei.market2=="W")
			{
				sprintf(sqlCmd,"SELECT idate,idx, twxptwx FROM hfFilters300 where idate = %d order by idx asc", udt);
			}
			else if(ei.market2=="SS")
			{
				sprintf(sqlCmd,"SELECT idate,idx, brxpbrx FROM hfFilters300 where idate = %d order by idx asc", udt);
			}

			vector<vector<string> >  lfilters;
			odbcHFD.ReadTable(sqlCmd,&lfilters);
			
			if( (ei.model == 101 || ei.model == 115 || ei.model == 116 || ei.model == 120) && (sfilters.size() != SHORT_FILT_LEN || lfilters.size() != LONG_FILT_LEN) ) // check size is ok
				filtersOK=0;
			else if( lfilters.size() != LONG_FILT_LEN  )
				filtersOK=0;

			if(filtersOK && (ei.model == 101 || ei.model == 115 || ei.model == 116 || ei.model == 120))
			{
				for(int i=0;i<SHORT_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(sfilters[i][2].c_str()); //spxPspx
					tso[1].filt0[i]=atof(sfilters[i][3].c_str()); //spfPspx
					tso[2].filt0[i]=atof(sfilters[i][5].c_str()); //lcPlc
					tso[4].filt0[i]=atof(sfilters[i][4].c_str()); //rusfPspx
					tso[6].filt0[i]=atof(sfilters[i][6].c_str()); //lcPlc5
				}

				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[3].filt0[i]=atof(lfilters[i][2].c_str()); //spfPlc
					tso[5].filt0[i]=atof(lfilters[i][3].c_str()); //rusfPlc
				}
			}
			else if(filtersOK && ei.market2=="J" )
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][2].c_str()); //tsxPtsx
					tso[1].filt0[i]=atof(lfilters[i][3].c_str()); //sfxPtsx
				}
			}
			else if(filtersOK && ei.timeZone == "GMT" )
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][2].c_str()); // euxPeux
				}
			}
			else if(filtersOK && (ei.market2=="T"))
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][2].c_str()); // 
				}
			}
			else if(filtersOK && (ei.market2=="H"))
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][3].c_str()); // 
				}
			}
			else if(filtersOK && (ei.market2=="S"))
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][4].c_str()); // 
				}
			}
			else if(filtersOK && ei.market2=="K" )
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][2].c_str()); //kqsxPkqsx
				}
			}
			else if(filtersOK && (ei.market2=="MJ"))
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][2].c_str()); // 
				}
			}
			else if(filtersOK && (ei.market2=="G"))
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][2].c_str()); // 
				}
			}
			else if(filtersOK && (ei.market2=="W"))
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][2].c_str()); // 
				}
			}
			else if(filtersOK && (ei.market2=="SS"))
			{
				for(int i=0;i<LONG_FILT_LEN;i++)
				{
					tso[0].filt0[i]=atof(lfilters[i][2].c_str()); // 
				}
			}
		}
	}

	if(!readFilters || !filtersOK)  // need to calculate them
	{
		// get dates 
		int fdts[FIT_FILT_DAYS];
		for(int i=0;i<FIT_FILT_DAYS;i++)
			fdts[i]=0;

        getValidDates(udt, FIT_FILT_DAYS, &(fdts[0]), ei.market2);

		// calculate filters
		for(int i=0;i<nFilters;i++)
			OMgetFilters(&(fdts[0]),FIT_FILT_DAYS, &tso[i]);  

		if(writetodb)
			writeFilters(udt, &(tso[0]),writetodb);
	}

	// final step is to fill in gsigs unless we are calculating filters the next day
	if(fillgSig)   
		getGlobalSigs(&udt,gsig,&(tso[0])); 
	
	free(tso);
	return;
}

void writeFilters(int udt, tsmodel* tso, int writeFlag)
{
	ODBCConnection odbcHF;
	int nFilters=0;
	if(tso[0].market == "U" || tso[0].market == "F"  || tso[0].market == "P"|| tso[0].market == "X")
	{
		nFilters=NUM_FILTERS;
		if(writeFlag==1)
			odbcHF.Set("hfStock","mercator1","DBacc101");
		else if(writeFlag==2)
			odbcHF.Set("hfDebug","mercator1","DBacc101");
	}
	else if(tso[0].market == "J")
	{
		nFilters=TSX_nFilters;
		if(writeFlag==1)
			odbcHF.Set("hfStockTsx","mercator1","DBacc101");
		else if(writeFlag==2)
			odbcHF.Set("hfStockTsx_debug","mercator1","DBacc101");
	}
	else if(tso[0].market=="E" || (tso[0].market.length()==2 && tso[0].market.substr(0,1)=="E") )
	{
		nFilters=EU_nFilters;
		if(writeFlag==1)
			odbcHF.Set("hfStockEU","mercator1","DBacc101");
		else if(writeFlag==2)
			odbcHF.Set("hfStockEU_debug","mercator1","DBacc101");
	}
	else if(tso[0].market=="T" || tso[0].market=="H" || tso[0].market=="S" || tso[0].market=="K"
		|| tso[0].market=="G" || tso[0].market=="W")
	{
		nFilters=EU_nFilters;
		if(writeFlag==1)
			odbcHF.Set("hfStockAsia","mercator1","DBacc101");
		else if(writeFlag==2)
			odbcHF.Set("hfStockAsia_debug","mercator1","DBacc101");
	}
	else if(tso[0].market=="MJ")
	{
		nFilters=EU_nFilters;
		if(writeFlag==1)
			odbcHF.Set("hfStockMA","mercator1","DBacc101");
		else if(writeFlag==2)
			odbcHF.Set("hfStockMA_debug","mercator1","DBacc101");
	}
	else if(tso[0].market=="SS")
	{
		nFilters=EU_nFilters;
		if(writeFlag==1)
			odbcHF.Set("hfStocksa","mercator1","DBacc101");
		else if(writeFlag==2)
			odbcHF.Set("hfStocksa_debug","mercator1","DBacc101");
	}
	else
		return;
	odbcHF.Open();

	int nfilts=0;
	for(int i=0;i<nFilters;i++)
		if(tso[i].filt0[0] != 0)
			++nfilts;

	// delete whatever is there 
	char sqlCmd[LARGEBUFFSIZE];
	if(tso[0].market == "U" || tso[0].market == "F"|| tso[0].market == "P"|| tso[0].market == "X")
	{
		sprintf(sqlCmd,"delete from hfFilters100 where idate=%d ",udt);
			odbcHF.ExecDirect(sqlCmd);
	}
	if(tso[0].market =="T" || tso[0].market =="H" || tso[0].market =="S"|| tso[0].market =="K"
		|| tso[0].market =="G" || tso[0].market =="W" )
	{
		sprintf(sqlCmd,"delete from hfFiltersOK where idate=%d and exchange = '%s' ",udt,tso[0].market.c_str());
			odbcHF.ExecDirect(sqlCmd);
		sprintf(sqlCmd,"insert into hfFiltersOK (idate,numOKFilts,exchange) "
				"VALUES (%d,%d,'%s')",
				 udt,nfilts,tso[0].market.c_str());
		odbcHF.ExecDirect(sqlCmd); 
	}
	else
	{
		sprintf(sqlCmd,"delete from hfFilters300 where idate=%d ",udt);
			odbcHF.ExecDirect(sqlCmd);
		sprintf(sqlCmd,"delete from hfFiltersOK where idate=%d ",udt);
			odbcHF.ExecDirect(sqlCmd);
		sprintf(sqlCmd,"insert into hfFiltersOK (idate,numOKFilts) "
				"VALUES (%d,%d)",
				 udt,nfilts);
		odbcHF.ExecDirect(sqlCmd); 
	}

	if(tso[0].market == "U" || tso[0].market == "F" || tso[0].market == "P"|| tso[0].market == "X")
	{
		for(int i=0;i<tso[0].filtlen;i++)
		{
			sprintf(sqlCmd,"insert into hfFilters100 (idate,idx,spxPspx,spfPspx,rusfPspx,lcPlc,lcPlc5) "
				"VALUES (%d,%d,%f,%f,%f,%f,%f)",
				 udt,i,tso[0].filt0[i],tso[1].filt0[i],tso[4].filt0[i],tso[2].filt0[i],tso[6].filt0[i]);

				odbcHF.ExecDirect(sqlCmd); 
		}

		for(int i=0;i<tso[3].filtlen;i++)
		{
			sprintf(sqlCmd,"insert into hfFilters300 (idate,idx,spfPlc,rusfPlc) "
				"VALUES (%d,%d,%f,%f)",
				 udt,i,tso[3].filt0[i],tso[5].filt0[i]);

				odbcHF.ExecDirect(sqlCmd); 
		}
	}
	else if(tso[0].market=="J")
	{
		for(int i=0;i<tso[0].filtlen;i++)
		{
			sprintf(sqlCmd,"insert into hfFilters300 (idate,idx,tsxPtsx,sxfPtsx) "
				"VALUES (%d,%d,%f,%f)",
				 udt,i,tso[0].filt0[i],tso[1].filt0[i]);

				odbcHF.ExecDirect(sqlCmd); 
		}
	}
	else if(tso[0].market=="E" || (tso[0].market.length()==2 && tso[0].market.substr(0,1)=="E"))
	{
		for(int i=0;i<tso[0].filtlen;i++)
		{
			sprintf(sqlCmd,"insert into hfFilters300 (idate,idx,euxPeux) "
				"VALUES (%d,%d,%f)",
				 udt,i,tso[0].filt0[i]);

				odbcHF.ExecDirect(sqlCmd); 
		}
	}
	else if(tso[0].market=="T" || tso[0].market=="H" || tso[0].market=="S" || tso[0].market=="K"
		|| tso[0].market =="G" || tso[0].market =="W" )
	{
		sprintf(sqlCmd,"select count(*) from hfFilters300 where idate = %d ", udt);
		vector<vector<string>> rowInfo;
		odbcHF.ReadTable(sqlCmd,&rowInfo);
		int nrows=0;
		if(rowInfo.size()==1)
			nrows=atoi(rowInfo[0][0].c_str());

		string colname="tsexPtsex";
		if(tso[0].market=="H")
			colname="hkxPhkx";
		if(tso[0].market=="S")
			colname="auxPaux";
		if(tso[0].market=="K")
			colname="kqsxPkqsx";
		if(tso[0].market=="G")
			colname="sgxPsgx";
		if(tso[0].market=="W")
			colname="twxPtwx";
	
		if(nrows==tso[0].filtlen) // already exists
		{
			for(int i=0;i<tso[0].filtlen;i++)
			{
				sprintf(sqlCmd,"update hfFilters300 set %s = %f  "
					" where idate = %d and idx = %d ", 
					colname.c_str(),tso[0].filt0[i],udt,i);
				odbcHF.ExecDirect(sqlCmd); 
			}
		}
		else // create it
		{
			for(int i=0;i<tso[0].filtlen;i++)
			{
				sprintf(sqlCmd,"insert into hfFilters300 (idate,idx,%s) "
					"VALUES (%d,%d,%f)",
					colname.c_str(),udt,i,tso[0].filt0[i]);
				odbcHF.ExecDirect(sqlCmd); 
			}
		}

	}
	else if(tso[0].market=="MJ")
	{
		for(int i=0;i<tso[0].filtlen;i++)
		{
			sprintf(sqlCmd,"insert into hfFilters300 (idate,idx,jnbpjnb) "
				"VALUES (%d,%d,%f)",
				 udt,i,tso[0].filt0[i]);

				odbcHF.ExecDirect(sqlCmd); 
		}
	}
	else if(tso[0].market=="SS")
	{
		for(int i=0;i<tso[0].filtlen;i++)
		{
			sprintf(sqlCmd,"insert into hfFilters300 (idate,idx,brxpbrx) "
				"VALUES (%d,%d,%f)",
				 udt,i,tso[0].filt0[i]);

				odbcHF.ExecDirect(sqlCmd); 
		}
	}
	return;
}

