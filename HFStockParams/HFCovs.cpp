#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;

void  coVar::addupCov(int s, int d)   
{
	// s == 1 if we are adding; s == -1 if we are subtracting
	// nGroups = NUM_TIME_SLICES for the 10 and 60 min; nsyms for the 1 min and 5 min 
	// for the day d 
	int lcov = nSigs*(nSigs+1);
	lcov = lcov/2;
	for(int k=0; k<nGroups; k++)
	{
		cov[k].npts += s*covD[d][k].npts;
	//	cov[k].meanTar[0] += s*covD[d][k].meanTar[0];  		// NEW 
	//	cov[k].meanTar[1] += s*covD[d][k].meanTar[1];
		
		for(int l =0;l<nSigs;l++)
		{
	//		cov[k].meanSig[l] += s*covD[d][k].meanSig[l]; 			// NEW 
			cov[k].rhs[l]  += s*covD[d][k].rhs[l];
			cov[k].rhs2[l] += s*covD[d][k].rhs2[l];
		}
		for(int l =0;l<lcov;l++)
			cov[k].cov[l]  += s*covD[d][k].cov[l];
	}
	return;
}

void coVar::setDate(int d, int date)
{
	for(int i=0;i<nGroups;i++)
	{
		covD[d][i].date = date;
		cov[i].date = date; 
	}	
	return;
}

void  coVar::getCov(int d, int g, float* sig, float tar, float tar2)
{
	int covidx=0;
	++covD[d][g].npts;
//	covD[d][g].meanTar[0] += tar;  // NEW 
//	covD[d][g].meanTar[1] += tar2; 

	for(int l =0;l<nSigs;l++)
	{
//		covD[d][g].meanSig[l] += sig[l];  	// NEW 
		covD[d][g].rhs[l]  += sig[l] * tar;
		covD[d][g].rhs2[l] += sig[l] * tar2;

		for(int m=0;m<=l; m++)
		{
			covD[d][g].cov[covidx] += sig[l]*sig[m]; 
			++covidx; 	
		}
	}
	return;
}

void  coVar::reInitCovD(int d)
{
	int lcov = nSigs*(nSigs+1);
	lcov = lcov/2;
	for(int n=0; n<nGroups; n++)
	{
		covD[d][n].npts = 0;
		covD[d][n].meanTar[0] = covD[d][n].meanTar[1] = 0.;
	
		for(int i=0;i<nSigs;i++) 
			covD[d][n].rhs[i]=covD[d][n].rhs2[i]=covD[d][n].meanSig[i]=0;

		for(int i =0;i<lcov;i++)
			covD[d][n].cov[i] = 0.;
	}	
	return;	
}

void coVar::writeCovD(int d, int g)
{
	char fsigs[BUFFSIZE];
	sprintf(fsigs,"%scovD.%d.txt",DEBUG_DIR, covD[d][g].date);
	fstream fsTMSPCov(fsigs,ios::out);
	fsTMSPCov.precision(6);

	int lcov = (covD[d][g].size*(covD[d][g].size+1))/2;

	fsTMSPCov << "npts" << "\t";
	for(int i=0;i<covD[d][g].size;i++)
		fsTMSPCov << "sigtar." << i << "\t";

	for(int i=0;i<lcov;i++)
		fsTMSPCov << "sigsig." << i  << "\t";

	fsTMSPCov << endl;

	fsTMSPCov << covD[d][g].npts << "\t";
	for(int j=0;j<covD[d][g].size;j++)
		fsTMSPCov << covD[d][g].rhs[j] << "\t";
	for(int j=0;j<lcov;j++)
		fsTMSPCov << covD[d][g].cov[j] << "\t";
	fsTMSPCov << endl;
	
}

void coVar::writeCov(int g)
{
	char fsigs[BUFFSIZE];
	sprintf(fsigs,"%scov.%d.txt",DEBUG_DIR, cov[g].date);
	fstream fsTMSPCov(fsigs,ios::out);
	fsTMSPCov.precision(6);

	int lcov = (cov[g].size*(cov[g].size+1))/2;

	fsTMSPCov << "npts" << "\t";
	for(int i=0;i<cov[g].size;i++)
		fsTMSPCov << "sigtar." << i << "\t";

	for(int i=0;i<lcov;i++)
		fsTMSPCov << "sigsig." << i  << "\t";

	fsTMSPCov << endl;

	fsTMSPCov << cov[g].npts << "\t";
	for(int j=0;j<cov[g].size;j++)
		fsTMSPCov << cov[g].rhs[j] << "\t";
	for(int j=0;j<lcov;j++)
		fsTMSPCov << cov[g].cov[j] << "\t";
	fsTMSPCov << endl;
}

/*
void coVar::writeCovDBinary( int d )
{
	char fname[BUFFSIZE];
	for(int g=0;g<nGroups;g++)
	{
		sprintf(fname,"%scov%s%d%d%d.bin",BIN_COV_DIR, model.c_str(), g, covD[d][g].date, market);
		string filename = fname;

		//open file for binary writing
		fstream fsWrite(filename.c_str(),ios::out|ios::binary);
		
		//write out a blocks of data
		fsWrite.write((char*)&(covD[d][g].date), sizeof(int)); 
		fsWrite.write((char*)&(covD[d][g].npts), sizeof(int)); 

		fsWrite.write((char*)(covD[d][g].rhs),     nSigs*sizeof(double)); 
		fsWrite.write((char*)(covD[d][g].rhs2),    nSigs*sizeof(double)); 
		fsWrite.write((char*)(covD[d][g].meanSig), nSigs*sizeof(double)); 

		fsWrite.write((char*)(covD[d][g].cov), nCovs*sizeof(double)); 

		fsWrite.write((char*)(covD[d][g].meanTar), 2*sizeof(double)); 
	
		//done writing
		fsWrite.close();
	}

	return;	
}

int coVar::readCovDBinary( int d )
{
	char fname[BUFFSIZE];

	int OK=0; 
	for(int g=0;g<nGroups;g++)
	{
		sprintf(fname,"%scov%s%d%d%d.bin",BIN_COV_DIR, model.c_str(), g, covD[d][g].date, market);
		string filename = fname;

		//open file for binary reading
		fstream fsRead(filename.c_str(),ios::in|ios::binary);

		int ok = 0;
		//read blocks of data
		if( fsRead.is_open() ) //check whether file was opened for reading
		{
			//	fsRead.read((char*)(covD[d][g].size), sizeof(int)); 
			if( !fsRead.eof() )
			{
				fsRead.read((char*)&(covD[d][g].date), sizeof(int)); 
				if(fsRead.rdstate()==0)
					++ok;
			}

			if(ok==1  && !fsRead.eof() )
			{
				fsRead.read((char*)&(covD[d][g].npts), sizeof(int)); 
				if(fsRead.rdstate()==0)
					++ok;				
			}
	
			if(ok==2 && !fsRead.eof() )
			{
				fsRead.read((char*)(covD[d][g].rhs),  nSigs*sizeof(double)); 
				if(fsRead.rdstate()==0)
					++ok;				
			}				

			if(ok==3 && !fsRead.eof() )
			{
				fsRead.read((char*)(covD[d][g].rhs2),  nSigs*sizeof(double)); 
				if(fsRead.rdstate()==0)
					++ok;				
			}			

			if(ok==4 && !fsRead.eof() )
			{
			fsRead.read((char*)(covD[d][g].meanSig),  nSigs*sizeof(double));
				if(fsRead.rdstate()==0)
					++ok;				
			}
				
 			if(ok==5 && !fsRead.eof() )
			{
			fsRead.read((char*)(covD[d][g].cov), nCovs*sizeof(double)); 
				if(fsRead.rdstate()==0)
					++ok;				
			}
 
			if(ok==6 && !fsRead.eof() )
			{
			fsRead.read((char*)(covD[d][g].meanTar), 2*sizeof(double));
				if(fsRead.rdstate()==0)
					++ok;				
			}
	
			OK += ok;
		}
		//done reading
		fsRead.close();
	}

	if( OK == 7 * nGroups)
		OK = 1;
	else 
		OK = 0;

	return(OK);	
}

int coVar::covDBinaryFilesExist(int d)
{
	char fname[BUFFSIZE];

	int OK=0; 
	for(int g=0;g<nGroups;g++)
	{
		sprintf(fname,"%scov%s%d%d%d.bin",BIN_COV_DIR, model.c_str(), g, covD[d][g].date, market);
		string filename = fname;

		//open file for binary reading
		fstream fsRead(filename.c_str(),ios::in|ios::binary);

		if( fsRead.is_open() ) //check whether file was opened for reading
			++OK;

		fsRead.close();
	}

	if(OK == nGroups)
		OK = 1;
	else 
		OK = 0;
	
	return(OK);
}
*/	


	


