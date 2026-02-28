#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;


double ExpFitError(const double* x,const void* params)
{	const FitParams* fpa=(const FitParams*)params;
	
	double msq=0.;
	for(int u=0;u<fpa->nPts;++u)
		msq+=SQR(fpa->yValues[u] -x[0]*exp(-x[1]*fpa->xValues[u]));

	return msq/fpa->nPts;
}

double PowExpFitError(const double* x,const void* params)
{	const FitParams* fpa=(const FitParams*)params;
	
	double msq=0.;
	for(int u=0;u<fpa->nPts;++u)
		msq+=SQR(fpa->yValues[u] -x[0]* pow(fpa->xValues[u], x[2]) * exp(-x[1]*fpa->xValues[u] ));

	return msq/fpa->nPts;
}

double GaussTailFitError(const double* x,const void* params)
{
	const FitParams* fpa=(const FitParams*)params;
	
	double msq=0.;
	for(int u=0;u<fpa->nPts;++u)
		msq+=SQR(fpa->yValues[u] -x[0]*exp(-x[1]* SQR(fpa->xValues[u]+x[2]) ));

	return msq/fpa->nPts;
}

double gaussTail(double x, double* p)
{
	return p[0]*exp(-p[1]* SQR(x+p[2])) ;
}

double PowGuassTailFitError(const double* x,const void* params)
{
	const FitParams* fpa=(const FitParams*)params;
	double msq=0.;

	for(int u=0;u<fpa->nPts;++u)
		msq+=SQR(fpa->yValues[u] - x[0] * pow(fpa->xValues[u], .25) * exp(-x[1]* SQR(fpa->xValues[u]+x[2]) ) );

	return msq/fpa->nPts;
}

double powGaussTail(double x, double* p)
{
	return p[0] * pow(x, .25) * exp(-p[1]* SQR(x+p[2])) ;	
}

double PowerLawFitError(const double* x,const void* params)
{
	const FitParams* fpa=(const FitParams*)params;
	double msq=0.;

	for(int u=0;u<fpa->nPts;++u)
		msq+=SQR(fpa->yValues[u] - x[0]/pow( fpa->xValues[u] + fabs(x[1]), x[2]) );

	return msq/fpa->nPts;
}

int CALL_CONVENTION choldc(double** matrix,	// matrix A = L L^T
			int np,				// dimension of matrix
			double* dp )		// where diagonal of L is stored 
{		                        
	// Cholesky decomposition. Calculates lower triangular matrix L such that positive definite symmetric matrix A = L L^T.
	// Stores the off diagonal terms of L in the lower part of A (only the upper diagonal half of A needs to be specified on input).
	// Stores the diagonal part of L in *dp. 
	// Returns 1 if sucessful; zero if not.

	int i,j,k;   
	int ok=1;
	double sum;                        

	for( i=0; i<np; i++ )
	{
		for( j=i; j<np; j++ )
		{
			sum = matrix[i][j];
			k = i;
			while ( --k >= 0 )
				sum -= matrix[i][k] * matrix[j][k];
			if ( i==j )
			{
				if (sum <= 0.0)
				{
					ERROR_HANDLER("Singular or non-positive definite matrix in routine choldc",EL_WARNING);
					ok=0;
					return ok;
				}
				else
					dp[i] = sqrt( sum );
			}
			else
				matrix[j][i] = sum / dp[i];
		}
	}
	return ok;
}

void CALL_CONVENTION cholsl( double** matrix,
	     int np,
	     double* dp,
	     double* b,    // rhs of linear equation A x = b 
	     double* x)    // soultion
{
	// Uses the Cholesky decomposition of a positive definite matrix, produced by choldc, to
	// solve the linear equation A x = L L^T x = b by backsubstitution (L is lower triangular) 

	int i,k;                      
	double sum;                   
    
	for( i=0; i<np; i++ )
	{
		sum = b[i];
		k = i;
		while ( --k >= 0 )
			sum -= matrix[i][k] * x[k];
		x[i] = sum / dp[i];
    }

	for( i=np-1; i>=0; i-- )
    {
		sum = x[i];
		k = i;
		while ( ++k < np )
			sum -= matrix[k][i] * x[k];
		x[i] = sum / dp[i];
    }
    return;
}


///////////////////////////// MC UTILS 

double Maximum(double *x, long n) {
/*
   Finds the maximum value in an array of data.
*/
  double max;
  long i;
  max = x[0];
  for (i = 1;  i < n;  i++)
    if (x[i] > max) max = x[i];
  return max;
}

#define IA 16807
#define IM 2147483647
#define AM (1.0/IM)
#define IQ 127773
#define IR 2836
#define MASK 123459876

float CALL_CONVENTION ran0(long *idum)
{
	long k;
	float ans;

	*idum ^= MASK;
	k=(*idum)/IQ;
	*idum=IA*(*idum-k*IQ)-IR*k;
	if (*idum < 0) *idum += IM;
	ans=AM*(*idum);
	*idum ^= MASK;
	return ans;
}
#undef IA
#undef IM
#undef AM
#undef IQ
#undef IR
#undef MASK

void CALL_CONVENTION indexxFloat(long *indx, long n, float *arrin) {
	// Arrange indx[] so arrin[indx[j]] j=1,2,..,n is sorted.
        long l,j,ir,indxt,i;
        float q;
 
        l=(n >> 1) + 1;
        ir=n;
        for (;;) {
                if (l > 1)
                        q=arrin[(indxt=indx[--l])];
                else {
                        q=arrin[(indxt=indx[ir])];
                        indx[ir]=indx[1];
                        if (--ir == 1) {
                                indx[1]=indxt;
                                return;
                        }
                }
                i=l;
                j=l << 1;
                while (j <= ir) {
                        if (j < ir && arrin[indx[j]] < arrin[indx[j+1]]) j++;
                        if (q < arrin[indx[j]]) {
                                indx[i]=indx[j];
                                j += (i=j);
                        }
                        else j=ir+1;
                }
                indx[i]=indxt;
        }
}

void CALL_CONVENTION NrcwrapIndexxFloat(long n, float *arrin, long *indx, long flag) {
 // if(flag) assumes indx is uninitialized.
 long i;
        if(flag) {for (i=0;i<n;i++) indx[i]=i;}
 else ; /* there is useful indexing inromation already in indx */
 indexxFloat(indx-1,n,arrin);
}

// examples of function calls to dfpmin
float testfuncj(const float* a,const void* params)
{
	const FitParams* fpa=(const FitParams*)params;
	float s;
	s=100*(a[0]-fpa->yValues[1])*(a[0]-fpa->yValues[1]) + (a[1]-fpa->yValues[2])*(a[1]-fpa->yValues[2]);
	return s;
}

void testfuncjg(const float* a, const void* params, float* g)
{
	const FitParams* fpa=(const FitParams*)params;
	g[0]=200*(a[0]-fpa->yValues[1]);
	g[1]=2*(a[1]-fpa->yValues[2]);
	return;
}
// called from main program
/*	float p[2]; p[0]=6;p[1]=-3;
	int n=2; float gtol = .0001F; int iter =0;
	float fret=0;
	FitParams fpa; 
 	fpa.nPts = 3;
	double* x;
	double* y;
	x =(double *)calloc(fpa.nPts, sizeof(double));
	y =(double *)calloc(fpa.nPts, sizeof(double));
	x[0]=0;x[1]=1;x[2]=2;y[0]=0;y[1]=1;y[2]=4;
	fpa.xValues = x;
	fpa.yValues = y;
	dfpmin(p,n,gtol,&iter,&fret,testfuncj,testfuncjg,(const void*)&fpa);
	free(x);
	free(y);
*/


// find the root of a 1-d function when you know the first derivavtive; this 
// is a safe implementation of netwon-ralphson
#define MAXIT 100
float rtsafe(void (*funcd)(float, float *, float *), float x1, float x2,
	float xacc)
{
//	void nrerror(char error_text[]);
	int j;
	float df,dx,dxold,f,fh,fl;
	float temp,xh,xl,rts;

	(*funcd)(x1,&fl,&df);
	(*funcd)(x2,&fh,&df);
	if ((fl > 0.0 && fh > 0.0) || (fl < 0.0 && fh < 0.0))
	ERROR_HANDLER("Root must be bracketed in rtsafe",EL_WARNING);
//		nrerror("Root must be bracketed in rtsafe");
	if (fl == 0.0) return x1;
	if (fh == 0.0) return x2;
	if (fl < 0.0) {
		xl=x1;
		xh=x2;
	} else {
		xh=x1;
		xl=x2;
	}
	rts=0.5*(x1+x2);
	dxold=fabs(x2-x1);
	dx=dxold;
	(*funcd)(rts,&f,&df);
	for (j=1;j<=MAXIT;j++) {
		if ((((rts-xh)*df-f)*((rts-xl)*df-f) >= 0.0)
			|| (fabs(2.0*f) > fabs(dxold*df))) {
			dxold=dx;
			dx=0.5*(xh-xl);
			rts=xl+dx;
			if (xl == rts) return rts;
		} else {
			dxold=dx;
			dx=f/df;
			temp=rts;
			rts -= dx;
			if (temp == rts) return rts;
		}
		if (fabs(dx) < xacc) return rts;
		(*funcd)(rts,&f,&df);
		if (f < 0.0)
			xl=rts;
		else
			xh=rts;
	}
//	nrerror("Maximum number of iterations exceeded in rtsafe");
	ERROR_HANDLER("Maximum number of iterations exceeded in rtsafe",EL_WARNING);
	return 0.0;
}
#undef MAXIT





#define ALF 1.0e-4
#define TOLX 1.0e-7
// xnew = xold + lamda p; find  0 < lamda <= 1 so that f(xold + lamda p) has decreased "enough"
// n = dimension of space; xold = point in that space; fold, f = value of function at points
// xold, xnew
// g = gradient of function at xold; p = direction in the n dimensional space; finds 
// a new point xnew along the direction p from xold where func has decreased "enough"
void CALL_CONVENTION lnsrch(int n, float xold[], float fold, float g[], float p[], float x[],
	float *f, float stpmax, int *check, RealFuncMultiF *func,const void *params)
{
	int i;
	float a,alam,alam2,alamin,b,disc,f2,fold2,rhs1,rhs2,slope,sum,temp,
		test,tmplam;

	*check=0;
	for (sum=0.0,i=0;i<n;i++) sum += p[i]*p[i];
	sum=sqrt(sum);
	if (sum > stpmax)
		for (i=0;i<n;i++) p[i] *= stpmax/sum;
	for (slope=0.0,i=0;i<n;i++)
		slope += g[i]*p[i];
	test=0.0;
	for (i=0;i<n;i++) {
		temp=fabs(p[i])/FMAX(fabs(xold[i]),1.0);
		if (temp > test) test=temp;
	}
	alamin=TOLX/test;
	alam=1.0;
	for (;;) {
		for (i=0;i<n;i++) x[i]=xold[i]+alam*p[i];
//		*f=(*func)(x);
		*f=(*func)(x,params);
		if (alam < alamin) {
			for (i=0;i<n;i++) x[i]=xold[i];
			*check=1;
			return;
		} else if (*f <= fold+ALF*alam*slope) return;
		else {
			if (alam == 1.0)
				tmplam = -slope/(2.0*(*f-fold-slope));
			else {
				rhs1 = *f-fold-alam*slope;
				rhs2=f2-fold2-alam2*slope;
				a=(rhs1/(alam*alam)-rhs2/(alam2*alam2))/(alam-alam2);
				b=(-alam2*rhs1/(alam*alam)+alam*rhs2/(alam2*alam2))/(alam-alam2);
				if (a == 0.0) tmplam = -slope/(2.0*b);
				else {
					disc=b*b-3.0*a*slope;
					if (disc<0.0) ERROR_HANDLER("Roundoff problem in lnsrch.",EL_WARNING);
					else tmplam=(-b+sqrt(disc))/(3.0*a);
				}
				if (tmplam>0.5*alam)
					tmplam=0.5*alam;
			}
		}
		alam2=alam;
		f2 = *f;
		fold2=fold;
		alam=FMAX(tmplam,0.1*alam);  
	}
}
#undef ALF
#undef TOLX

#define ITMAX 200
#define EPS 3.0e-8
#define TOLX (4*EPS)
#define STPMX 100.0

#define FREEALL delete xi;delete pnew; \
fmatfree(hessin,n);delete hdg;delete g;delete dg;
// starting at point p in an n dimensional space, minimize func
// using the gradient calculated in dfunc
// gtol is the convergence requirement for the grad; returned is 
// iter, fret and p; 
void CALL_CONVENTION dfpmin(float p[], int n, float gtol, int *iter, float *fret,
	RealFuncMultiF *func, VectorFuncMultiF *dfunc, const void *params)
{
	int check,i,its,j;
	float den,fac,fad,fae,fp,stpmax,sum=0.0,sumdg,sumxi,temp,test;
	float *dg,*g,*hdg,**hessin,*pnew,*xi;

	dg=new float[n];
	g=new float[n];
	hdg=new float[n];
	hessin=fmatcalloc(n,n);
	pnew=new float[n];
	xi=new float[n];
//	fp=(*func)(p);
	fp=(*func)(p,params);
//	(*dfunc)(p,g);
	(*dfunc)(p,params,g);
	for (i=0;i<n;i++) {
		for (j=0;j<n;j++) hessin[i][j]=0.0;
		hessin[i][i]=1.0;
		xi[i] = -g[i];
		sum += p[i]*p[i];
	}
	stpmax=STPMX*FMAX(sqrt(sum),(float)n);
	for (its=0;its<ITMAX;its++) {
		*iter=its;
		lnsrch(n,p,fp,g,xi,pnew,fret,stpmax,&check,func,params);
		fp = *fret;
		for (i=0;i<n;i++) {
			xi[i]=pnew[i]-p[i];
			p[i]=pnew[i];
		}
		test=0.0;
		for (i=0;i<n;i++) {
			temp=fabs(xi[i])/FMAX(fabs(p[i]),1.0);
			if (temp > test) test=temp;
		}
		if (test < TOLX) {
			FREEALL
			return;
		}
		for (i=0;i<n;i++) dg[i]=g[i];
//		(*dfunc)(p,g);
		(*dfunc)(p,params,g);
		test=0.0;
		den=FMAX(*fret,1.0);
		for (i=0;i<n;i++) {
			temp=fabs(g[i])*FMAX(fabs(p[i]),1.0)/den;
			if (temp > test) test=temp;
		}
		if (test < gtol) {
			FREEALL
			return;
		}
		for (i=0;i<n;i++) dg[i]=g[i]-dg[i];
		for (i=0;i<n;i++) {
			hdg[i]=0.0;
			for (j=0;j<n;j++) hdg[i] += hessin[i][j]*dg[j];
		}
		fac=fae=sumdg=sumxi=0.0;
		for (i=0;i<n;i++) {
			fac += dg[i]*xi[i];
			fae += dg[i]*hdg[i];
			sumdg += SQR(dg[i]);
			sumxi += SQR(xi[i]);
		}
		if (fac*fac > EPS*sumdg*sumxi) {
			fac=1.0/fac;
			fad=1.0/fae;
			for (i=0;i<n;i++) dg[i]=fac*xi[i]-fad*hdg[i];
			for (i=0;i<n;i++) {
				for (j=0;j<n;j++) {
					hessin[i][j] += fac*xi[i]*xi[j]
					-fad*hdg[i]*hdg[j]+fae*dg[i]*dg[j];
				}
			}
		}
		for (i=0;i<n;i++) {
			xi[i]=0.0;
			for (j=0;j<n;j++) xi[i] -= hessin[i][j]*g[j];
		}
	}
	ERROR_HANDLER("too many iterations in dfpmin",EL_WARNING);
	FREEALL 
}

#undef ITMAX
#undef EPS
#undef TOLX
#undef STPMX
#undef FREEALL

void statsObject::mEV(float* pred, float* tar, float* cost, int cattar,
		int nrow, statinfo *si)
{
	// modified to look at tradable predictions - those that 
	// beat a cost (in bps) and half sprd
	// there are two cases: cattar = 0 (standard) and cattar = 1 (new)
	
	float sumtarB=0;
	float sumpredB=0;
	int   ntrdsB=0;
	float sumtarS=0;
	float sumpredS=0;
	int   ntrdsS=0;
	
	if(cattar==0)
	{
		for(int i=0;i<nrow;i++)
		{
			if( fabs(pred[i]) < cost[i])
				continue; 
			else if(pred[i] > cost[i])
			{
				sumtarB  += (tar[i] - cost[i]);
				sumpredB += (pred[i] - cost[i]);
				++ntrdsB;
			}
			else if(-pred[i] > cost[i])
			{
				sumtarS  +=  (-tar[i] - cost[i]) ;
				sumpredS +=  (-pred[i] - cost[i]) ;
				++ntrdsS;
			}
		}
	}
//	else
//	{
//		for(int i=0;i<nrow;i++)
//		{
//// buy/do nothing/sell		
//			//if( pred[i] == 1)
//			//	continue; 
//			//else if(pred[i]==2)
//			//{
//			//	sumtar  += (tar[i] - cost[i]);
//			//	++ntrds[0];
//			//}
//			//else if(pred[i]==0)
//			//{
//			//	sumtar  +=  (-tar[i] - cost[i]) ;
//			//	++ntrds[0];
//			//}
//			// binary 
//			if( pred[i] == -1)
//				continue; 
//			// OK for buy tree but not for sell tree!
//			else if(pred[i]==1)
//			{
//				sumtar  += (tar[i] - cost[i]);
//				++ntrds[0];
//			}
//			//else if(pred[i]==0)
//			//{
//			//	sumtar  +=  (-tar[i] - cost[i]) ;
//			//	++ntrds[0];
//			//}
//		}
//	}
//
	si->ev[0]=sumtarB;
	si->of[0]=sumpredB-sumtarB;
	si->ntrds[0]=ntrdsB;

	si->ev[1]=sumtarS;
	si->of[1]=sumpredS-sumtarS;
	si->ntrds[1]=ntrdsS;

	if(si->ntrds[0]>0)
	{
		si->ev[0]/=si->ntrds[0];
		si->of[0]/=si->ntrds[0];
	}
	if(si->ntrds[1]>0)
	{
		si->ev[1]/=si->ntrds[1];
		si->of[1]/=si->ntrds[1];
	}
	return;
}


void statsObject::mEV(float* pred, float* tar, float* cost, int cattar, int nrow, double* ev, double* of, int* ntrds)
{
	// modified to look at tradable predictions - those that 
	// beat a cost (in bps) and half sprd
	// there are two cases: cattar = 0 (standard) and cattar = 1 (new)
	
	float sumtar=0;
	float sumpred=0;
	*ntrds=0;
	
	if(cattar==0)
	{
		for(int i=0;i<nrow;i++)
		{
			if( fabs(pred[i]) < cost[i])
				continue; 
			else if(pred[i] > cost[i])
			{
				sumtar  += (tar[i] - cost[i]);
				sumpred += (pred[i] - cost[i]);
				++ntrds[0];
			}
			else if(-pred[i] > cost[i])
			{
				sumtar  +=  (-tar[i] - cost[i]) ;
				sumpred +=  (-pred[i] - cost[i]) ;
				++ntrds[0];
			}
		}
	}
	else
	{
		for(int i=0;i<nrow;i++)
		{
// buy/do nothing/sell		
			//if( pred[i] == 1)
			//	continue; 
			//else if(pred[i]==2)
			//{
			//	sumtar  += (tar[i] - cost[i]);
			//	++ntrds[0];
			//}
			//else if(pred[i]==0)
			//{
			//	sumtar  +=  (-tar[i] - cost[i]) ;
			//	++ntrds[0];
			//}
			// binary 
			if( pred[i] == -1)
				continue; 
			// OK for buy tree but not for sell tree!
			else if(pred[i]==1)
			{
				sumtar  += (tar[i] - cost[i]);
				++ntrds[0];
			}
			//else if(pred[i]==0)
			//{
			//	sumtar  +=  (-tar[i] - cost[i]) ;
			//	++ntrds[0];
			//}


		}
	}

	ev[0]=sumtar;
	of[0]=sumpred-sumtar;
	if(ntrds[0]>0)
	{
		ev[0]/=ntrds[0];
		of[0]/=ntrds[0];
	}
	return;
}

void statsObject::eV(float* pred, float* tar,int nrow,double* ev,double* of,double* malpred)
{
	vector<long> vIdxO; 
	vIdxO.resize(nrow); 
	// get indices in order from smallest to largest
	NrcwrapIndexxFloat((long)vIdxO.size(),pred,&(vIdxO[0]),1);

	int binSize = (int)(EV_BIN_QUANT * nrow);
	vector<float> pB;
	vector<float> tB;
	tB.resize(2);
	pB.resize(2);
	if(binSize < nrow && binSize > 0)
	{
		for(int i=0;i<binSize;i++)
		{
			pB[0] += pred[vIdxO[i]];
			pB[1] += pred[vIdxO[vIdxO.size()-1-i]];
			tB[0] += tar[vIdxO[i]];
			tB[1] += tar[vIdxO[vIdxO.size()-1-i]];
		}	
		pB[0]/= binSize;
		pB[1]/= binSize;
		tB[0]/= binSize;
		tB[1]/= binSize;
	}
	ev[0]=.5*(tB[1]-tB[0]);
	of[0]=.5* ( (pB[1]-tB[1])- (pB[0]-tB[0]) );
	malpred[0]=.5*(pB[1]-pB[0]);
	return;
}

void statsObject::calcMean(float** dmat,int nrow,int ncol,double* mean)
{
	for(int i=0;i<nrow;i++)
		for(int j=0;j<ncol;j++)
			mean[j]+=dmat[i][j];

	for(int j=0;j<ncol;j++)
		mean[j]/=nrow;

	return;
}

void statsObject::calcMean(float** dmat,int nrow,vector<int> &cols,double* mean)
{
	int ncol=(int)cols.size();
	for(int i=0;i<nrow;i++)
		for(int j=0;j<ncol;j++)
			mean[j]+=dmat[i][cols[j]];

	for(int j=0;j<ncol;j++)
		mean[j]/=nrow;

	return;
}

void statsObject::calcMeanTrans(dataObject& dataobj)
{
	for(int j=0;j<dataobj.mean.size();j++)
		dataobj.mean[j]=0;

	for(int i=0;i<dataobj.pmat->cols;i++)
		for(int j=0;j<dataobj.mean.size();j++)
			dataobj.mean[j]+=dataobj.pmat->elemF[j][i];

	for(int j=0;j<dataobj.mean.size();j++)
		dataobj.mean[j]/=dataobj.pmat->cols;

	return;
}

void statsObject::calcSecMom(float** dmat,int nrow,int ncol,double** secMom)
{
	for(int i=0;i<nrow;i++)
		for(int j=0;j<ncol;j++)
			for(int k=0;k<=j;k++) // just doing lower left half the matrix
				secMom[j][k]+=dmat[i][j]*dmat[i][k];
		
	for(int j=0;j<ncol;j++)
		for(int k=0;k<=j;k++) 
			secMom[j][k]/=nrow;		
	
	return;
}

void statsObject::calcSecMom(float** dmat,int nrow,vector<int> &cols,double** secMom)
{
	int ncol=(int)cols.size();
	
	for(int i=0;i<nrow;i++)
		for(int j=0;j<ncol;j++)
			for(int k=0;k<=j;k++) // just doing lower left half the matrix
				secMom[j][k]+=dmat[i][cols[j]]*dmat[i][cols[k]];
		
	for(int j=0;j<ncol;j++)
		for(int k=0;k<=j;k++) 
			secMom[j][k]/=nrow;		
	
	return;
}

void statsObject::calcSecMomTrans(dataObject& dataobj)
{
	for(int i=0;i<dataobj.pmat->cols;i++)
		for(int j=0;j<dataobj.pmat->rows;j++)
			for(int k=0;k<=j;k++) // just doing lower left half the matrix
				dataobj.cov[j][k]+=dataobj.pmat->elemF[j][i]*dataobj.pmat->elemF[k][i];

	for(int j=0;j<dataobj.pmat->rows;j++)
		for(int k=0;k<=j;k++) // just doing lower left half the matrix
			dataobj.cov[j][k]/=dataobj.pmat->cols;
	
	return;
}

void statsObject::calcCov(float** dmat,int nrow,int ncol,double** cov)
{
	vector<double> mean;
	mean.resize(ncol);
	
	calcMean(dmat,nrow,ncol,&(mean[0]));
	calcSecMom(dmat,nrow,ncol,cov);
	
	for(int j=0;j<ncol;j++)
		for(int k=0;k<=j;k++) 
			cov[j][k]-=mean[j]*mean[k];

	return;
}

void statsObject::calcCov(float** dmat,int nrow,vector<int> &cols,double** cov)
{
	int ncol=(int)cols.size();
	vector<double> mean;
	mean.resize(ncol);
	
	calcMean(dmat,nrow,cols,&(mean[0]));
	calcSecMom(dmat,nrow,cols,cov);
	
	for(int j=0;j<ncol;j++)
		for(int k=0;k<=j;k++) 
			cov[j][k]-=mean[j]*mean[k];

	return;
}

void statsObject::calcCovTrans(dataObject& dataobj)
{
	calcMeanTrans(dataobj);
	calcSecMomTrans(dataobj);
	
	for(int j=0;j<dataobj.nrowsCov;j++)
		for(int k=0;k<=j;k++) 
			dataobj.cov[j][k]-=dataobj.mean[j]*dataobj.mean[k];

	return;
}

void statsObject::calcCor(float** dmat,int nrow,int ncol,double** cor)
{
	calcCov(dmat,nrow,ncol,cor);

	vector<double> stdev;
	stdev.resize(ncol);	
	
	for(int i=0;i<ncol;i++)
		stdev[i]=sqrt(cor[i][i]);
	
	for(int j=0;j<ncol;j++)
		for(int k=0;k<=j;k++) 
			if(stdev[j]>0 && stdev[k]>0)
				cor[j][k]/=stdev[j]*stdev[k];

	return;
}

// specify which columns to use
void statsObject::calcCor(float** dmat,int nrow,vector<int> &cols,double** cor)
{
	int ncol = (int)cols.size();

	calcCov(dmat,nrow,ncol,cor);

	vector<double> stdev;
	stdev.resize(ncol);	
	
	for(int i=0;i<ncol;i++)
		stdev[i]=sqrt(cor[i][i]);
	
	for(int j=0;j<ncol;j++)
		for(int k=0;k<=j;k++) 
			if(stdev[j]>0 && stdev[k]>0)
				cor[j][k]/=stdev[j]*stdev[k];

	return;
}

void statsObject::calcCorTrans(dataObject& dataObj)
{
	calcCovTrans(dataObj);

	vector<double> stdev;
	stdev.resize(dataObj.nrowsCor);	
	
	for(int i=0;i<dataObj.nrowsCor;i++)
		stdev[i]=sqrt(dataObj.cov[i][i]);
	
	for(int j=0;j<dataObj.nrowsCor;j++)
		for(int k=0;k<=j;k++) 
			if(stdev[j]>0 && stdev[k]>0)
				dataObj.cor[j][k]=dataObj.cov[j][k]/(stdev[j]*stdev[k]);

	return;
}

void statsObject::summary(dataObject &data, double costdollars, int cattar) // assumes matrix is data by row
{
	int ncols=data.mat.cols; // number of variables; order is full target, bm pred , total pred;
	int nrows=data.mat.rows;

	vector<int> cols;
	cols.resize(3);
	cols[0]=0;cols[1]=1;cols[2]=2; // tar, bmpred, pred
	calcCor(data.mat.elemF,nrows,cols,data.cor);

	vector<float> tar;
	vector<float> bmpred;
	vector<float> pred;
	vector<float> cost;
	tar.resize(nrows);
	bmpred.resize(nrows);
	pred.resize(nrows);
	cost.resize(nrows);

	for(int j=0;j<nrows;j++)
	{
		tar[j]=data.mat.elemF[j][0];
		bmpred[j]=data.mat.elemF[j][1];
		pred[j]=data.mat.elemF[j][2];
		cost[j]=.5*data.mat.elemF[j][3];
	}
	if(costdollars !=0 && ncols > 6) // just options right now 
		for(int j=0;j<nrows;j++)
		{
			if(	data.mat.elemF[j][6] > 0)
				cost[j]+=BASIS_PTS * costdollars/data.mat.elemF[j][6]; 	
		}

	// bm preds 
	if(cattar==0)
		eV(&(bmpred[0]),&(tar[0]),nrows,&(data.ev[1]),&(data.of[1]),&(data.malpred[1]));	

	mEV(&(bmpred[0]),&(tar[0]),&(cost[0]),cattar,nrows, &(data.mev[1]), &(data.mbias[1]), &(data.ntrds[1]));			

	// new preds 
	if(cattar==0)
		eV(&(pred[0]),&(tar[0]),nrows,&(data.ev[2]),&(data.of[2]),&(data.malpred[2]));	
	mEV(&(pred[0]),&(tar[0]),&(cost[0]),cattar,nrows, &(data.mev[2]), &(data.mbias[2]), &(data.ntrds[2]));			


	return;
}

void statsObject::summary2(dataObject &data, double costdollars, int cattar) // assumes matrix is data by row
{
	int ncols=data.mat.cols; // number of variables; order is full target, bm pred , total pred;
	int nrows=data.mat.rows;

	vector<int> cols;
	cols.resize(3);
	cols[0]=0;cols[1]=1;cols[2]=2; // tar, bmpred, pred
	calcCor(data.mat.elemF,nrows,cols,data.cor);

	vector<float> tar;
	vector<float> bmpred;
	vector<float> pred;
	vector<float> cost;
	tar.resize(nrows);
	bmpred.resize(nrows);
	pred.resize(nrows);
	cost.resize(nrows);

	for(int j=0;j<nrows;j++)
	{
		tar[j]=data.mat.elemF[j][0];
		bmpred[j]=data.mat.elemF[j][1];
		pred[j]=data.mat.elemF[j][2];
		cost[j]=.5*data.mat.elemF[j][3];
	}
	if(costdollars !=0 && ncols > 6) // just options right now 
		for(int j=0;j<nrows;j++)
		{
			if(	data.mat.elemF[j][6] > 0)
				cost[j]+=BASIS_PTS * costdollars/data.mat.elemF[j][6]; 	
		}

	// bm preds 
	if(cattar==0)
		eV(&(bmpred[0]),&(tar[0]),nrows,&(data.ev[1]),&(data.of[1]),&(data.malpred[1]));	
	mEV(&(bmpred[0]),&(tar[0]),&(cost[0]),cattar,nrows,&(data.si[1]) );
//	mEV(&(bmpred[0]),&(tar[0]),&(cost[0]),cattar,nrows, &(data.mev[1]), &(data.mbias[1]), &(data.ntrds[1]));			

	// new preds 
	if(cattar==0)
		eV(&(pred[0]),&(tar[0]),nrows,&(data.ev[2]),&(data.of[2]),&(data.malpred[2]));	
//	mEV(&(pred[0]),&(tar[0]),&(cost[0]),cattar,nrows, &(data.mev[2]), &(data.mbias[2]), &(data.ntrds[2]));			
	mEV(&(pred[0]),&(tar[0]),&(cost[0]),cattar,nrows,&(data.si[2]) );

	return;
}









