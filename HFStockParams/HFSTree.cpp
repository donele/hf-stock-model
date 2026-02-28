#include "precompile.h"
#include "HFStockParams.h"
//#include "HFTrees.h"
#include <algorithm>
#include <process.h>

using namespace std;

void TreeBoost::getData(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,vector<long> &Sflags)
{
	dI.getDataDirs(binmodel,bindir,"treeBoost",Sflags[0]);
	dI.research=Sflags[13];
	dI.dHmodel=Sflags[11];
	dI.selectDataRows(nSigs,Sflags);
	dI.isEvent=Sflags[30];

	if(binmodel == "vol")
	{
		// read in the already normalized data 
//		string tfile=bindir+"pool24_msdst_0_578_fitvar.txt";
		string tfile=bindir+"pool24_hl_0_578_fitvar.txt";
		dI.totFitPts=dI.getDataTransposeAscii(dataFit,nSigs,tfile);
//		tfile=bindir+"pool24_msdst_579_888_fitvar.txt";
		tfile=bindir+"pool24_hl_579_888_fitvar.txt";
		dI.totTestPts=dI.getDataTransposeAscii(dataTest,nSigs,tfile);
		dI.selectDataRowsAux(4,Sflags);
		dI.getDataTransposeAscii(dataAux,dI.nAuxCols-1,tfile);
	}
	else if(binmodel.substr(0,3) == "opt")
	{
		dI.selectDataRowsAux(7,Sflags); // include term and delta info as well
		dI.getFitDatesOpt(udate,nfitdays);
		dI.getTestDatesOpt(lasttestdate);

		// sample every other day
		//vector<int> tmp;
		//tmp.resize( ( dI.fitDates.size()+1 )/2 );
		//for(int z=0;z<tmp.size();z++)
		//	tmp[z]=dI.fitDates[z*2];
		//swap(dI.fitDates,tmp);
		//dI.nFitDays=(int)dI.fitDates.size();

		// get totFitPts
		dI.totFitPts =0;
		dI.getDataTransposeOpt2(dataFit,nSigs,dI.totFitPts,dI.fitDates,dI.s);
		// get fit data 
		dI.getDataTransposeOpt2(dataFit,nSigs,dI.totFitPts,dI.fitDates,dI.s);
		dI.totTestPts=0;
		dI.getDataTransposeOpt2(dataTest,nSigs,dI.totTestPts,dI.testDates,dI.s);
		if(dI.totTestPts>0)
		{
			dI.getDataTransposeOpt2(dataTest,nSigs,dI.totTestPts,dI.testDates,dI.s);
			dI.getDataTransposeOpt2(dataAux,dI.nAuxCols-1,dI.totTestPts,dI.testDates,dI.saux);			
		}
	}
	else
	{
		if(dI.binModel=="ex" || dI.binModel=="tm" )  
			dI.selectDataRowsAux(8,Sflags);
		else if(dI.binModel=="om" ) 
			dI.selectDataRowsAux(5,Sflags);
		else
			dI.selectDataRowsAux(4,Sflags);
		dI.getFitDates(udate,nfitdays);
		dI.getTestDates(lasttestdate);

		// override the "sprd" label = short term kludge
		if(binmodel == "sprd")
			dI.binModel = "om";
		dI.totFitPts =dI.getNRowsData(dI.fitDates);
		dI.totTestPts=dI.getNRowsData(dI.testDates);
		if(Sflags[15]==0) // usual case
		{
			dI.getDataTranspose(dataFit,nSigs,dI.totFitPts,dI.fitDates,dI.s);
			if(dI.totTestPts>0)
			{
				dI.getDataTranspose(dataTest,nSigs,dI.totTestPts,dI.testDates,dI.s);
				dI.getDataTranspose(dataAux,dI.nAuxCols-1,dI.totTestPts,dI.testDates,dI.saux);
			}
		}
		else // case where we are reading signals from previous days 
		{
			dI.getDataTransposeTwoDay(dataFit,nSigs,dI.totFitPts,dI.fitDates,dI.s);
			if(dI.totTestPts>0)
			{
				dI.getDataTransposeTwoDay(dataTest,nSigs,dI.totTestPts,dI.testDates,dI.s);
				dI.getDataTranspose(dataAux,dI.nAuxCols-1,dI.totTestPts,dI.testDates,dI.saux);
			}
		}
		if(binmodel == "sprd")
			dI.binModel = "sprd";
	}
}

void TreeBoost::getSignalDataByDate(int udate,string binmodel,string bindir,vector<long> &Sflags)
{
	dI.getDataDirs(binmodel,bindir,"treeBoost",Sflags[0]);
	dI.research=Sflags[13];
	dI.dHmodel=Sflags[11];
	dI.isEvent=Sflags[30];

	dI.selectDataRows(nSigs,Sflags);
	//EXPER modifyBin: just read the binary signals in the appropriate order
	if(Sflags[14]==2||Sflags[14]==3||Sflags[14]==4)
	{
		dI.s.resize(71);	// eg 70 signals and 1 target
		for(int w=0;w<dI.s.size();w++)
			dI.s[w]=w;
	
	}
	dI.testDates.resize(1);
	dI.testDates[0]=udate;
	if(binmodel.substr(0,3) == "opt")
	{
		dI.selectDataRowsAux(7, Sflags);	
		dI.totTestPts=0;
		dI.getDataTransposeOpt2(dataTest,nSigs,dI.totTestPts,dI.testDates,dI.s);
		if(dI.totTestPts>0)
		{
			dI.getDataTransposeOpt2(dataTest,nSigs,dI.totTestPts,dI.testDates,dI.s);
			dI.getDataTransposeOpt2(dataAux,dI.nAuxCols-1,dI.totTestPts,dI.testDates,dI.saux);	
		}
	}
	else
	{
		if((dI.binModel=="ex" || dI.binModel == "tm") ) 
			dI.selectDataRowsAux(8,Sflags);
		else 
			dI.selectDataRowsAux(5,Sflags);
		
		if(binmodel == "sprd")
			dI.binModel = "om";
		dI.totTestPts=dI.getNRowsData(dI.testDates);
		if(dI.totTestPts>0)
		{
			// EXPER
			int tNSigs = nSigs; 
			if(Sflags[14]==2 ||Sflags[14]==3||Sflags[14]==4)
				tNSigs = int(dI.s.size())-1;

			dI.getDataTranspose(dataTest,tNSigs,dI.totTestPts,dI.testDates,dI.s);
			dI.getDataTranspose(dataAux,dI.nAuxCols-1,dI.totTestPts,dI.testDates,dI.saux);
		}
		if(binmodel == "sprd")
			dI.binModel = "sprd";
	}
}

void TreeBoost::deleteData()
{
	dI.freeData(dataFit);
	if(dI.totTestPts>0)
	{
		dI.freeData(dataTest);
		dI.freeData(dataAux);
	}
}

void TreeBoost::deleteSignalDataByDate()
{
	dI.freeData(dataTest);
	dI.freeData(dataAux);
}

void TreeBoost::makeTrees()
{
	trees.len=nTrees;
	trees.wts=(double*)calloc(nTrees,sizeof(double));
	trees.elem=(TNODE **)calloc(nTrees,sizeof(TNODE *));
}

void TreeBoost::calcResiduals(int i)
{
	TreeBoostResidual(&dataFit,&trees,i-1,i-1);
}

void TreeBoost::fitTree(long monitor,int i)
{
    int maxnodes=2*maxNodes-1;
	trees.elem[i]=TreeModelTsFitFast2(minPtsNode,&dataFit,maxLevels,maxnodes,monitor,nThreads,catTar);
	trees.wts[i]=shrinkage;
}	

void TreeBoost::deleteTrees()
{
	free(trees.wts);
	for(int i=0;i<trees.len;i++) TnodeKill(trees.elem[i]);
	free(trees.elem);
}

void TreeBoost::calcStats()
{
	// Do some stats on the tree (assumes you have an array of trees "tree" (could be of length 1) )
	char buf[100]; 	
	MATRIX *stats;
 	stats=MakeMatrix(nTrees,dataFit.rows-1);  
	for(int i=0;i<stats->cols;i++) stats->collabel[i]=MakeString(dataFit.rowlabel[i]);
    for(int i=0;i<stats->rows-1;i++) {
     sprintf(buf,"tree.%d",i);
     stats->rowlabel[i]=MakeString(buf);
    }
	stats->rowlabel[stats->rows-1]=MakeString("treeMu");
    for(int i=0;i<nTrees;i++) TnodeDevianceImprovement(trees.elem[i],stats->elem[i]);
	TnodeDevianceNormalize(stats);
	sprintf(buf,"%sstats%d%s.txt",statsDir.c_str(),dI.uDate,dI.market.c_str());
	MccDumpMatrixNew2(stats,buf,"",6,"w");
	KillMatrix(stats);	
	return;
}	

void TreeBoost::writeFile()
{
	char buf[200]; 	
	sprintf(buf,"%s\\coef%d%s.txt",statsDir.c_str(),dI.uDate,dI.market.c_str());
	for(int i=0;i<nTrees;i++)
		TnodeDumpFname2(trees.elem[i],buf,trees.wts[i],i);
}

void TreeBoost::readFile()
{
	char tbuf[500]; 
	sprintf(tbuf,"%s\\coef%d%s.txt",statsDir.c_str(),dI.uDate,dI.market.c_str());
	trees = *TreeBoostReadFname(tbuf);  // TREEBOOST is a very small structure so just copy it 
}

void TreeBoost::writeDB(vector<long> &Sflags)
{
	for(int i=0;i<nTrees;i++)
		TnodeBoostWriteDB(dI.uDate,Sflags,trees.elem[i],i,trees.wts[i]); // tm tree boost
}

void TreeBoost::readDB(vector<long> &Sflags)
{
	makeTrees();
	for(int i=0;i<nTrees;i++)
		trees.elem[i] = TnodeBoostCreate(Sflags,dI.uDate,dI.market,dI.binModel,i,&(trees.wts[i]));
}

float TreeBoost::makePreds(int observ,vector<double>& vec)
{
	float pred;
	pred=(float)TreeBoostPred(&dataTest,&trees,0,nTrees-1,(long)observ,&(vec[0]),NULL);
	return pred;
}

void TreeBoost::getPreds()
{
	vector<double> vec;
	vec.resize(nSigs);
	for(int i=0;i<dataAux.cols;i++)
		dataAux.elemF[2][i]=makePreds(i,vec);   // always put this in the order tar, bm, tree
}
// the following two functions allow one to use just a subset of the trees 
float TreeBoost::makePreds(int observ,vector<double>& vec,int ntrees)
{
	float pred;
	if(catTar==0)
		pred=(float)TreeBoostPred(&dataTest,&trees,0,ntrees-1,(long)observ,&(vec[0]),NULL);
	else
		pred=(float)TreeBoostPredCat(&dataTest,&trees,0,ntrees-1,(long)observ,&(vec[0]),NULL);
	return pred;
}

float TreeBoost::makePredsCat(int observ,vector<double>& vec,int ntrees)
{
	float pred;
	pred=(float)TreeBoostPredCat(&dataTest,&trees,0,ntrees-1,(long)observ,&(vec[0]),NULL);
	return pred;
}

void TreeBoost::getPreds(int ntrees)
{
	vector<double> vec;
	vec.resize(nSigs);

	if(catTar==0)
		for(int i=0;i<dataAux.cols;i++)
			dataAux.elemF[2][i]=makePreds(i,vec,ntrees);
	else
		for(int i=0;i<dataAux.cols;i++)
			dataAux.elemF[2][i]=makePredsCat(i,vec,ntrees);
}

float TreeBoost::getPreds(int ntrees, vector<double> &vec)  // for doing just one pred using inputs
{
	float pred=TreeBoostPred(NULL,&trees,0,ntrees-1,0,&(vec[0]),NULL);
	return pred;
}

// the folowing two functions allow one to specify the data set
float TreeBoost::makePreds(MATRIXSHORT &data,int observ,vector<double>& vec,int ntrees)
{
	float pred=(float)TreeBoostPred(&data,&trees,0,ntrees-1,(long)observ,&(vec[0]),NULL);
	return pred;
}

void TreeBoost::getPreds(MATRIXSHORT &data, int ntrees, int row) // row refers to row to modify
{
	vector<double> vec;
	vec.resize(nSigs);
	for(int i=0;i<data.cols;i++)
		data.elemF[row][i]=makePreds(data,i,vec,ntrees);
}

void TreeBoost::getModelDates(vector<int> &modelDts)
{
	string allFiles = "coef*" + dI.market + ".txt";
	allFiles=statsDir+allFiles;
	vector<string> fileNames=GetFiles(allFiles);
	modelDts.resize(fileNames.size());
	for(unsigned u=0;u<fileNames.size();++u)
		modelDts[u]=atoi(fileNames[u].substr(4,8).c_str());
}

int TreeBoost::getModelDate(vector<int> &modelDts, int udate) // get greatest model date <= udate
{
	int mdate=0;
	for(int i=0;i<(int)modelDts.size();i++)
		if(udate >= modelDts[i])
			mdate=modelDts[i];
	return mdate;
}

void TreeBoost::writeSigsAndPreds(int date)
{
	char fname[BUFFSIZE];
	sprintf(fname,"%sTarPred%d%s%s.txt",outDir.c_str(),date, dI.market.c_str(), dI.binModel.c_str() );
	fstream fsWrite(fname,ios::out);

	if(dataTest.cols!=dataAux.cols)
		return; 

	for(int j=0;j<dataTest.rows;j++)	
		fsWrite << dataTest.rowlabel[j] << "\t"; 
	for(int j=0;j<dataAux.rows-1;j++)	
		fsWrite << dataAux.rowlabel[j] << "\t";
	fsWrite << dataAux.rowlabel[dataAux.rows-1] << endl;
	for(int i=0; i<dataTest.cols; i++)
	{
		for(int j=0;j<dataTest.rows;j++)	
			fsWrite << dataTest.elemF[j][i] << "\t";  

		for(int j=0;j<dataAux.rows-1;j++)	
			fsWrite << dataAux.elemF[j][i] << "\t";  	
		fsWrite << dataAux.elemF[dataAux.rows-1][i] << endl;	
	}
	return;
}

