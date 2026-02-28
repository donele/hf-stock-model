#include "precompile.h"
#include "HFStockParams.h"
//#include "HFTrees.h"
#include <algorithm>
#include <process.h>

using namespace std;

#define NET_NUM_NODES    25   
//#define NET_NUM_INPUTS   34 
#define NET_REGB 0    
#define NET_REGW .000   
#define NET_REG_TYPE  0  // 0 is none; 1 is simple wt decay ; 2 is proportional wt decay
#define NET_NORM_DATES     4 
#define NET_BOOTSTRAP 0  // 0 if want straight ahead NNET; 1 if you are going to do bagging 
#define NET_ITER_MAX 200 
#define NET_BOOST_ITER_MAX 400
#define NET_BOOST_SHRINK	.1F
#define NET_BOOST_N_NETS	30

class nNet
{
	public:
		string statsDir; // where fit and summary stats go
		int nNodes;  // number of hidden nodes
		int nSigs;   // number of inputs, eg 14 if use treeBoost inputs
		double regB; // "weight decay" multiplier for output wts; set to 0 
		double regW; // "weight decay" multiplier for hidden wts; set to 0
		int nWts;    // total number of wts = nNodes (output) + nSigs*nNodes (hidden) 

		double err;  // numerical value of penalty function
		double reg;  // numerical value of regularization part of penalty func; 0 when regB and regW=0
		int iter;    // iteration in the quasi-netwon search
		int iterMax;

		dataHandler  dI;  // conatins info on where data is stored, date ranges etc
		MATRIXSHORT dataFit;  // the fit data
		MATRIXSHORT dataNorm; // the normalization data (prior to fitData)
		MATRIXSHORT dataTest; // the OOS test data
		MATRIXSHORT dataAux; // target, sprd, delta, pred info for binning etc 

		int nNormDays;
		vector<double> normMean;  // mean and stdev of normData
		vector<double> normStdev;

// going to add a constant so need to shift all indices by 1
		double c,dc;    // a constant (and derivative of E wrt c) added to the output; y = c + sum(yH)
		vector<double> bw;	 // vector containing all the wts
		vector<double> dbw;  // vector containing all the derivs wrt the wts
// the first element is the constant offset
		// the next nNodes elements of bw are the output wts
		// the other elements of of bw are the hidden wts: 
		// w[input i][node j]=bw[(nnodes)(i+1)+j  + 1 ]  <-  + 1 added on 12/19/06
		vector<double> actH;  // inner product of wts and inputs to hidden node
		vector<double> yH;   // 1/1+exp(-actH)   
		double y;   // prediction
  
		long  rSeed;   // seed that determines (random) initial values of wts 
		int rSeedInit; // "" 

		nNet(void){}; // initializer
		nNet(string statdir, int nsigs,int nnodes,double regb,double regw); // initializer
		void Init(string statdir,int nsigs,int nnodes,double regb,double regw); // initializer

		void getData(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,int imarket);

		void getDates(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,int imarket);
		void getNormData();
		void getFitTestData();
		
		void normalizeData();  // this does in 1 step what the two functions below do in 2 steps
		void calcNormMeanStdev();
		void normalizeFitTestData();

		void deleteData();
		void getSignalDataByDate(int udate,string binmodel,string bindir,int imarket);
		void deleteSignalDataByDate();

		void initWts();
		void forwProp(float* x);  // calc preds
		void backProp(float* x,float t); // calc derivs wrt wts 

		double objFunc();  // calc penalty func
		void  dObjFunc(); //  calc derivs of penaly func wrt wts
		void  minObjFunc(); // minimize penalty func wrt wts

		// same as above except that generic wts used rather than bw (for NR func) 
		void forwProp(float* x, double* wt);
		double objFunc(double* wt); 

		void lnsrch(double fold, double* p,double* x,  // finds min in given direction
			double *f, double stpmax, int *check);
		void dfpmin(double gtol);// NR implementation of quasi-netwon
		double oos();// simple OOS cor to monitor runs

		// OOS methods 
		int readNormFile();
		int readWtFile();
		void getModelDates(vector<int> &modelDts);		
		int getModelDate(vector<int> &modelDts, int udate); 
		vector<vector<string> > fileWts;
		void getPreds(MATRIXSHORT &data); // assumes data has been normalized
		void setFileWts(int nrow);

		~nNet(){return;} 
};

int nNet::getModelDate(vector<int> &modelDts, int udate) // get greatest model date <= udate
{
	int mdate=0;
	for(int i=0;i<(int)modelDts.size();i++)
		if(udate >= modelDts[i])
			mdate=modelDts[i];
	return mdate;
}

void nNet::getModelDates(vector<int> &modelDts)
{
	string allFiles = "netWts*" + dI.market + "*" + ".txt";
	allFiles=statsDir+allFiles;
	vector<string> fileNames=GetFiles(allFiles);
	modelDts.resize(fileNames.size());
	for(unsigned u=0;u<fileNames.size();++u)
		modelDts[u]=atoi(fileNames[u].substr(6,8).c_str());
}

int nNet::readNormFile()
{
	char fname[300];
	sprintf(fname,"%sNetNormWts%d%s%s.txt",statsDir.c_str(),dI.uDate,dI.market.c_str(),dI.binModel.c_str());
	vector<vector<string> > items;
	ReadTable(fname,&items);
	int isize=(int)items.size();
		if(isize!=3)
			return 0;

	int ncols = (int)items[0].size();
	if(ncols != nSigs+1)
		return 0;

	normMean.resize(ncols);
	normStdev.resize(ncols);
	for(int i=0;i<ncols;i++)
	{
		normMean[i]=atof(items[1][i].c_str());
		normStdev[i]=atof(items[2][i].c_str());
	}
	return 1; 
}

int nNet::readWtFile()
{
	char fname[300];
	sprintf(fname,"%sNetWts%d%s%s-0.txt" , statsDir.c_str(),dI.uDate,dI.market.c_str(),dI.binModel.c_str());
	ReadTable(fname,&fileWts);
	int fsize=(int)fileWts.size();
		if(fsize<2)
			return 0;

	return 1; 
}

nNet::nNet(string statdir,int nsigs,int nnodes,double regb,double regw) // initialize some values; alloc some memory
{
	Init(statdir,nsigs,nnodes,regb,regw);
	return;
}

void nNet::Init(string statdir,int nsigs,int nnodes,double regb,double regw) 
{
	statsDir=statdir;
	nNodes=nnodes;
	nSigs=nsigs;
	regB=regb;
	regW=regw;
	nWts=1 + nNodes*(nSigs+1);  // const offset + hidden nodes + outnodes 
	
	iter=0;
	iterMax=NET_ITER_MAX;
	err=0;
	reg=0;

	bw.resize(nWts);
	dbw.resize(nWts);

	actH.resize(nNodes);
	yH.resize(nNodes);

	dI.initMatrixShort(dataFit);
	dI.initMatrixShort(dataNorm);
	dI.initMatrixShort(dataTest);

	return;
}

void nNet::getData(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,int imarket)
{
	dI.getDataDirs(binmodel,bindir,"nNet",imarket);
vector<long> SflagsTmp;
SflagsTmp.resize(30);
dI.selectDataRows(nSigs,SflagsTmp);
//	dI.selectDataRows(nSigs);
	if(binmodel == "pnl")
	{
		// read in the already normalized data 
		string tfile=bindir+"dataFit.txt";
		dI.totFitPts=dI.getDataAscii(dataFit,nSigs,tfile);
		tfile=bindir+"dataTest.txt";
		dI.totTestPts=dI.getDataAscii(dataTest,nSigs,tfile);
	}
	else if(binmodel!="opt")
	{
		dI.getFitDates(udate,nfitdays);
//		dI.getNormDates(NET_NORM_DATES);
	dI.getNormDates(nNormDays);
		dI.getTestDates(lasttestdate);

		dI.totFitPts=dI.getNRowsData(dI.fitDates);
		dI.totTestPts=dI.getNRowsData(dI.testDates);
		dI.totNormPts=dI.getNRowsData(dI.normDates);

		dI.getData(dataFit,nSigs,dI.totFitPts,dI.fitDates);
		if(NET_BOOTSTRAP)
			dI.getDataBootStrap(dataFit,rSeedInit);
		dI.getData(dataTest,nSigs,dI.totTestPts,dI.testDates);
		dI.getData(dataNorm,nSigs,dI.totNormPts,dI.normDates);
	}
//	else
//	{
//		dI.getFitDatesOpt(udate,nfitdays);
////		dI.getNormDatesOpt(NET_NORM_DATES); // ad-hoc
//	dI.getNormDatesOpt(nNormDays);
//		dI.getTestDatesOpt(lasttestdate);
//		dI.totFitPts =dI.getNRowsDataOpt(dI.fitDates);
//		dI.totTestPts=dI.getNRowsDataOpt(dI.testDates);
//		dI.totNormPts=dI.getNRowsDataOpt(dI.normDates);
//		dI.getDataOpt(dataFit,nSigs,dI.totFitPts,dI.fitDates);
//		dI.getDataOpt(dataTest,nSigs,dI.totTestPts,dI.testDates);
//		dI.getDataOpt(dataNorm,nSigs,dI.totNormPts,dI.normDates);
//	}
}

void nNet::getFitTestData()
{
	if(dI.binModel == "pnl")
	{
		// read in the already normalized data 
		string tfile=dI.binDir+"dataFit.txt";
		dI.totFitPts=dI.getDataAscii(dataFit,nSigs,tfile);
		tfile=dI.binDir+"dataTest.txt";
		dI.totTestPts=dI.getDataAscii(dataTest,nSigs,tfile);
	}
	else if(dI.binModel!="opt")
	{
		dI.getData(dataFit,nSigs,dI.totFitPts,dI.fitDates);
		if(NET_BOOTSTRAP)
			dI.getDataBootStrap(dataFit,rSeedInit);
		dI.getData(dataTest,nSigs,dI.totTestPts,dI.testDates);
	}
	else
	{
		dI.getDataOpt(dataFit,nSigs,dI.totFitPts,dI.fitDates);
		dI.getDataOpt(dataTest,nSigs,dI.totTestPts,dI.testDates);
	}
}

void nNet::getNormData()
{
	if(dI.binModel!="opt")
		dI.getData(dataNorm,nSigs,dI.totNormPts,dI.normDates);
	else
		dI.getDataOpt(dataNorm,nSigs,dI.totNormPts,dI.normDates);
}

void nNet::getDates(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,int imarket)
{
	dI.getDataDirs(binmodel,bindir,"nNet",imarket);
vector<long> SflagsTmp;
SflagsTmp.resize(30);
dI.selectDataRows(nSigs,SflagsTmp);
//	dI.selectDataRows(nSigs);
	if(binmodel == "pnl")
	{
		// read in the already normalized data 
/*		string tfile=bindir+"dataFit.txt";
		dI.totFitPts=dI.getDataAscii(dataFit,nSigs,tfile);
		tfile=bindir+"dataTest.txt";
		dI.totTestPts=dI.getDataAscii(dataTest,nSigs,tfile);
*/	}
	else if(binmodel!="opt")
	{
		dI.getFitDates(udate,nfitdays);
		
//		dI.getNormDates(NET_NORM_DATES);
	dI.getNormDates(nNormDays);
		dI.getTestDates(lasttestdate);

		dI.totFitPts=dI.getNRowsData(dI.fitDates);
		dI.totTestPts=dI.getNRowsData(dI.testDates);
		dI.totNormPts=dI.getNRowsData(dI.normDates);

	}
	//else
	//{ 
	//	dI.getFitDatesOpt(udate,nfitdays);
	////	dI.getNormDatesOpt(NET_NORM_DATES); // ad-hoc
	//	dI.getNormDatesOpt(nNormDays);
	//	dI.getTestDatesOpt(lasttestdate);
	//	dI.totFitPts =dI.getNRowsDataOpt(dI.fitDates);
	//	dI.totTestPts=dI.getNRowsDataOpt(dI.testDates);
	//	dI.totNormPts=dI.getNRowsDataOpt(dI.normDates);

	//}
}

void nNet::getSignalDataByDate(int udate,string binmodel,string bindir,int imarket)
{
	dI.getDataDirs(binmodel,bindir,"nNet",imarket);
vector<long> SflagsTmp;
SflagsTmp.resize(30);
dI.selectDataRows(nSigs,SflagsTmp);
//	dI.selectDataRows(nSigs);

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
		// need to update this function for the new 
			dI.getDataOpt(dataTest,nSigs,dI.totTestPts,dI.testDates);
			dI.getDataOpt(dataAux,5,dI.totTestPts,dI.testDates);
		}
	}
}

void nNet::normalizeData()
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

//	// DON"T NORMALIZE THE TARGET - IT'S POINTLESS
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

void nNet::normalizeFitTestData()
{
 	for(int i=0;i<dataFit.rows;i++)
		for(int j=0;j<(int)normMean.size();j++)
			dataFit.elemF[i][j] = (dataFit.elemF[i][j] - normMean[j])/normStdev[j];

	for(int i=0;i<dataTest.rows;i++)
		for(int j=0;j<(int)normMean.size();j++)
			dataTest.elemF[i][j] = (dataTest.elemF[i][j] - normMean[j])/normStdev[j];

	return;
}

void nNet::calcNormMeanStdev()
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

// DON"T NORMALIZE THE TARGET - IT'S POINTLESS; actually, it's necessary when target doesn't have zero mean
normMean[nSigs] =0;
normStdev[nSigs]=1.;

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

void nNet::deleteData()
{
	dI.freeData(dataFit);
	dI.freeData(dataNorm);
	dI.freeData(dataTest);
}
void nNet::deleteSignalDataByDate()
{
	dI.freeData(dataTest);
	dI.freeData(dataAux);
}

void nNet::initWts()
{
	double rScale=sqrt(12./nSigs); // scale initial values so they sum to ~ 1 : but b values may have different scale 
	for(int j=0;j<(int)bw.size();j++)
		bw[j]=rScale*(ran0(&rSeed)-.5);
}

void nNet::forwProp(float* x)
{
	y=0;
	y+=bw[0]; // the const offset 12/19/06
	for(int j=0;j<nNodes;j++)
	{
		actH[j]=0;
		for(int i=0;i<nSigs;i++)
			actH[j]+=bw[(i+1)*nNodes+j + 1]*x[i];
//			actH[j]+=bw[(i+1)*nNodes+j]*x[i];

		yH[j]=1./(1+exp(-actH[j]));
//		y+=bw[j]*yH[j];
		y+=bw[j+1]*yH[j];
	}	
}
// same as above except uses input wts rather than bw
void nNet::forwProp(float* x, double* wt)
{
	y=0;
y+=wt[0];
	for(int j=0;j<nNodes;j++)
	{
		actH[j]=0;
		for(int i=0;i<nSigs;i++)
			actH[j]+=wt[(i+1)*nNodes+j + 1]*x[i];

		yH[j]=1./(1+exp(-actH[j]));
		y+=wt[j+1]*yH[j];
	}	
}

void nNet::backProp(float* x, float t)
{
	double d0=y-t; // prediction error
dbw[0] += d0; // added const offset on 12/19/06
	for(int j=0;j<nNodes;j++)
	{
		dbw[j+1] += (d0*yH[j]+regB*bw[j+1]);
//		dbw[j] += (d0*yH[j]+regB*bw[j]);

		double dfdactj = yH[j]*(1-yH[j]);
		for(int i=0;i<nSigs;i++)
			dbw[(i+1)*nNodes+j + 1] += d0*bw[j+1]*dfdactj*x[i];
//			dbw[(i+1)*nNodes+j] += d0*bw[j]*dfdactj*x[i];

		if(NET_REG_TYPE==1) // wt decay regulariztion; 
		{
			for(int i=0;i<nSigs;i++)
				dbw[(i+1)*nNodes+j + 1] += regW*bw[(i+1)*nNodes+j + 1];
//				dbw[(i+1)*nNodes+j] += regW*bw[(i+1)*nNodes+j];
		}
	}
}

double nNet::objFunc()
{
	double err=0.,regb=0.,regw=0,pred=0;
	for(int i=0;i<dataFit.rows;i++)
	{
		forwProp(dataFit.elemF[i]);
		err+=(dataFit.elemF[i][nSigs]-y)*(dataFit.elemF[i][nSigs]-y);
	} 
	err=err/dataFit.rows;
	if(NET_REG_TYPE==1)
	{
		for(int i=0;i<nNodes;i++)
			regb+=bw[i+1]*bw[i+1];
//			regb+=bw[i]*bw[i];

		for(int i=nNodes;i<nWts;i++)
			regw+=bw[i+1]*bw[i+1];
//			regw+=bw[i]*bw[i];

	}
	reg = (regW*regw + regB*regb);
	err = .5*(err+reg);

	return err;
}

double nNet::objFunc(double* wt)
{
	double err=0.,regb=0.,regw=0;//,pred=0;
	for(int i=0;i<dataFit.rows;i++)
	{
		forwProp(dataFit.elemF[i],wt);
		err+=(dataFit.elemF[i][nSigs]-y)*(dataFit.elemF[i][nSigs]-y);
	} 
	err=err/dataFit.rows;
	if(NET_REG_TYPE==1)
	{
		for(int i=0;i<nNodes;i++)
			regb+=wt[i+1]*wt[i+1];
//			regb+=wt[i]*wt[i];

		for(int i=nNodes;i<nWts;i++)
			regw+=wt[i+1]*wt[i+1];
//			regw+=wt[i]*wt[i];
	}

	reg = (regW*regw + regB*regb);
	err = .5*(err+reg);
	return err;
}

void nNet::dObjFunc()
{
	for(int j=0;j<(int)dbw.size();j++)
		dbw[j]=0;
	for(int i=0;i<dataFit.rows;i++)
	{
		forwProp(dataFit.elemF[i]);
		backProp(dataFit.elemF[i],dataFit.elemF[i][nSigs]);
	}
	for(int i=0;i<nWts;i++)
		dbw[i]/=dataFit.rows;
	return;
}

double nNet::oos()
{
	double ft=0,tt=0,ff=0,f=0,t=0;
	for(int i=0;i<dataTest.rows;i++)
	{
		forwProp(dataTest.elemF[i]);
		f+=y;
		t+=dataTest.elemF[i][nSigs];
		ff+=y*y;
		tt+=dataTest.elemF[i][nSigs]*dataTest.elemF[i][nSigs];
		ft+=dataTest.elemF[i][nSigs]*y;
	} 
	double cor=0;
	double af = f/dataTest.rows;
	if(tt>0 && ff>0)
		cor=(ft - af*t)/sqrt(tt*ff);
	return cor;
}

void nNet::minObjFunc()
{
	double gtol=.00001F;
	dfpmin(gtol);
	return;
}

void nNet::getPreds( MATRIXSHORT &data)
{
	for(int i=0;i<data.rows;i++)
	{
		forwProp(data.elemF[i]);
		dataAux.elemF[i][2] = y + normMean[nSigs];
//		netPred[i][j] = tNet[j].y + normFact.mat.elemF[0][tNet[0].nSigs];  // do I need the second part?
	}
	return;
} 

void nNet::setFileWts(int nrow)
{
	for(int j=0;j<nWts;j++)
		bw[j]=atof(fileWts[nrow][j+3].c_str());	   // +3 

	return;
}

void CALL_CONVENTION fitNNet( string statdir, // where summary stats will go
					int nInputs,   // how many signals (not including constant offset) 
					int nNodes,    // how many hidden nodes
					float regB,    // regularization term; set it to zero to start
					float regW,    // regularization term; set it to whatever regB is
					int rSeed,     // random seed to initialize wts 
					string dataFitFile,  // e.g. "e:\\hfs\\optimalRamp\\dataFit.txt"    format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
					string dataTestFile // e.g. "e:\\hfs\\optimalRamp\\dataTest.txt"   format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
				 )        
{                                     									 				   													 
	nNet tNet(statdir,nInputs,nNodes,regB,regW);
	tNet.rSeed=rSeed;
	tNet.rSeedInit=rSeed;

	tNet.dI.totFitPts=tNet.dI.getDataAscii(tNet.dataFit,tNet.nSigs,dataFitFile);
	tNet.dI.totTestPts=tNet.dI.getDataAscii(tNet.dataTest,tNet.nSigs,dataTestFile);

	if(tNet.dI.totFitPts==0) return;

	tNet.initWts();
	tNet.minObjFunc(); 
	
	tNet.deleteData();
	return;
}

void CALL_CONVENTION nNetPred(string statdir, // where output will go
					int nInputs,   // how many signals (not including constant offset) 
					int nNodes,    // how many hidden nodes
					string  nnetFitFile, // e.g. "e:\\hfs\\optimalRamp\\NetWts0-0.txt"    format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
					int fitRow,  // row to read wts from in file; corresponds to number of iterations in fit
					string dataTestFile // e.g. "e:\\hfs\\optimalRamp\\dataTest.txt"   format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
				 )        
{   
	nNet tNet(statdir,nInputs,nNodes,0,0);

	char fname[300];
	sprintf(fname,"%s",nnetFitFile.c_str());

	vector<vector<string> > wts;
	ReadTable(fname,&wts);
	int wtsize=(int)wts.size();
	if(wtsize==0)
		return;

	for(int j=0;j<tNet.nWts;j++)
		tNet.bw[j]=atof(wts[fitRow][j+3].c_str());	
			
	tNet.dI.totTestPts=tNet.dI.getDataAscii(tNet.dataTest,tNet.nSigs,dataTestFile);

	if(tNet.dI.totTestPts==0) return;

	vector<float> predOut;
	predOut.resize(tNet.dataTest.rows);

	for(int j=0;j<tNet.dataTest.rows;j++)
	{
		tNet.forwProp(tNet.dataTest.elemF[j]);
		predOut[j] = tNet.y ;
	}

	string predFile = statdir + "preds.txt";
	fstream predWrite(predFile.c_str(),ios::out);
	predWrite.precision(6);
	for(int k=0;k<tNet.dataTest.rows;k++)
		predWrite << predOut[k] << endl;
	
	tNet.deleteData();
	return;
}

/*void CALL_CONVENTION Shfnet(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags)        
{                                     									 				   													 
	string statdir="e:\\hfs\\netStats\\net-8\\";
	string outdir =statdir;

	nNet tNet(statdir,NET_NUM_INPUTS,NET_NUM_NODES,NET_REGB,NET_REGW);
	tNet.rSeed=Sflags[10];
	tNet.rSeedInit=Sflags[10];

	string model;
	string dataDir;
	int nFitDays = 1; //90;
	if(Sflags[11]==6 || Sflags[11] == 400)
	{
		model="opt";
		dataDir="\\\\smrc-chi-lacie3\\data\\optionSample\\smpl20070417\\";
		nFitDays = 32;  // to start with; should increase to 140 
	}
	if(Sflags[11]==100)
	{
		model="pnl";
		dataDir="e:\\hfs\\optimalRamp\\";
	}

//  if we are not worried about conserving memory, get all data
//	tNet.getData((int)(*udate),(int)(*lastTestDate),nFitDays,model,dataDir,(int)Sflags[0]);
//  else, get norm data first, calc means etc, and then delete it and get fit/test data
//	if(model!="pnl")
//		tNet.normalizeData();
	tNet.getDates((int)(*udate),(int)(*lastTestDate),nFitDays,model,dataDir,(int)Sflags[0]);
	tNet.getNormData();
	tNet.calcNormMeanStdev();
	tNet.dI.freeData(tNet.dataNorm);
	tNet.getFitTestData();
	tNet.normalizeFitTestData();

	if(tNet.dI.totFitPts==0) return;

	tNet.initWts();
	tNet.minObjFunc(); 
	
	tNet.deleteData();
	
	return;
}*/

void CALL_CONVENTION SFitNet(modelSpecs& ms)        
{                                     									 				   													 
//	nNet tNet(ms.statDir,NET_NUM_INPUTS,NET_NUM_NODES,NET_REGB,NET_REGW);
	nNet tNet(ms.statDir,ms.numSig,ms.nNodes,NET_REGB,NET_REGW);

	tNet.rSeed=0;
	tNet.rSeedInit=0;
	tNet.iterMax = ms.iterMax;
	tNet.nNormDays = ms.nNormDts;
	
//  if we are not worried about conserving memory, get all data
//	tNet.getData(ms.firstOOSDate,ms.lastOOSDateFit,ms.nFitDays,ms.model,ms.sigDir,0);
//  else, get norm data first, calc means etc, and then delete it and get fit/test data
//	if(model!="pnl")
//		tNet.normalizeData();
//
	tNet.getDates(ms.firstOOSDate,ms.lastOOSDateFit,ms.nFitDays,ms.model,ms.sigDir,0);
	tNet.getNormData();
	tNet.calcNormMeanStdev();
	tNet.dI.freeData(tNet.dataNorm);
	tNet.getFitTestData();
	tNet.normalizeFitTestData();

	if(tNet.dI.totFitPts==0) return;

	tNet.initWts();
	tNet.minObjFunc(); 
	
	tNet.deleteData();
	
	return;
}

void CALL_CONVENTION SANet(modelSpecs& ms)      
{                                     									 				   													 
	char fout[BUFFSIZE];

	sprintf(fout,"%soos%d%s.txt",ms.statDir.c_str(),ms.firstOOSDate,ms.market.c_str());
	fstream fsWrite(fout,ios::out);
	fsWrite.precision(6);
	fsWrite << "date" << "\t" << "sprd" << "\t" << "cbm" << "\t"<< "ctb" << "\t"<< "ebm" << "\t"<< 
		"etb" << "\t"<< "ofbm" << "\t"<< "oftb" << "\t"<<  "malpredbm" << "\t"<< "malpredtb" << "\t"<< "npts" << "\t"<< "nTrees" << endl;

	sprintf(fout,"%soosDELTA%d%s.txt",ms.statDir.c_str(),ms.firstOOSDate,ms.market.c_str());
	fstream fsWriteDELTA(fout,ios::out);
	fsWriteDELTA.precision(6);
	if(ms.doOptOOS)
		fsWriteDELTA << "date" << "\t" << "sprd" << "\t" << "cbm" << "\t"<< "ctb" << "\t"<< "ebm" << "\t"<< 
			"etb" << "\t"<< "ofbm" << "\t"<< "oftb" << "\t"<< "npts" << "\t" << "bin" << "\t" << "nTrees" << endl;

	sprintf(fout,"%soosTERM%d%s.txt",ms.statDir.c_str(),ms.firstOOSDate,ms.market.c_str());
	fstream fsWriteTERM(fout,ios::out);
	fsWriteTERM.precision(6);
	if(ms.doOptOOS)
		fsWriteTERM << "date" << "\t" << "sprd" << "\t" << "cbm" << "\t"<< "ctb" << "\t"<< "ebm" << "\t"<< 
			"etb" << "\t"<< "ofbm" << "\t"<< "oftb"  << "\t"<< "npts"<< "\t" << "bin" << "\t"<< "nTrees" << endl;

	int cattar=0;
	nNet tNet(ms.statDir,ms.numSig,ms.nNodes,NET_REGB,NET_REGW);
	tNet.rSeed=ms.sflags[10];
	
	// get test dates 
	//ms.modelType = "nNet" 
	tNet.dI.getDataDirs(ms.model,ms.sigDir,ms.modelType,ms.sflags[0]);
	int nDates=0;
	vector<int> testDates;
	tNet.dI.uDate = ms.firstOOSDate;	
	if(ms.model=="opt")
		tNet.dI.getTestDatesOpt( ms.lastOOSDateTest );
	else
		tNet.dI.getTestDates( ms.lastOOSDateTest );
	nDates=tNet.dI.nTestDays;
	testDates.resize(nDates);
	for(int i=0;i<nDates;i++)
		testDates[i]=tNet.dI.testDates[i];

	// figure out which model dates are available
	vector<int> modelDts;
	tNet.getModelDates(modelDts);
	if(modelDts.size()==0)
		return;

	int currentModelDate=0;
	for(int u=0;u<nDates;u++)
	{
		// get the closest model date <= testDates[u]
		tNet.dI.uDate = tNet.getModelDate(modelDts,testDates[u]);
		if(tNet.dI.uDate==0)
			return;

		// read in wts and normalizations 
		if(currentModelDate!=tNet.dI.uDate)
		{
			// get normalization file
			int ok = tNet.readNormFile();
			if(ok==0)
				continue;

			ok = tNet.readWtFile();   // store this whole damn thing in tNet
			if(ok==0)
				continue;

			currentModelDate=tNet.dI.uDate;
		}

		// get oos data; 
		tNet.getSignalDataByDate(testDates[u],ms.model,ms.sigDir,ms.sflags[0]);
		if(tNet.dI.totTestPts==0)
			continue;

		// normalize it 
		tNet.normalizeFitTestData();

		for(int z=ms.zmin;z<=ms.zmax;++z)
		{
			if(z*ms.step > (int)tNet.fileWts.size()-1)
				break;
			tNet.setFileWts(z*ms.step);

			// get preds and put them in dataAux 
			tNet.getPreds(tNet.dataTest);

			// modify prediction if appropriate 
			if(ms.isErrorCor) // add bm to treepred
				for(int i=0;i<tNet.dataAux.cols;i++)
					tNet.dataAux.elemF[i][2]+=tNet.dataAux.elemF[i][1];

			// make tight and wide dataObjs
			statsObject stats;
			int nDrows = tNet.dataAux.cols; 
			if(1) // do by sprd 
			{
			//			dataObject  datat(4),dataw(4);
				dataObject  dataa(nDrows), datat(nDrows),dataw(nDrows);
				int sprdRow=3;
				if(ms.doOptOOS)
				{
					dataa.dH.selectBySprd(tNet.dataAux,false,sprdRow,0,2000,dataa.mat);
					stats.summary(dataa,0,cattar);
					fsWrite << testDates[u] << "\t" << "a" << "\t" << dataa.cor[1][0] << "\t"<< dataa.cor[2][0]<< "\t" << 
						dataa.ev[1] << "\t"<< dataa.ev[2] << "\t"<< dataa.of[1] << "\t"<< dataa.of[2] << "\t" <<
						dataa.malpred[1] << "\t" << dataa.malpred[2] << "\t" << dataa.mat.rows <<"\t" << z*5 << endl;
				}
				else
				{
					datat.dH.selectBySprd(tNet.dataAux,false,sprdRow,0,20,datat.mat);
					dataw.dH.selectBySprd(tNet.dataAux,false,sprdRow,20,100,dataw.mat);
					stats.summary(datat,0,cattar);
					stats.summary(dataw,0,cattar);
					fsWrite << testDates[u] << "\t" << "t" << "\t" << datat.cor[1][0] << "\t"<< datat.cor[2][0]<< "\t" << 
						datat.ev[1] << "\t"<< datat.ev[2] << "\t"<< datat.of[1] << "\t"<< datat.of[2] << "\t" <<
						datat.malpred[1] << "\t" << datat.malpred[2] << "\t" << datat.mat.rows <<"\t" << z*5 << endl;
					fsWrite << testDates[u] << "\t" << "w" << "\t" << dataw.cor[1][0] << "\t"<< dataw.cor[2][0]<< "\t" << 
						dataw.ev[1] << "\t"<< dataw.ev[2] << "\t"<< dataw.of[1] << "\t"<< dataw.of[2] << "\t"<<  
						dataw.malpred[1] << "\t" << dataw.malpred[2] << "\t" << dataw.mat.rows <<"\t" << z*5 <<endl;
				}

		}
		
		dataHandler dH;
		if(ms.doOptOOS) // do delta bins
		{
			vector<double> delta;
			delta.resize(11);
			delta[0]=-1;
			for(int i=1;i<(int)delta.size();i++)
				delta[i]=delta[i-1]+.2;
			vector<dataObject> deltaBin;
			deltaBin.resize(10);
//			for(int i=0;i<(int)deltaBin.size();i++)
//				deltaBin[i].init(4);
			for(int i=0;i<(int)deltaBin.size();i++)
				deltaBin[i].init(nDrows);
			dH.bin(tNet.dataAux,false,5,delta,deltaBin); // 5 is delta; 4 is TTexp
			for(int i=0;i<(int)deltaBin.size();i++)
			{
				cout << i << "\t" << deltaBin[i].mat.rows << endl;
				if(deltaBin[i].mat.rows> 100)
					stats.summary( deltaBin[i],0 ,cattar);
				fsWriteDELTA << testDates[u] << "\t" << "a" << "\t" << deltaBin[i].cor[1][0] << "\t" 
				<< deltaBin[i].cor[2][0]<< "\t" << 
				deltaBin[i].ev[1] << "\t"<< deltaBin[i].ev[2] << "\t"<< deltaBin[i].of[1] << "\t"<< 
				deltaBin[i].of[2] << "\t"<< deltaBin[i].mat.rows <<"\t"<< i << "\t" << z*5 << endl; 
			}
		}

		if(ms.doOptOOS) // term bins 
		{
			int nbins = 6;
			vector<double> delta;
			delta.resize(nbins+1);

			delta[0]=0;
			delta[1]=1;
			delta[2]=2;
			delta[3]=3;
			delta[4]=4;
			delta[5]=5;
			delta[6]=6; 
			int wcol=4;

			vector<dataObject> deltaBin;
			deltaBin.resize(nbins);
			for(int i=0;i<(int)deltaBin.size();i++)
//				deltaBin[i].init(4);
			deltaBin[i].init(nDrows);
			dH.bin(tNet.dataAux,false,wcol,delta,deltaBin); // 5 is delta; 4 is TTexp
			for(int i=0;i<(int)deltaBin.size();i++)
			{
				cout << i << "\t" << deltaBin[i].mat.rows << endl;
				if(deltaBin[i].mat.rows> 100)
					stats.summary( deltaBin[i],0 ,cattar);
				fsWriteTERM << testDates[u] << "\t" << "a" << "\t" << deltaBin[i].cor[1][0] << "\t" 
				<< deltaBin[i].cor[2][0]<< "\t" << 
				deltaBin[i].ev[1] << "\t"<< deltaBin[i].ev[2] << "\t"<< deltaBin[i].of[1] << "\t"<< 
				deltaBin[i].of[2] << "\t"<< deltaBin[i].mat.rows <<"\t"<< i << "\t" << z*5 << endl;
			}
		} 
}
	tNet.deleteSignalDataByDate();  
	}

	return; 
}


/*
void CALL_CONVENTION ShfnetOOS(     // make predictions 
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags)        
{                                     									 				   													 
	int nNets=1;
	vector<nNet> tNet;
	tNet.resize(nNets);
	string statdir="e:\\hfs\\netStats\\net-4\\";
	string outdir =statdir;
	for(int i=0;i<nNets;i++)
	{
		tNet[i].Init(statdir,NET_NUM_INPUTS,NET_NUM_NODES,NET_REGB,NET_REGW);
		tNet[i].rSeedInit= Sflags[10];
	}

	// figure out which nnet to use for udate
	vector<long> newdts;
//	int nndts=8;
//	newdts.resize(nndts);
//
//	newdts[0]=20050614;  // udates
//	newdts[1]=20050815; 
//	newdts[2]=20051007; 
//	newdts[3]=20051129; 
//	newdts[4]=20060125; 
//	newdts[5]=20060317; 
//	newdts[6]=20060517; 
//	newdts[7]=20060726; 
	int nndts=1;
	newdts.resize(nndts);
	string statDir;
	string tmodel;
	string tsigDir;
	if(Sflags[11]==4)
	{
	newdts[0]=20060823; // for opts 
	statDir = "e:\\hfs\\netOptStats\\net-2\\";
	tmodel="opt";
	tsigDir="\\\\SMRC-CHI-MRCT14\\f\\optionStorage3\\sigs\\";
	}
	else
	{
newdts[0]=20051129; // for stocks
//newdts[0]=20060726;
	statDir = "e:\\hfs\\netStats\\net-4\\";
	tmodel="pnl";
	tsigDir="e:\\hfs\\binSigs10Exper\\";
	}
	char fout[BUFFSIZE];
	sprintf(fout,"%soos%d%d.txt",statDir.c_str(),*udate,Sflags[0]);
	fstream fsWrite(fout,ios::out);
	fsWrite.precision(6);
	fsWrite << "date" << "\t" << "sprd" << "\t" << "cbm" << "\t"<< "ctb" << "\t"<< 
			"ebm" << "\t"<< "etb" << "\t"<< "ofbm" << "\t"<< "oftb" << "\t"<< "npts" << endl;

	int sdate=*udate;
	int edate=*lastTestDate; // so that we get preds through 20060808

	tNet[0].dI.getDataDirs(tmodel,tsigDir,"nNet",Sflags[0]);
	int nDates=0;
	vector<int> testDates;
	tNet[0].dI.uDate = *udate;	
	if(Sflags[11]==4)
		tNet[0].dI.getTestDatesOpt( int(*lastTestDate) );
	else
		tNet[0].dI.getTestDates( int(*lastTestDate));
	nDates=tNet[0].dI.nTestDays;
	testDates.resize(nDates);
	for(int i=0;i<nDates;i++)
		testDates[i]=tNet[0].dI.testDates[i];

	for(int u=0;u<nDates;u++)
	{
		int ndate=0;
		for(int i=0;i<nndts;i++)
			if(testDates[u]>=newdts[i])
				ndate=newdts[i];

		if(ndate==0)
			return;
		tNet[0].dI.uDate = ndate;

		// read the signal data on *udate
		tNet[0].getSignalDataByDate(testDates[u],tmodel,tsigDir,(int)Sflags[0]);
		if(tNet[0].dI.totTestPts==0)
			return;

		// get normalization factors 
		char fname[300];
		sprintf(fname,"%sNetNormWts%d%s%s.txt",statDir.c_str(),tNet[0].dI.uDate,tNet[0].dI.market.c_str(),tNet[0].dI.binModel.c_str());
		vector<vector<string> > items;
		ReadTable(fname,&items);
		int isize=(int)items.size();
		if(isize!=3)
			return;

		dataObject normFact;
		normFact.mat.cols=tNet[0].nSigs+1;
		normFact.mat.rows=isize-1;
		normFact.mat.elemF=fmatcalloc(normFact.mat.rows,normFact.mat.cols);
		for(int i=0;i<normFact.mat.rows;i++)
			for(int j=0;j<normFact.mat.cols;j++)
				normFact.mat.elemF[i][j]=atof(items[i+1][j].c_str());

		// read in the wts 
		for(int i=0;i<nNets;i++)
		{
			sprintf(fname,"%sNetWts%d%s%s-%d.txt",statDir.c_str(),tNet[0].dI.uDate,tNet[0].dI.market.c_str(),tNet[0].dI.binModel.c_str(),tNet[i].rSeedInit);

			vector<vector<string> > wts;
			ReadTable(fname,&wts);
			int wtsize=(int)wts.size();
			if(wtsize==0)
				return;
//			int trow = min(20,wtsize-1); // iteration 500
//			int trow = min(15,wtsize-1); // iteration 500
//int trow = min(99,wtsize-1); // iteration 500
int trow = min(50,wtsize-1); // iteration 500

			for(int j=0;j<tNet[i].nWts;j++)
				tNet[i].bw[j]=atof(wts[trow][j+3].c_str());	
			//scale the first nNode varables
			for(int j=0;j<tNet[i].nNodes;j++)
				tNet[i].bw[j]= tNet[i].bw[j]*normFact.mat.elemF[1][tNet[i].nSigs]; 
		}

		double** netPred;
		netPred=dmatcalloc(tNet[0].dataTest.rows,nNets);
		for(int i=0;i<tNet[0].dataTest.rows;i++)
		{
			// normalize the signals of the test data and make preds
			for(int j=0;j<tNet[0].nSigs;j++)
				tNet[0].dataTest.elemF[i][j]=(tNet[0].dataTest.elemF[i][j]-normFact.mat.elemF[0][j])/normFact.mat.elemF[1][j];

			for(int j=0;j<nNets;j++)
			{
				tNet[j].forwProp(tNet[0].dataTest.elemF[i]);
				netPred[i][j] = tNet[j].y + normFact.mat.elemF[0][tNet[0].nSigs];  // do I need the second part?
			}
		}
		// do some stats 
		statsObject stats;
		int nrows=tNet[0].dataTest.rows;
		int ncols= 4; 
		dataObject tps;
		tps.mat.elemF=fmatcalloc(nrows,ncols);
		tps.mat.cols=ncols;
		tps.mat.rows=nrows;
		
//		float   **tp;
//		double **cor;
//		tp=fmatcalloc(nrows,ncols);
//		cor=dmatcalloc(ncols,ncols);

		for(int i=0;i<nrows;i++)
		{
//			tp[i][0]=tNet[0].dataTest.elemF[i][tNet[0].nSigs];//target
//tp[i][1]=tNet[0].dataTest.elemF[i][tNet[0].nSigs+2];//bm pred !!!!!!!!!!!!!! stocks 
//tp[i][1]=tNet[0].dataTest.elemF[i][tNet[0].nSigs+1];//bm pred // options 
//			tp[i][2]=netPred[i][0]; // net pred

			tps.mat.elemF[i][0]=tNet[0].dataTest.elemF[i][tNet[0].nSigs];//target
			tps.mat.elemF[i][1]=tNet[0].dataTest.elemF[i][tNet[0].nSigs+2];//bm pred !!!!!!!!!!!!!! stocks 
//tp[i][1]=tNet[0].dataTest.elemF[i][tNet[0].nSigs+1];//bm pred // options 
			tps.mat.elemF[i][2]=netPred[i][0]; // net pred
			tps.mat.elemF[i][3]=tNet[0].dataTest.elemF[i][tNet[0].nSigs+1]; // sprd
		}


  	// make tight and wide dataObjs
		dataObject dataa(4), datat(4),dataw(4);
		int sprdRow = 3;
		dataa.dH.selectBySprd(tps.mat,false,sprdRow,0,2000,dataa.mat);
		datat.dH.selectBySprd(tps.mat,false,sprdRow,0,20,datat.mat);
		dataw.dH.selectBySprd(tps.mat,false,sprdRow,20,100,dataw.mat);
//		treeBoost.deleteSignalDataByDate();  

		// do summary stats
//		statsObject stats;
		stats.summary(dataa);
		stats.summary(datat);
		stats.summary(dataw);

//		stats.calcCor(tp,nrows,ncols,cor);
//
//		vector<double> ev;
//		vector<double> of;
//		ev.resize(ncols-1);
//		of.resize(ncols-1);
//		vector<float> tar;
//		vector<float> pred;
//		tar.resize(nrows);
//		pred.resize(nrows);
//
//		for(int i=0;i<ncols-1;i++)
//		{
//			for(int j=0;j<nrows;j++)
//			{
//				tar[j]=tp[j][0];
//				pred[j]=tp[j][i+1];
//			}
//			stats.eV(&(pred[0]),&(tar[0]),nrows,&(ev[i]),&(of[i]));	
//		}
//
//	fsWrite << testDates[u] << "\t" << cor[1][0] << "\t"<< cor[2][0]<< "\t" << 
//		ev[0] << "\t"<< ev[1] << "\t"<< of[0] << "\t"<< of[1] << endl;
//

	// write summary stats
		fsWrite << testDates[u] << "\t" << "a" << "\t" << dataa.cor[1][0] << "\t"<< dataa.cor[2][0]<< "\t" << 
			dataa.ev[1] << "\t"<< dataa.ev[2] << "\t"<< dataa.of[1] << "\t"<< dataa.of[2] << "\t"<< dataa.mat.rows << endl;
		fsWrite << testDates[u] << "\t" << "t" << "\t" << datat.cor[1][0] << "\t"<< datat.cor[2][0]<< "\t" << 
			datat.ev[1] << "\t"<< datat.ev[2] << "\t"<< datat.of[1] << "\t"<< datat.of[2] << "\t"<< datat.mat.rows << endl;
		fsWrite << testDates[u] << "\t" << "w" << "\t" << dataw.cor[1][0] << "\t"<< dataw.cor[2][0]<< "\t" << 
			dataw.ev[1] << "\t"<< dataw.ev[2] << "\t"<< dataw.of[1] << "\t"<< dataw.of[2] << "\t"<< dataw.mat.rows << endl;


	tNet[0].deleteSignalDataByDate();
//	fmatfree(tp,nrows);
//	dmatfree(cor,ncols);
	dmatfree(netPred,nrows);
	}

//
//	// ok so, now I have the preds: write them to a file and then use these as the bms 
//	string sigdir;
//	if(Sflags[0])
//		sigdir="netPredsNY\\";
//	else	
//		sigdir="netPredsNASD\\";
////	sprintf(fname,"%s%s%s%d%s",DEBUG_DIR,sigdir.c_str(),"sig",(int)*udate,"NetPred.txt");
//	sprintf(fname,"%s%s%d%s%d%s",DEBUG_DIR,tstDir.c_str(),Sflags[0],"sig",(int)*udate,"NetPred.txt");
//
//	fstream fsWrite(fname,ios::out);
//	fsWrite.precision(6);
////	for(int i=0;i<tNet[0].dataTest.rows;i++)
////		fsWrite << netPred[i][0] << "\t" << tNet[0].dataTest.elemF[i][tNet[0].nSigs] << "\t" << tNet[0].dataTest.elemF[i][tNet[0].nSigs+1] << endl;
//// for boosting
//	for(int i=0;i<tNet[0].dataTest.rows;i++)
//	{
//		for(int j=0;j<nNets;j++)
//			fsWrite << netPred[i][j] << "\t";
//		fsWrite << tNet[0].dataTest.elemF[i][tNet[0].nSigs] << "\t";   // target 
//		fsWrite << tNet[0].dataTest.elemF[i][tNet[0].nSigs+1] << endl; // sprd 
//	}
//

	return;
}  */

/*
void CALL_CONVENTION SANet(
				 long*   udate,   // use date 
				 long*   ndts,    // fit dates 
				 long*   lastTestDate, 
				 long*   Sflags)       
{                                     									 				   													 
	sigFInOut   out;
	dataObject  ms,msNet,msNB;
	statsObject stats;

	string model="tm";
	string market="O";
	if(Sflags[0]==1)
		market="N";

	// read BM Tree Boost 
//	out.readPredsTrans(ms.mat,int(*lastTestDate),"e:\\hfs\\oos\\treeBoost\\TB-BM-Daily\\", model,market);
	// read BM Tree Boost Net 
//	out.readPredsTrans(msNB.mat,int(*lastTestDate),"e:\\hfs\\oos\\treeBoost\\TB-Net-Daily\\", model,market);

	// read NNET 
	string sigdir;
	sigdir="20nodes\\";
//	if(Sflags[0])
//		sigdir="netPredsNY\\";
//	else	
//		sigdir="netPredsNASD\\";
	char fname[BUFFSIZE];
	sprintf(fname,"%s%s%d%s%d%s",DEBUG_DIR,sigdir.c_str(),Sflags[0],"sig",(int)*udate,"NetPred.txt");
	vector<vector<string> > items;
	ReadTable(fname,&items,DEFAULT_COMMENTS,DEFAULT_SEPARATORS,DEFAULT_WHITESPACE,10000000);
	int isize=(int)items.size();

	msNet.mat.cols=3;
	//msNet.mat.cols=31;
	msNet.mat.rows=isize; 
	msNet.mat.elemF=fmatcalloc(msNet.mat.rows,msNet.mat.cols);
	for(int i=0;i<msNet.mat.rows;i++)
	{
//		for(int j=0;j<31;j++)
//			msNet.mat.elemF[i][j]=atof(items[i][j].c_str());
		msNet.mat.elemF[i][0]=atof(items[i][0].c_str());	//  pred 
		msNet.mat.elemF[i][1]=atof(items[i][1].c_str());    //  target
		msNet.mat.elemF[i][2]=atof(items[i][2].c_str());    //  sprd 
	}

	// read NNET+TreeBoost

	// if we want to do tight and narrow sprds, figure out tight and narrow rows 
	int nrowsT=0, nrowsW=0;
	for(int i=0;i<msNet.mat.rows;i++)
	{
		if(msNet.mat.elemF[i][2]<20)
			nrowsT++;
		else if(msNet.mat.elemF[i][2]>=20  && msNet.mat.elemF[i][2] < 100)
			nrowsW++;
		else
			;
	}

	int nrows=msNet.mat.rows;
//	int ncols=9;
int ncols=2;
//	int ncols=35;
	float   **tp;
	double  **cor;
	tp=fmatcalloc(nrows,ncols);
	cor=dmatcalloc(ncols,ncols);

	float   **tpT;
	double  **corT;
	tpT=fmatcalloc(nrowsT,ncols);
	corT=dmatcalloc(ncols,ncols);

	float   **tpW;
	double  **corW;
	tpW=fmatcalloc(nrowsW,ncols);
	corW=dmatcalloc(ncols,ncols);

	int iT=0,iW=0;
	for(int i=0;i<nrows;i++)
	{

tp[i][0]=msNet.mat.elemF[i][1];
tp[i][1]=msNet.mat.elemF[i][0];   // nnet
		
		//for(int j=0;j<30;j++)
//	for(int k=0;k<=j;k++)
//		tp[i][4+j]+=.1*msNet.mat.elemF[i][k];   // nnet


//		tp[i][6]=msNB.mat.elemF[i][0]+msNB.mat.elemF[i][1];  // target
//		tp[i][7]=msNB.mat.elemF[i][1];	                     // net 
//		tp[i][8]=msNB.mat.elemF[i][1]+msNB.mat.elemF[i][3];  // net + treeBoost 
//
		if(msNet.mat.elemF[i][2]<20)
		{

tpT[iT][0]=msNet.mat.elemF[i][1];
			tpT[iT][1]=msNet.mat.elemF[i][0];   // nnet
			iT++;
		}
		else if(msNet.mat.elemF[i][2]>=20 && msNet.mat.elemF[i][2] < 100)
		{

	tpW[iW][0]=msNet.mat.elemF[i][1]; 
			tpW[iW][1]=msNet.mat.elemF[i][0];   // nnet

		iW++;
		}
	}

	stats.calcCor(tp,nrows,ncols,cor);
	stats.calcCor(tpT,nrowsT,ncols,corT);
	stats.calcCor(tpW,nrowsW,ncols,corW);

	vector<double> ev;
	vector<double> of;
	vector<double> malpred;
	ev.resize(ncols-1);
	of.resize(ncols-1);
	malpred.resize(ncols-1);

	vector<float> tar;
	vector<float> pred;
	tar.resize(nrows);
	pred.resize(nrows);

	vector<double> evT;
	vector<double> ofT;
	evT.resize(ncols-1);
	ofT.resize(ncols-1);

	vector<float> tarT;
	vector<float> predT;
	tarT.resize(nrowsT);
	predT.resize(nrowsT);

	vector<double> evW;
	vector<double> ofW;
	evW.resize(ncols-1);
	ofW.resize(ncols-1);

	vector<float> tarW;
	vector<float> predW;
	tarW.resize(nrowsW);
	predW.resize(nrowsW);

	for(int i=0;i<ncols-1;i++)
	{
		for(int j=0;j<nrows;j++)
		{
			tar[j]=tp[j][0];
			pred[j]=tp[j][i+1];
		}
		stats.eV(&(pred[0]),&(tar[0]),nrows,&(ev[i]),&(of[i]),&(malpred[i]));	
	}
	for(int i=0;i<ncols-1;i++)
	{
		for(int j=0;j<nrowsT;j++)
		{
			tarT[j]=tpT[j][0];
			predT[j]=tpT[j][i+1];
		}
		stats.eV(&(predT[0]),&(tarT[0]),nrowsT,&(evT[i]),&(ofT[i]),&(malpred[i]));	
	}
	for(int i=0;i<ncols-1;i++)
	{
		for(int j=0;j<nrowsW;j++)
		{
			tarW[j]=tpW[j][0];
			predW[j]=tpW[j][i+1];
		}
		stats.eV(&(predW[0]),&(tarW[0]),nrowsW,&(evW[i]),&(ofW[i]),&(malpred[i]));	
	}

	out.writePreds2(cor,ev,of,(int)*udate,model,market,"treeboostNetCmp-20");	
	out.writePreds2(corT,evT,ofT,(int)*udate,model,market,"treeboostNetCmpT-20");	
	out.writePreds2(corW,evW,ofW,(int)*udate,model,market,"treeboostNetCmpW-20");	

	fmatfree(tp,nrows);
	dmatfree(cor,ncols);
	fmatfree(tpT,nrowsT);
	dmatfree(corT,ncols);
	fmatfree(tpW,nrowsW);
	dmatfree(corW,ncols);

	return; 
}
*/

#define ALF 1.0e-4
#define TOLX 1.0e-7
// xnew = xold + lamda p; find  0 < lamda <= 1 so that f(xold + lamda p) has decreased "enough"
// n = dimension of space; xold = point in that space; fold, f = value of function at points
// xold, xnew
// g = gradient of function at xold; p = direction in the n dimensional space; finds 
// a new point xnew along the direction p from xold where func has decreased "enough"
void nNet::lnsrch(double fold, double* p,double* x,double *f, double stpmax, int *check)
{
	int i;
	double a,alam,alam2,alamin,b,disc,f2,fold2,rhs1,rhs2,slope,sum,temp,
		test,tmplam;

	*check=0;
	for (sum=0.0,i=0;i<nWts;i++) sum += p[i]*p[i];
	sum=sqrt(sum);
	if (sum > stpmax)
		for (i=0;i<nWts;i++) p[i] *= stpmax/sum;
	for (slope=0.0,i=0;i<nWts;i++)
		slope += dbw[i]*p[i];
	test=0.0;
	for (i=0;i<nWts;i++) {
		temp=fabs(p[i])/FMAX(fabs(bw[i]),1.0);
		if (temp > test) test=temp;
	}
	alamin=TOLX/test;
	alam=1.0;
	for (;;) {
		for (i=0;i<nWts;i++) x[i]=bw[i]+alam*p[i];
		*f=objFunc(x);
		if (alam < alamin) {
			for (i=0;i<nWts;i++) x[i]=bw[i];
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

#define ITMAX 2000
#define EPS 3.0e-8
#define TOLX (4*EPS)
#define STPMX 100.0

#define FREEALL delete xi;delete pnew; \
dmatfree(hessin,nWts);delete hdg;delete dg;
// starting at point p in an n dimensional space, minimize func
// using the gradient calculated in dfunc
// gtol is the convergence requirement for the grad; returned is 
// iter, fret and p; 
 void nNet::dfpmin(double gtol) 
{
	int check,i,its,j;
	double den,fac,fad,fae,fp,stpmax,sum=0.0,sumdg,sumxi,temp,test;
	double *dg,*hdg,**hessin,*pnew,*xi;

	int sampleRate=5;
	char fname[BUFFSIZE];
	string filename;
	sprintf(fname,"%sNet%d%s%s-%d.txt",statsDir.c_str(),dI.uDate,dI.market.c_str(),dI.binModel.c_str(),rSeedInit);
	filename=fname;
	fstream fsWrite(filename.c_str(),ios::out);
	fsWrite.precision(6);
	fsWrite << "iter" << "\t" << "err" << "\t" << "ooscor" << endl;

//	char fname[BUFFSIZE];
	string filename2;
	sprintf(fname,"%sNetWts%d%s%s-%d.txt",statsDir.c_str() ,dI.uDate,dI.market.c_str(),dI.binModel.c_str(),rSeedInit);
	filename2=fname;
	fstream fsWrite2(filename2.c_str(),ios::out);
	fsWrite2.precision(6);
	fsWrite2 << "iter" << "\t" << "nNodes" << "\t" << "nSigs" << "\t";
	for(int k=0;k<nWts-1;k++)
		fsWrite2 << "bw" << k << "\t";
	fsWrite2 << "bw" << nWts-1 << endl;

	dg=new double[nWts];
	hdg=new double[nWts];
	hessin=dmatcalloc(nWts,nWts);
	pnew=new double[nWts];
	xi=new double[nWts];
	fp=objFunc();
	dObjFunc();   // need to replace g by dbw
	for (i=0;i<nWts;i++) {
		for (j=0;j<nWts;j++) hessin[i][j]=0.0;
		hessin[i][i]=1.0;
		xi[i] = -dbw[i];
		sum += bw[i]*bw[i];
	}
	stpmax=STPMX*FMAX(sqrt(sum),(float)nWts);
	for (its=0;its<ITMAX;its++) {
		iter=its;

int doOos = 1;
if(iter%doOos == 0)
{
		double cort=0;
		cort = oos();
		cout  << iter << "\t" << err << "\t" << cort<< endl;
		fsWrite << iter << "\t" << err << "\t" << cort << endl;
	fsWrite2 << iter << "\t" << nNodes << "\t" << nSigs << "\t";
	for(int k=0;k<nWts-1;k++)
		fsWrite2 << bw[k] << "\t";
	fsWrite2 << bw[nWts-1] << endl;
}
		lnsrch(fp,xi,pnew,&err,stpmax,&check); // ,func,params);
		fp = err;
		for (i=0;i<nWts;i++) {
			xi[i]=pnew[i]-bw[i];
			bw[i]=pnew[i];
		}
		test=0.0;
		for (i=0;i<nWts;i++) {
			temp=fabs(xi[i])/FMAX(fabs(bw[i]),1.0);
			if (temp > test) test=temp;
		}
		if (test < TOLX) {
			FREEALL
			return;
		}
		for (i=0;i<nWts;i++) dg[i]=dbw[i];
//		(*dfunc)(p,g);
//		(*dfunc)(p,params,g);
		dObjFunc();
		test=0.0;
		den=FMAX(err,1.0);
		for (i=0;i<nWts;i++) {
			temp=fabs(dbw[i])*FMAX(fabs(bw[i]),1.0)/den;
			if (temp > test) test=temp;
		}
		if (test < gtol || iter > iterMax) {
			FREEALL
			return;
		}
		for (i=0;i<nWts;i++) dg[i]=dbw[i]-dg[i];
		for (i=0;i<nWts;i++) {
			hdg[i]=0.0;
			for (j=0;j<nWts;j++) hdg[i] += hessin[i][j]*dg[j];
		}
		fac=fae=sumdg=sumxi=0.0;
		for (i=0;i<nWts;i++) {
			fac += dg[i]*xi[i];
			fae += dg[i]*hdg[i];
			sumdg += SQR(dg[i]);
			sumxi += SQR(xi[i]);
		}
		if (fac*fac > EPS*sumdg*sumxi) {
			fac=1.0/fac;
			fad=1.0/fae;
			for (i=0;i<nWts;i++) dg[i]=fac*xi[i]-fad*hdg[i];
			for (i=0;i<nWts;i++) {
				for (j=0;j<nWts;j++) {
					hessin[i][j] += fac*xi[i]*xi[j]
					-fad*hdg[i]*hdg[j]+fae*dg[i]*dg[j];
				}
			}
		}
		for (i=0;i<nWts;i++) {
			xi[i]=0.0;
			for (j=0;j<nWts;j++) xi[i] -= hessin[i][j]*dbw[j];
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




/*
void CALL_CONVENTION ShfnetBoost(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags)        
{                                     									 				   													 
	string statdir="e:\\hfs\\netStats\\net-4\\";
	string outdir =statdir;

	nNet tNet(statdir,NET_NUM_INPUTS,NET_NUM_NODES,NET_REGB,NET_REGW);
	tNet.rSeed=Sflags[10];
	tNet.rSeedInit=Sflags[10];
	tNet.iterMax = NET_ITER_MAX;

	string model="tm";
	string dataDir="e:\\hfs\\binSigs10Exper\\";
	if(Sflags[11]==6)
	{
		model="opt";
		dataDir="\\\\SMRC-CHI-MRCT14\\f\\optionStorage3\\sigs\\";
	}
	if(Sflags[11]==100)
	{
		model="pnl";
		dataDir="e:\\hfs\\optimalRamp\\";
	}

	tNet.getData((int)(*udate),(int)(*lastTestDate),(int)(*ndts),model,dataDir,(int)Sflags[0]);
	if(Sflags[11]!=100)
		tNet.normalizeData();
	else
	{
		tNet.dI.freeData(tNet.dataNorm);
		tNet.dataNorm.elemF=NULL;
		tNet.dataNorm.rowlabel=NULL;
	}
	
	if(tNet.dI.totFitPts==0) return;

//	statsObject stats;
	int ncols= 2; 
	float  **tp;
	double **cor;
	tp=fmatcalloc(tNet.dI.totTestPts,ncols);
	cor=dmatcalloc(ncols,ncols);

	for(int i=0;i<tNet.dI.totTestPts;i++)
		tp[i][0]=tNet.dataTest.elemF[i][tNet.nSigs];  // target

	vector<double> ev;
	vector<double> of;
	vector<double> malpred;
	ev.resize(ncols-1);
	of.resize(ncols-1);
	malpred.resize(ncols-1);
	vector<float> predOut;
	vector<float> tarOut;
	predOut.resize(tNet.dI.totTestPts);
	tarOut.resize(tNet.dI.totTestPts);

	for(int j=0;j<tNet.dI.totTestPts;j++)
		tarOut[j]=tp[j][0];
	
	char fname[300];
 	sprintf(fname,"%sNetBoostWts%d%s%s-%d.txt",DEBUG_DIR,tNet.dI.uDate,tNet.dI.market.c_str(),tNet.dI.binModel.c_str(),tNet.rSeedInit);
	fstream fsWrite(fname,ios::out);
	fsWrite.precision(6);
	fsWrite << "iter" << "\t" << "nNodes" << "\t" << "nSigs" << "\t";
	for(int k=0;k<tNet.nWts-1;k++)
		fsWrite << "bw" << k << "\t";
	fsWrite << "bw" << tNet.nWts-1 << endl;

	double** wts;
	int nnets = 1;
	wts=dmatcalloc(nnets,(int)tNet.bw.size());
	for(int i=0;i<nnets;i++)
	{
		tNet.initWts();
		tNet.minObjFunc(); 

		// copy wts
		for(int j=0;j<(int)tNet.bw.size();j++)
			wts[i][j]=tNet.bw[j];

		for(int j=0;j<tNet.dataTest.rows;j++)
		{
			tNet.forwProp(tNet.dataTest.elemF[j]);
			tp[j][1] = tNet.y ;
			predOut[j] = tNet.y ;
		}

	string predOutDir = statdir + "preds.txt";
	fstream predWrite(predOutDir.c_str(),ios::out);
	predWrite.precision(6);
	for(int k=0;k<tNet.dataTest.rows;k++)
	{
		for(int j=0;j<tNet.nSigs+1;j++)
			predWrite << tNet.dataTest.elemF[k][j] << "\t";
		predWrite << predOut[k] << endl;
	}

//		stats.calcCor(tp,tNet.dataTest.rows,ncols,cor);
//		stats.eV(&(predOut[0]),&(tarOut[0]),tNet.dataTest.rows,&(ev[0]),&(of[0]),&(malpred[0]));	
//		cout << "Net = " << i << "  Cor = " << cor[1][0] << endl;
//		cout << "Net = " << i << "  Ev = " << ev[0] << endl;
//		cout << "Net = " << i << "  Of = " << of[0] << endl;
//
		//write Boost wts 
		fsWrite << i << "\t" << tNet.nNodes << "\t" << tNet.nSigs << "\t";
		for(int k=0;k<tNet.nWts-1;k++)
			fsWrite << wts[i][k] << "\t";
		fsWrite << wts[i][tNet.nWts-1] << endl;
	}
	
	// free wts
	fmatfree(tp,tNet.dI.totTestPts);
	dmatfree(cor,ncols);
	dmatfree(wts,NET_BOOST_N_NETS);
	tNet.deleteData();

	return;
} */