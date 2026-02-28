#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;

void HedgeC::hedgePredictors(SigC *sig, int model)
{
	int i;
	if(nTrueSyms<=0)
		return;
	
	if(model == 101 ) // US
	{
		double* signals=new double[nTrueSyms];	
		double* hedgedSignals=new double[nTrueSyms];

		// hedge signals
//		for(l=0;l<TM_NUM_SIG;l++)
//		{
//			for(i=0; i<nTrueSyms; i++)
//				signals[i] = sig[lookup[i]].p.tm[l];
//			nfh.Hedge(signals,hedgedSignals);
//			for(i=0; i<nTrueSyms; i++)
//				sig[lookup[i]].p.tm[l] = hedgedSignals[i];
//		}
		

		// hedge target 10
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tar10;
		nfh.Hedge(signals,hedgedSignals);
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tar10 = hedgedSignals[i];

		// hedge target60
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tarIntra;
		nfh.Hedge(signals,hedgedSignals);
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tarIntra = hedgedSignals[i];

		// hedge target60Intra
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tar60Intra;
		nfh.Hedge(signals,hedgedSignals);
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tar60Intra = hedgedSignals[i];

		// hedge targetClose
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tarClose;
		nfh.Hedge(signals,hedgedSignals);
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tarClose = hedgedSignals[i];

		// hedge targetNextClose
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tarNextClose;
		nfh.Hedge(signals,hedgedSignals);
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tarNextClose = hedgedSignals[i];

		// get ret-resid target
//		for(i=0; i<nTrueSyms; i++)
//			signals[i] = sig[lookup[i]].p.tarF;
//		nfh.Hedge(signals,hedgedSignals);
//		for(i=0; i<nTrueSyms; i++)
//			sig[lookup[i]].p.tarF = sig[lookup[i]].p.tarF - hedgedSignals[i];
		delete signals;
		delete hedgedSignals;
	}
	else if(NFHedgeGTar == 0)  // non -US
	{	
		vector<double> signals;
		signals.resize(nTrueSyms);

		// hedge target 5
		double mean5=0,mean10=0,meanIntra=0,mean60Intra=0;
		double mean10L=0,meanIntraL=0;

		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tar5;
		for(i=0;i<nTrueSyms;i++)
			mean5+=signals[i];
		mean5/=nTrueSyms;
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tar5 = signals[i]-mean5;

		// hedge target 10
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tar10;
		for(i=0;i<nTrueSyms;i++)
			mean10+=signals[i];
		mean10/=nTrueSyms;
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tar10 = signals[i]-mean10;

		// hedge target10->70
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tarIntra;
		for(i=0;i<nTrueSyms;i++)
			meanIntra+=signals[i];
		meanIntra/=nTrueSyms;
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tarIntra = signals[i]-meanIntra;

		// hedge target70->Close
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tar60Intra;

		for(i=0;i<nTrueSyms;i++)
			mean60Intra+=signals[i];
		mean60Intra/=nTrueSyms;

		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tar60Intra = signals[i]-mean60Intra;

		//EXPER

		// hedge target 10L
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tar10L;
		for(i=0;i<nTrueSyms;i++)
			mean10L+=signals[i];
		mean10L/=nTrueSyms;
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tar10L = signals[i]-mean10L;

		// hedge target10->70L
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tarIntraL;
		for(i=0;i<nTrueSyms;i++)
			meanIntraL+=signals[i];
		meanIntraL/=nTrueSyms;
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tarIntraL = signals[i]-meanIntraL;


	}
	else if(NFHedgeGTar == 1)
	{
		vector<double> signals; // =new double[nTrueSyms];	
		vector<double> hedgedSignals; // =new double[nTrueSyms];
		signals.resize(nTrueSyms);
		hedgedSignals.resize(nTrueSyms);

		// hedge target
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tar10;
		nfhg.Hedge(&(signals[0]),&(hedgedSignals[0]));
		for(i=0; i<nTrueSyms; i++)
		{
			cout << signals[i] << "\t" << hedgedSignals[i] << endl; 
			sig[lookup[i]].p.tar10 = hedgedSignals[i];
		}

		// hedge target60
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tarIntra;
		nfhg.Hedge(&(signals[0]),&(hedgedSignals[0]));
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tarIntra = hedgedSignals[i];

		// hedge target60Intra
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tar60Intra;
		nfhg.Hedge(&(signals[0]),&(hedgedSignals[0]));
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tar60Intra = hedgedSignals[i];

		// hedge targetClose
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tarClose;
		nfhg.Hedge(&(signals[0]),&(hedgedSignals[0]));
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tarClose = hedgedSignals[i];

		// hedge targetNextClose
		for(i=0; i<nTrueSyms; i++)
			signals[i] = sig[lookup[i]].p.tarNextClose;
		nfhg.Hedge(&(signals[0]),&(hedgedSignals[0]));
		for(i=0; i<nTrueSyms; i++)
			sig[lookup[i]].p.tarNextClose = hedgedSignals[i];

	}
	return;
}

void HedgeC::Set(int hdate, int nsyms, SigC *sig, int inUnivOnly)
{ 
	nfh = NorthfieldHedge(hdate, "equityData");
	for(int u=0;u<nsyms;++u)
	{	
		if( sig[u].ticker == "" || (sig[u].inUniv == 0 && inUnivOnly) )
			continue;
		if(idxMap.find(sig[u].ticker)!=idxMap.end())
			ERROR_HANDLER("duplicate ticker",EL_SERIOUS);

		idxMap[sig[u].ticker] = u;
		nfh.AddToUniverse(sig[u].ticker);
	}
	nTrueSyms=(int)idxMap.size();
	for(map<string,int>::iterator itIdx=idxMap.begin();itIdx!=idxMap.end();++itIdx)
		lookup.push_back(itIdx->second);
	nfh.CalcHedgeMatrices(2,true);
	return;
};

void HedgeC::Set(int hdate, int nsyms, SigC *sig, int inUnivOnly, map<string,string> &exCMap)
{         
	nfhg = NorthfieldGlobal(hdate,"equityData");

	for(int u=0;u<nsyms;++u)
	{	
		map<string,string>::iterator it=exCMap.find(sig[u].exchangeChar);
        if(it==exCMap.end())
			continue;
		if( sig[u].ticker == "" || (sig[u].inUniv == 0 && inUnivOnly) )
			continue;

		if(idxMap.find(sig[u].uid)!=idxMap.end()) 
			ERROR_HANDLER("duplicate uid",EL_SERIOUS);
		idxMap[sig[u].uid] = u;    // modified this to uid 

		nfhg.AddToUniverse(sig[u].ticker,it->second);
	}
    nfhg.CalcHedgeMatrices(5,HM_FULL_GLOBAL);

	nTrueSyms=(int)idxMap.size();
	for(map<string,int>::iterator itIdx=idxMap.begin();itIdx!=idxMap.end();++itIdx)
		lookup.push_back(itIdx->second);

      return;
}

void HedgeC::Set(int hdate, int nsyms, int nBins, vector<predTar> &pT)
{
	// for hedging the 40 min treeboost predictions for the mIfilter 
	nfh = NorthfieldHedge(hdate, "equityData");
	for(int u=0;u<nsyms;++u)
	{	
		if( pT[u*nBins].ticker == "" ) // || sig[u].inUniv == 0)
			continue;
		if(idxMap.find(pT[u*nBins].ticker)!=idxMap.end())
			ERROR_HANDLER("duplicate ticker",EL_SERIOUS);

		idxMap[pT[u*nBins].ticker] = u;
		nfh.AddToUniverse(pT[u*nBins].ticker);
	}
	nTrueSyms=(int)idxMap.size();
	for(map<string,int>::iterator itIdx=idxMap.begin();itIdx!=idxMap.end();++itIdx)
		lookup.push_back(itIdx->second);

	nfh.CalcHedgeMatrices(2,true);
	return;
};

void HedgeC::Set(int nsyms,SigC *sig, int inUnivOnly)
{ 
	// when we don't have NF data, e.g. Canada
	for(int u=0;u<nsyms;++u)
	{	
		if( sig[u].ticker == "" || (inUnivOnly && sig[u].inUniv == 0) )
			continue;

		if(idxMap.find(sig[u].uid)!=idxMap.end())
			ERROR_HANDLER("duplicate ticker",EL_SERIOUS);

		idxMap[sig[u].uid] = u;
	}

	nTrueSyms=(int)idxMap.size();
	for(map<string,int>::iterator itIdx=idxMap.begin();itIdx!=idxMap.end();++itIdx)
		lookup.push_back(itIdx->second);
	return;
};

void HedgeC::hedgepTB(int nBins, vector<predTar> &pT)
{
	vector<double> signals;
	vector<double> hedgedSignals;
	signals.resize(nTrueSyms);
	hedgedSignals.resize(nTrueSyms);
	for(int k=0;k<nBins;k++)
	{
		for(int i=0; i<nTrueSyms; i++)
			signals[i] = pT[lookup[i]*nBins+k].pr40; //    sig[lookup[i]].sI[k].voluMom600;

		nfh.Hedge(&(signals[0]),&(hedgedSignals[0]));
		for(int i=0; i<nTrueSyms; i++)
			pT[lookup[i]*nBins+k].pr40 = hedgedSignals[i];
	}
	return;
}

void  HedgeC::getNFSignals(int nsyms,SigC *sig)
{
 	float mnorthrst=0,mnorthtrd=0,mnorthbp=0;
	vector<int> missingidx;
	int nok=0;

	for(int u=0;u<nsyms;++u)
	{
		NFStockParams nfParams;
//		cout << sig[u].ticker;
		if(nfh.GetParams(sig[u].ticker,&nfParams)&&nfParams.sector>=0)
		{     
			sig[u].northBP=nfParams.northFactors[2];
			sig[u].northTRD=nfParams.northFactors[4];
			sig[u].northRST=nfParams.northFactors[5];
			mnorthbp+=nfParams.northFactors[2];
			mnorthtrd+=nfParams.northFactors[4];
			mnorthrst+=nfParams.northFactors[5];
			++nok;
//			for(unsigned v=0;v<N_NORTH_ENDO;++v)
//			 cout << "   " << nfParams.northFactors[v];
		}
		else
		{     
			missingidx.push_back(u);
			//cout << 	"no params available";
		}
//		cout << endl;
	}

	if(nok>0)
	{
		mnorthbp/=nok;
		mnorthtrd/=nok;
		mnorthrst/=nok;
	}
	for(int i=0;i<(int)missingidx.size();i++)
	{
		int u=missingidx[i];
		sig[u].northBP=mnorthbp;
		sig[u].northTRD=mnorthtrd;
		sig[u].northRST=mnorthrst;		
	}

	//The array NFStockParams::northFactors contains the N_NORTH_ENDO=12 endogenous Nothfield 
	// params in this order:
	//BETA
	//E/P
	//B/P
	//YIELD
	//TRADE
	//RST
	//CAP
	//EVAR
	//EGR
	//R/P
	//DEBT/EQ
	//PR VOL
}

//void  HedgeC::getNFGSignals(int nsyms,SigC *sig, map<string,string> &exCMap)
//{
//	vector<float> mGNF;
//	mGNF.resize(nNFGSigs);
//	vector<float> mNFGSector;
//	mNFGSector.resize(nNFGSect);
//	vector<float> mNFGRegion;
//	mNFGRegion.resize(nNFGRegion);
//
//	vector<int> missingidx;
//	int nok=0;
//
//	for(int u=0;u<nsyms;++u)
//	{
//		NFGStockParams nfParams;
////		cout << sig[u].ticker;
//		map<string,string>::iterator it=exCMap.find(sig[u].exchangeChar);
//		bool foundCountry = it!=exCMap.end();
//		bool gotparams=0;
//		if(foundCountry)
//			gotparams = nfhg.GetParams(sig[u].ticker,it->second, &nfParams);
//
//		if(foundCountry && gotparams)
//		{     
//			for(int w=0;w<nNFGSigs;w++)
//			{
//				sig[u].NFGSig[w] =  nfParams.northFactors[w];
//				mGNF[w] +=  nfParams.northFactors[w];
//			}
//
//			if( nfParams.region < nNFGRegion && nfParams.region >= 0)
//				sig[u].NFGRegion[nfParams.region] = nfParams.northFactors[0];
//			if( nfParams.sector < nNFGSect && nfParams.sector >= 0)
//				sig[u].NFGSector[nfParams.sector] = nfParams.northFactors[1];
//
//			++nok;
//		//	for(unsigned v=0;v<nNFGSigs;++v)
//		//	 cout << "   " << nfParams.northFactors[v];
//		}
//		else
//		{     
//			missingidx.push_back(u);
//		//	cout << "no params available";
//		}
//		//cout << endl;
//	}
//
//	if(nok>0)
//	{
//		for(int w=0;w<nNFGSigs;w++)
//			mGNF[w] /= nok;		
//	}
//	for(int i=0;i<(int)missingidx.size();i++)
//	{
//		int u=missingidx[i];
//		for(int w=0;w<nNFGSigs;w++)
//			sig[u].NFGSig[w] = mGNF[w];	
//	}
//
////struct NFGStockParams
////{     int region;
////      int sector;
////      int currency;
////      double northFactors[12];
////};
////
////
////The GetParams function is slightly changed:
////
////bool NorthfieldGlobal::GetParams(const std::string& symbol,const std::string& country,NFGStockParams* retval) const;
////The northFactors are the exposures to the following factors (the currency exposure is always 1):
////
////0: Region
////1: Sector
////2: Interest rates
////3: Oil prices
////4: Value / growth
////5: Market development
////6: Company size
////7: “Blind factor” 1
////8: “Blind factor” 2
////9: “Blind factor” 3
////10: “Blind factor” 4
////11: “Blind factor” 5
////
////region:
////0 = English speaking countries
////1 = continental Europe and middle east
////2 = Scandinavia
////3 = Latin America
////4 = Asia
////
////sector:
////0 = Industrial
////1 = Consumer
////2 = Technology and Health
////3 = Interest Rate Sensitive
////4 = Non-Energy Minerals
////5 = Energy Minerals 
//}