#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;

gSig* CALL_CONVENTION gSigcalloc(int nrow, int ncol,string market,int n1sec)
{
	// nrow is say days; ncol is gPts
	int i,j;
	gSig *sig;
	sig = (gSig *)calloc(nrow, sizeof(gSig));
	for(i=0;i<nrow;i++)
	{
		sig[i].spxPspx  = NULL;
		sig[i].spfPspx  = NULL;
		sig[i].rusfPspx	= NULL;
		sig[i].lcPlc	= NULL;
		sig[i].lcPlc5	= NULL;
		sig[i].spfPlc	= NULL;
		sig[i].rusfPlc	= NULL;

		sig[i].tsxPtsx  = NULL;
		sig[i].sxfPtsx  = NULL;

		sig[i].euxPeux  = NULL;

		//sig[i].e5fPeux = NULL;
		//sig[i].eafPeax = NULL;
		//sig[i].ebfPebx = NULL;
		//sig[i].epfPepx = NULL;
		//sig[i].effPefx = NULL;
		//sig[i].elfPelx = NULL;
		//sig[i].edfPedx = NULL;
		//sig[i].emfPemx = NULL;
		//sig[i].ezfPezx = NULL;

		sig[i].tsexPtsex = NULL;
		sig[i].hkxPhkx = NULL;
		sig[i].auxPaux = NULL;
		sig[i].kqsxPkqsx = NULL;
		sig[i].kqsfPkqsx = NULL;

		sig[i].jnbPjnb = NULL; 
		sig[i].sgxPsgx = NULL; 
		sig[i].twxPtwx = NULL; 
		sig[i].brxPbrx = NULL; 

		sig[i].oil = sig[i].gold = sig[i].longrate = NULL;
		
		sig[i].n1sec = n1sec;
	}
	if(market=="U" || market=="F" || market=="P" || market=="X")   // US 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].spxPspx = (float *)calloc(ncol, sizeof(float));	
			sig[i].spfPspx = (float *)calloc(ncol, sizeof(float));
			sig[i].rusfPspx	  = (float *)calloc(ncol, sizeof(float));
			sig[i].lcPlc	= (float *)calloc(ncol, sizeof(float));
			sig[i].lcPlc5	= (float *)calloc(ncol, sizeof(float));
			
			sig[i].spfPlc	= (float *)calloc(ncol, sizeof(float));
			sig[i].rusfPlc	= (float *)calloc(ncol, sizeof(float));

			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
			{
				sig[i].spxPspx[j] = 0.;
				sig[i].spfPspx[j] = 0.;
				sig[i].rusfPspx[j] = 0.;
				sig[i].lcPlc[j] = 0.;
				sig[i].lcPlc5[j] = 0.;

				sig[i].spfPlc[j] = 0.;
				sig[i].rusfPlc[j] = 0.;
			}
		}
	}
	else if(market=="J") // Canada 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].tsxPtsx	= (float *)calloc(ncol, sizeof(float));
			sig[i].sxfPtsx	= (float *)calloc(ncol, sizeof(float));

			if( useCommodJ )
			{
				sig[i].oil		= (float *)calloc(ncol, sizeof(float));
				sig[i].gold		= (float *)calloc(ncol, sizeof(float));
				sig[i].longrate = (float *)calloc(ncol, sizeof(float));
			}
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
			{
				sig[i].tsxPtsx[j] = 0.;
				sig[i].sxfPtsx[j] = 0.;

				if( useCommodJ )
				{
					sig[i].oil[j]	  = 0.;
					sig[i].gold[j]	  = 0.;
					sig[i].longrate[j]= 0.;
				}
			}
		}
	}
	else if(market=="E" || (market.length() == 2 && market.substr(0,1) == "E" )) 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].euxPeux	= (float *)calloc(ncol, sizeof(float));
			//sig[i].e5fPeux  = (float *)calloc(ncol, sizeof(float));
			//sig[i].eafPeax = (float *)calloc(ncol, sizeof(float));
			//sig[i].ebfPebx = (float *)calloc(ncol, sizeof(float));
			//sig[i].epfPepx = (float *)calloc(ncol, sizeof(float));
			//sig[i].effPefx = (float *)calloc(ncol, sizeof(float));
			//sig[i].elfPelx = (float *)calloc(ncol, sizeof(float));
			//sig[i].edfPedx = (float *)calloc(ncol, sizeof(float));
			//sig[i].emfPemx = (float *)calloc(ncol, sizeof(float));
			//sig[i].ezfPezx = (float *)calloc(ncol, sizeof(float));

			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
			{
				sig[i].euxPeux[j] = 0.;
				//sig[i].e5fPeux[j] = 0.;
				//sig[i].eafPeax[j] = 0.;
				//sig[i].ebfPebx[j] = 0.;
				//sig[i].epfPepx[j] = 0.;
				//sig[i].effPefx[j] = 0.;
				//sig[i].elfPelx[j] = 0.;
				//sig[i].edfPedx[j] = 0.;
				//sig[i].emfPemx[j] = 0.;
				//sig[i].ezfPezx[j] = 0.;
			}
		}
	}
	else if(market=="T") 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].tsexPtsex	= (float *)calloc(ncol, sizeof(float));
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
				sig[i].tsexPtsex[j] = 0.;

		}
	}
	else if(market=="H") 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].hkxPhkx	= (float *)calloc(ncol, sizeof(float));
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
				sig[i].hkxPhkx[j] = 0.;

		}
	}
	else if(market=="S") 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].auxPaux	= (float *)calloc(ncol, sizeof(float));
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
				sig[i].auxPaux[j] = 0.;
		}
	}
	else if(market=="K") 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].kqsxPkqsx	= (float *)calloc(ncol, sizeof(float));
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
			{
				sig[i].kqsxPkqsx[j] = 0.;
			}
			if(useKFUTS)
			{
				sig[i].kqsfPkqsx	= (float *)calloc(ncol, sizeof(float));
				for(j=0;j<ncol;j++)	
				{
					sig[i].kqsfPkqsx[j] = 0.;
				}
			}
		}
	}
	else if(market=="MJ") 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].jnbPjnb	= (float *)calloc(ncol, sizeof(float));
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
				sig[i].jnbPjnb[j] = 0.;

		}
	}
	else if(market=="G") 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].sgxPsgx	= (float *)calloc(ncol, sizeof(float));
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
				sig[i].sgxPsgx[j] = 0.;
		}
	}
	else if(market=="W") 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].twxPtwx	= (float *)calloc(ncol, sizeof(float));
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
				sig[i].twxPtwx[j] = 0.;
		}
	}
	else if(market=="SS") 
	{
		for(i=0;i<nrow;i++)
		{
			sig[i].brxPbrx	= (float *)calloc(ncol, sizeof(float));
			sig[i].gPts = ncol;
			for(j=0;j<ncol;j++)	
				sig[i].brxPbrx[j] = 0.;

		}
	}
	return sig;
}

dynCoVar* CALL_CONVENTION dynCoVarcallocV(int nrow, int ncol)
{
	// nrow is say days; ncol is gPts
	dynCoVar* cov;
	cov = (dynCoVar*)calloc(nrow, sizeof(dynCoVar)); 
	int lcov = ncol*(ncol+1);
	lcov = lcov/2;
	for(int i=0;i<nrow;i++)
	{
		cov[i].rhs     = dvcalloc(ncol);
		cov[i].rhs2    = dvcalloc(ncol);
		cov[i].meanSig = dvcalloc(ncol);
		cov[i].cov     = dvcalloc(lcov);
	}
	// initialize
	for(int i=0;i<nrow;i++)
	{
		cov[i].size = ncol;
		cov[i].date =0;
		cov[i].npts =0;
		cov[i].meanTar[0]=cov[i].meanTar[1]=0;
	}
	return cov;
}

dynCoVar** CALL_CONVENTION dynCoVarcallocM(int ndts, int nrow, int ncol)
{
	dynCoVar** cov;
	cov = (dynCoVar**)calloc(ndts, sizeof(dynCoVar*)); 
	for(int i=0;i<ndts;i++)
		cov[i]=dynCoVarcallocV(nrow,ncol);
	return cov;
}

void CALL_CONVENTION gSigfree(gSig* sig, int nrow)
{
	for(int i=0;i<nrow;i++)
	{
		if(	sig[i].spxPspx != NULL )
			free(sig[i].spxPspx);
		if(	sig[i].spfPspx != NULL )
			free(sig[i].spfPspx);
		if(	sig[i].rusfPspx != NULL )
			free(sig[i].rusfPspx);
		if(	sig[i].lcPlc != NULL )	
			free(sig[i].lcPlc);
		if(	sig[i].lcPlc5 != NULL )	
			free(sig[i].lcPlc5);
		if(	sig[i].spfPlc != NULL )	
			free(sig[i].spfPlc);
		if(	sig[i].rusfPlc != NULL )		
			free(sig[i].rusfPlc);
		//tsx
		if(	sig[i].tsxPtsx != NULL )		
			free(sig[i].tsxPtsx);
		if(	sig[i].sxfPtsx != NULL )		
			free(sig[i].sxfPtsx);

		//eu 
		if(	sig[i].euxPeux != NULL )		
			free(sig[i].euxPeux);
		//if(	sig[i].e5fPeux != NULL )		
		//	free(sig[i].e5fPeux);
		//if(	sig[i].eafPeax != NULL )		
		//	free(sig[i].eafPeax);
		//if(	sig[i].ebfPebx != NULL )		
		//	free(sig[i].ebfPebx);
		//if(	sig[i].epfPepx != NULL )		
		//	free(sig[i].epfPepx);
		//if(	sig[i].effPefx != NULL )		
		//	free(sig[i].effPefx);
		//if(	sig[i].elfPelx != NULL )		
		//	free(sig[i].elfPelx);
		//if(	sig[i].edfPedx != NULL )		
		//	free(sig[i].edfPedx);
		//if(	sig[i].emfPemx != NULL )		
		//	free(sig[i].emfPemx);
		//if(	sig[i].ezfPezx != NULL )		
		//	free(sig[i].ezfPezx);

		// asia
		if(	sig[i].tsexPtsex != NULL )		// jp
			free(sig[i].tsexPtsex);	
		if(	sig[i].hkxPhkx != NULL )		// hk
			free(sig[i].hkxPhkx);
		if(	sig[i].auxPaux != NULL )		// au
			free(sig[i].auxPaux);			
		if(	sig[i].kqsxPkqsx != NULL )		// kr
			free(sig[i].kqsxPkqsx);
		if(	sig[i].kqsfPkqsx != NULL )		// kr
			free(sig[i].kqsfPkqsx);
		if(	sig[i].sgxPsgx != NULL )		// sg
			free(sig[i].sgxPsgx);
		if(	sig[i].twxPtwx != NULL )		// tw	
			free(sig[i].twxPtwx);

		// africa
		if(	sig[i].jnbPjnb != NULL )		
			free(sig[i].jnbPjnb);

		// commodity
		if(	sig[i].oil != NULL )		
			free(sig[i].oil);
		if(	sig[i].gold != NULL )		
			free(sig[i].gold);
		if(	sig[i].longrate != NULL )		
			free(sig[i].longrate);
	}
	free(sig);
	return;
}

void CALL_CONVENTION dynCoVarfreeV(dynCoVar* cov, int nrow)
{
	for(int i=0;i<nrow;i++)
	{
		free(cov[i].rhs);
		free(cov[i].rhs2);
		free(cov[i].meanSig);
		free(cov[i].cov);
	}
	free(cov);
	return;
}

void CALL_CONVENTION dynCoVarfreeM(dynCoVar** cov, int ndts, int nrow)
{
	for(int i=0;i<ndts;i++)
		dynCoVarfreeV(cov[i], nrow);	
	
	free(cov);
	return;
}

hfData*** CALL_CONVENTION callochfDataTensor(int nsyms, int ndays, int gPts)
{
	int i,j,k;
	hfData ***dat;
	dat = (hfData ***)calloc(nsyms, sizeof(hfData**));
	for(i=0;i<nsyms;i++)
	{
		dat[i] = (hfData **)calloc(ndays, sizeof(hfData*));
		for(j=0;j<ndays;j++)
		{
			dat[i][j] = (hfData *)calloc(gPts, sizeof(hfData));
			for(k=0;k<gPts;k++)
			{
				dat[i][j][k].ok = 0;
				dat[i][j][k].x  = 0.;
			}
		}
	}
	return dat;
}

void CALL_CONVENTION freehfDataTensor(hfData*** dat, int nsyms, int ndays, int gPts)
{
	int i,j;
	for(i=0;i<nsyms;i++)
	{
		for(j=0;j<ndays;j++)
			free(dat[i][j]);
		free(dat[i]);			
	}
	free(dat);

	return;
}

double** CALL_CONVENTION dmatcalloc(int nrow, int ncol)
{
	int i,j;
	double **mat;
	mat = (double **)calloc(nrow, sizeof(double*));   
	for(i=0;i<nrow;i++)
		mat[i] = (double *)calloc(ncol, sizeof(double));
	for(i=0;i<nrow;i++)
	{
		for(j=0;j<ncol;j++)	mat[i][j]=0.;
	}
	return mat;
}

void CALL_CONVENTION dmatfree(double** mat, int nrow)
{
	for(int i=0;i<nrow;i++)
		free(mat[i]);
	free(mat);
	return;
}

float** CALL_CONVENTION fmatcalloc(int nrow, int ncol)
{
	int i,j;
	float **mat;
	mat = (float **)calloc(nrow, sizeof(float*));   
	for(i=0;i<nrow;i++)
		mat[i] = (float *)calloc(ncol, sizeof(float));
	for(i=0;i<nrow;i++)
	{
		for(j=0;j<ncol;j++)	mat[i][j]=0.;
	}
	return mat;
}

float* CALL_CONVENTION fvcalloc(int nrow)
{
	int i;
	float *vec;
	vec = (float *)calloc(nrow, sizeof(float));   
	for(i=0;i<nrow;i++)
	 vec[i]=0.;
	return vec;
}

void CALL_CONVENTION fmatfree(float** mat, int nrow)
{
	for(int i=0;i<nrow;i++)
		free(mat[i]);
	free(mat);
	return;
}

double* CALL_CONVENTION dvcalloc(int nrow)
{
	int i;
	double *vec;
	vec = (double *)calloc(nrow, sizeof(double));   
	for(i=0;i<nrow;i++)
	 vec[i]=0.;
	return vec;
}

long* CALL_CONVENTION lvcalloc(int nrow)
{
	int i;
	long *vec;
	vec = (long *)calloc(nrow, sizeof(long));   
	for(i=0;i<nrow;i++)
	 vec[i]=0.;
	return vec;
}

int** CALL_CONVENTION imatcalloc(int nrow, int ncol)
{
	int i,j;
	int **mat;
	mat = (int **)calloc(nrow, sizeof(int*));   
	for(i=0;i<nrow;i++)
		mat[i] = (int *)calloc(ncol, sizeof(int));
	for(i=0;i<nrow;i++)
	{
		for(j=0;j<ncol;j++)	mat[i][j]=0;
	}
	return mat;
}

long** CALL_CONVENTION longmatcalloc(int nrow, int ncol)
{
	int i,j;
	long **mat;
	mat = (long **)calloc(nrow, sizeof(long*));   
	for(i=0;i<nrow;i++)
		mat[i] = (long *)calloc(ncol, sizeof(long));
	for(i=0;i<nrow;i++)
	{
		for(j=0;j<ncol;j++)	mat[i][j]=0;
	}
	return mat;
}

short** CALL_CONVENTION shortmatcalloc(int nrow, int ncol)
{
	int i,j;
	short **mat;
	mat = (short **)calloc(nrow, sizeof(short*));   
	for(i=0;i<nrow;i++)
		mat[i] = (short *)calloc(ncol, sizeof(short));
	for(i=0;i<nrow;i++)
	{
		for(j=0;j<ncol;j++)	mat[i][j]=0;
	}
	return mat;
}

void CALL_CONVENTION imatfree(int** mat, int nrow)
{
	for(int i=0;i<nrow;i++)
		free(mat[i]);
	free(mat);
	return;
}

void CALL_CONVENTION shortmatfree(short** mat, int nrow)
{
	for(int i=0;i<nrow;i++)
		free(mat[i]);
	free(mat);
	return;
}

void CALL_CONVENTION longmatfree(long** mat, int nrow)
{
	for(int i=0;i<nrow;i++)
		free(mat[i]);
	free(mat);
	return;
}

void CALL_CONVENTION getValidDates(int useDay, int ndts, int* dts, string market)
{
	// this function takes a date, useDay, and gets the ndts that are strictly prior to it on which there 
	// is valid tick data. the choices are: 1. valid nbb0, valid tob, valid both. 
	// get rid of flags and just go for simplicity: dates prior to 11/02/05 are nbbo ok; after 11/02/05 both nbbo and tob ok
	// get all the most recent valid days and check whether this is enough	
	
	ODBCConnection eqData;
	char sqlCmd[LARGEBUFFSIZE]; 
	if( market=="U" || market=="F"|| market=="P"|| market=="X")
	{
		eqData.Set("equitydata","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataElvOk WHERE dataOK = 1 AND "
			        " arcaOK = 1 and inetOK = 1 and nyseOK = 1 "
					" and ( batsOK = 1 or idate < 20071121) "
					" and ( edgxOK = 1 or idate < 20080710) "
					" AND idate < %d "
					" and (idate < 20070806 or idate > 20070810) order by idate asc",
					   useDay);
	}
	else if(market=="J")
	{
		eqData.Set("hfstockTsx","mercator1","DBacc101");
		sprintf(sqlCmd, "select idate from tickdataOK "
			"where market in ('J') and dataOK=1 "
			"and idate between 20050101 and 20090216 and idate < % d "
			"group by idate "
			"having count(*) = 1 "
			"union "
			"select idate from tickdataOK  "
			"where market in ('J','P','C') and dataOK=1 "
			"and idate between 20090217 and 20090831 and idate < % d "
			"group by idate "
			"having count(*) = 3 "
			"union "
			"select idate from tickdataOK  "
			"where market in ('J','P','H','C') and dataOK=1 "
			"and idate between 20090901 and 20440101 and idate < %d "
			"group by idate "
			"having count(*) = 4 "
			"order by idate ", useDay, useDay, useDay);
	}
	else if(market=="L")
	{
		eqData.Set("hfStockEU","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = '%s' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc", market.c_str(),useDay);
	}
	else if(market.length() == 2 && market.substr(0,1) == "E") 
	{
		string mkt = market.substr(1,2);
		eqData.Set("hfStockEU","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = '%s' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc", mkt.c_str(),useDay);
	}
	else if(market=="E") // euronext ---> 
	{
		eqData.Set("hfStockEU","mercator1","DBacc101");
		sprintf(sqlCmd,"select idate from tickdataOK  where market "
			"IN ('A','B','F','I','P','Z','X','C','W','Y','M','D','O','L') and idate <%d "
			"group by idate "
			"having count(*) = 14 and sum(dataOK) >= 10 and sum(bookdataOK) >= 10 "
			"order by idate asc ",useDay); 
	}
	else if(market=="T") //
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'T' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc",useDay);
	}
	else if(market=="H") // 
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'H' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc",useDay);
	}
	else if(market=="S") // 
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'S' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc",useDay);
	}
	else if(market=="K") // 
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'K' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc",useDay);
	}
	else if(market=="MJ") // 
	{
		eqData.Set("hfstockMA","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'J' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc",useDay);
	}
	else if(market=="G") // 
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'G' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc",useDay);
	}
	else if(market=="W") // 
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'W' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc",useDay);
	}
	else if(market=="SS") // 
	{
		eqData.Set("hfstocksa","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'S' and idate < %d AND dataOk = 1 and bookdataOK = 1 order by idate asc",useDay);
	}
	eqData.Open();

	vector<vector<string> >   okDts;
	eqData.ReadTable(sqlCmd,&okDts);
	int nOkDts = (int)okDts.size();	

	int istart = max(0, ndts-nOkDts);
	for(int i=istart;i<ndts;i++)
		dts[i] = atoi(okDts[nOkDts-ndts+i][0].c_str());			

	return;
}

void  CALL_CONVENTION getValidDatesSdEd(int useDay, int sdate, int *ndts, int* dts, int flag, string market)
{
	// this function is similar to the one above except that it gets all the dates >= sdate and < useDate
	// flag[0] = 1 fill dates; first call this function to get the number of dates

	ODBCConnection eqData;   	
	char sqlCmd[LARGEBUFFSIZE]; 

	if( market=="U" || market == "F"|| market == "P"|| market == "X") //  && useConsolBookBBO) // excludeLo: make this permanent
	{
		eqData.Set("equitydata","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataElvOk WHERE dataOK = 1 AND "
			        " arcaOK = 1 and inetOK = 1 and nyseOK = 1 "
					" and ( batsOK = 1 or idate < 20071121) "
					" and ( edgxOK = 1 or idate < 20080710) "
					" AND idate < %d AND idate >= %d "
					" and (idate < 20070806 or idate > 20070810) order by idate asc",
					   useDay, sdate);
	}
	else if(market=="J")
	{
		eqData.Set("hfstockTsx","mercator1","DBacc101");
		sprintf(sqlCmd, "select idate from tickdataOK "
			"where market in ('J') and dataOK=1 "
			"and idate between 20050101 and 20090216 and idate < % d and idate >= %d "
			"group by idate "
			"having count(*) = 1 "
			"union "
			"select idate from tickdataOK  "
			"where market in ('J','P','C') and dataOK=1 "
			"and idate between 20090217 and 20090831 and idate < % d and idate >= %d "
			"group by idate "
			"having count(*) = 3 "
			"union "
			"select idate from tickdataOK  "
			"where market in ('J','P','H','C') and dataOK=1 "
			"and idate between 20090901 and 20440101 and idate < %d and idate >= %d "
			"group by idate "
			"having count(*) = 4 "
			"order by idate ", useDay, sdate, useDay, sdate, useDay, sdate);
	}
	else if(market=="L")
	{
		eqData.Set("hfStockEU","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = '%s' and idate < %d AND dataOk = 1 and bookdataOK = 1 and idate >= %d order by idate asc",market.c_str(),useDay,sdate);
	}
	else if(market.length() == 2 && market.substr(0,1) == "E") 
	{
		string mkt = market.substr(1,2);
		eqData.Set("hfStockEU","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = '%s' and idate < %d AND dataOk = 1 and idate >= %d order by idate asc",mkt.c_str(),useDay,sdate);
	}
	else if(market=="E")
	{
		eqData.Set("hfStockEU","mercator1","DBacc101");
		sprintf(sqlCmd,"select idate from tickdataOK  where market "
			"IN ('A','B','F','I','P','Z','X','C','W','Y','M','D','O','L') and idate <%d and idate >= %d "
			"group by idate "
			"having count(*) = 14 and sum(dataOK) >= 10 and sum(bookdataOK) >= 10 "
			"order by idate asc ",useDay,sdate); 
	}
	else if(market=="T")
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'T' and idate < %d AND dataOk = 1 and idate >= %d and bookdataOK = 1 order by idate asc",useDay,sdate);
	}
	else if(market=="H")
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'H' and idate < %d AND dataOk = 1 and idate >= %d and bookdataOK = 1 order by idate asc",useDay,sdate);
	}
	else if(market=="S")
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'S' and idate < %d AND dataOk = 1 and idate >= %d and bookdataOK = 1 order by idate asc",useDay,sdate);
	}
	else if(market=="K") // 
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'K' and idate < %d AND dataOk = 1 and idate >= %d and bookdataOK = 1 order by idate asc",useDay,sdate);
	}
	else if(market=="MJ") // 
	{
		eqData.Set("hfstockMA","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'J' and idate < %d AND dataOk = 1 and idate >= %d and bookdataOK = 1 order by idate asc",useDay,sdate);
	}
	else if(market=="G")
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'G' and idate < %d AND dataOk = 1 and idate >= %d and bookdataOK = 1 order by idate asc",useDay,sdate);
	}
	else if(market=="W")
	{
		eqData.Set("hfstockAsia","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'W' and idate < %d AND dataOk = 1 and idate >= %d and bookdataOK = 1 order by idate asc",useDay,sdate);
	}
	else if(market=="SS")
	{
		eqData.Set("hfstocksa","mercator1","DBacc101");
		sprintf(sqlCmd,"SELECT idate FROM tickDataOK WHERE market = 'S' and idate < %d AND dataOk = 1 and idate >= %d and bookdataOK = 1 order by idate asc",useDay,sdate);
	}
	eqData.Open();

	vector<vector<string> >   okDts;
	eqData.ReadTable(sqlCmd,&okDts);
	if(flag==0)
		*ndts = (int)okDts.size();	
	else
		for(int i=0;i<*ndts;i++)
			dts[i] = atoi(okDts[i][0].c_str());			
	return;
}

void CALL_CONVENTION SgetValidDates(
				 long* SuseDay,  // day on which filers should be used
				 long* Ssdate, 
				 long* Sndts, 
				 long* Sdts, 
				 long* Sflag  // flag[0] = 1 get ndts;
				)
{
		int useDay = *SuseDay;
		int ndts=0;
		int* dts;
		int sdate = *Ssdate;
		string market="N";
	
		if(Sflag[0]==0)
		{
			// figure out how many dates
			int tdts=0;
			getValidDatesSdEd(useDay, sdate, &ndts, &tdts, 0,market);
		}

		else
			ndts = *Sndts;
		
		dts = (int *)calloc(ndts,sizeof(int) );	
		for(int i =0; i<ndts; i++)
			dts[i]=0;

		if(Sflag[0]==0)
				getValidDatesSdEd(useDay, sdate, &ndts, dts, 1,market);
			
		else
			getValidDates(useDay,ndts, dts, 0);
		
		if(Sflag[1]==1) // fill the Sdts; ow used for getting the number of dates
			for(int i=0;i<ndts;i++)
				Sdts[i] = dts[i];
		
		*Sndts=ndts;

		free(dts); 
		return; 
}

void JMErr(char* mes1,char* mes2)
{
	
/*	char in[50];
	fprintf(stderr,"ERROR: In %s, %s\n",mes1,mes2);
	fprintf(stderr,"  EXIT    \n\a");
	fprintf(stderr,"press any key to continue\n"); gets(in); //added for Splus
		exit(-1); */
	return;
}

void *MyCalloc(long num, long size, char *callingprog) {
/*
   Alloc's num * size bytes and returns pointer to memory.
   Space is zero'd out.  Checks for failure.
*/
  char *name="MyCalloc()";
  char buf[100];
  void *ptr;
  if (num<=0 || !size)  {
    sprintf(buf, "Call to MyCalloc in %s for <=0 bytes", callingprog);
    JMErr(name,buf);
  }
  ptr = (void *) calloc((int) num, (int) size);
  if (ptr == (void *) NULL) {
    sprintf(buf, "Calloc failure for %ld x %ld bytes in %s", num, size, callingprog);
    JMErr(name,buf);
  }
/* Commented out by MCC, 20Jan95
  if (a != (ALLOC *) NULL) AddPointer(ptr);
*/
  return ptr;
}

vector<string> CALL_CONVENTION GetFiles(const string& pattern)
{ 
	vector<string> retval;
    struct _finddata_t fileinfo;
	int fileFindHandle=_findfirst(pattern.c_str(),&fileinfo);
	if(fileFindHandle!=-1)
	{     
		do
		{     
			retval.push_back(fileinfo.name);
		}while(_findnext(fileFindHandle,&fileinfo)!=-1);

    }
     else
		ERROR_HANDLER("no files found for pattern: "+pattern,EL_WARNING);

      _findclose(fileFindHandle);
      return retval;
}

bool CALL_CONVENTION IsAtLocation(const std::string& str,char c,unsigned loc)
{     
	bool retval=false;
	if(str.length()>loc)
	{     
		retval=(str.c_str()[loc]==c);
	}
    return retval;
}

