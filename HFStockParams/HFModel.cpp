#include "precompile.h"
#include "HFStockParams.h"
//#include "HFTrees.h"
#include <algorithm>
#include <process.h>
#include <direct.h>

using namespace std;

FUNC_DECLSPEC void CALL_CONVENTION smodel(
				 int  oosStartDate,  // use date
				 int  oosEndDate,
				 vector<long>  &Sflags)
{

	modelObj mod;
	mod.initialize(oosStartDate,oosEndDate,Sflags);
	if(Sflags[14]==0)
	{
		cout << "Start Analysis" << endl;
	    mod.analyze(Sflags);
	}
	if(Sflags[14]==1)
	{
		cout << "Start Binning" << endl;	
		mod.nFitDays=Sflags[19]; // 140;
		mod.bin(Sflags);
	}
	if(Sflags[14]==2)
	{
		cout << "Start ModifyFiles" << endl;	
		mod.modifyBinFile(Sflags);
	}
	if(Sflags[14]==3)
	{
		cout << "Start ModifyFilesPBPA" << endl;	
		mod.modifyBinFileBuySell(Sflags);
	}
	if(Sflags[14]==4)
	{
		cout << "Start Make Predictions" << endl;	
		mod.predictLin(Sflags);	
	}
	//if(Sflags[14]==1000000)
	//{
	//	cout << "Start LinPreds" << endl;	
	//	mod.predictLin(Sflags);		
	//}
	if(Sflags[14]==10)
	{
		cout << "Start Fit" << endl;	
		mod.fit(Sflags);
		cout << "Start Analysis" << endl;
	    mod.analyze(Sflags);
	}
	if(Sflags[14]==100)
	{
		cout << "Start Fit" << endl;	
		mod.fit(Sflags);
		cout << "Start Analysis" << endl;
	    mod.analyze(Sflags);
		cout << "Start preds" << endl;	
		mod.predict(Sflags);
	}
	if(Sflags[14]==1000)
	{
		cout << "Start preds" << endl;	
		mod.predict(Sflags);
	}
	if(Sflags[14]==10000)
	{
		cout << "Start Analysis" << endl;
	    mod.analyze(Sflags);	
		cout << "Start preds" << endl;	
		mod.predict(Sflags);
	}
	if(Sflags[14]==100000)
	{
		cout << "Start Fit" << endl;	
		mod.fit(Sflags);		
	}


	return;
}

void modelObj::initialize(int oosStartDt, int oosEndDt, vector<long> &Sflags)
{                                     									 				   													 
	cout << "Initializing Model" << endl;

	oosStartDate = oosStartDt;
	oosEndDate = oosEndDt;
	modelNumber = Sflags[11];
	marketNumber = Sflags[0];

	doOptOOS=0;
	zmin=10;
	zmax=10;
	isErrorCor=0;
	isSingleTree=0;
	addBMtoTarget=0;
	treeStep = 5; // go through in steps of 5
	writeDataAux=0;
	nthreads=1;
	cattar=0;
	dollarcost=0;
	doNYNASD = 0;
	doisF = 0;
	exchangerow=-1;

	readTreeDB=0;
	minPtsNode=TREE_MIN_PTS_NODE;

	string drive = output_drive( Sflags[16] );

	if(Sflags[11]>=1010 && Sflags[11]<=1300) // unified 1 min model 
	{
		string ddir;
		string sdir;
		string sdirExper;
		numSig=12;	

		nTrees=1;
		treeWt=1.;
		nFitDays = OM_TREE_FIT_DAYS;

		model="om";
		maxNodes=TREE_MAX_NODES;
		nthreads=Sflags[20];

		isErrorCor=1;
		isSingleTree=1;
		addBMtoTarget=1;
		writeDataAux=1;

		if(Sflags[13]==43 || Sflags[13]==42 || Sflags[13]==47)
		{
			numSig = 29; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees=30; // 30
			zmin = 3;
			zmax = 6;  // 6 
			writeDataAux=6;
			nFitDays = 70;
			sdirExper = "29sigsB\\";
			if(Sflags[13]==42)
				sdirExper = "29sigsBpurestockspecific\\";
		}

		if(Sflags[13]==44)
		{
			numSig = 36; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees=30;
			zmin = 6;
			zmax = 6;
			writeDataAux=6;
			sdirExper = "36sigsB\\";
			nFitDays = 70;
		}

		if(Sflags[13]==45)
		{
			numSig = 31; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees=30;
			zmin = 2;
			zmax = 6;
			writeDataAux=6;
			sdirExper = "31sigsB\\";
			nFitDays = 70;
		}

		if(Sflags[13]==46) // add some spread inputs 
		{
			numSig = 30; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees = 30; // 30
			zmin = 3;
			zmax = 6;  // 6 
			writeDataAux=6;
			nFitDays = 70;
			sdirExper = "30sigsB\\";
//			if(Sflags[22] == 1)
//				addBMtoTarget=0;
		}

		if(Sflags[13]==52) // 
		{
			numSig = 32; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees= 45; // 30
			zmin = 5;
			zmax = 9;  // 6 
			writeDataAux=  9;
			nFitDays = 130;
			sdirExper = "32sigsB60secTar\\";
			isErrorCor=0;
			addBMtoTarget=0;
		}
		if(Sflags[13]==53) // just like 52 as far as data reading 
			// and signals go but really using the coefs from 43 
		{
			numSig = 29; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees=30; // 30
			zmin = 6;
			zmax = 6;  // 6 
			writeDataAux=6;
			nFitDays = 70;
			sdirExper = "29sigsB\\";
			// this is different from the usual case 
			addBMtoTarget=0;
			isErrorCor=1;
		}
		if(Sflags[13]==54) // same as 52 except it is error correction model
		{
			numSig = 32; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees= 45; // 30
			zmin = 5;
			zmax = 9;  // 6 
			writeDataAux=  9;
			nFitDays = 70;
			sdirExper = "32sigsB60secTarEC\\";
			isErrorCor=1;
			addBMtoTarget=1;
		}
		if(Sflags[13]==55) // same as 43 except uses event data(?) 
		{
			numSig = 29; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees= 30; // 30
			zmin = 4;
			zmax = 6;  // 6 
			writeDataAux=  6;
			nFitDays = 70;
			sdirExper = "29sigsB60secTarEC\\";
			isErrorCor=1;
			addBMtoTarget=1;
		}
		if(Sflags[13]==62)
		{
			numSig = 30; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees=30; // 30
			zmin = 6;
			zmax = 6;  // 6 
			writeDataAux=6;
			nFitDays = 70;
			sdirExper = "qIdiff\\";
		}


		if(Sflags[0] == 101) // us
		{
			sdir = ddir = "\\om\\us\\";
			doNYNASD=1;
		}
		else if(Sflags[0]==105)
		{
			sdir = ddir = "\\om\\tsx\\";
			if(Sflags[30]==1)
			{
				sdir="\\om\\J\\";
//				ddir="\\om\\J\\";
//				ddir="\\om\\JE\\";
				ddir="\\om\\JEL\\";
			}
		}
		else if(Sflags[0]==107)
		{
			sdir="\\om\\lseEn\\";		
			ddir="\\om\\lseEuEcn\\";
		}
		else if(Sflags[0]==109)
		{
			vector<string> tmarket;
			tmarket.resize(14);
			tmarket[0]="A";  
			tmarket[1]="B";  
			tmarket[2]="I";  
			tmarket[3]="P";  
			tmarket[4]="F";  
			tmarket[5]="Z"; 
			tmarket[6]="X";  
			tmarket[7]="C";  
			tmarket[8]="W";  
			tmarket[9]="Y";  		
			tmarket[10]="M";  
			tmarket[11]="D";  
			tmarket[12]="O"; 
			tmarket[13]="L"; 
			sdir = ddir = string("\\om\\E") + string(tmarket[Sflags[24]]) + string("\\");
		}
		else if(Sflags[0]==110)
		{
			sdir="\\om\\jp\\";
			ddir="\\om\\jp\\";
		}
		else if(Sflags[0]==112)
		{
			sdir="\\om\\hk\\";
			ddir="\\om\\hk\\";
		}	
		else if(Sflags[0]==113)
		{
			sdir="\\om\\au\\";
			ddir="\\om\\au\\";
			if(Sflags[30]==1)
			{
				sdir="\\om\\S\\";
				ddir="\\om\\SEL\\";
//				ddir="\\om\\SE\\";
				// ddir="\\om\\au\\";
			}
		}
		else if(Sflags[0]==114)
		{
			sdir="\\om\\kr\\";
			ddir="\\om\\kr\\";
		}
		else if(Sflags[0]==115)
		{
			sdir="\\om\\uscef\\";
			ddir="\\om\\uscef\\";
		}
		else if(Sflags[0]==116)
		{
			sdir="\\om\\uspref\\";
			ddir="\\om\\uspref\\";
		}
		else if(Sflags[0]==120)
		{
			sdir="\\om\\usetf\\";
			ddir="\\om\\usetf\\";

			// EXPER  --  This is the directory that has the signals.
			// When making linear predictions, these signal files will
			// be rewritten with the linear predictions in them.
			if(Sflags[30]==1)
			{
				/**********************************************************
				*  for making linear predictions and calculating residuals
				***********************************************************/
				
				//sdir="\\om\\XE\\trdbk_events\\";
				//ddir="\\om\\XE\\trdbk_events\\";

				//sdir="\\om\\XE\\random1000\\no_transients\\nbbo_events\\";
				//ddir="\\om\\XE\\random1000\\no_transients\\nbbo_events\\";

				/****************************************
				*  for non-linear fitting on residuals.
				*****************************************/

				//sdir="\\om\\XEL\\random1000\\reg_samples\\";
				//ddir="\\om\\XEL\\random1000\\reg_samples\\";

				//sdir="\\om\\XEL\\random1000\\nbbo_events\\";
				//ddir="\\om\\XEL\\random1000\\nbbo_events\\";

				//sdir="\\om\\XEL\\random1000\\trdbk_events\\";
				//ddir="\\om\\XEL\\random1000\\trdbk_events\\";

				//sdir="\\om\\XEL\\random1000\\reg_samples\\";
				//ddir="\\om\\XEL\\random1000\\nbbo_events\\";

				//sdir="\\om\\XEL\\random1000\\nbbo_events\\";
				//ddir="\\om\\XEL\\random1000\\nbbo_events\\";

				//sdir="\\om\\XEL\\random1000\\trdbk_events\\";
				//ddir="\\om\\XEL\\random1000\\trdbk_events\\";

				//sdir="\\om\\XEL\\random1000\\trdbk_events\\";
				//ddir="\\om\\XEL\\random1000\\trdbk_events\\";

				//sdir="\\om\\XEL\\trdbk_events\\";
				//ddir="\\om\\XEL\\trdbk_events\\";

				//sdir="\\om\\XEL\\reg_samples\\";
				//ddir="\\om\\XEL\\reg_samples\\";

				//sdir="\\om\\XEL\\random1000\\no_transients\\nbbo_events\\";
				//ddir="\\om\\XEL\\random1000\\no_transients\\nbbo_events\\";

				//sdir="\\om\\XEL\\random1000\\with_transients\\reg_samples\\";
				//ddir="\\om\\XEL\\random1000\\no_transients\\trdbk_events\\";

				sdir="\\om\\XEL\\";
				ddir="\\om\\XEL\\";
			}
		}
		else if(Sflags[0]==117)
		{
			sdir="\\om\\za\\";
			ddir="\\om\\za\\";
		}
		else if(Sflags[0]==118)
		{
			sdir="\\om\\sg\\";
			ddir="\\om\\sg\\";
		}
		else if(Sflags[0]==119)
		{
			sdir="\\om\\tw\\";
			ddir="\\om\\tw\\";
		}
		else if(Sflags[0]==121)
		{
			sdir="\\om\\br\\";
			ddir="\\om\\br\\";
		}
		else if(Sflags[0]==130)
		{
			sdir="\\om\\hkw\\";
			ddir="\\om\\hkw\\";
		}

		if(Sflags[30] == 0) // reg models, reg data
		{
			sigDir = drive + hfStockResBinSigDir + ddir;
			statDir= drive + tbResStatDir + sdir + sdirExper;
		}
		else
		{
			sigDir = drive + hfStockEventBinSigDir + ddir;
// EXPER !!!! 
//sigDir = drive + hfStockResBinSigDir + ddir;
			statDir= drive + tbEventStatDir + sdir + sdirExper;
//EXPER!!!!
//			statDir= drive + tbResStatDir + sdir + sdirExper;
		}

		outDir = statDir + (string)"\\preds\\";
		if(Sflags[30] == 0)
			txtDir = drive + hfStockTxtSigDir + ddir ; 
		else if(Sflags[30] == 1)
			txtDir = drive + hfStockEventTxtSigDir + ddir ; 

		sigmap.resize(numSig +20);

		for(int z=0;z<9;z++)
			sigmap[z]=z+2;
		sigmap[9] =20;
		sigmap[10]=21;
		sigmap[11]=22;

		sigmap[numSig] = 18; // target 
		sigmap[numSig+1] = 19; // lin pred 

		if(Sflags[13]==42  || Sflags[13]==43 || Sflags[13]==44|| Sflags[13]==45 || Sflags[13] == 47 )
		{
			sigmap[12] = 14;
			sigmap[13] = 16;
			sigmap[14] = 17;

			for(int z=15;z<23;z++)
				sigmap[z] = z+8;

			sigmap[8] = 40;//s[8] =  37;    ret5
			sigmap[19]= 41;//s[19]=  38;   ret15
			sigmap[12]= 42;//s[12] = 39;   ret30

			sigmap[23]= 43;//s[23]= 40;
			sigmap[24]= 44;//s[24]= 41; 
			sigmap[25]= 47;//s[25] =44;
			sigmap[26]= 48;//s[26] =45;
			sigmap[27]= 50;//s[27] =47; // ret
			sigmap[28]= 51;//s[28] =48; // g
		}
		if(Sflags[13]==44) // etf
		{
				sigmap[29]= 52;//s[29]= 49;
				sigmap[30]= 53;//s[30]= 50; 
				sigmap[31]= 54;//s[31] = 51;
				sigmap[32]= 55;//s[32] =52;
				sigmap[33]= 56;//s[33] = 53; // ret
				sigmap[34]= 57;//s[34]= 54; // g
				sigmap[35]= 58;//s[35]= 55; // g
		}
		if(Sflags[13]==45) // add 1 sec and .5 sec rets 
		{
				sigmap[29]= 75;//s[29]= 49;
				sigmap[30]= 76;//s[30]= 50; 
		}
		if(Sflags[13]==47) // 1 sec tar 
		{
				sigmap[7]= 75;
				sigmap[24]= 76;
				sigmap[numSig] = 77; // target 
				if(Sflags[0]==113) 
					sigmap[numSig+1] = 20; // use the exchange flag which is zero 
		}
		if(Sflags[13] == 42) 
		{
			sigmap[numSig+1] = 78;
		}
	}
	else if(Sflags[11]>=10100 && Sflags[11]<=13000 ) // treeBoost for tm lse or xet 
	{
		string sdir;
		string ddir;
		string sdirExper;

		numSig=70; 
		nFitDays =250;

		if(Sflags[13]==13) // 19  // U,L, or T
		{
				sdirExper = "New60VP\\";
				numSig=60;
		}
		if(Sflags[13]==14) // 19  // U,L, or T
		{
				sdirExper = "New61VP\\";
				numSig=61;
		}
	
		if(Sflags[13]==31) // 70 input model; 250 days
		{
				sdirExper = "New70L\\";
				numSig=70;
				nFitDays =250;
		}
		if(Sflags[13]==37) // 70 input model; 250 days
		{
			sdirExper = "New70LDV\\";
			numSig=70;
			nFitDays =250;
		}
		if(Sflags[13]==40) // periodic returns
		{
			sdirExper = "New72L\\";
			numSig=72;
			nFitDays =250; // 250;
		}
		if(Sflags[13]==41) // 70 + 9 NF ir, oil, value gr, mktcap + 5 blind factors 
		{
			sdirExper = "New79L\\";
			numSig=79;
			nFitDays =250;
		}
		if(Sflags[13]==50) // 72 input ETF
		{
			sdirExper = "New72L\\";
			numSig=72;
			nFitDays =250;
		}
		if(Sflags[13]==51) // 72 input ETF
		{
			sdirExper = "New72L5MINTAR\\";
			numSig=72;
			nFitDays =250;
		}
		if(Sflags[13]==52) // 70 input model; 250 days
		{
			sdirExper = "New71L\\";
			numSig=71;
			nFitDays =250;
		}

		nTrees = 45; 	
		zmin = 6;
		zmax = 9;
		writeDataAux=9; // set to 14 if you don't want to write preds
		maxNodes=TREEBOOST_MAX_NODES;
		if(Sflags[0]==101)
		{
			sdir=ddir="\\tm\\us\\";
    		maxNodes=2*TREEBOOST_MAX_NODES; // where did this come from? 
			nTrees =100; // 65;
			zmin=1; // 10 //EXPER 
			zmax = 20; // 1
			writeDataAux=20; // 1
			doNYNASD=1;
		}
		else if(Sflags[0]==105)  // 20080507  this is now the default model for the TSX 
		{
			sdir=ddir="\\tm\\tsx\\";
		}
		else if(Sflags[0]==108)
		{
			sdir="\\tm\\lseecn\\";
			ddir="\\tm\\lseecn\\";
		}
		else if(Sflags[0]==107)
		{	
			nTrees =65;
			zmin=10;
			zmax = 13;
			writeDataAux=13;
			sdir="\\tm\\lseEn\\";		
			ddir="\\tm\\lseEuEcn\\";
		}
		else if(Sflags[0]==110)
		{
			sdir="tm\\jp\\";
			ddir="\\tm\\jp\\";
			nTrees =65;
			zmin=10;
			zmax = 13;
			writeDataAux=13;		
		}
		else if(Sflags[0]==112)
		{
			sdir="tm\\hk\\";
			ddir="\\tm\\hk\\";
			nTrees =65;
			zmin=9;
			zmax = 13;
			writeDataAux=13;
		}
		else if(Sflags[0]==113)
			{sdir="tm\\au\\";ddir="\\tm\\au\\";}
		else if(Sflags[0]==114)
		{
			sdir="tm\\kr\\";
			ddir="\\tm\\kr\\";
			nTrees =100;
			zmin=15;
			zmax = 20;
			writeDataAux=20;	
		}
		else if(Sflags[0]==115)
		{
			sdir="tm\\uscef\\";
			ddir="\\tm\\uscef\\";
			nTrees =45; // 65;
			zmin=6; // 10
			zmax = 9;	// 1
			writeDataAux=9; // 1
		}
		else if(Sflags[0]==116)
		{
			nTrees =45;
			zmin=3;
			zmax = 9;
			writeDataAux=9;
			sdir="tm\\uspref\\";ddir="\\tm\\uspref\\";
		}
		else if(Sflags[0]==120)
		{
			sdir="tm\\usetf\\";
			ddir="\\tm\\usetf\\";
			nTrees = 25; // 65;
			zmin = 3; // 10
			zmax = 5;	// 1
			writeDataAux=5; // 1
		}
		else if(Sflags[0]==117)
		{	
			nTrees = 25;
			zmin = 4;
			zmax = 5;
			writeDataAux=5;
			sdir="\\tm\\za\\";		
			ddir="\\tm\\za\\";
		}
		else if(Sflags[0]==118)
		{	
			nTrees =25;
			zmin=4;
			zmax = 5;
			writeDataAux=5;
			sdir="\\tm\\sg\\";		
			ddir="\\tm\\sg\\";
		}
		else if(Sflags[0]==119)
		{	
			nTrees =45;
			zmin=6;
			zmax = 9;
			writeDataAux=9;
			sdir="\\tm\\tw\\";		
			ddir="\\tm\\tw\\";
		}
		else if(Sflags[0]==121)
		{	
			nTrees =25;
			zmin=3;
			zmax = 5;
			writeDataAux=5;
			sdir="\\tm\\br\\";		
			ddir="\\tm\\br\\";
		}
		else if(Sflags[0]==130)
		{	
			nTrees =20;
			zmin=2;
			zmax = 4;
			writeDataAux=4;
			nFitDays =140;
			sdir="\\tm\\hkw\\";		
			ddir="\\tm\\hkw\\";
		}
		if(Sflags[13]>10)
		{
			sigDir = drive + hfStockResBinSigDir + ddir;
			statDir= drive + tbResStatDir + sdir + sdirExper;
		}
		else if(Sflags[13]>=8)
		{
			sigDir = drive + hfStockBinSigDir + ddir;
			statDir= drive + tbStatDir + sdir + sdirExper;
		}
	
		outDir = statDir + (string)"\\preds\\";
		txtDir = drive + hfStockTxtSigDir + ddir; 

		treeWt=TREEBOOST_SHRINK;

		model="tm";
		nthreads=Sflags[20];

		doisF=0;
		exchangerow=6;

		sigmap.resize(numSig+10);
		for(int z=0;z<22;z++)
			sigmap[z]=z+2;
		for(int z=22;z<36;z++)
			sigmap[z]= z+4;  

		if( Sflags[13]==31 )
		{
			for(int z=36;z<numSig;z++)
				sigmap[z]= z+4;

			for(int z=60;z<numSig;z++)
				sigmap[z]= z+11;
		}

		sigmap[numSig] = 24; // 27; // target

	}
	//else if(Sflags[11]==47) // option error model using tree boost; 10 signals 
	//{
	//	statDir="e:\\hfs\\optStats\\opt-2009-3\\";
	//	outDir = statDir + (string)"\\preds\\";
	//	doOptOOS=1;
	//	//	numSig=49;   // get rid of filtering
	//	numSig=25;

	//	nTrees=50;
	//	treeWt=.1; 
	//	maxNodes= 5000; //500000; //5000; // TREEBOOST_MAX_NODES;
	//	cattar=0;

	//	zmin=5;
	//	zmax=10;

	//	minPtsNode= 10000; // TREE_MIN_PTS_NODE;
	//	nFitDays = 145;  // to start with; should increase to 140 
	//	model="opt";  //delta between 1 and .8; term = 1; 

	//	sigDir="\\\\smrc-chi-lacie3\\data\\optionSample\\20080222";
	//	olsdir ="\\\\smrc-chi-lacie3\\data\\optionSample\\OLS0706\\on\\hybrid\\bil41trd";
	//	nthreads = Sflags[20];

	//	// EC
	//	isErrorCor=1;
	//	addBMtoTarget=1;
	//	dollarcost=.01;
	//}


	else if(Sflags[11]>=101000 && Sflags[11]<=130000) // sprd model 
	{
		string ddir;
		string sdir;
		string sdirExper;
		numSig=10;	

		nTrees=30;
		treeWt=1.;
		nFitDays = OM_TREE_FIT_DAYS;

		model="sprd";
		maxNodes=TREE_MAX_NODES;
		nthreads=Sflags[20];

		isErrorCor=0;
		isSingleTree=0;
		addBMtoTarget=0;
		writeDataAux=1;

		if(Sflags[13]==1)
		{
			numSig = 10; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees=30; // 30
			zmin = 1;
			zmax = 6;  
			writeDataAux=6;
			nFitDays = 70; // 70;
			sdirExper = "10sigs\\";
		}
		if(Sflags[13]==2)
		{
			numSig = 13; 
			isSingleTree=0;	
			treeWt=.1;
			maxNodes = TREEBOOST_MAX_NODES;
			nTrees=30; // 30
			zmin = 1;
			zmax = 6;  
			writeDataAux=6;
			nFitDays = 70; // 70;
			sdirExper = "13sigs\\";
		}

		if(Sflags[26] == 0)
			sdirExper = sdirExper + string("p1\\");
		else if(Sflags[26] == 1)
			sdirExper = sdirExper + string("p5\\");
		else if(Sflags[26] == 2)
			sdirExper = sdirExper + string("2\\");
		else if(Sflags[26] == 3)
			sdirExper = sdirExper + string("10\\");
		else if(Sflags[26] == 4)
			sdirExper = sdirExper + string("60\\");
		else if(Sflags[26] == 5)
			sdirExper = sdirExper + string("300\\");
		
		if(Sflags[0]==101) // us 
		{
			ddir = "\\om\\us\\";
			sdir = "\\sprd\\us\\";
			doNYNASD=1;
		}
		//else if(Sflags[0]==105)
		//{
		//	sdir = ddir = "\\om\\tsx\\";
		//}
		//else if(Sflags[0]==107)
		//{
		//	sdir="\\om\\lseEn\\";		
		//	ddir="\\om\\lseEuEcn\\";
		//}
		//else if(Sflags[0]==109)
		//{
		//	vector<string> tmarket;
		//	tmarket.resize(14);
		//	tmarket[0]="A";  
		//	tmarket[1]="B";  
		//	tmarket[2]="I";  
		//	tmarket[3]="P";  
		//	tmarket[4]="F";  
		//	tmarket[5]="Z"; 
		//	tmarket[6]="X";  
		//	tmarket[7]="C";  
		//	tmarket[8]="W";  
		//	tmarket[9]="Y";  		
		//	tmarket[10]="M";  
		//	tmarket[11]="D";  
		//	tmarket[12]="O"; 
		//	tmarket[13]="L"; 
		//	sdir = ddir = string("\\om\\E") + string(tmarket[Sflags[24]]) + string("\\");
		//}
		//else if(Sflags[0]==110)
		//{
		//	sdir="\\om\\jp\\";
		//	ddir="\\om\\jp\\";
		//}
		//else if(Sflags[0]==112)
		//{
		//	sdir="\\om\\hk\\";
		//	ddir="\\om\\hk\\";
		//}	
		//else if(Sflags[0]==113)
		//{
		//	sdir="\\om\\au\\";
		//	ddir="\\om\\au\\";
		//}
		//else if(Sflags[0]==114)
		//{
		//	sdir="\\om\\kr\\";
		//	ddir="\\om\\kr\\";
		//}
		//else if(Sflags[0]==115)
		//{
		//	sdir="\\om\\uscef\\";
		//	ddir="\\om\\uscef\\";
		//}
		//else if(Sflags[0]==116)
		//{
		//	sdir="\\om\\uspref\\";
		//	ddir="\\om\\uspref\\";
		//}
		//else if(Sflags[0]==120)
		//{
		//	sdir="\\om\\usetf\\";
		//	ddir="\\om\\usetf\\";
		//}
		//else if(Sflags[0]==117)
		//{
		//	sdir="\\om\\za\\";
		//	ddir="\\om\\za\\";
		//}
		//else if(Sflags[0]==118)
		//{
		//	sdir="\\om\\sg\\";
		//	ddir="\\om\\sg\\";
		//}
		//else if(Sflags[0]==119)
		//{
		//	sdir="\\om\\tw\\";
		//	ddir="\\om\\tw\\";
		//}
		//else if(Sflags[0]==121)
		//{
		//	sdir="\\om\\br\\";
		//	ddir="\\om\\br\\";
		//}
		//else if(Sflags[0]==130)
		//{
		//	sdir="\\om\\hkw\\";
		//	ddir="\\om\\hkw\\";
		//}
		if(Sflags[13]>0)
		{
			sigDir = drive + hfStockResBinSigDir + ddir;
			statDir= drive + tbResStatDir + sdir + sdirExper;
		}
		else 
		{
			sigDir = drive + hfStockBinSigDir + ddir;
			statDir= drive + tbStatDir + sdir + sdirExper;
		}
		outDir = statDir + (string)"\\preds\\";
		txtDir = drive + hfStockTxtSigDir + ddir ; 

		sigmap.resize(numSig +10);

		sigmap[0]=2;
		sigmap[1]=3;
		sigmap[2]=4;
		sigmap[3]=5;
		sigmap[4]=60;
		sigmap[5]=61;
		sigmap[6]=62;
		sigmap[7]=63;
		sigmap[8]=64;
		sigmap[9]=65;
		if(Sflags[13]==2)
		{
			sigmap[10]=72;
			sigmap[11]=74;
			sigmap[12]=73;
		}

		// target
		if(Sflags[26] == 0)
			sigmap[numSig] = 66;
		else if(Sflags[26] == 1)
			sigmap[numSig] = 67;
		else if(Sflags[26] == 2)
			sigmap[numSig] = 68;
		else if(Sflags[26] == 3)
			sigmap[numSig] = 69;
		else if(Sflags[26] == 4)
			sigmap[numSig] = 70;
		else if(Sflags[26] == 5)
			sigmap[numSig] = 71;

	}
	else if(Sflags[11]==48 || Sflags[11]==47 || Sflags[11]==49|| Sflags[11]==50|| Sflags[11]==51|| 
		Sflags[11]==52 || Sflags[11]==53) // option puretreeboost model using tree boost; 10 signals 
	{

		// 48 is our 35 signal BM model right now. It uses the target to the close and it uses the 
		// piecewise linear input.
		
		// 49 is going to be a five minute target with 51 inputs 
		// 50 is going to be a five minute target with ? inputs 

		if( Sflags[11]==48 )
			statDir="f:\\hfs\\optStats\\opt-2011-4\\"; // 
		if( Sflags[11]==49 )
			statDir="f:\\hfs\\optStats\\opt-2011-5\\"; // 	
		if( Sflags[11]==49 )
			statDir="f:\\hfs\\optStats\\opt-2011-6\\"; // 	

		outDir = statDir + (string)"\\preds\\";
		doOptOOS=1;
		nTrees=50; 
		
		treeWt=.1; 
		maxNodes = 50; // 500;// 5000; //500000; //5000; // TREEBOOST_MAX_NODES;
		cattar=0;

		zmin=1;   // 5
		zmax=10; //  13 
		minPtsNode= 10000; // TREE_MIN_PTS_NODE;
		model="opt";  //delta between 1 and .8; term = 1; 
		
		nFitDays = 20; // 100; // 130;	180
		numSig =35;
		if( Sflags[11]==48)
			numSig=35;
		if( Sflags[11]==49)
			numSig=52;

		if(Sflags[22]) // get data from non-local machine
		{
			sigDir="f:\\optionSample\\20090304";
			olsdir ="f:\\optionSample\\OLS0903\\on\\hybrid\\bil41trd";
			if(Sflags[11]==49 || Sflags[11]==50 || Sflags[11]==51 )
				olsdir ="f:\\optionSample\\OLS0903\\60m\\bil41trd";
			if(Sflags[11]==52)
				olsdir ="f:\\optionSample\\OLS0903\\60mH\\bil41trd";
			if(Sflags[11]==53)
				olsdir ="f:\\optionSample\\OLS0903\\60mM\\bil41trd";
		}
		else
		{
			sigDir="f:\\optionSample\\20110110";
			olsdir ="\\\\smrc-ltc-mrct47\\f\\optionSample\\OLS0903\\on\\hybrid\\bil41trd";
			if(Sflags[11]==48)
				olsdir ="f:\\optionSample\\OLS0903\\cls\\hybrid\\bil41trd";
		}

		nthreads = Sflags[20];
		// EC
		if(Sflags[11]==47 || Sflags[11]==50)
		{
			isErrorCor=1;
			addBMtoTarget=1;
		}
		dollarcost=.01;
	}
	else if(Sflags[11]==12) // testing cattar 
	{
		Sflags[0]=101;
		nTrees = 1; 
		treeWt=1; // TREEBOOST_SHRINK;
		numSig=34; //22 4 are new book
	cattar = 1;

	//	maxNodes=TREEBOOST_MAX_NODES;
		maxNodes=TREE_MAX_NODES;
	minPtsNode= 5000;
//		minPtsNode=	TREE_MIN_PTS_NODE;
		nFitDays =140;

		statDir=drive + tbStatDir + (string)"tm\\test\\";
		outDir = statDir;
		string tstring = "\\tm\\tsx\\";
	// 	sigDir = drive + hfStockBinSigDir + tstring;
//		sigDir = exBinSigDir;

		// model="tm";
		model="ex";
	nthreads=Sflags[20];
	}
	else if(Sflags[11]==2000) // testing lowfreq options 
	{
		nTrees = 50; 
		numSig=12; // 4 are new book
		statDir="e:\\hfs\\lowFreqVol\\statDir\\";
		outDir = statDir;
		treeWt=.1; 
		maxNodes=TREEBOOST_MAX_NODES;
		minPtsNode= 5000;
		nFitDays =2;
		model="vol";
		sigDir = "e:\\hfs\\lowFreqVol\\sigs\\";
		nthreads=Sflags[20];
		cattar = 0;
	}
	else 
		return;

	return; 
}

void modelObj::fit(vector<long> &Sflags)
{                                     									 				   													 
	char fsigs[BUFFSIZE];
	sprintf(fsigs,"hftreeboostlog%d-%d.txt", marketNumber,modelNumber);
	writeFile wLog(fsigs);
	wLog.startLog("Start Time");

// declare treeboost obj
	cout << "Declare TB Object" << endl;
	cout << "Model = " << modelNumber << endl;
	cout << "StatDir = " << statDir << endl; 
	TreeBoost treeBoost(statDir,outDir,numSig,nTrees,treeWt,
		maxNodes,minPtsNode,TREE_MAX_LEVELS,modelNumber,nthreads, cattar);

	// get the data
	//																				/*
	cout << "Read Data" << endl;
	if(model=="opt")
		treeBoost.dI.getOLSParams(olsdir,Sflags);
	treeBoost.getData(oosStartDate,oosEndDate,nFitDays,model,sigDir,Sflags);

	cout << "N Fit Points = " << treeBoost.dI.totFitPts << endl;
	cout << "N Test Points = " << treeBoost.dI.totTestPts << endl;

	if(treeBoost.dI.totFitPts==0)
		return;

	// catagorical targets 
	if(treeBoost.catTar==1)
	{
//		treeBoost.dI.writeMatrixShort(treeBoost.dataFit,treeBoost.outDir + (string)"sig.txt");
		int spotidx=2;
		int sprdidx=21;
		if(model=="opt")
		{
			spotidx=17;
			sprdidx=18; // options 
		}

		double thresh= .005; // .01; <--- for options 
//		treeBoost.dI.makeCatTarget(treeBoost.dataFit, treeBoost.nSigs,sprdidx,spotidx,thresh);
		int buySell=1;
		treeBoost.dI.makeBinaryCatTarget(treeBoost.dataFit, treeBoost.nSigs,sprdidx,spotidx,thresh,buySell);
//		treeBoost.dI.writeMatrixShort(treeBoost.dataFit,treeBoost.outDir + (string)"catsig.txt");
	}

	// sort rows 
	cout << "Sort Rows" << endl;
	treeBoost.dI.sortDataRows(treeBoost.dataFit, treeBoost.nThreads);

	// allocate memory for pointer to trees
	cout << "Allocate Memory for Trees" << endl;
	treeBoost.makeTrees();

	// for performance monitoring 
	MATRIX *z;
	z = MakeMatrix(1,9);    	
	long monitor = 1; 
	
	char buf[BUFFSIZE]; 	
	sprintf(buf,"%s\\coef%d%s.txt",treeBoost.statsDir.c_str(),treeBoost.dI.uDate,treeBoost.dI.market.c_str());

	// store in and out of sample predictions from previous trees so they do not need to be recomputed 
	vector<float> predsFit;
	vector<float> predsTst; 
	if(Sflags[9] && treeBoost.dataTest.cols>0)
	{
		predsFit.resize(treeBoost.dataFit.cols);
		predsTst.resize(treeBoost.dataTest.cols);
	}

	// loop over ntrees
	cout << "Start Loop over Trees" << endl; 
	for(int i=0;i<treeBoost.nTrees;i++)
	{
		if(i>0 && treeBoost.catTar==0) 
			treeBoost.calcResiduals(i);
	
		// look at oos perf 
		int count5 = (i) % 5;
		if(Sflags[9] && treeBoost.dataTest.cols>0 && (count5 == 0 || i == treeBoost.nTrees -1)) {
			sprintf(fsigs,"%s\\perf%d%d.txt",treeBoost.statsDir.c_str(),treeBoost.dI.uDate,Sflags[0]);
			TreeBoostPerformance(z,&(treeBoost.dataFit),&(treeBoost.dataTest),&(treeBoost.trees),0,i-1,i,&(predsFit[0]), &(predsTst[0]) );
			if(i==0) MccDumpMatrixNew2(z,fsigs,"",10,"w");	//w=write
			else	 MccDumpMatrixNew2(z,fsigs,"",10,"a");	//a=append
		}
		// fit tree for tree boosting
		treeBoost.fitTree(monitor,i);
		TnodeDumpFname2(treeBoost.trees.elem[i],buf,treeBoost.trees.wts[i],i);  // write tree by tree 
	
		wLog.writeLog("fit tree number ", i);
		cout << "fit tree number  " << i << endl;	
	}
	
	// calc stats and write coefs
	cout << "Calc Stats" << endl; 
	treeBoost.calcStats(); 
	cout << "Write Coefs" << endl; 
	treeBoost.writeFile();  // write all at once  (overwrites the other one but that's fine)

	if(Sflags[8])
	{
		cout << "Write to DB" << endl; 
		treeBoost.writeDB(Sflags);
		wLog.writeLog("wrote to DB");
	}
//	treeBoost.deleteTrees();    // if we want to check the reading function 
//	treeBoost.readDB(Sflags);

	// 																	*/
//						
/*
	treeBoost.dI.uDate=oosStartDate;

	if(Sflags[0]==101)
		treeBoost.dI.market="U";
	else if(Sflags[0]==105)
		treeBoost.dI.market="J";
	else if(Sflags[0]==107)
		treeBoost.dI.market="E";
	else if(Sflags[0]==108)
		treeBoost.dI.market="L";
	else if(Sflags[0]==110)
		treeBoost.dI.market="T";
	else if(Sflags[0]==112)
		treeBoost.dI.market="H";
	else if(Sflags[0]==115)
		treeBoost.dI.market="F";
	else if(Sflags[0]==116)
		treeBoost.dI.market="P";
	else if(Sflags[0]==120)
		treeBoost.dI.market="X";
	else if(Sflags[0]==117)
		treeBoost.dI.market="J";
	else if(Sflags[0]==118)
		treeBoost.dI.market="G";
	else if(Sflags[0]==119)
		treeBoost.dI.market="W";
	else if(Sflags[0]==121)
		treeBoost.dI.market="S";

//	treeBoost.readDB(Sflags);
//	treeBoost.writeFile();  // write all at once  (overwrites the other one but that's fine)
	treeBoost.readFile();
//	treeBoost.nTrees=50;
	int test = treeBoost.nTrees;
	treeBoost.writeDB(Sflags); 
//	treeBoost.calcStats(); 
//  							
	*/
//				/*
	cout << "Delete Data" << endl;
	treeBoost.deleteData();
	cout << "Delete Trees" << endl;
	treeBoost.deleteTrees();
	wLog.writeLog("deleted data");
// */
	return; 
}

void modelObj::analyze(vector<long> &Sflags)
{                                     									 				   													 
	char fout[BUFFSIZE];

	sprintf(fout,"%soos%d%d.txt",statDir.c_str(),oosStartDate,marketNumber);
	fstream fsWrite(fout,ios::out);
	fsWrite.precision(6);
	fsWrite << "date" << "\t" << "sprd" << "\t" << "cbm" << "\t"<< "ctb" << "\t"<< "ebm" << "\t"<< 
			"etb" << "\t"<< "ofbm" << "\t"<< "oftb" << "\t"<<  "malpredbm" << "\t"<< "malpredtb" << "\t"<< "npts" << "\t"<< "nTrees" << 
			"\t" << "sumMEVbm" << "\t" << "sumMEV" << "\t" << "sumBiasbm" << "\t" <<  "sumBias" << "\t" "nTradablebm" << "\t" "nTradable" << endl;

	sprintf(fout,"%soosNQ%d%d.txt",statDir.c_str(),oosStartDate,marketNumber);
	fstream fsWriteNQ(fout,ios::out);
	if(doNYNASD)
	{
		fsWriteNQ.precision(6);
		fsWriteNQ << "date" << "\t"  << "NQ"  << "\t" << "sprd" << "\t" << "cbm" << "\t"<< "ctb" << "\t"<< "ebm" << "\t"<< 
			"etb" << "\t"<< "ofbm" << "\t"<< "oftb" << "\t"<<  "malpredbm" << "\t"<< "malpredtb" << "\t"<< "npts" << "\t"<< "nTrees" << 
			"\t" << "sumMEVbm" << "\t" << "sumMEV" << "\t" << "sumBiasbm" << "\t" <<  "sumBias" << "\t" "nTradablebm" << "\t" "nTradable" << endl;
	}

	sprintf(fout,"%soosF%d%d.txt",statDir.c_str(),oosStartDate,marketNumber);
	fstream fsWriteF(fout,ios::out);
	if(doisF)
	{
		fsWriteF.precision(6);
		fsWriteF << "date" << "\t"  << "NQ"  << "\t" << "sprd" << "\t" << "cbm" << "\t"<< "ctb" << "\t"<< "ebm" << "\t"<< 
			"etb" << "\t"<< "ofbm" << "\t"<< "oftb" << "\t"<<  "malpredbm" << "\t"<< "malpredtb" << "\t"<< "npts" << "\t"<< "nTrees" << 
			"\t" << "sumMEVbm" << "\t" << "sumMEV" << "\t" << "sumBiasbm" << "\t" <<  "sumBias" << "\t" "nTradablebm" << "\t" "nTradable" << endl;
	}

	sprintf(fout,"%soosDELTA%d%d.txt",statDir.c_str(),oosStartDate,marketNumber);
	fstream fsWriteDELTA;
	if(doOptOOS)
	{
		fsWriteDELTA.open(fout,ios::out);
		fsWriteDELTA.precision(6);		
		//fsWriteDELTA << "date"  <<"\t"<<  "sprd"  <<"\t"<<  "cbm"  <<"\t"<<  "ctb"  <<"\t"<< "ebm"  <<"\t"<< 
		//	"etb"  <<"\t"<< "ofbm"  <<"\t"<< "oftb" <<"\t"<< "npts" <<"\t"<< "bin" <<"\t"<< "nTrees" 
		//	<<"\t"<<  "mevBbm"  <<"\t"<< "mevB" <<"\t"<< "mevSbm" <<"\t"<< "mevS" <<"\t"<< 
		//	"biasBbm" <<"\t"<<  "biasB" <<"\t"<< "biasSbm" <<"\t"<<  "biasS" <<"\t"<< 
		//	"nTradableBbm" <<"\t"<< "nTradableB" <<"\t"<< "nTradableSbm" <<"\t"<< "nTradableS" << endl;
		fsWriteDELTA << "date"  <<"\t"<<  "sprd"  <<"\t"<<  "cbm"  <<"\t"<<  "ctb"  <<"\t"<< "ebm"  <<"\t"<< 
			"etb"  <<"\t"<< "ofbm"  <<"\t"<< "oftb" <<"\t"<< "npts" <<"\t"<< "bin" <<"\t"<< "nTrees" 
			<<"\t"<<  "mevbm"  <<"\t"<< "mev" <<"\t"<< 
			"biasbm" <<"\t"<<  "bias"  <<"\t"<< 
			"nTradablebm" <<"\t"<< "nTradable" << endl;
	}

	sprintf(fout,"%soosTERM%d%d.txt",statDir.c_str(),oosStartDate,marketNumber);
	fstream fsWriteTERM;
	if(doOptOOS)
	{
		fsWriteTERM.open(fout,ios::out);
		fsWriteTERM.precision(6);
		fsWriteTERM << "date"  <<"\t"<<  "sprd"  <<"\t"<<  "cbm"  <<"\t"<<  "ctb"  <<"\t"<< "ebm"  <<"\t"<< 
			"etb"  <<"\t"<< "ofbm"  <<"\t"<< "oftb" <<"\t"<< "npts" <<"\t"<< "bin" <<"\t"<< "nTrees" 
			<<"\t"<<  "mevbm"  <<"\t"<< "mev" <<"\t"<< 
			"biasbm" <<"\t"<<  "bias"  <<"\t"<< 
			"nTradablebm" <<"\t"<< "nTradable" << endl;
	}

	// declare a tree boost object(s) 
	TreeBoost treeBoost(statDir,outDir,numSig,nTrees,treeWt,
		maxNodes,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNumber,nthreads,cattar);

// for om tree 
//TreeBoost treeBoost2(statDir,outDir,23,30,treeWt,
//		maxNodes,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNumber/10,nthreads,cattar);


	cout << "Get Data Dirs" << endl;
	treeBoost.dI.getDataDirs(model,sigDir,"treeBoost",marketNumber);
//string model2="om";
//string sigDir2="e:\\hfs\\resBinSigs\\om\\tsx\\";
//string sigDir2="e:\\hfs\\resBinSigs\\om\\eu\\";
//treeBoost2.dI.getDataDirs(model2,sigDir2,"treeBoost",marketNumber);

	if(model=="opt")
		treeBoost.dI.getOLSParams(olsdir,Sflags);
	int nDates=0;
	cout << "Get Test Dates" << endl;
	vector<int> testDates;
	treeBoost.dI.uDate = oosStartDate;	
	if(doOptOOS)
		treeBoost.dI.getTestDatesOpt( oosEndDate );
	else
		treeBoost.dI.getTestDates( oosEndDate);
	nDates=treeBoost.dI.nTestDays;
	testDates.resize(nDates);
	for(int i=0;i<nDates;i++)
		testDates[i]=treeBoost.dI.testDates[i];

	cout << "Get Model Dates" << endl; 
	vector<int> modelDts;
	if(modelNumber != 2000)
	{
		treeBoost.getModelDates(modelDts);
		if(modelDts.size()==0)
			return;
	}
	else
	{
		modelDts.push_back(0);
		testDates[0]=0;
	
		string tfile=treeBoost.dI.binDir+"pool24_hl_579_888_fitvar.txt";
		treeBoost.dI.totTestPts=treeBoost.dI.getDataTransposeAscii(treeBoost.dataTest,treeBoost.nSigs,tfile);
		treeBoost.dI.selectDataRowsAux(4, Sflags);
		treeBoost.dI.getDataTransposeAscii(treeBoost.dataAux,treeBoost.dI.nAuxCols-1,tfile);
		treeBoost.dI.uDate=0;
		treeBoost.readFile();
		treeBoost.getPreds(treeBoost.nTrees);

			sprintf(fout,"%sPred%d%s.txt",outDir.c_str(),0,treeBoost.dI.market.c_str());
			fstream fpreds(fout,ios::out);
			fpreds.precision(6);
			fpreds << "target" << "\t" << "bmpred" << "\t" << "tbpred" << "\t"<< "sprd" <<  endl;

			for(int k=0;k<treeBoost.dataAux.cols;k++)
				fpreds << treeBoost.dataAux.elemF[0][k] << "\t" << treeBoost.dataAux.elemF[1][k] << "\t" << treeBoost.dataAux.elemF[2][k] << "\t"<< treeBoost.dataAux.elemF[3][k]  <<  endl;
	
	}

	// EXPER -- write out targets and predictions
	//std::ofstream txtpred ("txtpredsall.txt");

	cout << "Start Loop over Test Dates " << endl; 
	for(int u=0;u<nDates;u++)
	{
		cout << "Test Date = " << "\t" << testDates[u] << endl; 
		// get the closest model date <= testDates[u]
		treeBoost.dI.uDate = treeBoost.getModelDate(modelDts,testDates[u]);

		if(treeBoost.dI.uDate==0)
			return;

		// get oos data; 
		treeBoost.getSignalDataByDate(testDates[u],model,sigDir,Sflags);
		if(treeBoost.dI.totTestPts==0)
			continue;
		treeBoost.readFile();

		// get linear predictions if we need to; 
//EXPER 
int makeLinPreds=0;
vector<float> predLin;
if(makeLinPreds)
{
	predLin.resize(treeBoost.dataAux.cols); 
	predictLinCalcs(Sflags, testDates[u], treeBoost,predLin);
}
int getLinPreds=0;
vector<float> filetarget;
if(getLinPreds)
{
	sprintf(fout,"%soos%dbmpred.txt",sigDir.c_str(),testDates[u]);
	vector<vector<string> > predFile;
	ReadTable(fout,&predFile);
	if(predFile.size()==treeBoost.dataAux.cols+1)
	{
		predLin.resize(treeBoost.dataAux.cols); 
		filetarget.resize(treeBoost.dataAux.cols); 
	
		for(int w=0; w<treeBoost.dataAux.cols;w++)
		{
			predLin[w] = atof(predFile[w+1][0].c_str()); 
			filetarget[w] = atof(predFile[w+1][1].c_str()); 
			treeBoost.dataAux.elemF[1][w]= predLin[w];
		}
	}
	else
		cout << "warning, wrong size for prediction file (analyze) "
		<< predFile.size() << " vs " << (treeBoost.dataAux.cols+1)
		<< endl; 
}


	// modify target if appropriate
		if(addBMtoTarget) // add bm to target and treepred NOT 8
			for(int i=0;i<treeBoost.dataAux.cols;i++)	
				treeBoost.dataAux.elemF[0][i]+=treeBoost.dataAux.elemF[1][i];

		for ( int z=zmin; z<=zmax; z++ )
		{
			if(isSingleTree)
				treeBoost.getPreds(1);
			else
				treeBoost.getPreds(z*treeStep);
			// modify prediction if appropriate 

//treeBoost2.getPreds(30);
	
			float sumpred=0;
			for(int w=0;w<treeBoost.dataAux.cols;w++)
				if(treeBoost.dataAux.elemF[2][w] != 1)
					sumpred++;

			if(isErrorCor) // add bm to treepred
				for(int i=0;i<treeBoost.dataAux.cols;i++)
					treeBoost.dataAux.elemF[2][i]+=treeBoost.dataAux.elemF[1][i];

			// EXPER -- write out target and prediction.
			//txtpred << 


			// make tight and wide dataObjs
			statsObject stats;
			int nDrows = treeBoost.dataAux.rows; 
			if(1) // do by sprd 
			{
			//	 dataObject  datat(4),dataw(4); // copy all the variables on the subset of rows that we care about
				dataObject  dataa(nDrows), datat(nDrows),dataw(nDrows);
				int sprdRow=3;
				if(doOptOOS)
				{
					dataa.dH.selectBySprd(treeBoost.dataAux,true,sprdRow,0,2000,dataa.mat);
					stats.summary(dataa,dollarcost,cattar);
					fsWrite << testDates[u] << "\t" << "a" << "\t" << dataa.cor[1][0] << "\t"<< dataa.cor[2][0]<< "\t" << 
						dataa.ev[1] << "\t"<< dataa.ev[2] << "\t"<< dataa.of[1] << "\t"<< dataa.of[2] << "\t" <<
						dataa.malpred[1] << "\t" << dataa.malpred[2] << "\t" << dataa.mat.rows <<"\t" << z*treeStep << 
						 "\t" << dataa.mev[1] << "\t" << dataa.mev[2] << "\t" << dataa.mbias[1] <<  "\t" << dataa.mbias[2] <<  "\t" << dataa.ntrds[1] << "\t" << dataa.ntrds[2] <<  
						 endl;
											
				}
				else
				{
					datat.dH.selectBySprd(treeBoost.dataAux,true,sprdRow,0,20,datat.mat);
					dataw.dH.selectBySprd(treeBoost.dataAux,true,sprdRow,20,100,dataw.mat);
					stats.summary(datat,0,cattar);
					stats.summary(dataw,0,cattar);
					fsWrite << testDates[u] << "\t" << "t" << "\t" << datat.cor[1][0] << "\t"<< datat.cor[2][0]<< "\t" << 
						datat.ev[1] << "\t"<< datat.ev[2] << "\t"<< datat.of[1] << "\t"<< datat.of[2] << "\t" <<
						datat.malpred[1] << "\t" << datat.malpred[2] << "\t" << datat.mat.rows <<"\t" << z*treeStep << 
						"\t" << datat.mev[1] << "\t" << datat.mev[2] << "\t" << datat.mbias[1] <<  "\t" << datat.mbias[2] <<  "\t" << datat.ntrds[1] << "\t" << datat.ntrds[2] <<  
						 endl;
					fsWrite << testDates[u] << "\t" << "w" << "\t" << dataw.cor[1][0] << "\t"<< dataw.cor[2][0]<< "\t" << 
						dataw.ev[1] << "\t"<< dataw.ev[2] << "\t"<< dataw.of[1] << "\t"<< dataw.of[2] << "\t"<<  
						dataw.malpred[1] << "\t" << dataw.malpred[2] << "\t" << dataw.mat.rows <<"\t" << z*treeStep <<
						 "\t" << dataw.mev[1] << "\t" << dataw.mev[2] << "\t" << dataw.mbias[1] <<  "\t" << dataw.mbias[2] << "\t" << dataw.ntrds[1] << "\t" << dataw.ntrds[2] <<  
						 endl;
				}
			}
		
		if(doNYNASD && exchangerow >=0 ) // seperate NY and NASD
		{
			dataObject  dataNt(nDrows), dataQt(nDrows);
			dataObject  dataNw(nDrows), dataQw(nDrows);	
			int sprdRow=3;
		
			int nqrow=exchangerow;

			dataQt.dH.selectBySprdNQ(treeBoost.dataAux,true,sprdRow,0,20,dataQt.mat,nqrow,0);
			dataQw.dH.selectBySprdNQ(treeBoost.dataAux,true,sprdRow,20,100,dataQw.mat,nqrow,0);
			dataNt.dH.selectBySprdNQ(treeBoost.dataAux,true,sprdRow,0,20,dataNt.mat,nqrow,1);
			dataNw.dH.selectBySprdNQ(treeBoost.dataAux,true,sprdRow,20,100,dataNw.mat,nqrow,1);

			stats.summary(dataQt,0,cattar);
			stats.summary(dataNt,0,cattar);
			stats.summary(dataQw,0,cattar);
			stats.summary(dataNw,0,cattar);
			fsWriteNQ << testDates[u] << "\t" << "N" << "\t" << "t" << "\t" << dataNt.cor[1][0] << "\t"<< dataNt.cor[2][0]<< "\t" << 
				dataNt.ev[1] << "\t"<< dataNt.ev[2] << "\t"<< dataNt.of[1] << "\t"<< dataNt.of[2] << "\t" <<
				dataNt.malpred[1] << "\t" << dataNt.malpred[2] << "\t" << dataNt.mat.rows <<"\t" << z*treeStep << 
				"\t" << dataNt.mev[1] << "\t" << dataNt.mev[2] << "\t" << dataNt.mbias[1] <<  "\t" << dataNt.mbias[2] <<  "\t" << dataNt.ntrds[1] << "\t" << dataNt.ntrds[2] <<  
				 endl;

			fsWriteNQ << testDates[u] << "\t" << "N" << "\t" << "w" << "\t" << dataNw.cor[1][0] << "\t"<< dataNw.cor[2][0]<< "\t" << 
				dataNw.ev[1] << "\t"<< dataNw.ev[2] << "\t"<< dataNw.of[1] << "\t"<< dataNw.of[2] << "\t" <<
				dataNw.malpred[1] << "\t" << dataNw.malpred[2] << "\t" << dataNw.mat.rows <<"\t" << z*treeStep << 
				"\t" << dataNw.mev[1] << "\t" << dataNw.mev[2] << "\t" << dataNw.mbias[1] <<  "\t" << dataNw.mbias[2] <<  "\t" << dataNw.ntrds[1] << "\t" << dataNw.ntrds[2] <<  
				 endl;

			fsWriteNQ << testDates[u] << "\t" << "Q" << "\t" << "t" << "\t" << dataQt.cor[1][0] << "\t"<< dataQt.cor[2][0]<< "\t" << 
				dataQt.ev[1] << "\t"<< dataQt.ev[2] << "\t"<< dataQt.of[1] << "\t"<< dataQt.of[2] << "\t" <<
				dataQt.malpred[1] << "\t" << dataQt.malpred[2] << "\t" << dataQt.mat.rows <<"\t" << z*treeStep << 
				"\t" << dataQt.mev[1] << "\t" << dataQt.mev[2] << "\t" << dataQt.mbias[1] <<  "\t" << dataQt.mbias[2] <<  "\t" << dataQt.ntrds[1] << "\t" << dataQt.ntrds[2] <<  
				 endl;

			fsWriteNQ << testDates[u] << "\t" << "Q" << "\t" << "w" << "\t" << dataQw.cor[1][0] << "\t"<< dataQw.cor[2][0]<< "\t" << 
				dataQw.ev[1] << "\t"<< dataQw.ev[2] << "\t"<< dataQw.of[1] << "\t"<< dataQw.of[2] << "\t" <<
				dataQw.malpred[1] << "\t" << dataQw.malpred[2] << "\t" << dataQw.mat.rows <<"\t" << z*treeStep << 
				"\t" << dataQw.mev[1] << "\t" << dataQw.mev[2] << "\t" << dataQw.mbias[1] <<  "\t" << dataQw.mbias[2] <<  "\t" << dataQw.ntrds[1] << "\t" << dataQw.ntrds[2] <<  
				 endl;
		}

		if(doisF) // seperate NY and NASD
		{
			dataObject  dataNt(nDrows), dataQt(nDrows);
			dataObject  dataNw(nDrows), dataQw(nDrows);	
			int sprdRow=3;
			int nqrow=7;

			dataQt.dH.selectBySprdNQ(treeBoost.dataAux,true,sprdRow,0,20,dataQt.mat,nqrow,0);
			dataQw.dH.selectBySprdNQ(treeBoost.dataAux,true,sprdRow,20,100,dataQw.mat,nqrow,0);
			dataNt.dH.selectBySprdNQ(treeBoost.dataAux,true,sprdRow,0,20,dataNt.mat,nqrow,1);
			dataNw.dH.selectBySprdNQ(treeBoost.dataAux,true,sprdRow,20,100,dataNw.mat,nqrow,1);

			stats.summary(dataQt,0,cattar);
			stats.summary(dataNt,0,cattar);
			stats.summary(dataQw,0,cattar);
			stats.summary(dataNw,0,cattar);
			fsWriteF << testDates[u] << "\t" << "1" << "\t" << "t" << "\t" << dataNt.cor[1][0] << "\t"<< dataNt.cor[2][0]<< "\t" << 
				dataNt.ev[1] << "\t"<< dataNt.ev[2] << "\t"<< dataNt.of[1] << "\t"<< dataNt.of[2] << "\t" <<
				dataNt.malpred[1] << "\t" << dataNt.malpred[2] << "\t" << dataNt.mat.rows <<"\t" << z*treeStep << 
				"\t" << dataNt.mev[1] << "\t" << dataNt.mev[2] << "\t" << dataNt.mbias[1] <<  "\t" << dataNt.mbias[2] <<  "\t" << dataNt.ntrds[1] << "\t" << dataNt.ntrds[2] <<  
				 endl;

			fsWriteF << testDates[u] << "\t" << "1" << "\t" << "w" << "\t" << dataNw.cor[1][0] << "\t"<< dataNw.cor[2][0]<< "\t" << 
				dataNw.ev[1] << "\t"<< dataNw.ev[2] << "\t"<< dataNw.of[1] << "\t"<< dataNw.of[2] << "\t" <<
				dataNw.malpred[1] << "\t" << dataNw.malpred[2] << "\t" << dataNw.mat.rows <<"\t" << z*treeStep << 
				"\t" << dataNw.mev[1] << "\t" << dataNw.mev[2] << "\t" << dataNw.mbias[1] <<  "\t" << dataNw.mbias[2] <<  "\t" << dataNw.ntrds[1] << "\t" << dataNw.ntrds[2] <<  
				 endl;

			fsWriteF << testDates[u] << "\t" << "0" << "\t" << "t" << "\t" << dataQt.cor[1][0] << "\t"<< dataQt.cor[2][0]<< "\t" << 
				dataQt.ev[1] << "\t"<< dataQt.ev[2] << "\t"<< dataQt.of[1] << "\t"<< dataQt.of[2] << "\t" <<
				dataQt.malpred[1] << "\t" << dataQt.malpred[2] << "\t" << dataQt.mat.rows <<"\t" << z*treeStep << 
				"\t" << dataQt.mev[1] << "\t" << dataQt.mev[2] << "\t" << dataQt.mbias[1] <<  "\t" << dataQt.mbias[2] <<  "\t" << dataQt.ntrds[1] << "\t" << dataQt.ntrds[2] <<  
				 endl;

			fsWriteF << testDates[u] << "\t" << "0" << "\t" << "w" << "\t" << dataQw.cor[1][0] << "\t"<< dataQw.cor[2][0]<< "\t" << 
				dataQw.ev[1] << "\t"<< dataQw.ev[2] << "\t"<< dataQw.of[1] << "\t"<< dataQw.of[2] << "\t" <<
				dataQw.malpred[1] << "\t" << dataQw.malpred[2] << "\t" << dataQw.mat.rows <<"\t" << z*treeStep << 
				"\t" << dataQw.mev[1] << "\t" << dataQw.mev[2] << "\t" << dataQw.mbias[1] <<  "\t" << dataQw.mbias[2] <<  "\t" << dataQw.ntrds[1] << "\t" << dataQw.ntrds[2] <<  
				 endl;
		}

		dataHandler dH;
		if(doOptOOS) // do delta bins
		{
			vector<double> delta;
			delta.resize(11);
			delta[0]=-1;
			for(int i=1;i<(int)delta.size();i++)
				delta[i]=delta[i-1]+.2;
			vector<dataObject> deltaBin;
			deltaBin.resize(10);
			for(int i=0;i<(int)deltaBin.size();i++)
				deltaBin[i].init(nDrows);
			dH.bin(treeBoost.dataAux,true,5,delta,deltaBin); // 5 is delta; 4 is TTexp
			for(int i=0;i<(int)deltaBin.size();i++)
			{
				cout << i << "\t" << deltaBin[i].mat.rows << endl;
				if(deltaBin[i].mat.rows> 100)
					stats.summary( deltaBin[i],dollarcost,cattar );
				//	stats.summary2( deltaBin[i],dollarcost,cattar );

				fsWriteDELTA << testDates[u] << "\t" << "a" << "\t" << deltaBin[i].cor[1][0] << "\t" << deltaBin[i].cor[2][0]<< "\t" << 
				deltaBin[i].ev[1] << "\t"<< deltaBin[i].ev[2] << "\t"<< deltaBin[i].of[1] << "\t"<< 
				deltaBin[i].of[2] << "\t"<< deltaBin[i].mat.rows <<"\t"<< i << "\t" << z*treeStep << 
				"\t" << deltaBin[i].mev[1] << "\t" << deltaBin[i].mev[2] << "\t" << deltaBin[i].mbias[1] <<  "\t" << deltaBin[i].mbias[2] <<  "\t" << deltaBin[i].ntrds[1] << "\t" << deltaBin[i].ntrds[2] <<  
						 endl;

				//fsWriteDELTA << testDates[u]  <<"\t"<<  "a"  <<"\t"<<  deltaBin[i].cor[1][0]  <<"\t"<<  deltaBin[i].cor[2][0]  <<"\t"<< 
				//	deltaBin[i].ev[1]  <<"\t"<< deltaBin[i].ev[2]  <<"\t"<< deltaBin[i].of[1]  <<"\t"<< deltaBin[i].of[2] <<"\t"<< 
				//	deltaBin[i].mat.rows <<"\t"<< i <<"\t"<< z*treeStep <<"\t"<<
				//	deltaBin[i].si[1].ev[0] <<"\t"<< deltaBin[i].si[2].ev[0] <<"\t"<< deltaBin[i].si[1].ev[1] <<"\t"<< deltaBin[i].si[2].ev[1] <<"\t"<< 
				//	deltaBin[i].si[1].of[0] <<"\t"<< deltaBin[i].si[2].of[0] <<"\t"<< deltaBin[i].si[1].of[1] <<"\t"<< deltaBin[i].si[2].of[1] <<"\t"<< 
				//	deltaBin[i].si[1].ntrds[0] <<"\t"<< deltaBin[i].si[2].ntrds[0] <<"\t"<< deltaBin[i].si[1].ntrds[1] <<"\t"<< deltaBin[i].si[2].ntrds[1] <<endl;
			}
		}

		if(doOptOOS) // term bins 
		{
			int nbins = 6;
			vector<double> delta;
			delta.resize(nbins+1);
	/*		delta[0]=0;
			delta[1]=20;
			delta[2]=40;
			delta[3]=80;
			delta[4]=140;
			delta[5]=260;
			delta[6]=500; */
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
			dH.bin(treeBoost.dataAux,true,wcol,delta,deltaBin); // 5 is delta; 4 is TTexp
			for(int i=0;i<(int)deltaBin.size();i++)
			{
				cout << i << "\t" << deltaBin[i].mat.rows << endl;
				if(deltaBin[i].mat.rows> 100)
					stats.summary( deltaBin[i],dollarcost,cattar );
//					stats.summary2( deltaBin[i],dollarcost,cattar );
				fsWriteTERM << testDates[u] << "\t" << "a" << "\t" << deltaBin[i].cor[1][0] << "\t" 
				<< deltaBin[i].cor[2][0]<< "\t" << 
				deltaBin[i].ev[1] << "\t"<< deltaBin[i].ev[2] << "\t"<< deltaBin[i].of[1] << "\t"<< 
				deltaBin[i].of[2] << "\t"<< deltaBin[i].mat.rows <<"\t"<< i << "\t" << z*treeStep << 
				"\t" << deltaBin[i].mev[1] << "\t" << deltaBin[i].mev[2] << "\t" << deltaBin[i].mbias[1] <<  "\t" << deltaBin[i].mbias[2] <<  "\t" << deltaBin[i].ntrds[1] << "\t" << deltaBin[i].ntrds[2] <<  
						 endl;

				//fsWriteTERM<< testDates[u]  <<"\t"<<  "a"  <<"\t"<<  deltaBin[i].cor[1][0]  <<"\t"<<  deltaBin[i].cor[2][0]  <<"\t"<< 
				//	deltaBin[i].ev[1]  <<"\t"<< deltaBin[i].ev[2]  <<"\t"<< deltaBin[i].of[1]  <<"\t"<< deltaBin[i].of[2] <<"\t"<< 
				//	deltaBin[i].mat.rows <<"\t"<< i <<"\t"<< z*treeStep <<"\t"<<
				//	deltaBin[i].si[1].ev[0] <<"\t"<< deltaBin[i].si[2].ev[0] <<"\t"<< deltaBin[i].si[1].ev[1] <<"\t"<< deltaBin[i].si[2].ev[1] <<"\t"<< 
				//	deltaBin[i].si[1].of[0] <<"\t"<< deltaBin[i].si[2].of[0] <<"\t"<< deltaBin[i].si[1].of[1] <<"\t"<< deltaBin[i].si[2].of[1] <<"\t"<< 
				//	deltaBin[i].si[1].ntrds[0] <<"\t"<< deltaBin[i].si[2].ntrds[0] <<"\t"<< deltaBin[i].si[1].ntrds[1] <<"\t"<< deltaBin[i].si[2].ntrds[1] <<endl;
			}
		}

		if(z==writeDataAux && doOptOOS)
		{
			sprintf(fout,"%sPred%d%d.txt",outDir.c_str(),testDates[u],Sflags[0]);
			fstream fpreds(fout,ios::out);
			fpreds.precision(6);
			fpreds << "target" << "\t" << "bmpred" << "\t" << "tbpred" << "\t"<< "sprd" << "\t"<< "term" << "\t"<< 
				"delta"  <<  "\t" << "spot" << endl;

			for(int k=0;k<treeBoost.dataAux.cols;k++)
				fpreds << treeBoost.dataAux.elemF[0][k] << "\t" << treeBoost.dataAux.elemF[1][k] << "\t" << treeBoost.dataAux.elemF[2][k] << "\t"<< treeBoost.dataAux.elemF[3][k] << "\t"<< treeBoost.dataAux.elemF[4][k] << "\t"<< 
						treeBoost.dataAux.elemF[5][k]  <<  "\t" << treeBoost.dataAux.elemF[6][k]  << endl;


			sprintf(fout,"%sSigsandPred%d%d.txt",outDir.c_str(),testDates[u],Sflags[0]);
			fstream fpreds2(fout,ios::out);
			fpreds2.precision(6);
			for(int w=0;w<treeBoost.dataTest.rows-1;w++)
				fpreds2 << treeBoost.dataTest.rowlabel[w] << "\t"; 
			fpreds2 << treeBoost.dataTest.rowlabel[treeBoost.dataTest.rows-1] << endl;

			for(int k=0;k<treeBoost.dataTest.cols;k++)
			{
				for(int w=0;w<treeBoost.dataTest.rows-1;w++)
					fpreds2 << treeBoost.dataTest.elemF[w][k] << "\t"; 
				fpreds2 << treeBoost.dataTest.elemF[treeBoost.dataTest.rows-1][k]  << endl;
			}
		}

		if( (isSingleTree && writeDataAux) || (!isSingleTree && z>=writeDataAux && !doOptOOS))
		{
			sprintf(fout,"%s%dPred%d%s.txt",outDir.c_str(),z,testDates[u],treeBoost.dI.market.c_str());
			fstream fpreds(fout,ios::out);
			fpreds.precision(6);
			fpreds << "target" << "\t" << "bmpred" << "\t" << "tbpred" << "\t"<< "sprd" <<  endl;

			for(int k=0;k<treeBoost.dataAux.cols;k++)
				fpreds << treeBoost.dataAux.elemF[0][k] << "\t" << treeBoost.dataAux.elemF[1][k] << "\t" << treeBoost.dataAux.elemF[2][k] << "\t"<< treeBoost.dataAux.elemF[3][k]  <<  endl;

	//		sprintf(fout,"%sInputs%d%s.txt",outDir.c_str(),testDates[u],treeBoost.dI.market.c_str());
	//		fstream fpredsI(fout,ios::out);
	//		fpredsI.precision(6);

	//		for(int k=0;k<treeBoost.dataTest.cols;k++)
	//		{
	//			for(int j=0;j<treeBoost.dataTest.rows;j++)
	//				fpredsI << treeBoost.dataTest.elemF[j][k] << "\t"; 
	//			fpredsI << endl;
	//		}

		}
	}

	// EXPER -- file for targets and predictions.
	//txtpred.close();


	treeBoost.deleteSignalDataByDate();
	treeBoost.deleteTrees();
	}

	return; 
}
//
//// make preds on a specif day to compare with MM
void modelObj::predict(vector<long> &Sflags)
 {                                     									 				   													 

	// declare a tree boost object(s) 
	TreeBoost treeBoost(statDir,outDir,numSig,nTrees,treeWt,
		maxNodes,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,Sflags[11],nthreads,cattar);

//	// set date info
	treeBoost.dI.getDataDirs(model,sigDir,"treeBoost",Sflags[0]);

	vector<int> modelDts;
	treeBoost.getModelDates(modelDts);
	if(modelDts.size()==0)
		return;

	int nDates=0;
	vector<int> testDates;
	treeBoost.dI.uDate = oosStartDate;
	if(Sflags[11]==4)
		treeBoost.dI.getTestDatesOpt( oosEndDate);
	else
		treeBoost.dI.getTestDates( oosEndDate);
	nDates=treeBoost.dI.nTestDays;
	testDates.resize(nDates);
	for(int i=0;i<nDates;i++)
		testDates[i]=treeBoost.dI.testDates[i];

	for(int u=0;u<nDates;u++)
	{
		int testDate = testDates[u];
		cout << "Starting preds for day " << testDate << endl;
		treeBoost.dI.uDate = treeBoost.getModelDate(modelDts,testDate);

		// read in the test data and put it in dataTest 
		
		char fname[200];
//Non-one offs 
		string tmpBinModel = treeBoost.dI.binModel; 
		if(treeBoost.dI.binModel == "sprd")
			treeBoost.dI.binModel = "om"; 
		sprintf(fname,"%ssigTB%d%s%s.txt",txtDir.c_str(),testDate,treeBoost.dI.market.c_str(), treeBoost.dI.binModel.c_str());
		if(tmpBinModel == "sprd")
			treeBoost.dI.binModel = tmpBinModel; 
		
	// for one off predictions 
	//	sprintf(fname,"%scmp.txt",DEBUG_DIR);

		vector<vector<string> > sigs;
		ReadTable(fname,&sigs);
		int npts=(int)sigs.size()-1; // subtract out one row for header 
		if(npts<=0)
			continue;
	
		int nsigs=treeBoost.nSigs;
//      NON-ONE OFF
		treeBoost.dataTest.elemF=fmatcalloc(nsigs+1, npts);
		treeBoost.dataTest.rows = nsigs+1;    // Notice: we want columns to be observations, not rows
		treeBoost.dataTest.cols = npts;
		treeBoost.dataTest.rpartSorts = NULL;  // memory allocated in sorting routine 
		treeBoost.dataTest.rpartWhich = NULL;
		treeBoost.dataTest.target = NULL;   // if this is not NULL, then it is used in the tree fit
		treeBoost.dataTest.elem   = NULL;    // if this is NULL, use the elemF
		
		for(int i=0;i<npts;i++)
		{
			for(int j=0;j<nsigs;j++)
				treeBoost.dataTest.elemF[j][i]=atof(sigs[i+1][sigmap[j]].c_str()); // assumes a header 
			treeBoost.dataTest.elemF[nsigs][i]=atof(sigs[i+1][sigmap[nsigs]].c_str()); 
		}
	
		// read trees from db 
		if(readTreeDB)
			treeBoost.readDB(Sflags);
		else
			treeBoost.readFile();

		vector<double> vec;
		vec.resize(nsigs);
		vector<float>pred;
		vector<float>linpred; 
//// non -one off 
		pred.resize(npts);
		linpred.resize(npts);
		for(int i=0;i<npts;i++)
			pred[i]=treeBoost.makePreds(i,vec);
//EXPER
		if( ( Sflags[11]>=1010 && Sflags[11]<=1300 ) )
			for(int i=0;i<npts;i++)
				linpred[i]=atof(sigs[i+1][sigmap[nsigs+1]].c_str());

// one off : produce a file called cmp.txt with the appropiate inputs 
//pred.resize(2);
//for(int k=0;k<7;k++) vec[k]=atof(sigs[1][k].c_str());
//vec[14]=atof(sigs[1][7].c_str());
//vec[15]=atof(sigs[1][8].c_str());
//pred[0] = treeBoost.getPreds(1, vec);
//for(int k=0;k<7;k++) vec[k]=atof(sigs[2][k].c_str());
//vec[14]=atof(sigs[2][7].c_str());
//vec[15]=atof(sigs[2][8].c_str());
//pred[1] = treeBoost.getPreds(1, vec);

		// write preds to a file 
	//	sprintf(fname,"e:\\hfs\\oos\\20060916\\sig20061018%stmTreePred.txt",treeBoost.dI.market.c_str());
//		sprintf(fname,"%spred%d%s%s.txt",DEBUG_DIR,testDate,treeBoost.dI.market.c_str(), treeBoost.dI.binModel.c_str());
		sprintf(fname,"%spred%d%s%s.txt",outDir.c_str(),testDate,treeBoost.dI.market.c_str(), treeBoost.dI.binModel.c_str());

		fstream fsWrite(fname,ios::out);
		fsWrite.precision(6);
		fsWrite << "uid" << "\t" << "ticker" << "\t" << "time" << "\t" << "sprd" << "\t" << "target" << "\t" << "bmpred" << "\t" << "tbpred" << endl;
			//		"\t" << "spot" << endl; 

		if(model=="om")
			for(int i=0;i<npts;i++)
			{
				fsWrite << sigs[i+1][0] << "\t";
				fsWrite << sigs[i+1][1] << "\t";
				fsWrite << atof(sigs[i+1][2].c_str()) << "\t";
				fsWrite << atof(sigs[i+1][3].c_str()) << "\t";  // sprd 
				fsWrite << atof(sigs[i+1][sigmap[nsigs]].c_str()) << "\t"; // target atof(sigs[i+1][18].c_str()) << "\t"; // target 
				fsWrite << linpred[i] << "\t" ; //atof(sigs[i+1][19].c_str()) << "\t";
				fsWrite << pred[i] << endl;
			}
		else if(model=="tm")
			for(int i=0;i<npts;i++)
			{
				fsWrite << sigs[i+1][0] << "\t";
				fsWrite << sigs[i+1][1] << "\t";
				fsWrite << atof(sigs[i+1][2].c_str()) << "\t";
				fsWrite << atof(sigs[i+1][23].c_str()) << "\t"; // sprd
				fsWrite << atof(sigs[i+1][sigmap[nsigs]].c_str()) << "\t";
				fsWrite << linpred[i] << "\t"; // bmpred 
				fsWrite << pred[i] << endl;
			}
		if(model=="sprd")
			for(int i=0;i<npts;i++)
			{
				fsWrite << sigs[i+1][0] << "\t";
				fsWrite << sigs[i+1][1] << "\t";
				fsWrite << atof(sigs[i+1][2].c_str()) << "\t";
				fsWrite << atof(sigs[i+1][3].c_str()) << "\t";  // sprd 
				fsWrite << atof(sigs[i+1][sigmap[nsigs]].c_str()) << "\t"; // target 
				fsWrite << linpred[i] << "\t";
				fsWrite << pred[i] << endl;
			}
		//sprintf(fname,"%sinputs%d%s%s.txt",outDir.c_str(),testDate,treeBoost.dI.market.c_str(), treeBoost.dI.binModel.c_str());
		//fstream fsWriteI(fname,ios::out);
		//fsWriteI.precision(6);
		//for(int i=0;i<npts;i++)
		//{
		//	for(int j=0;j<nsigs;j++)
		//		fsWriteI << treeBoost.dataTest.elemF[j][i] << "\t";
		//	fsWriteI << pred[i] << endl;
		//}
		// should free the memory in tree boost;


		treeBoost.deleteTrees();

	}

	return; 
}

//// make preds on a specif day to compare with MM
//void modelObj::predictLin(vector<long> &Sflags)
// {                                     									 				   													 
//	char fout[BUFFSIZE];
//
//	// declare a tree boost object(s) 
//	TreeBoost treeBoost(statDir,outDir,numSig,nTrees,treeWt,
//		maxNodes,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNumber,nthreads,cattar);
//
//	cout << "Get Data Dirs" << endl;
//	treeBoost.dI.getDataDirs(model,sigDir,"treeBoost",marketNumber);
//
//	int nDates=0;
//	cout << "Get Test Dates" << endl;
//	treeBoost.dI.uDate = oosStartDate;	
//	treeBoost.dI.getTestDates(oosEndDate);
//	
//	nDates=treeBoost.dI.nTestDays;
//	vector<int> testDates;
//	testDates.resize(nDates);
//	for(int i=0;i<nDates;i++)
//		testDates[i]=treeBoost.dI.testDates[i];
//
//	cout << "Start Loop over Test Dates " << endl; 
//	for(int u=0;u<nDates;u++)
//	{
//		cout << "Test Date = " << "\t" << testDates[u] << endl; 
//
//		// get oos data; 
//		treeBoost.getSignalDataByDate(testDates[u],model,sigDir,Sflags);
//		if(treeBoost.dI.totTestPts==0)
//			continue;
//
//		// get linear params 
//		ODBCConnection odbcHFRead;	
//		if(Sflags[0]==101 || Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120)
//		{
//			if(Sflags[6])
//				odbcHFRead.Set("hfDebug","mercator1","DBacc101");
//			else
//				odbcHFRead.Set("hfStock","mercator1","DBacc101");
//		}
//		else if(Sflags[0] ==105) 
//		{
//			if(Sflags[6])
//				odbcHFRead.Set("hfStockTsx_debug","mercator1","DBacc101");
//			else
//				odbcHFRead.Set("hfStocktsx","mercator1","DBacc101");
//		}
//		else if((Sflags[0]>=106 && Sflags[0]<=109) ) 
//		{
//			if(Sflags[6])
//				odbcHFRead.Set("hfStockEU_debug","mercator1","DBacc101");
//			else
//				odbcHFRead.Set("hfStockEU","mercator1","DBacc101");
//		}
//		else if(Sflags[0]==110 || Sflags[0]==112|| Sflags[0]==113|| Sflags[0]==114 || Sflags[0]==118 || Sflags[0]==119) 
//		{
//			if(Sflags[6])
//				odbcHFRead.Set("hfStockasia_debug","mercator1","DBacc101");
//			else
//				odbcHFRead.Set("hfStockasia","mercator1","DBacc101");
//		}
//		else if(Sflags[0]==117) 
//		{
//			if(Sflags[6])
//				odbcHFRead.Set("hfStockma_debug","mercator1","DBacc101");
//			else
//				odbcHFRead.Set("hfStockma","mercator1","DBacc101");
//		}
//		else if(Sflags[0]==121) 
//		{
//			if(Sflags[6])
//				odbcHFRead.Set("hfStocksa_debug","mercator1","DBacc101");
//			else
//				odbcHFRead.Set("hfStocksa","mercator1","DBacc101");
//		}
//		odbcHFRead.Open();
//		char sqlCmd[LARGEBUFFSIZE];
//
//		if(Sflags[0]==101 || Sflags[0]==105)
//			sprintf(sqlCmd,"SELECT max(idate) from stockparams1bysymbol where idate <= %d  ",
//				testDates[u] );
//		else
//			sprintf(sqlCmd,"SELECT max(idate) from stockparams1bysymbol where idate <= %d and exchange = '%s' ",
//				testDates[u], treeBoost.dI.market.c_str() );
//		vector<vector<string> > pdates;
//		odbcHFRead.ReadTable(sqlCmd,&pdates);
//		int pdate = atoi(pdates[0][0].c_str());
//
//		if(Sflags[0]==101 || Sflags[0]==105)
//			sprintf(sqlCmd,"SELECT * from stockparams1bysymbol where idate = %d  ",
//				pdate );
//		else
//			sprintf(sqlCmd,"SELECT * from stockparams1bysymbol where idate = %d and exchange = '%s' ",
//				pdate, treeBoost.dI.market.c_str() );
//
//		vector<vector<string> > params;
//		odbcHFRead.ReadTable(sqlCmd,&params);   // m0 = minus 0; m1 = minus 1; p1 = plus 1
//		map<string,int> paramsMap;
//		for(unsigned i=0;i<params.size();i++)
//		{
//			string s1 = FirstWord(params[i][2]); 
//			string s2 = FirstWord(params[i][1]);
//			string s3 = "-";
//			paramsMap.insert(pair<string,int>(s1+s3+s2,i));
//		}	
//
//		if(Sflags[0]==101 || Sflags[0]==105)
//			sprintf(sqlCmd,"SELECT * from stockparams1bysymbolsprd where idate = %d  ",
//				pdate);
//		else
//			sprintf(sqlCmd,"SELECT * from stockparams1bysymbolsprd where idate = %d and exchange = '%s' ",
//				pdate, treeBoost.dI.market.c_str() );
//
//		vector<vector<string> > sparams;
//		odbcHFRead.ReadTable(sqlCmd,&sparams);   // m0 = minus 0; m1 = minus 1; p1 = plus 1
//		map<string,int> sparamsMap;
//		for(unsigned i=0;i<sparams.size();i++)
//		{
//			string s1 = FirstWord(sparams[i][2]); 
//			string s2 = FirstWord(sparams[i][1]);
//			string s3 = "-";
//			sparamsMap.insert(pair<string,int>(s1+s3+s2,i));
//		}
//// need a loop over threads 
//		if(Sflags[0]==101 || Sflags[0]==105)
//			sprintf(sqlCmd,"SELECT distinct itime from stockparams1bysymbol where idate = %d  order by itime",
//				pdate );
//		else
//			sprintf(sqlCmd,"SELECT distinct itime from stockparams1bysymbol where idate = %d and exchange = '%s' order by itime",
//				pdate, treeBoost.dI.market.c_str() );
//
//		vector<vector<string> > itimes;
//		odbcHFRead.ReadTable(sqlCmd,&itimes);
//		vector<int> vitime;
//		for(int z=0; z<itimes.size();z++)
//			vitime.push_back(atoi(itimes[z][0].c_str()));
//
//		// get text file of names and times
////		sprintf(sqlCmd,"%ssig%d-0.txt",sigDir.c_str(),testDates[u]);
////		sprintf(sqlCmd,"%ssig%d%s%s.txt",sigDir.c_str(),testDates[u],treeBoost.dI.market.c_str(),treeBoost.dI.binModel.c_str());
//
//		vector<vector<string> > symFile;
////		ReadTable(sqlCmd,&symFile);
////		int npts=(int)symFile.size()-1; // subtract out one row for header 				
//	
//		
////		sprintf(sqlCmd,"sig%d*.bin",dates[n]);
//		sprintf(sqlCmd,"%ssig%d*.txt",sigDir.c_str(),testDates[u]);
//		string allFiles = sqlCmd;	
//		vector<string> fileNames=GetFiles(allFiles);
//
//		vector<vector<vector<string> > > vsymFile;
//		vsymFile.resize(fileNames.size());
//
//		for(int z=0;z<fileNames.size();z++)
//		{
//			sprintf(sqlCmd,"%s%s",sigDir.c_str(),fileNames[z].c_str());
//			ReadTable(sqlCmd,&(vsymFile[z]));			
//		}
//
//		int nPtsFiles = 0; 
//		for(int z=0;z<vsymFile.size();z++)
//			nPtsFiles += int(vsymFile[z].size()); 
//		nPtsFiles -= (int(vsymFile.size())-1);
//
//		symFile.resize(nPtsFiles);
//		int nrows = int(vsymFile[0][0].size());
//	
//		for(int z=0;z<nPtsFiles;z++)
//			symFile[z].resize(nrows); 
//
//		for(int z=0;z<nrows;z++)
//			symFile[0][z] = vsymFile[0][0][z];
//
//		int idxcount=1; 
//		for(int z=0;z<vsymFile.size();z++)
//		{
//			for(int w=1;w<vsymFile[z].size();w++)
//			{
//				for(int v=0;v<nrows;v++)
//					symFile[idxcount][v] = vsymFile[z][w][v];
//				++idxcount;
//			}
//		}
//
//
//		if(symFile.size()!=treeBoost.dataAux.cols+1)
//			continue; 
//
//		vector<int> idx;
//		vector<int> idxs;
//		for(int i=0;i<treeBoost.dataAux.cols;i++)	
//		{
//			string tickertime;
//			float time = atof(symFile[i+1][2].c_str());
//			int trunctime = vitime[0];
//			for(int z=1; z<vitime.size(); z++)
//			{
//				if(time < vitime[z])
//					break;
//				else
//					trunctime = vitime[z];
//			}
//
//			sprintf(sqlCmd,"%d",trunctime);
//			string truncTimeString = sqlCmd; 
//			tickertime = symFile[i+1][1] + string("-") + truncTimeString;
//			
//			// identify the correct line
//
//			map<string,int>::const_iterator iteru = paramsMap.find( tickertime );
//			if(iteru != paramsMap.end() )
//				idx.push_back(iteru->second);
//			else
//				idx.push_back(-1);
//
//			map<string,int>::const_iterator iterus = sparamsMap.find( tickertime );
//			if(iterus != sparamsMap.end() )
//				idxs.push_back(iterus->second);
//			else
//				idxs.push_back(-1);
//	//		treeBoost.dataAux.elemF[0][i]+=treeBoost.dataAux.elemF[1][i];
//
//		}
//
//
///*
//	sig1[0] = qutImb
//    sig1[1] = fillImb
//    sig1[2] = mret60
//    sig1[3] = hilo 
//    sig1[4] = spxPspx    (Read as spx predicts spx etc.) 
//    sig1[5] = spfPspx
//    sig1[6] = lcPlc
//    sig1[7] = spfPlc
//    sig1[8] = qutImb1
//    sig1[9] = qutImb2
//    sig1[10] = offset1       TOB signals 
//    sig1[11] = offset2
//    sig1[12] =  rusfPspx     Russell
//    sig1[13] =  rusfPlc
//    sig1[14] = mret300
//    sig1[15] = mret300lag */  // OM 
//                                                                     //      3     4     5   6    7           8      9 
///*	sprintf(sqlCmd,"insert into stockParams1bySymbol (symbol,itime,idate,qutImb,fillImb,ret,hilo,euxPeux,volatility,volume,
//      10        11     12        13      14       15       16    17         18   
//    inUniverse,close_,qutImb1,qutImb2, midOff1,midOff2,mret300,mret300lag,medSprd,exchange) "
//		"VALUES ('%s',%d,%d,%f,%f,%f,%f,%f,%f,%f,%d,%f,%f,%f,%f,%f,%f,%f,%f,'%s')",
//		wts[0].stweight[n].ticker,timeSliceStart[u],(int)udate,omwts[0],omwts[1],  // 4
//		omwts[2],omwts[3],omwts[4], //7 
//		wts[0].stweight[n].volatility,wts[0].stweight[n].volume, // 9
//		inUniv, wts[0].stweight[n].close,omwts[8], omwts[9], omwts[10], omwts[11], // 15 
//		omwts[14], omwts[15],wts[0].stweight[n].medSprd,wts[0].stweight[n].exchangeChar);	19  */ 
//
//		vector<float> predLin;
//		vector<float> predLinS;
//		vector<float> predLinTot;
//
//		predLin.resize(treeBoost.dataTest.cols);
//		predLinS.resize(treeBoost.dataTest.cols);
//		predLinTot.resize(treeBoost.dataTest.cols);
//		// make linear predictions 
//	
//		//sprintf(fout,"%soos%d%dpred.txt",sigDir.c_str(),treeBoost.dI.testDates[u],marketNumber);
//		//fstream fsWrite(fout,ios::out);
//		//fsWrite.precision(6);
//		//fsWrite << "pred" << "\t" << "predS" << "\t" << "predTot"  << "\t" << "target1" << "\t" << "targetaux" << endl; 
//	
//		sprintf(fout,"%soos%dbmpred.txt",sigDir.c_str(),testDates[u]);
//		fstream fsWrite(fout,ios::out);
//		fsWrite.precision(6);
//		fsWrite << "pred" << "\t" << "target1" <<  endl; 
//
//		for(int z=0;z<treeBoost.dataTest.cols;z++)
//		{
//			
//			if(idx[z]>=0 && idxs[z]>0  && treeBoost.dataTest.elemF[0][z]==300 && FirstWord(params[idx[z]][2]) == "SIP")
//			{
//				int junk =0;
//				cout << FirstWord(params[idx[z]][2]) << endl; 
//
//				cout << "qutImb" << "\t"  << params[idx[z]][3].c_str()  << "\t" <<  treeBoost.dataTest.elemF[4][z] << endl;   //qutImb
//				cout << "fillImb" << "\t"  << params[idx[z]][4].c_str()  << "\t" <<  treeBoost.dataTest.elemF[27][z] << endl;   //qutImb
//				cout << "mret60" << "\t"  << params[idx[z]][5].c_str()  << "\t" <<  treeBoost.dataTest.elemF[5][z] << endl;   //qutImb
//				cout << "hilo" << "\t"  << params[idx[z]][6].c_str()  << "\t" <<  treeBoost.dataTest.elemF[28][z] << endl;   //qutImb
//				cout << "spxpspx" << "\t"  << params[idx[z]][7].c_str()  << "\t" <<  treeBoost.dataTest.elemF[26][z] << endl;   //qutImb
//				cout << "mret300" << "\t"  << params[idx[z]][16].c_str()  << "\t" <<  treeBoost.dataTest.elemF[7][z] << endl;   //qutImb
//				cout << "mret300L" << "\t"  << params[idx[z]][17].c_str()  << "\t" <<  treeBoost.dataTest.elemF[24][z] << endl;   //qutImb
//				
//				cout << "qutImb" << "\t"  << sparams[idxs[z]][3].c_str()  << "\t" <<  treeBoost.dataTest.elemF[4][z] << endl;   //qutImb
//				cout << "fillImb" << "\t"  << sparams[idxs[z]][4].c_str()  << "\t" <<  treeBoost.dataTest.elemF[27][z] << endl;   //qutImb
//				cout << "mret60" << "\t"  << sparams[idxs[z]][5].c_str()  << "\t" <<  treeBoost.dataTest.elemF[5][z] << endl;   //qutImb
//				cout << "hilo" << "\t"  << sparams[idxs[z]][6].c_str()  << "\t" <<  treeBoost.dataTest.elemF[28][z] << endl;   //qutImb
//				cout << "spxpspx" << "\t"  << sparams[idxs[z]][7].c_str()  << "\t" <<  treeBoost.dataTest.elemF[26][z] << endl;   //qutImb
//				cout << "mret300" << "\t"  << sparams[idxs[z]][16].c_str()  << "\t" <<  treeBoost.dataTest.elemF[7][z] << endl;   //qutImb
//				cout << "mret300L" << "\t"  << sparams[idxs[z]][17].c_str()  << "\t" <<  treeBoost.dataTest.elemF[24][z] << endl;   //qutImb
//			}
//			
//			
//			if(idx[z]>=0 && idxs[z]>0 )
//			{
//				predLin[z] = atof(params[idx[z]][3].c_str())  * treeBoost.dataTest.elemF[4][z];   //qutImb
//				predLin[z] += atof(params[idx[z]][4].c_str()) * treeBoost.dataTest.elemF[27][z]; //fillImb
//				predLin[z] += atof(params[idx[z]][5].c_str()) * treeBoost.dataTest.elemF[5][z];  //mret60
//				predLin[z] += atof(params[idx[z]][6].c_str()) * treeBoost.dataTest.elemF[28][z]; //hilo
//				predLin[z] += atof(params[idx[z]][7].c_str()) * treeBoost.dataTest.elemF[26][z]; //spxpspx
//
//				predLin[z] += atof(params[idx[z]][12].c_str()) * 0; // treeBoost.dataTest.elemF[6][z]; //qutImb1
//				predLin[z] += atof(params[idx[z]][13].c_str()) * 0; //treeBoost.dataTest.elemF[6][z]; //qutImb2
//				predLin[z] += atof(params[idx[z]][14].c_str()) * treeBoost.dataTest.elemF[6][z]; //toboff1
//				predLin[z] += atof(params[idx[z]][15].c_str()) * 0; // treeBoost.dataTest.elemF[6][z]; //toboff2
//
//				predLin[z] += atof(params[idx[z]][16].c_str()) *  treeBoost.dataTest.elemF[7][z];  //mret300
//				predLin[z] += atof(params[idx[z]][17].c_str()) *  (treeBoost.dataTest.elemF[24][z] - treeBoost.dataTest.elemF[7][z]); //mret300L = mret600 - mret300
//
//				predLinS[z] = atof(sparams[idxs[z]][3].c_str())  * treeBoost.dataTest.elemF[4][z];   //qutImb
//				predLinS[z] += atof(sparams[idxs[z]][4].c_str()) * treeBoost.dataTest.elemF[27][z]; //fillImb
//				predLinS[z] += atof(sparams[idxs[z]][5].c_str()) * treeBoost.dataTest.elemF[5][z];  //mret60
//				predLinS[z] += atof(sparams[idxs[z]][6].c_str()) * treeBoost.dataTest.elemF[28][z]; //hilo
//				predLinS[z] += atof(sparams[idxs[z]][7].c_str()) * treeBoost.dataTest.elemF[26][z]; //spxpspx
//
//				predLinS[z] += atof(sparams[idxs[z]][12].c_str()) * 0; // treeBoost.dataTest.elemF[6][z]; //qutImb1
//				predLinS[z] += atof(sparams[idxs[z]][13].c_str()) * 0; //treeBoost.dataTest.elemF[6][z]; //qutImb2
//				predLinS[z] += atof(sparams[idxs[z]][14].c_str()) * treeBoost.dataTest.elemF[6][z]; //toboff1
//				predLinS[z] += atof(sparams[idxs[z]][15].c_str()) * 0; // treeBoost.dataTest.elemF[6][z]; //toboff2
//
//				predLinS[z] += atof(sparams[idxs[z]][16].c_str()) *  treeBoost.dataTest.elemF[7][z];  //mret300
//				predLinS[z] += atof(sparams[idxs[z]][17].c_str()) *  (treeBoost.dataTest.elemF[24][z] - treeBoost.dataTest.elemF[7][z]); //mret300L = mret600 - mret300
//
//				float sprdc = min(fabs( treeBoost.dataTest.elemF[1][z] ), 50.); 
//				predLinS[z] *= sprdc; 
//
//				predLinTot[z] = predLin[z] + predLinS[z];
//			}
//// skip this point 
//			else
//				;
//
//	///		fsWrite << predLin[z] << "\t" << predLinS[z] << "\t" << predLinTot[z]  << "\t" << treeBoost.dataTest.elemF[32][z] << "\t" << treeBoost.dataAux.elemF[0][z] << endl; 
//			fsWrite  << predLinTot[z] << "\t" << treeBoost.dataAux.elemF[0][z] << endl; 
//
//		}
//
//
//		//// modify target if appropriate
//		//if(addBMtoTarget) // add bm to target and treepred NOT 8
//		//	for(int i=0;i<treeBoost.dataAux.cols;i++)	
//		//		treeBoost.dataAux.elemF[0][i]+=treeBoost.dataAux.elemF[1][i];
//
//
//	treeBoost.deleteSignalDataByDate();  
////	treeBoost.deleteTrees();
//	}
//
//	return; 
//}


//// make preds on a specif day to compare with MM
void modelObj::predictLin(vector<long> &Sflags)
 {                                     									 				   													 

	// declare a tree boost object(s) 
	TreeBoost treeBoost(statDir,outDir,numSig,nTrees,treeWt,
		maxNodes,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNumber,nthreads,cattar);

	cout << "Get Data Dirs" << endl;
	treeBoost.dI.getDataDirs(model,sigDir,"treeBoost",marketNumber);

	int nDates=0;
	cout << "Get Test Dates" << endl;
	treeBoost.dI.uDate = oosStartDate;	
	treeBoost.dI.getTestDates(oosEndDate);
	
	nDates=treeBoost.dI.nTestDays;
	vector<int> testDates;
	testDates.resize(nDates);
	for(int i=0;i<nDates;i++)
		testDates[i]=treeBoost.dI.testDates[i];

	cout << "Start Loop over Test Dates " << endl; 
	for(int u=0;u<nDates;u++)
	{
		cout << "Test Date = " << "\t" << testDates[u] << endl; 

		// get oos data; 
		treeBoost.getSignalDataByDate(testDates[u],model,sigDir,Sflags);
		if(treeBoost.dI.totTestPts==0)
			continue;

		vector<float> predLin; 
		predLin.resize(treeBoost.dataAux.cols); 
		predictLinCalcs(Sflags, testDates[u], treeBoost,predLin);

		treeBoost.deleteSignalDataByDate();  
		treeBoost.deleteTrees();
	}
	return; 
}


//// make preds on a specif day to compare with MM
void modelObj::predictLinCalcs(vector<long> &Sflags, int tdate, TreeBoost & treeBoost, vector<float> &predLin)
{
	char fout[BUFFSIZE];
	// get linear params 
	ODBCConnection odbcHFRead;	
	if(Sflags[0]==101 || Sflags[0]==115 || Sflags[0]==116 || Sflags[0]==120)
	{
		if(Sflags[6])
			odbcHFRead.Set("hfDebug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStock","mercator1","DBacc101");
	}
	else if(Sflags[0] ==105) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStockTsx_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStocktsx","mercator1","DBacc101");
	}
	else if((Sflags[0]>=106 && Sflags[0]<=109) ) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStockEU_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStockEU","mercator1","DBacc101");
	}
	else if(Sflags[0]==110 || Sflags[0]==112|| Sflags[0]==113|| Sflags[0]==114 || Sflags[0]==118 || Sflags[0]==119) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStockasia_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStockasia","mercator1","DBacc101");
	}
	else if(Sflags[0]==117) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStockma_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStockma","mercator1","DBacc101");
	}
	else if(Sflags[0]==121) 
	{
		if(Sflags[6])
			odbcHFRead.Set("hfStocksa_debug","mercator1","DBacc101");
		else
			odbcHFRead.Set("hfStocksa","mercator1","DBacc101");
	}
	odbcHFRead.Open();

	char sqlCmd[LARGEBUFFSIZE];

	char sqlCmdTime[LARGEBUFFSIZE];
	char sqlCmdDate[LARGEBUFFSIZE];
	char sqlCmdParams[LARGEBUFFSIZE];
	char sqlCmdParamsSprd[LARGEBUFFSIZE];

	// 1. get closest date
	// EXPER
	if(Sflags[0]==101 || Sflags[0]==105 || Sflags[0] == 120 )
		sprintf(sqlCmdDate,"SELECT max(idate) from stockparams1bysymbol where idate <= %d  ",
				tdate );
	else
		sprintf(sqlCmdDate,"SELECT max(idate) from stockparams1bysymbol where idate <= %d and exchange = '%s' ",
			tdate, treeBoost.dI.market.c_str() );
	vector<vector<string> > pdates;
	odbcHFRead.ReadTable(sqlCmdDate,&pdates);
	int pdate = atoi(pdates[0][0].c_str());
	//int pdate = 20111212;    // EXPER

	// 2. select params
	string paramsQ; 
	paramsQ = "SELECT idate, itime, symbol, qutimb, fillimb, ret, hilo, ";

	if(Sflags[0]==101)
	{
		sprintf(sqlCmdParams,"SELECT * from stockparams1bysymbol where idate = %d  ",
			pdate );
	}
	// EXPER
	else if ( Sflags[0] == 120 )
	{
		sprintf(sqlCmdParams,"SELECT idate, itime, symbol, qutImb, fillImb, ret, hilo, "
			"retMkt, retFut, lowcapIdx, lowcapFut, qutImb1, qutImb2, midOff1, midOff2, "
			"russIdx, russLowcap, mret300, mret300Lag "
			"from stockparams1bysymbol where idate = %d;", pdate );
	}
	else if(Sflags[0]==105)
	{
		paramsQ += string(" tsxptsx, sxfptsx, 0, 0, qutimb1, qutimb2, midoff1, midoff2, 0, 0, mret300, mret300lag ");
		sprintf(sqlCmdParams," %s from stockparams1bysymbol where idate = %d  ",
			paramsQ.c_str(),pdate );
	}
	else
	{
		paramsQ += string(" euxpeux, 0, 0, 0, qutimb1, qutimb2, midoff1, midoff2, 0, 0, mret300, mret300lag ");
		sprintf(sqlCmdParams," %s from stockparams1bysymbol where idate = %d and exchange = '%s' ",
			paramsQ.c_str(), pdate, treeBoost.dI.market.c_str() );
	}


	vector<vector<string> > params;
	odbcHFRead.ReadTable(sqlCmdParams,&params);   // m0 = minus 0; m1 = minus 1; p1 = plus 1
	map<string,int> paramsMap;
	for(unsigned i=0;i<params.size();i++)
	{
		string s1 = FirstWord(params[i][2]);
		string s2 = FirstWord(params[i][1]);
		string s3 = "-";
		paramsMap.insert(pair<string,int>(s1+s3+s2,i));
	}

	// 3. select sprd params 
	if( Sflags[0]==101 )
	{
		sprintf(sqlCmdParamsSprd,"SELECT * from stockparams1bysymbolsprd where idate = %d  ",
			pdate );
	}
	// EXPER
	else if ( Sflags[0] == 120 )
	{
		sprintf(sqlCmdParamsSprd,"SELECT idate, itime, symbol, qutImb, fillImb, ret, hilo, "
			"retMkt, retFut, lowcapIdx, lowcapFut, qutImb1, qutImb2, midOff1, midOff2, "
			"russIdx, russLowcap, mret300, mret300Lag "
			"from stockparams1bysymbolsprd where idate = %d", pdate );
	}
	else if(Sflags[0]==105)
	{
			sprintf(sqlCmdParamsSprd," %s from stockparams1bysymbolsprd where idate = %d  ",
			paramsQ.c_str(), pdate );
	}
	else
	{
		sprintf(sqlCmdParamsSprd," %s from stockparams1bysymbolsprd where idate = %d and exchange = '%s' ",
			paramsQ.c_str(), pdate, treeBoost.dI.market.c_str() );
	}
	vector<vector<string> > sparams;
	odbcHFRead.ReadTable(sqlCmdParamsSprd,&sparams);   // m0 = minus 0; m1 = minus 1; p1 = plus 1
	map<string,int> sparamsMap;
	for(unsigned i=0;i<sparams.size();i++)
	{
		string s1 = FirstWord(sparams[i][2]); 
		string s2 = FirstWord(sparams[i][1]);
		string s3 = "-";
		sparamsMap.insert(pair<string,int>(s1+s3+s2,i));
	}

	// need a loop over threads 

	// 4. get times
	// EXPER
	if(Sflags[0]==101 || Sflags[0]==105 || Sflags[0] == 120)
		sprintf(sqlCmdTime,"SELECT distinct itime from stockparams1bysymbol where idate = %d  order by itime",
			pdate );
	else
		sprintf(sqlCmdTime,"SELECT distinct itime from stockparams1bysymbol where idate = %d and exchange = '%s' order by itime",
			pdate, treeBoost.dI.market.c_str() );

	vector<vector<string> > itimes;
	odbcHFRead.ReadTable(sqlCmdTime,&itimes);
	vector<int> vitime;
	for(int z=0; z<itimes.size();z++)
		vitime.push_back(atoi(itimes[z][0].c_str()));

	// 5. get file of symbols and times so we can match up the params
	sprintf(sqlCmd,"%ssig%d*.txt",sigDir.c_str(),tdate);
	string allFiles = sqlCmd;	
	vector<string> fileNames=GetFiles(allFiles);
	vector<vector<vector<string> > > vsymFile;
	vsymFile.resize(fileNames.size());
	for(int z=0;z<fileNames.size();z++)
	{
		sprintf(sqlCmd,"%s%s",sigDir.c_str(),fileNames[z].c_str());
		ReadTable(sqlCmd,&(vsymFile[z]));			
	}
	int nPtsFiles = 0; 
	for(int z=0;z<vsymFile.size();z++)
		nPtsFiles += int(vsymFile[z].size()); 
	nPtsFiles -= (int(vsymFile.size())-1);

	vector<vector<string> > symFile;
	symFile.resize(nPtsFiles);
	int nrows = int(vsymFile[0][0].size());

	for(int z=0;z<nPtsFiles;z++)
		symFile[z].resize(nrows); 

	for(int z=0;z<nrows;z++)
		symFile[0][z] = vsymFile[0][0][z];

	int idxcount=1; 
	for(int z=0;z<vsymFile.size();z++)
	{
		for(int w=1;w<vsymFile[z].size();w++)
		{
			for(int v=0;v<nrows;v++)
				symFile[idxcount][v] = vsymFile[z][w][v];
			++idxcount;
		}
	}

	if(symFile.size()!=treeBoost.dataAux.cols+1)
		return; 

	// 6. create an index that matches dat points to the appropriate row in the table 
	vector<int> idx;
	vector<int> idxs;
	for(int i=0;i<treeBoost.dataAux.cols;i++)
	{
		string tickertime;
		float time = atof(symFile[i+1][2].c_str());
		int trunctime = vitime[0];
		for(int z=1; z<vitime.size(); z++)
		{
			if(time < vitime[z])
				break;
			else
				trunctime = vitime[z];
		}

		sprintf(sqlCmd,"%d",trunctime);
		string truncTimeString = sqlCmd; 
		tickertime = symFile[i+1][1] + string("-") + truncTimeString;
		
		// identify the correct line

		map<string,int>::const_iterator iteru = paramsMap.find( tickertime );
		if(iteru != paramsMap.end() )
			idx.push_back(iteru->second);
		else
			idx.push_back(-1);

		map<string,int>::const_iterator iterus = sparamsMap.find( tickertime );
		if(iterus != sparamsMap.end() )
			idxs.push_back(iterus->second);
		else
			idxs.push_back(-1);
//		treeBoost.dataAux.elemF[0][i]+=treeBoost.dataAux.elemF[1][i];
	}
//
//
///*

		vector<float> predLinU;
		vector<float> predLinS;
	//	vector<float> predLinTot;

		predLinU.resize(treeBoost.dataTest.cols);
		predLinS.resize(treeBoost.dataTest.cols);
//		predLinTot.resize(treeBoost.dataTest.cols);
		// make linear predictions 
	
		sprintf(fout,"%soos%dbmpred.txt",sigDir.c_str(),tdate);
		fstream fsWrite(fout,ios::out);
		fsWrite.precision(6);
		fsWrite << "pred" << "\t" << "target1" <<  endl;
		int offset = 3;

		//std::cerr << "ticker\ttime\ttotal\tsd\tsid\tsdTob\tsidTob\beta1m" << std::endl;

		for(int z=0;z<treeBoost.dataTest.cols;z++)
		{
			/*if(idx[z]>=0 && idxs[z]>0  && treeBoost.dataTest.elemF[0][z]==5700 && FirstWord(params[idx[z]][2]) == "AMZN")
			{
				int junk =0;
				cout << FirstWord(params[idx[z]][2]) << endl; 


				cout << "qutImb" << "\t"  << atof(params[idx[z]][offset].c_str())  << "\t" <<  treeBoost.dataTest.elemF[4][z]<< endl;   //qutImb
				cout << "fillImb"<< "\t" <<  atof(params[idx[z]][1+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[29][z]<< endl; //fillImb
				cout << "mret60" << "\t"  << atof(params[idx[z]][2+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[5][z]<< endl;  //mret60
				cout << "hilo" << "\t"  << atof(params[idx[z]][3+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[20][z]<< endl; //hilo
				cout << "spxpspx" << "\t" << atof(params[idx[z]][4+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[33][z]<< endl; //spxpspx
				cout << "spfpspx" << "\t" << atof(params[idx[z]][5+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[34][z]<< endl; //spfpspx
				cout << "lcPlc" << "\t" << atof(params[idx[z]][6+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[51][z]<< endl; //lcPlc
				cout << "spfPlc" << "\t" << atof(params[idx[z]][7+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[52][z]<< endl; //spfPlc
				cout << "qutImb1" << "\t" << atof(params[idx[z]][8+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[59][z]<< endl; //qutImb1
				cout << "qutImb2" << "\t" << atof(params[idx[z]][9+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[60][z]<< endl; //qutImb2
				cout << "offset1" << "\t" << atof(params[idx[z]][10+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[6][z]<< endl; //offset1
				cout << "offset2" << "\t" << atof(params[idx[z]][11+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[61][z]<< endl; //offset2
				cout << "rusfPspx" << "\t" << atof(params[idx[z]][12+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[53][z]<< endl; //rusfPspx
				cout << "rusfPlc" << "\t" << atof(params[idx[z]][13+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[54][z]<< endl; //rusfPlc
				cout << "mret300" << "\t" << atof(params[idx[z]][14+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[7][z]<< endl; //mret300
				cout << "mret300lag" << "\t" << atof(params[idx[z]][15+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[8][z]<< endl; //mret300lag

				cout << std::endl << "SPARAMS" << std::endl;
				cout << "qutImb" << "\t"  << atof(sparams[idx[z]][offset].c_str())  << "\t" <<  treeBoost.dataTest.elemF[4][z]<< endl;   //qutImb
				cout << "fillImb"<< "\t" <<  atof(sparams[idx[z]][1+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[29][z]<< endl; //fillImb
				cout << "mret60" << "\t"  << atof(sparams[idx[z]][2+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[5][z]<< endl;  //mret60
				cout << "hilo" << "\t"  << atof(sparams[idx[z]][3+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[20][z]<< endl; //hilo
				cout << "spxpspx" << "\t" << atof(sparams[idx[z]][4+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[33][z]<< endl; //spxpspx
				cout << "spfpspx" << "\t" << atof(sparams[idx[z]][5+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[34][z]<< endl; //spfpspx
				cout << "lcPlc" << "\t" << atof(sparams[idx[z]][6+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[51][z]<< endl; //lcPlc
				cout << "spfPlc" << "\t" << atof(sparams[idx[z]][7+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[52][z]<< endl; //spfPlc
				cout << "qutImb1" << "\t" << atof(sparams[idx[z]][8+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[59][z]<< endl; //qutImb1
				cout << "qutImb2" << "\t" << atof(sparams[idx[z]][9+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[60][z]<< endl; //qutImb2
				cout << "offset1" << "\t" << atof(sparams[idx[z]][10+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[6][z]<< endl; //offset1
				cout << "offset2" << "\t" << atof(sparams[idx[z]][11+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[61][z]<< endl; //offset2
				cout << "rusfPspx" << "\t" << atof(sparams[idx[z]][12+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[53][z]<< endl; //rusfPspx
				cout << "rusfPlc" << "\t" << atof(sparams[idx[z]][13+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[54][z]<< endl; //rusfPlc
				cout << "mret300" << "\t" << atof(sparams[idx[z]][14+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[7][z]<< endl; //mret300
				cout << "mret300lag" << "\t" << atof(sparams[idx[z]][15+offset].c_str()) << "\t" <<  treeBoost.dataTest.elemF[8][z]<< endl; //mret300lag

			}*/
	
	//labels = "time,sprd,logVolu,logPrice," // 3
	//		"qI,mret60,TOBoff1,mret300,mret300L," //8
	//		"restar,bmpred,"  //10
	//		"sprdDiff100ms,sprdDiff500ms,BsRat1,BsRat2,BqI2,sprdDiff2,Boff1,"  //17
	//		"exchange,medVolat,hilo,"//20
	//		"Boff2,BOffmedVol.01,sprdDiff10,sprdDiff60,sprdDiff300,"  // 25
	//		"qILag5,qILag15,sprdTar2,fillImb,BmedSprdqI1,"  // 30
	//		"BmedSprdqI2,BmedSprdqI4,spxPspx,spfPspx,qILag30,qILag60," //minTick";  // 36
	//		"mret5,mret15,mret30,mret120,mret600," // 41
	//		"hiloQAI,hiloLag1Open,hiloLag1Rat,"//,minTick";  //44
	//		"hiloLag1,hilo900,bollinger300,bollinger900," // 48
	//		"dmret5,dqI,lcPlc,spfPlc,rusfPspx,rusfPlc,tmp1," // 55 <- these are for ETFs only
	//		"tmp2,tmp3," // 57
	//		"target1UH,TOBqI2,TOBqI3,TOBoff2," // 61
	//		"sprdCents,bidSize," // 63
	//		"askSize,bidPersists,askPersists,target1sec,qILagmean,zero,tsincelastquote"; // 70
//	sig1[0] = qutImb
//    sig1[1] = fillImb
//    sig1[2] = mret60
//    sig1[3] = hilo 
//    sig1[4] = spxPspx    (Read as spx predicts spx etc.) 
//    sig1[5] = spfPspx
//    sig1[6] = lcPlc
//    sig1[7] = spfPlc
//    sig1[8] = qutImb1
//    sig1[9] = qutImb2
//    sig1[10] = offset1       TOB signals 
//    sig1[11] = offset2
//    sig1[12] =  rusfPspx     Russell
//    sig1[13] =  rusfPlc
//    sig1[14] = mret300
//    sig1[15] = mret300lag */  // OM 

			if ( idx[z] >= 0 && idxs[z] > 0 )
			{
				// EXPER
				std::string sym = FirstWord(params[idx[z]][2]);
				int ts = treeBoost.dataTest.elemF[0][z];

				/*if ( sym == "MS" )
				{
					std::cout << "   calculating prediction for "
						<< sym << " at " << ts << std::endl;
				}*/

				float sprdc = min(fabs( treeBoost.dataTest.elemF[1][z] ), 50.);

				float qutImb     = treeBoost.dataTest.elemF[4][z];
				float fillImb    = treeBoost.dataTest.elemF[29][z];
				float mret60     = treeBoost.dataTest.elemF[5][z];
				float hilo       = treeBoost.dataTest.elemF[20][z];
				float spxpspx    = treeBoost.dataTest.elemF[33][z];
				float spfpspx    = treeBoost.dataTest.elemF[34][z];
				float lcPlc      = treeBoost.dataTest.elemF[51][z];
				float spfPlc     = treeBoost.dataTest.elemF[52][z];
				float qutImb1    = treeBoost.dataTest.elemF[59][z];
				float qutImb2    = treeBoost.dataTest.elemF[60][z];
				float offset1    = treeBoost.dataTest.elemF[6][z];
				float offset2    = treeBoost.dataTest.elemF[61][z];
				float rusfPspx   = treeBoost.dataTest.elemF[53][z];
				float rusfPlc    = treeBoost.dataTest.elemF[54][z];
				float mret300    = treeBoost.dataTest.elemF[7][z];
				float mret300lag = treeBoost.dataTest.elemF[8][z];

				float par_qutImb     = atof(params[idx[z]][offset].c_str());
				float par_fillImb    = atof(params[idx[z]][offset+1].c_str());
				float par_mret60     = atof(params[idx[z]][offset+2].c_str());
				float par_hilo       = atof(params[idx[z]][offset+3].c_str());
				float par_spxpspx    = atof(params[idx[z]][offset+4].c_str());
				float par_spfpspx    = atof(params[idx[z]][offset+5].c_str());
				float par_lcPlc      = atof(params[idx[z]][offset+6].c_str());
				float par_spfPlc     = atof(params[idx[z]][offset+7].c_str());
				float par_qutImb1    = atof(params[idx[z]][offset+8].c_str());
				float par_qutImb2    = atof(params[idx[z]][offset+9].c_str());
				float par_offset1    = atof(params[idx[z]][offset+10].c_str());
				float par_offset2    = atof(params[idx[z]][offset+11].c_str());
				float par_rusfPspx   = atof(params[idx[z]][offset+12].c_str());
				float par_rusfPlc    = atof(params[idx[z]][offset+13].c_str());
				float par_mret300    = atof(params[idx[z]][offset+14].c_str());
				float par_mret300lag = atof(params[idx[z]][offset+15].c_str());

				float spar_qutImb     = atof(sparams[idx[z]][offset].c_str());
				float spar_fillImb    = atof(sparams[idx[z]][offset+1].c_str());
				float spar_mret60     = atof(sparams[idx[z]][offset+2].c_str());
				float spar_hilo       = atof(sparams[idx[z]][offset+3].c_str());
				float spar_spxpspx    = atof(sparams[idx[z]][offset+4].c_str());
				float spar_spfpspx    = atof(sparams[idx[z]][offset+5].c_str());
				float spar_lcPlc      = atof(sparams[idx[z]][offset+6].c_str());
				float spar_spfPlc     = atof(sparams[idx[z]][offset+7].c_str());
				float spar_qutImb1    = atof(sparams[idx[z]][offset+8].c_str());
				float spar_qutImb2    = atof(sparams[idx[z]][offset+9].c_str());
				float spar_offset1    = atof(sparams[idx[z]][offset+10].c_str());
				float spar_offset2    = atof(sparams[idx[z]][offset+11].c_str());
				float spar_rusfPspx   = atof(sparams[idx[z]][offset+12].c_str());
				float spar_rusfPlc    = atof(sparams[idx[z]][offset+13].c_str());
				float spar_mret300    = atof(sparams[idx[z]][offset+14].c_str());
				float spar_mret300lag = atof(sparams[idx[z]][offset+15].c_str());

				float sdTob = (spar_qutImb1*qutImb1)
					+ (spar_qutImb2*qutImb2)
					+ (spar_offset1*offset1)
					+ (spar_offset2*offset2);
				sdTob *= sprdc;

				float sidTob = (par_qutImb1*qutImb1)
					+ (par_qutImb2*qutImb2)
					+ (par_offset1*offset1)
					+ (par_offset2*offset2);
				
				float sd =
					(spar_qutImb * qutImb) +
					(spar_fillImb * fillImb) +
					(spar_mret60 * mret60) +
					(spar_hilo * hilo) +
					(spar_mret300 * mret300) +
					(spar_mret300lag * mret300lag);
				sd *= sprdc;

				float sid =
					(par_qutImb * qutImb) +
					(par_fillImb * fillImb) +
					(par_mret60 * mret60) +
					(par_hilo * hilo) +
					(par_mret300 * mret300) +
					(par_mret300lag * mret300lag);

				float beta1m =
					(par_spxpspx * spxpspx) +
					(par_spfpspx * spfpspx) +
					(par_lcPlc * lcPlc) +
					(par_spfPlc * spfPlc) +
					(par_rusfPspx * rusfPspx) +
					(par_rusfPlc * rusfPlc) +
					sprdc * (
						(spar_spxpspx * spxpspx) +
						(spar_spfpspx * spfpspx) +
						(spar_lcPlc * lcPlc) +
						(spar_spfPlc * spfPlc) +
						(spar_rusfPspx * rusfPspx) +
						(spar_rusfPlc * rusfPlc) );

				float total_pred = sd + sid + sdTob + sidTob + beta1m;
				predLin[z] = total_pred;

				/*if ( ts == 300 )
				{
					std::cerr << sym << "\t"
						<< ts << "\t"
						<< total_pred << "\t"
						<< sd << "\t"
						<< sid << "\t"
						<< sdTob << "\t"
						<< sidTob << "\t"
						<< beta1m << std::endl;
				}*/

				/*predLinU[z] = atof(params[idx[z]][offset].c_str())  * treeBoost.dataTest.elemF[4][z];   //qutImb
				predLinU[z] += atof(params[idx[z]][1+offset].c_str()) * treeBoost.dataTest.elemF[29][z]; //fillImb
				predLinU[z] += atof(params[idx[z]][2+offset].c_str()) * treeBoost.dataTest.elemF[5][z];  //mret60
				predLinU[z] += atof(params[idx[z]][3+offset].c_str()) * treeBoost.dataTest.elemF[20][z]; //hilo
				predLinU[z] += atof(params[idx[z]][4+offset].c_str()) * treeBoost.dataTest.elemF[33][z]; //spxpspx
				predLinU[z] += atof(params[idx[z]][5+offset].c_str()) * treeBoost.dataTest.elemF[34][z]; //spfpspx
				predLinU[z] += atof(params[idx[z]][6+offset].c_str()) * treeBoost.dataTest.elemF[51][z]; //lcPlc
				predLinU[z] += atof(params[idx[z]][7+offset].c_str()) * treeBoost.dataTest.elemF[52][z]; //spfPlc
				predLinU[z] += atof(params[idx[z]][8+offset].c_str()) * treeBoost.dataTest.elemF[59][z]; //qutImb1
				predLinU[z] += atof(params[idx[z]][9+offset].c_str()) * treeBoost.dataTest.elemF[60][z]; //qutImb2
				predLinU[z] += atof(params[idx[z]][10+offset].c_str()) * treeBoost.dataTest.elemF[6][z]; //offset1
				predLinU[z] += atof(params[idx[z]][11+offset].c_str()) * treeBoost.dataTest.elemF[61][z]; //offset2
				predLinU[z] += atof(params[idx[z]][12+offset].c_str()) * treeBoost.dataTest.elemF[53][z]; //rusfPspx
				predLinU[z] += atof(params[idx[z]][13+offset].c_str()) * treeBoost.dataTest.elemF[54][z]; //rusfPlc
				predLinU[z] += atof(params[idx[z]][14+offset].c_str()) * treeBoost.dataTest.elemF[7][z]; //mret300
				predLinU[z] += atof(params[idx[z]][15+offset].c_str()) * treeBoost.dataTest.elemF[8][z]; //mret300lag
				*/
				// EXPER
				/*predLinU[z] = atof(params[idx[z]][offset].c_str())     * qutImb;
				predLinU[z] += atof(params[idx[z]][1+offset].c_str())  * fillImb;
				predLinU[z] += atof(params[idx[z]][2+offset].c_str())  * mret60;
				predLinU[z] += atof(params[idx[z]][3+offset].c_str())  * hilo;
				predLinU[z] += atof(params[idx[z]][4+offset].c_str())  * spxpspx;
				predLinU[z] += atof(params[idx[z]][5+offset].c_str())  * spfpspx;
				predLinU[z] += atof(params[idx[z]][6+offset].c_str())  * lcPlc;
				predLinU[z] += atof(params[idx[z]][7+offset].c_str())  * spfPlc;
				predLinU[z] += atof(params[idx[z]][8+offset].c_str())  * qutImb1;
				predLinU[z] += atof(params[idx[z]][9+offset].c_str())  * qutImb2;
				predLinU[z] += atof(params[idx[z]][10+offset].c_str()) * offset1;
				predLinU[z] += atof(params[idx[z]][11+offset].c_str()) * offset2;
				predLinU[z] += atof(params[idx[z]][12+offset].c_str()) * rusfPspx;
				predLinU[z] += atof(params[idx[z]][13+offset].c_str()) * rusfPlc;
				predLinU[z] += atof(params[idx[z]][14+offset].c_str()) * mret300;
				predLinU[z] += atof(params[idx[z]][15+offset].c_str()) * mret300lag;
				float tmpU = predLinU[z];
				*/	
				/*predLinS[z] = atof(sparams[idx[z]][offset].c_str())  * treeBoost.dataTest.elemF[4][z];   //qutImb
				predLinS[z] += atof(sparams[idx[z]][1+offset].c_str()) * treeBoost.dataTest.elemF[29][z]; //fillImb
				predLinS[z] += atof(sparams[idx[z]][2+offset].c_str()) * treeBoost.dataTest.elemF[5][z];  //mret60
				predLinS[z] += atof(sparams[idx[z]][3+offset].c_str()) * treeBoost.dataTest.elemF[20][z]; //hilo
				predLinS[z] += atof(sparams[idx[z]][4+offset].c_str()) * treeBoost.dataTest.elemF[33][z]; //spxpspx
				predLinS[z] += atof(sparams[idx[z]][5+offset].c_str()) * treeBoost.dataTest.elemF[34][z]; //spfpspx
				predLinS[z] += atof(sparams[idx[z]][6+offset].c_str()) * treeBoost.dataTest.elemF[51][z]; //lcPlc
				predLinS[z] += atof(sparams[idx[z]][7+offset].c_str()) * treeBoost.dataTest.elemF[52][z]; //spfPlc
				predLinS[z] += atof(sparams[idx[z]][8+offset].c_str()) * treeBoost.dataTest.elemF[59][z]; //qutImb1
				predLinS[z] += atof(sparams[idx[z]][9+offset].c_str()) * treeBoost.dataTest.elemF[60][z]; //qutImb2
				predLinS[z] += atof(sparams[idx[z]][10+offset].c_str()) * treeBoost.dataTest.elemF[6][z]; //offset1
				predLinS[z] += atof(sparams[idx[z]][11+offset].c_str()) * treeBoost.dataTest.elemF[61][z]; //offset2
				predLinS[z] += atof(sparams[idx[z]][12+offset].c_str()) * treeBoost.dataTest.elemF[53][z]; //rusfPspx
				predLinS[z] += atof(sparams[idx[z]][13+offset].c_str()) * treeBoost.dataTest.elemF[54][z]; //rusfPlc
				predLinS[z] += atof(sparams[idx[z]][14+offset].c_str()) * treeBoost.dataTest.elemF[7][z]; //mret300
				predLinS[z] += atof(sparams[idx[z]][15+offset].c_str()) * treeBoost.dataTest.elemF[8][z]; //mret300lag
				*/
				/*
				// EXPER
				predLinS[z] = atof(sparams[idx[z]][offset].c_str())     * qutImb;
				predLinS[z] += atof(sparams[idx[z]][1+offset].c_str())  * fillImb;
				predLinS[z] += atof(sparams[idx[z]][2+offset].c_str())  * mret60;
				predLinS[z] += atof(sparams[idx[z]][3+offset].c_str())  * hilo;
				predLinS[z] += atof(sparams[idx[z]][4+offset].c_str())  * spxpspx;
				predLinS[z] += atof(sparams[idx[z]][5+offset].c_str())  * spfpspx;
				predLinS[z] += atof(sparams[idx[z]][6+offset].c_str())  * lcPlc;
				predLinS[z] += atof(sparams[idx[z]][7+offset].c_str())  * spfPlc;
				predLinS[z] += atof(sparams[idx[z]][8+offset].c_str())  * qutImb1;
				predLinS[z] += atof(sparams[idx[z]][9+offset].c_str())  * qutImb2;
				predLinS[z] += atof(sparams[idx[z]][10+offset].c_str()) * offset1;
				predLinS[z] += atof(sparams[idx[z]][11+offset].c_str()) * offset2;
				predLinS[z] += atof(sparams[idx[z]][12+offset].c_str()) * rusfPspx;
				predLinS[z] += atof(sparams[idx[z]][13+offset].c_str()) * rusfPlc;
				predLinS[z] += atof(sparams[idx[z]][14+offset].c_str()) * mret300;
				predLinS[z] += atof(sparams[idx[z]][15+offset].c_str()) * mret300lag;
				float tmpS= predLinS[z];

				//float sprdc = min(fabs( treeBoost.dataTest.elemF[1][z] ), 50.); 
				predLinS[z] *= sprdc; 
				tmpS= predLinS[z];

				predLin[z] = predLinU[z] + predLinS[z];
				float tmp = predLin[z];

				if ( fabs(predLin[z] - total_pred) > FLT_MIN )
				{
					std::cerr << "Prediction disagreement: "
						<< sym << " at " << ts 
						<< "    " << predLin[z] << "    " << total_pred
						<< std::endl;
				}*/
			}
// skip this point 
			else
				;

			fsWrite  << predLin[z] << "\t" << treeBoost.dataTest.elemF[58][z] << endl; 

			// at this stage I could stick the predictions into the db and rewrite it
			treeBoost.dataTest.elemF[10][z] = predLin[z];
			treeBoost.dataTest.elemF[9][z] = treeBoost.dataTest.elemF[58][z] - predLin[z];

		}


	// write the databack again 
		string outdir;
		string outDrive = output_drive( Sflags[16] );

		char evfname[BUFFSIZE];

		//string tmpDir = "EL"; // E = Event; L = linear pred added 
		string tmpDir = "EL";   // "EL\\trdbk_events"
		string tstring = string("\\om\\") + treeBoost.dI.market2 + tmpDir + string("\\");
		string omdir =outDrive + string(":\\hfs\\eventBinSigsNew\\") + tstring;

		_mkdir( omdir.c_str() );

		sprintf(evfname,"%ssig%d",omdir.c_str(),tdate);
		outdir = evfname;

		sprintf(evfname,"%s.bin",outdir.c_str());
		string filename = evfname;	
		sprintf(evfname,"%s.txt",outdir.c_str());
		string textFile = evfname;

		ofstream fsWriteEVPure( filename.c_str(), ios::binary );
		ofstream fsWriteTxtEVPure( textFile.c_str() );
	
		writeFileHeaders(&fsWriteEVPure,&fsWriteTxtEVPure); 

		fsWriteEVPure.precision(10);
		fsWriteTxtEVPure.precision(10);

		// do the actual writing 
		vector<vector<string> > predFile;
		rewEventSigBinary(treeBoost.dataTest,&fsWriteEVPure,&fsWriteTxtEVPure,predFile,symFile);

	return; 
}


void modelObj::bin(vector<long> &Sflags)     
{                                     									 				   													 
	char fsigs[BUFFSIZE];
	sprintf(fsigs,"hftreeboostlog%d-%d.txt", Sflags[0],Sflags[11]);
	writeFile wLog(fsigs);
	wLog.startLog("Start Time");

	// declare treeboost obj
	TreeBoost treeBoost(statDir,outDir,numSig,nTrees,treeWt,
		maxNodes,minPtsNode,TREE_MAX_LEVELS,Sflags[11],nthreads, cattar);

	// get the data
	if(model=="opt")
		treeBoost.dI.getOLSParams(olsdir,Sflags);
	treeBoost.getData(oosStartDate,oosEndDate,nFitDays,model,sigDir,Sflags);

	if(treeBoost.dI.totFitPts==0)
		return;

		// sort rows 
	treeBoost.dI.sortDataRows(treeBoost.dataFit, treeBoost.nThreads);
		
//	int nBins = 100;
	int nBins = max(10, Sflags[18]);
	int binSize=  (float(treeBoost.dataFit.cols)/nBins);
	vector<int> binCutPts;
	binCutPts.resize(nBins+1);
	vector<int> binPts;
	binPts.resize(nBins);
	binCutPts[0]=0;
	binCutPts[nBins]=treeBoost.dataFit.cols;
	for(int i=1;i<nBins;i++)
		binCutPts[i]=binCutPts[i-1]+binSize;

	if(binCutPts[nBins-1]>=binCutPts[nBins])
		return;

	MATRIXSHORT bdata;
	bdata.elemF    = fmatcalloc(nBins,treeBoost.nSigs); // nsigs+fulltarget+bmpred+treePred
	bdata.cols     = treeBoost.nSigs;    
	bdata.rows     = nBins;
	bdata.rpartSorts = NULL;  // not needed except by trees 
	bdata.rpartWhich = NULL;
	bdata.target   = NULL;    // if this is not NULL, then it is used in the tree fit;
	bdata.elem     = NULL;    // if this is NULL, use the elemF
	bdata.rowlabel = NULL;	

	// target
	MATRIXSHORT tdata;
	tdata.elemF    = fmatcalloc(nBins,treeBoost.nSigs); // nsigs+fulltarget+bmpred+treePred
	tdata.cols     = treeBoost.nSigs;    
	tdata.rows     = nBins;
	tdata.rpartSorts = NULL;  // not needed except by trees 
	tdata.rpartWhich = NULL;
	tdata.target   = NULL;    // if this is not NULL, then it is used in the tree fit;
	tdata.elem     = NULL;    // if this is NULL, use the elemF
	tdata.rowlabel = NULL;	

	//double fracTOBzero=0;
	//double fracBOOKzero=0;

	int whichBin=0;
	for(int i=0;i<treeBoost.dataFit.cols;i++)
	{
		for(int j=0;j<treeBoost.nSigs;j++)
		{
			bdata.elemF[whichBin][j]+= treeBoost.dataFit.elemF[j][treeBoost.dataFit.rpartSorts[j][i]];
			tdata.elemF[whichBin][j]+= treeBoost.dataFit.elemF[treeBoost.nSigs][treeBoost.dataFit.rpartSorts[j][i]];
		}
		++binPts[whichBin];
		if(i>=binCutPts[whichBin+1])
			++whichBin;		

	}

	for(int j=0;j<treeBoost.nSigs;j++)
		for(int k=0;k<nBins;k++)
		{
			bdata.elemF[k][j]/=binPts[k];
			tdata.elemF[k][j]/=binPts[k];
		}

	
	char fname[BUFFSIZE];
 	sprintf(fname,"%sBinSigs%d%s%s.txt",DEBUG_DIR, oosStartDate,  treeBoost.dI.market.c_str(), model.c_str() );
	fstream fsWrite(fname,ios::out);
	fsWrite.precision(6);

 	sprintf(fname,"%sBinTars%d%s%s.txt",DEBUG_DIR, oosStartDate,  treeBoost.dI.market.c_str(), model.c_str() );
	fstream fsWritet(fname,ios::out);
	fsWritet.precision(6);

	for(int j=0;j<treeBoost.nSigs;j++)
	{
		fsWrite << treeBoost.dI.colLabels[treeBoost.dI.s[j]] << "\t";
		fsWritet << treeBoost.dI.colLabels[treeBoost.dI.s[j]] << "\t";
	}
	fsWrite << endl;	
	fsWritet << endl;

	for(int k=0;k<nBins;k++)
	{
		for(int j=0;j<treeBoost.nSigs;j++)
		{
			fsWrite << bdata.elemF[k][j] << "\t";
			fsWritet << tdata.elemF[k][j] << "\t";
		}
		fsWrite << endl;	
		fsWritet << endl;
	}

	// calc correlations 
	dataObject corStuff(&(treeBoost.dataFit),1); 
	statsObject statsObj;
	statsObj.calcCorTrans(corStuff);
	
 	sprintf(fname,"%sCorSigs%d%s%s.txt",DEBUG_DIR, oosStartDate,  treeBoost.dI.market.c_str(), model.c_str() );
	fstream fsWritec(fname,ios::out);
	fsWritec.precision(6);

	for(int k=0;k<corStuff.nrowsCor;k++)
	{
		for(int j=0;j<corStuff.nrowsCor;j++)
			fsWritec << corStuff.cor[k][j] << "\t";
		fsWritec << endl;	
	}

	fmatfree(bdata.elemF,bdata.rows);
	fmatfree(tdata.elemF,bdata.rows);
	treeBoost.deleteData();
	wLog.writeLog("deleted data");
	return; 
}




// make preds on a specif day to compare with MM
void modelObj::modifyBinFile(vector<long> &Sflags)
 {                                     									 				   													 
	char fout[BUFFSIZE];

	// declare a tree boost object(s) 
	TreeBoost treeBoost(statDir,outDir,numSig,nTrees,treeWt,
		maxNodes,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNumber,nthreads,cattar);

	cout << "Get Data Dirs" << endl;
	treeBoost.dI.getDataDirs(model,sigDir,"treeBoost",marketNumber);

	int nDates=0;
	cout << "Get Test Dates" << endl;
	vector<int> testDates;
	treeBoost.dI.uDate = oosStartDate;	

	treeBoost.dI.getTestDates( oosEndDate);
	nDates=treeBoost.dI.nTestDays;
	testDates.resize(nDates);
	for(int i=0;i<nDates;i++)
		testDates[i]=treeBoost.dI.testDates[i];

	cout << "Start Loop over Test Dates " << endl; 
	for(int u=0;u<nDates;u++)
	{
		cout << "Test Date = " << "\t" << testDates[u] << endl; 
	
		// get data;
		treeBoost.getSignalDataByDate(testDates[u],model,sigDir,Sflags);
	
		// get predictions 
		vector<float> filetarget;
		vector<float> predLin;
		sprintf(fout,"%soos%dbmpred.txt",sigDir.c_str(),testDates[u]);
		vector<vector<string> > predFile;
		//ReadTable(fout,&predFile);
		ReadTable(fout,&predFile,DEFAULT_COMMENTS,DEFAULT_SEPARATORS,DEFAULT_WHITESPACE,1e9);
		
		if ( predFile.empty() )
		{
			std::cout << "warning: no prediction file: " << fout << std::endl;
			continue;
		}
		else if ( predFile.size() == treeBoost.dataAux.cols+1 )
		{
			predLin.resize(treeBoost.dataAux.cols); 
			filetarget.resize(treeBoost.dataAux.cols); 

			for(int w=0; w<treeBoost.dataAux.cols;w++)
			{
				predLin[w] = atof(predFile[w+1][0].c_str()); 
				filetarget[w] = atof(predFile[w+1][1].c_str()); 
				treeBoost.dataAux.elemF[1][w]= predLin[w];

				// calculate the residual target and the prediction
				treeBoost.dataTest.elemF[9][w]= treeBoost.dataTest.elemF[58][w]  - predLin[w];
				treeBoost.dataTest.elemF[10][w]= predLin[w];


				//cout << filetarget[w] << "\t" << treeBoost.dataTest.elemF[58][w] << "\t" << treeBoost.dataTest.elemF[9][w] 
				//	<< "\t" << treeBoost.dataTest.elemF[10][w]<< endl; 
				//if(w%1000 == 0)
				//{
				//	int junk=0;
				//}
			}
		}
		else
		{
			cout << "warning, wrong size for prediction file (modifyBinFile) "
				<< predFile.size() << " vs " << (treeBoost.dataAux.cols+1)
				<< endl;
		}


		// make sure targets are still the same 


		// write the databack again 
		string outdir;
		string outDrive = output_drive( Sflags[16] );
		char evfname[BUFFSIZE];

		//string tmpDir = "EL"; // E = Event; L = linear pred added 
		string tmpDir = "EL\\trdbk_events";
		string tstring = string("\\om\\") + treeBoost.dI.market2 + tmpDir + string("\\");
		string omdir =outDrive + string(":\\hfs\\eventBinSigsNew\\") + tstring;

		_mkdir( omdir.c_str() );

		sprintf(evfname,"%ssig%d",omdir.c_str(),testDates[u]);
		outdir = evfname;

		sprintf(evfname,"%s.bin",outdir.c_str());
		string filename = evfname;	
		sprintf(evfname,"%s.txt",outdir.c_str());
		string textFile = evfname;

		ofstream fsWriteEVPure(filename.c_str(),ios::out|ios::binary);
		ofstream fsWriteTxtEVPure(textFile.c_str(),ios::out);
	
		writeFileHeaders(&fsWriteEVPure,&fsWriteTxtEVPure); 

		fsWriteEVPure.precision(10);
		fsWriteTxtEVPure.precision(10);

		// do the actual writing 
		vector<vector<string> > symFile; 
		rewEventSigBinary(treeBoost.dataTest,&fsWriteEVPure,&fsWriteTxtEVPure,predFile,symFile);

		treeBoost.deleteSignalDataByDate();  
	}

	return; 
}



//// make preds on a specif day to compare with MM
void modelObj::modifyBinFileBuySell(vector<long> &Sflags)
 {                                     									 				   													 
//	char fout[BUFFSIZE];

	// declare a tree boost object(s) 
	TreeBoost treeBoost(statDir,outDir,numSig,nTrees,treeWt,
		maxNodes,TREE_MIN_PTS_NODE,TREE_MAX_LEVELS,modelNumber,nthreads,cattar);

	cout << "Get Data Dirs" << endl;
	treeBoost.dI.getDataDirs(model,sigDir,"treeBoost",marketNumber);

	int nDates=0;
	cout << "Get Test Dates" << endl;
	vector<int> testDates;
	treeBoost.dI.uDate = oosStartDate;	

	treeBoost.dI.getTestDates( oosEndDate);
	nDates=treeBoost.dI.nTestDays;
	testDates.resize(nDates);
	for(int i=0;i<nDates;i++)
		testDates[i]=treeBoost.dI.testDates[i];

	cout << "Start Loop over Test Dates " << endl; 
	for(int u=0;u<nDates;u++)
	{
		cout << "Test Date = " << "\t" << testDates[u] << endl; 
	
		// get data;
		treeBoost.getSignalDataByDate(testDates[u],model,sigDir,Sflags);
	
		// write the databack again 
		string outdir;
		string outDrive = output_drive( Sflags[16] );
		char evfname[BUFFSIZE];

		vector<string> elp;
		elp.push_back("ELPA");
		elp.push_back("ELPB");

		for(int q=0;q<elp.size();q++)
		{
			string tmpDir = elp[q]; // E = Event; L = linear pred added; PA = persistent ask
			string tstring = string("\\om\\") + treeBoost.dI.market2 + tmpDir + string("\\");
			string omdir =outDrive + string(":\\hfs\\eventBinSigsNew\\") + tstring;
			sprintf(evfname,"%ssig%d",omdir.c_str(),testDates[u]);
			outdir = evfname;

			sprintf(evfname,"%s.bin",outdir.c_str());
			string filename = evfname;	
			sprintf(evfname,"%s.txt",outdir.c_str());
			string textFile = evfname;

			ofstream fsWriteEVPure(filename.c_str(),ios::out|ios::binary);
			ofstream fsWriteTxtEVPure(textFile.c_str(),ios::out);
		
			writeFileHeaders(&fsWriteEVPure,&fsWriteTxtEVPure); 

			fsWriteEVPure.precision(10);
			fsWriteTxtEVPure.precision(10);
			// do the actual writing 
			rewEventSigBinaryAPBP(treeBoost.dataTest,&fsWriteEVPure,&fsWriteTxtEVPure,elp[q]);
		}

		treeBoost.deleteSignalDataByDate();  
	}

	return; 
}

