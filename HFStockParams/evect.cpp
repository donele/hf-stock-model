#include "TickData.h"
#include <algorithm>



using namespace std;




int main(void)
{	string cvmDir="l:\\crcls\\us";

	const unsigned nFact=10;
	int idate=20080205;


	vector<vector<string> > records;
	char sqlCmd[LARGEBUFFSIZE];
	ODBCConnection odbcHF("hfStock","mercator1","DBacc101");

	//read symbol universe from DB
	sprintf(sqlCmd,"select RTRIM(symbol) from hfuniverse where inUniverse>=0 "
						"and idate=(select max(idate) from hfuniverse where idate <=%d) "
						"ORDER BY symbol",idate);
	odbcHF.ReadTable(sqlCmd,&records);
	vector<string> uni;
	for(unsigned u=0;u<records.size();++u)
	{	uni.push_back(records[u][0]);
	}



	//this loads the covariance matrix for a specific set of tickers
	//if you prefer to use unique ids, use true for the last param
	double **covMat=NULL;
	LoadTRMatrixForSyms(idate,cvmDir,uni,&covMat,false);
	if(covMat==NULL)//check that matrix was loaded
		return 0;

	//allocate memory for eigenvalues and eigenvectors
	double* eVal=new double[nFact];
	double** eVect=new double*[nFact];
	for(unsigned u=0;u<nFact;++u)
		eVect[u]=new double[uni.size()];


	//multiply diagonal elements with 0.5 assuming that about
	//half of the variance is stock specific
	//I admit, this this is a bit arbitrary, but I do not know 
	//how else to account for the stock specific part of the variance
	for(unsigned u=0;u<uni.size();++u)
		covMat[u][u]*=0.5;


	//calculate eigenvectors and eigenvalues
	//the vectors will be in decreasing order of the eigenvalues
	SimpleDiag(covMat,(int)uni.size(),nFact,eVect,eVal,30);

	//output eigenvectors
	fstream fs("evect.txt",ios::out);
	for(unsigned u=0;u<uni.size();++u)
	{	fs << uni[u];
		for(unsigned v=0;v<nFact;++v)
			fs << "	" << eVect[v][u];
		fs << endl;
	}


	//free memory
	for(unsigned u=0;u<uni.size();++u)
		delete covMat[u];
	delete covMat;
	for(unsigned u=0;u<nFact;++u)
		delete eVect[u];
	delete eVect;
	delete eVal;

	return 0;
}



