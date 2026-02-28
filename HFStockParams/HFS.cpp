#include "precompile.h"
#include "HFStockParams.h"
//#include "HFTrees.h"
#include <algorithm>
#include <process.h>
#include <list>

using namespace std;


std::string output_drive ( long _n )
{
	std::string c;

	switch ( _n )
	{
		case 0:
			c = "E";
			break;
		case 1:
			c = "F";
			break;
		case 2:
			c = "L";
			break;		
		default:
			c = "E";
			break;
	}

	return ( c );
}


void GetDataFunc(void* args)
{	
	GetDataFuncArgs* rfArgs=(GetDataFuncArgs*)args;
	//char fname[BUFFSIZE];
	//sprintf(fname,"%sBooks%d.txt",DEBUG_DIR,rfArgs->idt);
	//fstream fsWrite(fname,ios::out);

	bool isUS=false;
	bool longISIN=false;
	Exchange ex;

	TickAccessMulti<QuoteInfo> taq;
	TickAccessMulti<TradeInfo> trd;
	TickTobAcc* tta = NULL;

	int tdataidx = -1;
	for(int i=0; i< (*rfArgs->tDSources).size(); i++)
	{
		if(rfArgs->idt >= atof((*rfArgs->tDSources)[i][0].c_str() ))
			tdataidx++;
	}
	if(tdataidx == -1)
		return;

	// Set the data dirs
	string nbboDir, tobDir;
	string nbboDir2;
	string netNbboDir; 

	nbboDir = (*rfArgs->tDSources)[tdataidx][1];
	string bookDir = (*rfArgs->tDSources)[tdataidx][6];  // if there is just one market; ie model < 111

	string etfCompRets = "L:\\\\tickC\\us\\book\\fduRetFact";

	int countETFS=0;
	if(rfArgs->exinfo->model==101 || rfArgs->exinfo->model==115 || rfArgs->exinfo->model==116 || rfArgs->exinfo->model==120)
	{
		nbboDir = "\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\nbbo\\1";
		nbboDir2= "\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\nbbo\\2";
		tobDir =  "\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\tob";
//		tobDir2 = "";

		ex.Set("US");
		//EXPER 
//		tta = new TickTobAcc(tobDir);
		// new 20120530
		tta = new TickTobAcc;
	    tta[0].AddSpecificRoot("C","\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\tob\\C");
	    tta[0].AddSpecificRoot("D","\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\tob\\D");
	    tta[0].AddSpecificRoot("J","\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\tob\\J");
	    tta[0].AddSpecificRoot("N","\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\tob\\N");
	    tta[0].AddSpecificRoot("P","\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\tob\\P");
	    tta[0].AddSpecificRoot("Q","\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\tob\\Q");
	   
		isUS=true;
//		if(tobDir2!="")
//			tta[0].AddRootDirectory(tobDir2); // for US we are splitting up the data dirs 
	}
	else if(rfArgs->exinfo->market2=="J")
	{
		ex.Set("CA");
	}
	else if(rfArgs->exinfo->market2=="L")
	{
		ex.Set("GB");	
		longISIN=true;
	}
	else if(rfArgs->exinfo->market2=="E")
	{
		ex.Set("FR");	
		longISIN=true;
	}
	else if(rfArgs->exinfo->market2.length()==2 && rfArgs->exinfo->market2.substr(0,1)=="E")
	{
		ex.Set(rfArgs->exinfo->country[0]);	
		longISIN=true;
	}
	//else if(rfArgs->exinfo->market2=="F")
	//{
	//	ex.Set("DE");	
	//	longISIN=true;
	//}
	else if(rfArgs->exinfo->market2=="T")
	{
		ex.Set("JP");	
		longISIN=false;
	}
	else if(rfArgs->exinfo->market2=="H")
	{
		ex.Set("HK");	
		longISIN=false;
	}
	else if(rfArgs->exinfo->market2=="S")
	{
		ex.Set("AU");	
		longISIN=false;
	}
	else if(rfArgs->exinfo->market2=="K")
	{
		ex.Set("KR");	
		longISIN=false;
	}
	else if(rfArgs->exinfo->market2=="MJ")
	{
		ex.Set("ZA");	
		longISIN=false;
	}
	else if(rfArgs->exinfo->market2=="G")
	{
		ex.Set("SG");	
		longISIN=false;
	}
	else if(rfArgs->exinfo->market2=="W")
	{
		ex.Set("TW");	
		longISIN=false;
	}
	else if(rfArgs->exinfo->market2=="SS")
	{
		ex.Set("BR");	
		longISIN=false;
	}
	else
		return;

	map<string,TickAccessMulti<QuoteInfo> > taqMap;
	map<string,TickAccessMulti<TradeInfo> > trdMap; 
	map<string,OrderBkAcc<OrderData> > obaMap; 	 // EU; ASIA
	vector<OrderBkAcc<OrderData>> obav; // CA; later US
	vector<string> okEuEcns;
	// introduced with event code

	if( (rfArgs->exinfo->model!=115 && rfArgs->exinfo->model!=116 && rfArgs->exinfo->model!=120) && (rfArgs->exinfo->model==105 || rfArgs->exinfo->model==107 || rfArgs->exinfo->model==109 || rfArgs->exinfo->model >= 112))
	{
		// figure out the indices 
		int nexchanges = (int) rfArgs->exinfo->exchanges.size();
		vector<int> vtdataidx;
		for(int u=0;u<nexchanges;u++)
			vtdataidx.push_back(-1);
		for(int u=0;u<nexchanges;u++)
		{
			for(int v=0;v<rfArgs->tDSources->size();v++)
			{
				int dt = atoi( (*rfArgs->tDSources)[v][0].c_str() );
				if( (*rfArgs->tDSources)[v][5].c_str() == rfArgs->exinfo->exchanges[u] && 
						rfArgs->idt >= dt )
							vtdataidx[u]=v;
			}
			if(vtdataidx[u]==-1)
				cout << "warning - vtdataidx - no data for exchange " << rfArgs->exinfo->exchanges[u] 
			        << "on date " << rfArgs->idt << endl;
		}
		if(rfArgs->exinfo->model==112 || rfArgs->exinfo->model==130)
		{
			taqMap["H"]=TickAccessMulti<QuoteInfo>();
			taqMap["H"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			trdMap["H"]=TickAccessMulti<TradeInfo>();
			trdMap["H"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);	
			obaMap["H"]=OrderBkAcc<OrderData>();
			obaMap["H"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);
		}
		else if(rfArgs->exinfo->model==113)
		{
			taqMap["S"]=TickAccessMulti<QuoteInfo>();
			taqMap["S"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			trdMap["S"]=TickAccessMulti<TradeInfo>();
			trdMap["S"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);	
			obaMap["S"]=OrderBkAcc<OrderData>();
			obaMap["S"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);
//			bookDescriptionVect.push_back(pair<char,string>('S',(*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ));
		}
		else if(rfArgs->exinfo->model==114)
		{
			taqMap["K"]=TickAccessMulti<QuoteInfo>();
			taqMap["K"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			trdMap["K"]=TickAccessMulti<TradeInfo>();
			trdMap["K"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);	
			obaMap["K"]=OrderBkAcc<OrderData>();
			obaMap["K"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);

			taqMap["Q"]=TickAccessMulti<QuoteInfo>();
			taqMap["Q"].AddRoot( (*rfArgs->tDSources)[vtdataidx[1]][1].c_str() ,longISIN);
			trdMap["Q"]=TickAccessMulti<TradeInfo>();
			trdMap["Q"].AddRoot( (*rfArgs->tDSources)[vtdataidx[1]][1].c_str() ,longISIN);	
			obaMap["Q"]=OrderBkAcc<OrderData>();
			obaMap["Q"].AddRoot( (*rfArgs->tDSources)[vtdataidx[1]][6].c_str() ,longISIN);
		}
		else if(rfArgs->exinfo->model==105)
		{
			nbboDir = (*rfArgs->tDSources)[vtdataidx[0]][1];
			tobDir = (*rfArgs->tDSources)[vtdataidx[0]][7];	
			tobDir = tobDir.substr(0,tobDir.size()-1);

			if(rfArgs->research == 77) // net book 
			{
				netNbboDir  = "L:\\tickNet\\ca\\net\\nbbo\\";
				tobDir =  "L:\\tickNet\\ca\\net\\bk\\";
			}

			tta = new TickTobAcc(tobDir);

			int nOKBooks=0; // tsx 
			for(int s=0;s<vtdataidx.size();s++)
				if(vtdataidx[s]>=0)
					nOKBooks++;

			obav.resize(nOKBooks);
			if(rfArgs->research != 77) // full book
			{
			//	for(int s=0;s<vtdataidx.size();s++)
			//		if(vtdataidx[s]>=0)
			//			obav[s].Init((*rfArgs->tDSources)[vtdataidx[s]][6].c_str() ,longISIN);
				int ut=0; // changed this on 4/5/2011 because it seems the old loop could run out of bounds
				for(int s=0;s<vtdataidx.size();s++)
					if(vtdataidx[s]>=0)
					{					
						obav[ut].Init((*rfArgs->tDSources)[vtdataidx[s]][6].c_str() ,longISIN);
						++ut;
					}
			}
			else  // net book 
			{
				int ut=0;
				for(int s=0;s<vtdataidx.size();s++)
					if(vtdataidx[s]>=0)
					{
						string tdir = 	string("L:\\tickNet\\ca\\net\\bk\\") + 	(*rfArgs->tDSources)[vtdataidx[s]][5].c_str();		
						obav[ut].Init(tdir ,longISIN);
						++ut;
					}
			}

		}
		else if(rfArgs->exinfo->model==107)
		{	
			tta = new TickTobAcc("",true,true,LSE_OPEN_MSECS,LSE_CLOSE_MSECS);

			taqMap["A"]=TickAccessMulti<QuoteInfo>();
			taqMap["A"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			tta->AddSpecificRoot("A",(*rfArgs->tDSources)[vtdataidx[0]][7].c_str(),true);
			taqMap["B"]=TickAccessMulti<QuoteInfo>();
			taqMap["B"].AddRoot( (*rfArgs->tDSources)[vtdataidx[1]][1].c_str() ,longISIN);
			tta->AddSpecificRoot("B",(*rfArgs->tDSources)[vtdataidx[1]][7].c_str(),true);
			taqMap["I"]=TickAccessMulti<QuoteInfo>();
			taqMap["I"].AddRoot( (*rfArgs->tDSources)[vtdataidx[2]][1].c_str() ,longISIN);
			tta->AddSpecificRoot("I",(*rfArgs->tDSources)[vtdataidx[2]][7].c_str(),true);
			taqMap["P"]=TickAccessMulti<QuoteInfo>();
			taqMap["P"].AddRoot( (*rfArgs->tDSources)[vtdataidx[3]][1].c_str() ,longISIN);
			tta->AddSpecificRoot("P",(*rfArgs->tDSources)[vtdataidx[3]][7].c_str(),true);
			taqMap["F"]=TickAccessMulti<QuoteInfo>();
			taqMap["F"].AddRoot( (*rfArgs->tDSources)[vtdataidx[4]][1].c_str() ,longISIN);
			tta->AddSpecificRoot("F",(*rfArgs->tDSources)[vtdataidx[4]][7].c_str(),true);

			taqMap["Z"]=TickAccessMulti<QuoteInfo>();
			taqMap["X"]=TickAccessMulti<QuoteInfo>();
			taqMap["C"]=TickAccessMulti<QuoteInfo>();
			taqMap["W"]=TickAccessMulti<QuoteInfo>();
			taqMap["Y"]=TickAccessMulti<QuoteInfo>();
			taqMap["M"]=TickAccessMulti<QuoteInfo>();
			taqMap["D"]=TickAccessMulti<QuoteInfo>();
			taqMap["O"]=TickAccessMulti<QuoteInfo>();

			taqMap["Z"].AddRoot( (*rfArgs->tDSources)[vtdataidx[5]][1].c_str() ,longISIN);
			taqMap["X"].AddRoot( (*rfArgs->tDSources)[vtdataidx[6]][1].c_str() ,longISIN);
			taqMap["C"].AddRoot( (*rfArgs->tDSources)[vtdataidx[7]][1].c_str() ,longISIN);
			taqMap["W"].AddRoot( (*rfArgs->tDSources)[vtdataidx[8]][1].c_str() ,longISIN);
			taqMap["Y"].AddRoot( (*rfArgs->tDSources)[vtdataidx[9]][1].c_str() ,longISIN);
			taqMap["M"].AddRoot( (*rfArgs->tDSources)[vtdataidx[10]][1].c_str() ,longISIN);
			taqMap["D"].AddRoot( (*rfArgs->tDSources)[vtdataidx[11]][1].c_str() ,longISIN);
			taqMap["O"].AddRoot( (*rfArgs->tDSources)[vtdataidx[12]][1].c_str() ,longISIN);

			tta->AddSpecificRoot("Z",(*rfArgs->tDSources)[vtdataidx[5]][7].c_str(),true);
			tta->AddSpecificRoot("X",(*rfArgs->tDSources)[vtdataidx[6]][7].c_str(),true);
			tta->AddSpecificRoot("C",(*rfArgs->tDSources)[vtdataidx[7]][7].c_str(),true);
			tta->AddSpecificRoot("W",(*rfArgs->tDSources)[vtdataidx[8]][7].c_str(),true);
			tta->AddSpecificRoot("Y",(*rfArgs->tDSources)[vtdataidx[9]][7].c_str(),true);
			tta->AddSpecificRoot("M",(*rfArgs->tDSources)[vtdataidx[10]][7].c_str(),true);
			tta->AddSpecificRoot("D",(*rfArgs->tDSources)[vtdataidx[11]][7].c_str(),true);
			tta->AddSpecificRoot("O",(*rfArgs->tDSources)[vtdataidx[12]][7].c_str(),true);

			trdMap["A"]=TickAccessMulti<TradeInfo>();
			trdMap["A"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			trdMap["B"]=TickAccessMulti<TradeInfo>();
			trdMap["B"].AddRoot( (*rfArgs->tDSources)[vtdataidx[1]][1].c_str() ,longISIN);
			trdMap["I"]=TickAccessMulti<TradeInfo>();
			trdMap["I"].AddRoot( (*rfArgs->tDSources)[vtdataidx[2]][1].c_str() ,longISIN);
			trdMap["P"]=TickAccessMulti<TradeInfo>();
			trdMap["P"].AddRoot( (*rfArgs->tDSources)[vtdataidx[3]][1].c_str() ,longISIN);
			trdMap["F"]=TickAccessMulti<TradeInfo>();
			trdMap["F"].AddRoot( (*rfArgs->tDSources)[vtdataidx[4]][1].c_str() ,longISIN);

			trdMap["Z"]=TickAccessMulti<TradeInfo>();
			trdMap["X"]=TickAccessMulti<TradeInfo>();
			trdMap["C"]=TickAccessMulti<TradeInfo>();
			trdMap["W"]=TickAccessMulti<TradeInfo>();
			trdMap["Y"]=TickAccessMulti<TradeInfo>();
			trdMap["Z"].AddRoot( (*rfArgs->tDSources)[vtdataidx[5]][1].c_str() ,longISIN);
			trdMap["X"].AddRoot( (*rfArgs->tDSources)[vtdataidx[6]][1].c_str() ,longISIN);
			trdMap["C"].AddRoot( (*rfArgs->tDSources)[vtdataidx[7]][1].c_str() ,longISIN);
			trdMap["W"].AddRoot( (*rfArgs->tDSources)[vtdataidx[8]][1].c_str() ,longISIN);
			trdMap["Y"].AddRoot( (*rfArgs->tDSources)[vtdataidx[9]][1].c_str() ,longISIN);
			trdMap["M"]=TickAccessMulti<TradeInfo>();
			trdMap["D"]=TickAccessMulti<TradeInfo>();
			trdMap["O"]=TickAccessMulti<TradeInfo>();
			trdMap["M"].AddRoot( (*rfArgs->tDSources)[vtdataidx[10]][1].c_str() ,longISIN);
			trdMap["D"].AddRoot( (*rfArgs->tDSources)[vtdataidx[11]][1].c_str() ,longISIN);
			trdMap["O"].AddRoot( (*rfArgs->tDSources)[vtdataidx[12]][1].c_str() ,longISIN);

			obaMap["A"]=OrderBkAcc<OrderData>();
			obaMap["A"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);
			obaMap["B"]=OrderBkAcc<OrderData>();
			obaMap["B"].AddRoot( (*rfArgs->tDSources)[vtdataidx[1]][6].c_str() ,longISIN);
			obaMap["I"]=OrderBkAcc<OrderData>();
			obaMap["I"].AddRoot( (*rfArgs->tDSources)[vtdataidx[2]][6].c_str() ,longISIN);
			obaMap["P"]=OrderBkAcc<OrderData>();
			obaMap["P"].AddRoot( (*rfArgs->tDSources)[vtdataidx[3]][6].c_str() ,longISIN);
			obaMap["F"]=OrderBkAcc<OrderData>();
			obaMap["F"].AddRoot( (*rfArgs->tDSources)[vtdataidx[4]][6].c_str() ,longISIN);

			obaMap["Z"]=OrderBkAcc<OrderData>();
			obaMap["X"]=OrderBkAcc<OrderData>();
			obaMap["C"]=OrderBkAcc<OrderData>();
			obaMap["W"]=OrderBkAcc<OrderData>();
			obaMap["Y"]=OrderBkAcc<OrderData>();
			obaMap["Z"].AddRoot( (*rfArgs->tDSources)[vtdataidx[5]][6].c_str() ,longISIN);
			obaMap["X"].AddRoot( (*rfArgs->tDSources)[vtdataidx[6]][6].c_str() ,longISIN);
			obaMap["C"].AddRoot( (*rfArgs->tDSources)[vtdataidx[7]][6].c_str() ,longISIN);
			obaMap["W"].AddRoot( (*rfArgs->tDSources)[vtdataidx[8]][6].c_str() ,longISIN);
			obaMap["Y"].AddRoot( (*rfArgs->tDSources)[vtdataidx[9]][6].c_str() ,longISIN);
			obaMap["M"]=OrderBkAcc<OrderData>();
			obaMap["D"]=OrderBkAcc<OrderData>();
			obaMap["O"]=OrderBkAcc<OrderData>();
			obaMap["M"].AddRoot( (*rfArgs->tDSources)[vtdataidx[10]][6].c_str() ,longISIN);
			obaMap["D"].AddRoot( (*rfArgs->tDSources)[vtdataidx[11]][6].c_str() ,longISIN);
			obaMap["O"].AddRoot( (*rfArgs->tDSources)[vtdataidx[12]][6].c_str() ,longISIN);

			taqMap["L"]=TickAccessMulti<QuoteInfo>();
			taqMap["L"].AddRoot( (*rfArgs->tDSources)[vtdataidx[13]][1].c_str() ,longISIN);
			trdMap["L"]=TickAccessMulti<TradeInfo>();
			trdMap["L"].AddRoot( (*rfArgs->tDSources)[vtdataidx[13]][1].c_str() ,longISIN);
			obaMap["L"]=OrderBkAcc<OrderData>();
			obaMap["L"].AddRoot( (*rfArgs->tDSources)[vtdataidx[13]][6].c_str() ,longISIN);
			tta->AddSpecificRoot("L",(*rfArgs->tDSources)[vtdataidx[13]][7].c_str(),true);

			// ECN data 
			// check if ecn data is OK
			int hOK = 0; // chi-x
			int tOK = 0; // turq 
			int gOK = 0; // bats 
			map<string,int>::const_iterator iteru;
			iteru = rfArgs->tickDataOKmap->find("H");
			if(iteru != rfArgs->tickDataOKmap->end() )
				hOK = atoi((*rfArgs->tickDataOK)[iteru->second][2].c_str());
			iteru = rfArgs->tickDataOKmap->find("T");
			if(iteru != rfArgs->tickDataOKmap->end() )
				tOK = atoi((*rfArgs->tickDataOK)[iteru->second][2].c_str());
			iteru = rfArgs->tickDataOKmap->find("G");
			if(iteru != rfArgs->tickDataOKmap->end() )
				gOK = atoi((*rfArgs->tickDataOK)[iteru->second][2].c_str());

			if(hOK)
			{
				okEuEcns.push_back("H");

				string bdir = (*rfArgs->tDSources)[vtdataidx[14]][6].c_str();
				string tobdir = (*rfArgs->tDSources)[vtdataidx[14]][7].c_str();

				obaMap["H"]=OrderBkAcc<OrderData>();
				obaMap["H"].AddRoot( bdir.c_str() ,longISIN);
				tta->AddSpecificRoot("H",tobdir.c_str(),true);
			}
			if(tOK)	
			{
				okEuEcns.push_back("T");

				string bdir = (*rfArgs->tDSources)[vtdataidx[15]][6].c_str();
				string tobdir = (*rfArgs->tDSources)[vtdataidx[15]][7].c_str();

				obaMap["T"]=OrderBkAcc<OrderData>();
				obaMap["T"].AddRoot( bdir.c_str() ,longISIN);
				tta->AddSpecificRoot("T",tobdir.c_str(),true);
			}
			if(gOK)	
			{
				okEuEcns.push_back("G");

				string bdir = (*rfArgs->tDSources)[vtdataidx[16]][6].c_str();
				string tobdir = (*rfArgs->tDSources)[vtdataidx[16]][7].c_str();

				obaMap["G"]=OrderBkAcc<OrderData>();
				obaMap["G"].AddRoot( bdir.c_str() ,longISIN);
				tta->AddSpecificRoot("G",tobdir.c_str(),true);
			}
		}
		else if(rfArgs->exinfo->model==109)
		{	
			tta = new TickTobAcc("",true,true,LSE_OPEN_MSECS,LSE_CLOSE_MSECS);
			string mkt=rfArgs->exinfo->market;

			taqMap[mkt]=TickAccessMulti<QuoteInfo>();
			taqMap[mkt].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			tta->AddSpecificRoot(mkt,(*rfArgs->tDSources)[vtdataidx[0]][7].c_str(),true);
		
			trdMap[mkt]=TickAccessMulti<TradeInfo>();
			trdMap[mkt].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			
			obaMap[mkt]=OrderBkAcc<OrderData>();
			obaMap[mkt].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);
	
			// Check if ecn data is OK
			int hOK = 0;
			int tOK = 0;
			map<string,int>::const_iterator iteru;
			iteru = rfArgs->tickDataOKmap->find("H");
			if(iteru != rfArgs->tickDataOKmap->end() )
				hOK = atoi((*rfArgs->tickDataOK)[iteru->second][2].c_str());
			iteru = rfArgs->tickDataOKmap->find("T");
			if(iteru != rfArgs->tickDataOKmap->end() )
				tOK = atoi((*rfArgs->tickDataOK)[iteru->second][2].c_str());

			if(hOK)
			{
				okEuEcns.push_back("H");

				string bdir = (*rfArgs->tDSources)[vtdataidx[1]][6].c_str();
				string tobdir = (*rfArgs->tDSources)[vtdataidx[1]][7].c_str();

				obaMap["H"]=OrderBkAcc<OrderData>();
				obaMap["H"].AddRoot( bdir.c_str() ,longISIN);
				tta->AddSpecificRoot("H",tobdir.c_str(),true);
			}
			if(tOK)	
			{
				okEuEcns.push_back("T");

				string bdir = (*rfArgs->tDSources)[vtdataidx[2]][6].c_str();
				string tobdir = (*rfArgs->tDSources)[vtdataidx[2]][7].c_str();

				obaMap["T"]=OrderBkAcc<OrderData>();
				obaMap["T"].AddRoot( bdir.c_str() ,longISIN);
				tta->AddSpecificRoot("T",tobdir.c_str(),true);
			}
		}
		else if(rfArgs->exinfo->model==117)
		{
			taqMap["J"]=TickAccessMulti<QuoteInfo>();
			taqMap["J"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			trdMap["J"]=TickAccessMulti<TradeInfo>();
			trdMap["J"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);	
			obaMap["J"]=OrderBkAcc<OrderData>();
			obaMap["J"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);
		}
		else if(rfArgs->exinfo->model==118)
		{
			taqMap["G"]=TickAccessMulti<QuoteInfo>();
			taqMap["G"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			trdMap["G"]=TickAccessMulti<TradeInfo>();
			trdMap["G"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);	
			obaMap["G"]=OrderBkAcc<OrderData>();
			obaMap["G"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);
		}
		else if(rfArgs->exinfo->model==119)
		{
			taqMap["W"]=TickAccessMulti<QuoteInfo>();
			taqMap["W"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			trdMap["W"]=TickAccessMulti<TradeInfo>();
			trdMap["W"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);	
			obaMap["W"]=OrderBkAcc<OrderData>();
			obaMap["W"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);
		}
		else if(rfArgs->exinfo->model==121)
		{
			taqMap["S"]=TickAccessMulti<QuoteInfo>();
			taqMap["S"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);
			trdMap["S"]=TickAccessMulti<TradeInfo>();
			trdMap["S"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][1].c_str() ,longISIN);	
			obaMap["S"]=OrderBkAcc<OrderData>();
			obaMap["S"].AddRoot( (*rfArgs->tDSources)[vtdataidx[0]][6].c_str() ,longISIN);
		}
	}

	if(rfArgs->research == 77) // net book 
		taq.AddRoot(netNbboDir,longISIN); 
	else
		taq.AddRoot(nbboDir,longISIN); 
	if(rfArgs->exinfo->model==101 || rfArgs->exinfo->model==115 || rfArgs->exinfo->model==116 || rfArgs->exinfo->model==120)
	{
		taq.AddRoot(nbboDir2,longISIN); 
		trd.AddRoot(nbboDir2,longISIN); 
	}
	trd.AddRoot(nbboDir,longISIN);
	// only applies to non US markets 
	OrderBkAcc<OrderData> oba(bookDir,longISIN);

// FOR THE US
	  string usbookdir = "\\\\smrc-ltc-mrct50\\gf0\\book_us\\"; // 20120117

	  string nysebookdir = "nysebook\\";
	  if(rfArgs->idt >= 20080602)
			nysebookdir = "nyseultrabook\\";

     int nUSDirs=20;
//	 int nUSBooks=5;
//EXPER 
int nUSBooks=6;
	 //vector<string> dirNum; 
	 //dirNum.resize(nUSDirs); 
	 //dirNum[0]="1"; dirNum[1]="2"; dirNum[2]="3"; dirNum[3]="4"; dirNum[4]="5"; 
	 //dirNum[5]="6"; dirNum[6]="7"; dirNum[7]="8"; dirNum[8]="9"; dirNum[9]="10"; 
	 //dirNum[10]="11"; dirNum[11]="12"; dirNum[12]="13"; dirNum[13]="14"; dirNum[14]="15"; 
	 //dirNum[15]="16"; dirNum[16]="17"; dirNum[17]="18"; dirNum[18]="19"; dirNum[19]="20"; 
	 vector<string> dirName; 
	 dirName.resize(nUSBooks); 
	 dirName[0]="inetbook\\"; 
	 dirName[1]="arcabook\\"; 
	 dirName[2]=nysebookdir; 
	 dirName[3]="batsbook\\"; 
	 dirName[4]="edgx\\"; 
	 dirName[5]="edga\\";

	/*	  map<char,string> bookRoots;
		  bookRoots['C']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\batsbook";
		  bookRoots['D']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\edgx";
		  bookRoots['J']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\edga";
		  bookRoots['N']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\nyseultrabook";
		  bookRoots['P']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\arcabook";
		  bookRoots['Q']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\inetbook";

		  for(map<char,string>::iterator it=bookRoots.begin();it!=bookRoots.end();++it)
		  {     vector<string> bkDirs=FindAllSubdirs(it->second);
				for(unsigned u=0;u<bkDirs.size();++u)
					  tp.AddBookRoot(it->first,bkDirs[u]);
		  }*/


	 if((rfArgs->exinfo->model==101 || rfArgs->exinfo->model==115 || rfArgs->exinfo->model==116 || rfArgs->exinfo->model==120) ) 
	  {
			obav.resize(nUSBooks);
			for(int s=0;s<nUSBooks;s++)
			{
				vector<string> bkDirs=FindAllSubdirs(usbookdir + dirName[s]);
				if(bkDirs.size()>0)
				{	
					obav[s].Init(bkDirs[0]);
					for(int b=1;b<bkDirs.size();b++)
					{
						obav[s].AddRoot(bkDirs[b]);
					}
					//obav[s].Init(usbookdir + dirName[s] + dirNum[0],longISIN);
					//for(int b=1;b<nUSDirs;b++)
					//{
					//	obav[s].AddRoot(usbookdir + dirName[s] + dirNum[b]);
					//}
				}
			}
	  }

	QuoteBinInfo *quotes=NULL;
	int nQuotes=0, nTrades=0;
	TradeBinInfo *trades=NULL;

	// do euro fx 
	float chf=1;
	float dkk=1;
	float nok=1;
	float sek=1;
	float gbp=1;
	int fxOK=0;
	if((rfArgs->exinfo->model == 107) && (*rfArgs->fxRate).size() == 6 && doFX) 
	{
		float eu=(float)atof((*rfArgs->fxRate)[5][2].c_str());
		chf=(float)atof((*rfArgs->fxRate)[4][2].c_str());
		dkk=(float)atof((*rfArgs->fxRate)[1][2].c_str());
		nok=(float)atof((*rfArgs->fxRate)[2][2].c_str());
		sek=(float)atof((*rfArgs->fxRate)[3][2].c_str());
		gbp=100*(float)atof((*rfArgs->fxRate)[0][2].c_str());
		if(eu>0 && chf>0 && dkk>0 && nok>0 && sek>0 && gbp>0)
		{
			fxOK=1;
			chf=eu/chf;
			dkk=eu/dkk;
			nok=eu/nok;
			sek=eu/sek;
			gbp=eu/gbp;
		}	
	}

 	for(map<string,int>::const_iterator itIdx=rfArgs->itStart;itIdx!=rfArgs->itEnd;++itIdx)	
	{
		int i = itIdx->second; 
		int idx = -1;
		map<string,int>::const_iterator iteru = rfArgs->todaysUidMap->find( rfArgs->sig[i].uid );
		if(iteru != rfArgs->todaysUidMap->end() )
			idx = iteru->second;
		else
			continue;

		//if(rfArgs->sig[i].ticker == "S" || 
		//	rfArgs->sig[i].ticker == "PFE" || 
		//	rfArgs->sig[i].ticker == "MS" ||
		//	rfArgs->sig[i].ticker == "MGM"
		//	)
		//{
		//	int test=0;
		//}

		SigC & sig = rfArgs->sig[i];
		std::string symbol = sig.ticker;

		sig.avgdlyvolume = (float)atof((*rfArgs->stchar)[idx][1].c_str());  //
		sig.avdlyvolat = (float)(BASIS_PTS * atof((*rfArgs->stchar)[idx][2].c_str()));  //
		sig.adjprevclose = (float) atof((*rfArgs->stchar)[idx][3].c_str());  //
		sig.inUnivStChar = atoi((*rfArgs->stchar)[idx][4].c_str());
		sig.inUniv = rfArgs->sig[i].inUnivStChar;
		sig.medSprd = (float) atof((*rfArgs->stchar)[idx][5].c_str());  //
		sig.prevDayVolume = (float)atof((*rfArgs->stchar)[idx][8].c_str());
		sig.prevDayVolat = (float)(BASIS_PTS * atof((*rfArgs->stchar)[idx][9].c_str()));

		// EXPER -- TODO: load med_nquotes and med_ntrades
		sig.medNtrades = atof((*rfArgs->stchar)[idx][13].c_str());
		sig.medNquotes = atof((*rfArgs->stchar)[idx][14].c_str());

		// EXPER -- Get some signals from the hfUniverse database instead of stockcharacteristics.
		if ( rfArgs->exinfo->model == 120 && !rfArgs->stockinfoMap->empty() )
		{
			StockInfoMap::const_iterator si = rfArgs->stockinfoMap->find(symbol);

			if ( si != rfArgs->stockinfoMap->end() )
			{
				const StockInfo & s = si->second;
				sig.avdlyvolat = s.medVolatility;
				sig.avgdlyvolume = s.medVolume;
				sig.adjprevclose = s.prevClose;
				sig.medSprd = s.medMedSprd;
			}
		}

		// for europe, canada
//		sig.ticker = (*rfArgs->stchar)[idx][11].c_str();   // 20080204
		sig.exchangeChar = (*rfArgs->stchar)[idx][10].c_str();   // 20080109

		// for europe and asia
		if(rfArgs->sig[i].usePrimExTicker)
			rfArgs->sig[i].primExTicker = rfArgs->sig[i].exchangeChar + string(":") + rfArgs->sig[i].ticker;
		else
			rfArgs->sig[i].primExTicker = rfArgs->sig[i].ticker;
	
		// set FX rate 
		if((rfArgs->exinfo->model == 107) && doFX) 
		{
			if(fxOK != 1)
				continue;

			if(rfArgs->sig[i].exchangeChar == "Z" || rfArgs->sig[i].exchangeChar == "X")
				rfArgs->sig[i].fxRate = chf;
			else if(rfArgs->sig[i].exchangeChar == "C")
				rfArgs->sig[i].fxRate = dkk;
			else if(rfArgs->sig[i].exchangeChar == "O")
				rfArgs->sig[i].fxRate = nok;
			else if(rfArgs->sig[i].exchangeChar == "W")
				rfArgs->sig[i].fxRate = sek;
			else if(rfArgs->sig[i].exchangeChar == "L")
				rfArgs->sig[i].fxRate = gbp;
		}

		if(rfArgs->exinfo->model==101)
		{
			if(rfArgs->sig[i].exchangeChar != "Q")
				rfArgs->sig[i].exchange = 1.;
			rfArgs->sig[i].secType = (*rfArgs->stchar)[idx][12].c_str();  // 20080204
			if(rfArgs->sig[i].secType == "F")
				rfArgs->sig[i].isSecTypeF = 1.;
	
			// have two defs of inUniv: inUniv means in the fit universe; inUnivStChar means that inUniverse = 1 in stchar
			if(rfArgs->sig[i].adjprevclose > .5 && 
				rfArgs->sig[i].adjprevclose*rfArgs->sig[i].avgdlyvolume > 60000 &&
//				rfArgs->sig[i].avdlyvolat > .005 &&  // changed this 20101027
				rfArgs->sig[i].avdlyvolat > 50 &&
				rfArgs->sig[i].adjprevclose < 900 && 
				rfArgs->sig[i].medSprd >= .00008 &&
				rfArgs->sig[i].medSprd <.04 && 
				rfArgs->sig[i].secType != "P" &&
				rfArgs->sig[i].secType != "F" && 
				rfArgs->sig[i].secType != "X"
				) 
					rfArgs->sig[i].inUniv = 1;
			else                             
				rfArgs->sig[i].inUniv = 0;  
		}
		else if(rfArgs->exinfo->model==115 )
		{
			if(rfArgs->sig[i].exchangeChar != "Q")
				rfArgs->sig[i].exchange = 1.;
			rfArgs->sig[i].secType = (*rfArgs->stchar)[idx][12].c_str();  // 20080204
			if(rfArgs->sig[i].secType == "F")
				rfArgs->sig[i].isSecTypeF = 1.;

		}
		else if(rfArgs->exinfo->model==116)
		{
			if(rfArgs->sig[i].exchangeChar != "Q")
				rfArgs->sig[i].exchange = 1.;
			rfArgs->sig[i].secType = (*rfArgs->stchar)[idx][12].c_str();  // 20080204
			if(rfArgs->sig[i].secType == "F")
				rfArgs->sig[i].isSecTypeF = 1.;
		
// have two defs of inUniv: inUniv means in the fit universe; inUnivStChar means that inUniverse = 1 in stchar
			if(rfArgs->sig[i].adjprevclose > .5 && 
				(rfArgs->sig[i].adjprevclose*rfArgs->sig[i].avgdlyvolume > 60000 ) &&
//				rfArgs->sig[i].avdlyvolat > .005 &&
				rfArgs->sig[i].avdlyvolat > 50 &&
				rfArgs->sig[i].adjprevclose < 900 && 
				rfArgs->sig[i].medSprd >= .00008 &&
				rfArgs->sig[i].medSprd <.04 && 
				rfArgs->sig[i].secType == "P" 
				) 
					rfArgs->sig[i].inUniv = 1;
			else                             
				rfArgs->sig[i].inUniv = 0;  
		}
		else if(rfArgs->exinfo->model==120)
		{
			if(rfArgs->sig[i].exchangeChar != "Q")
				rfArgs->sig[i].exchange = 1.;
			rfArgs->sig[i].secType = (*rfArgs->stchar)[idx][12].c_str();  // 20080204
			if(rfArgs->sig[i].secType == "F")
				rfArgs->sig[i].isSecTypeF = 1.;
	
			// have two defs of inUniv: inUniv means in the fit universe; inUnivStChar means that inUniverse = 1 in stchar
			if(rfArgs->sig[i].adjprevclose > .5 && 
				rfArgs->sig[i].adjprevclose*rfArgs->sig[i].avgdlyvolume > 60000 &&
//				rfArgs->sig[i].avdlyvolat > .005 &&  // changed this 20101027
				
				rfArgs->sig[i].avgdlyvolume > rfArgs->USHighVolumeCutoff && 

				rfArgs->sig[i].avdlyvolat > 50 &&
				rfArgs->sig[i].adjprevclose < 900 && 
				rfArgs->sig[i].medSprd >= .00008 &&
				rfArgs->sig[i].medSprd <.04 && 
				rfArgs->sig[i].secType != "P" &&
				rfArgs->sig[i].secType != "F" && 
				rfArgs->sig[i].secType != "X"
				) 
					rfArgs->sig[i].inUniv = 1;
			else                             
				rfArgs->sig[i].inUniv = 0;  
			
//			if(rfArgs->sig[i].exchangeChar != "Q")
//				rfArgs->sig[i].exchange = 1.;
//			rfArgs->sig[i].secType = (*rfArgs->stchar)[idx][12].c_str();  // 20080204
//			if(rfArgs->sig[i].secType == "F")
//				rfArgs->sig[i].isSecTypeF = 1.;
//		
//// have two defs of inUniv: inUniv means in the fit universe; inUnivStChar means that inUniverse = 1 in stchar
//			if(rfArgs->sig[i].adjprevclose > .5 && 
//				(rfArgs->sig[i].adjprevclose*rfArgs->sig[i].avgdlyvolume > 60000 ) &&
////				rfArgs->sig[i].avdlyvolat > .005 &&
//				rfArgs->sig[i].avdlyvolat > 50 &&
//				rfArgs->sig[i].adjprevclose < 900 && 
//				rfArgs->sig[i].medSprd >= .00008 &&
//				rfArgs->sig[i].medSprd <.04 && 
//				rfArgs->sig[i].secType == "X" 
//				) 
//					rfArgs->sig[i].inUniv = 1;
//			else                             
//				rfArgs->sig[i].inUniv = 0;  
		}
		else if(rfArgs->exinfo->model==130)
		{
			rfArgs->sig[i].secType = rfArgs->sig[i].uid.substr(2,1);
			if(rfArgs->sig[i].adjprevclose >= .1 && 
				rfArgs->sig[i].adjprevclose*rfArgs->sig[i].avgdlyvolume > 50000 &&
				rfArgs->sig[i].avdlyvolat > .0 &&
				rfArgs->sig[i].medSprd <.03 && 
				rfArgs->sig[i].secType == "W" 
				)  
					rfArgs->sig[i].inUniv = 1;
			else                             
				rfArgs->sig[i].inUniv = 0;  
		}	


		// adjust the prev day close and adjust the previous day hi and lo
		double adj1=1;
		int tvalid = 1;
		float currentClose=0;
		{
			map<string,int>::const_iterator iterAdj = rfArgs->stCharHLAdjTm0Map->find(rfArgs->sig[i].uid);
 			if(iterAdj != rfArgs->stCharHLAdjTm0Map->end() )
			{
				adj1 = atof((*rfArgs->stCharHLAdjTm0)[iterAdj->second][1].c_str() );
				currentClose = atof((*rfArgs->stCharHLAdjTm0)[iterAdj->second][2].c_str() );

				if(rfArgs->exinfo->model == 107 || rfArgs->exinfo->model == 109 || rfArgs->exinfo->model == 117 || rfArgs->exinfo->model == 118 || rfArgs->exinfo->model == 119)
					tvalid = atoi((*rfArgs->stCharHLAdjTm0)[iterAdj->second][6].c_str() );
			//cout << rfArgs->sig[i].ticker << "\t" << tvalid << endl;
			}
			if(adj1 > 0)
				rfArgs->sig[i].adjprevclose = (float)(rfArgs->sig[i].adjprevclose/adj1);
		}
		if(tvalid==0)
			continue; 

		if(rfArgs->sig[i].medSprd <= 0)   // case where the medsprd is NULL in db
		{
			rfArgs->sig[i].medSprd = TYP_MED_SPRD;
			continue; 
		}
		if(rfArgs->sig[i].medSprd <= MIN_MED_SPRD )
		{
			rfArgs->sig[i].medSprd = MIN_MED_SPRD;
			continue; 
		}
		if(rfArgs->sig[i].medSprd > MAX_MED_SPRD)
		{
			rfArgs->sig[i].medSprd=MAX_MED_SPRD;
			continue;
		}
		if(rfArgs->sig[i].avgdlyvolume <= 0 || rfArgs->sig[i].avdlyvolat <= 0 || rfArgs->sig[i].adjprevclose <= 0)
			continue;

		// for model 107, check if book data is OK at the exchange level
		int bvalid=1;
		if( (rfArgs->model==107 || rfArgs->model==109 ) && rfArgs->tickDataOK->size() > 0)
		{
			map<string,int>::const_iterator itere;
			itere = rfArgs->tickDataOKmap->find(rfArgs->sig[i].exchangeChar);
			if(itere != rfArgs->tickDataOKmap->end() )
				bvalid = atoi((*rfArgs->tickDataOK)[itere->second][2].c_str());
		}
//		cout << rfArgs->sig[i].exchangeChar << "\t" << bvalid << endl;
		if(bvalid == 0)
			continue; 

		// get the previous day open and close to calc intra day rets	
	    float open_=0,close_=0,high_=0,low_=0;
		if( rfArgs->stCharHLAdjTm1Map->size() > 0)
		{
			map<string,int>::const_iterator iterSt2 = rfArgs->stCharHLAdjTm1Map->find( rfArgs->sig[i].uid );
 			if(iterSt2 != rfArgs->stCharHLAdjTm1Map->end() )
			{
				close_	= atof((*rfArgs->stCharHLAdjTm1)[iterSt2->second][2].c_str() );
				open_	= atof((*rfArgs->stCharHLAdjTm1)[iterSt2->second][3].c_str() );
				high_	= atof((*rfArgs->stCharHLAdjTm1)[iterSt2->second][4].c_str() );
				low_	= atof((*rfArgs->stCharHLAdjTm1)[iterSt2->second][5].c_str() );
			}
		}

		if(open_ > 0 && close_ > 0)
			rfArgs->sig[i].mretIntraLag1 = BASIS_PTS * (close_/open_-1);
		if(fabs(rfArgs->sig[i].mretIntraLag1) > maxRet)
			rfArgs->sig[i].mretIntraLag1 = maxRet * rfArgs->sig[i].mretIntraLag1/fabs(rfArgs->sig[i].mretIntraLag1);

		if(low_ > 0 && open_ > 0 && close_ > 0 && high_>low_)
		{
			rfArgs->sig[i].hiloQAI = 2.*(close_-low_)/(high_-low_)-1.;
			if(fabs(rfArgs->sig[i].hiloQAI) > 1.0)
				rfArgs->sig[i].hiloQAI = rfArgs->sig[i].hiloQAI/fabs(rfArgs->sig[i].hiloQAI); 
		// hiloLag1Open
			rfArgs->sig[i].hiloLag1Open = 2.*(open_-low_)/(high_-low_)-1.;
			if(fabs(rfArgs->sig[i].hiloLag1Open) > 1.0)
				rfArgs->sig[i].hiloLag1Open = rfArgs->sig[i].hiloLag1Open/fabs(rfArgs->sig[i].hiloLag1Open); 

			rfArgs->sig[i].hiloLag1Rat = (high_-low_)/close_;
		}

		// adjust the lagged hi and lo
		rfArgs->sig[i].hiLag1 = high_;
		rfArgs->sig[i].loLag1 = low_;
		if(adj1>0)
		{
			rfArgs->sig[i].hiLag1 = (float)(rfArgs->sig[i].hiLag1/adj1);
			rfArgs->sig[i].loLag1 = (float)(rfArgs->sig[i].loLag1/adj1);
		}

		// get the open and close 2 days ago to calc intra day rets	
		float open2_=0,close2_=0,high2_=0,low2_=0;
		if( rfArgs->stCharHLAdjTm2Map->size() > 0)
		{
			map<string,int>::const_iterator iterSt2 = rfArgs->stCharHLAdjTm2Map->find( rfArgs->sig[i].uid );
 			if(iterSt2 != rfArgs->stCharHLAdjTm2Map->end() )
			{
				close2_	= atof((*rfArgs->stCharHLAdjTm2)[iterSt2->second][2].c_str() );
				open2_	= atof((*rfArgs->stCharHLAdjTm2)[iterSt2->second][3].c_str() );
				high2_	= atof((*rfArgs->stCharHLAdjTm2)[iterSt2->second][4].c_str() );
				low2_	= atof((*rfArgs->stCharHLAdjTm2)[iterSt2->second][5].c_str() );
			}
		}

		if(open2_ > 0 && close2_ > 0)
			rfArgs->sig[i].mretIntraLag2 = BASIS_PTS * (close2_/open2_-1);
		if( fabs(rfArgs->sig[i].mretIntraLag2) > maxRet)
			rfArgs->sig[i].mretIntraLag2 = maxRet * rfArgs->sig[i].mretIntraLag2/fabs(rfArgs->sig[i].mretIntraLag2);

		if(low2_ > 0 && open2_ > 0 && close2_ > 0 && high2_>low2_)
		{
			rfArgs->sig[i].hiloQAI2 = 2.*(close2_-low2_)/(high2_-low2_)-1.;
			if(fabs(rfArgs->sig[i].hiloQAI2) > 1.0)
				rfArgs->sig[i].hiloQAI2 = rfArgs->sig[i].hiloQAI2/fabs(rfArgs->sig[i].hiloQAI2); 
		// hiloLag2Open
			rfArgs->sig[i].hiloLag2Open = 2.*(open2_-low2_)/(high2_-low2_)-1.;
			if(fabs(rfArgs->sig[i].hiloLag2Open) > 1.0)
				rfArgs->sig[i].hiloLag2Open = rfArgs->sig[i].hiloLag2Open/fabs(rfArgs->sig[i].hiloLag2Open); 

			rfArgs->sig[i].hiloLag2Rat = (high2_-low2_)/close2_;
		}

		// find the adjustment one day ago and calculate the lagged ON ret
		float adj2=1;
		float close2_adj = close2_;
		rfArgs->sig[i].hiLag2 = high2_;
		rfArgs->sig[i].loLag2 = low2_;
		if(rfArgs->stCharHLAdjTm1Map->size() > 0)
		{
			map<string,int>::const_iterator iterAdj = rfArgs->stCharHLAdjTm1Map->find(rfArgs->sig[i].uid);
 			if(iterAdj != rfArgs->stCharHLAdjTm1Map->end() )
				adj2 = atof((*rfArgs->stCharHLAdjTm1)[iterAdj->second][1].c_str() );
			if(adj2 > 0)
				close2_adj = (float)(close2_adj/adj2);
		}

		if(close2_adj > 0 && open_ > 0)
		{
			rfArgs->sig[i].mretONLag1 = BASIS_PTS * ( open_ /close2_adj - 1);
			if( fabs(rfArgs->sig[i].mretONLag1) > maxRet)
				rfArgs->sig[i].mretONLag1 = maxRet * rfArgs->sig[i].mretONLag1/fabs(rfArgs->sig[i].mretONLag1);
		}

		// adjust the lagged hi2 and lo2
		rfArgs->sig[i].hiLag2 = high2_;
		rfArgs->sig[i].loLag2 = low2_;
		if(adj2>0 && adj1>0)
		{
			float adj = 1./(adj1*adj2);
			rfArgs->sig[i].hiLag2 = (float)(adj*rfArgs->sig[i].hiLag2);
			rfArgs->sig[i].loLag2 = (float)(adj*rfArgs->sig[i].loLag2);
		}

		// find the adjustment for the next day and caluclate the close->close pseudotarget 
		float adjn=1;
		float closen_=0;
		if(rfArgs->stCharHLAdjTp1Map->size() > 0)
		{
			map<string,int>::const_iterator iterAdj = rfArgs->stCharHLAdjTp1Map->find(rfArgs->sig[i].uid);
 			if(iterAdj != rfArgs->stCharHLAdjTp1Map->end() )
			{
				adjn = atof((*rfArgs->stCharHLAdjTp1)[iterAdj->second][1].c_str() );
				closen_ = atof((*rfArgs->stCharHLAdjTp1)[iterAdj->second][2].c_str() );
			}
		}

		if(adjn > 0 && closen_ > 0 && currentClose > 0)
		{
			currentClose = currentClose/adjn;
			rfArgs->sig[i].closeNextCloseRet = BASIS_PTS * ( closen_ /currentClose - 1);
			if( fabs(rfArgs->sig[i].closeNextCloseRet) > TM_ONRET_SIG_CLIP )
			rfArgs->sig[i].closeNextCloseRet = TM_ONRET_SIG_CLIP * rfArgs->sig[i].closeNextCloseRet/fabs(rfArgs->sig[i].closeNextCloseRet);
		}

		if(rfArgs->sig[i].hiLag1 <=0 || rfArgs->sig[i].hiLag2 <=0 || rfArgs->sig[i].loLag1 <= 0 || rfArgs->sig[i].loLag2 <= 0)
			continue;

		// ran gauntlet of checks so day is ok
		rfArgs->sig[i].dayok = 1;


		// EXPER -- no signal calculation if using event/callback code, we are done.
		if ( rfArgs->doEventCalcs == 1 && rfArgs->exinfo->model == 120 )
		{
			continue;
		}

		// get data
		nQuotes=0; nTrades=0;
		quotes=NULL;
		trades=NULL;

		TickSeries<QuoteInfo> tsq;
		TickSeries<TradeInfo> tst;

		if(rfArgs->exinfo->model == 101 || rfArgs->exinfo->model == 105  || 
			rfArgs->exinfo->model == 110 || rfArgs->exinfo->model == 115 || rfArgs->exinfo->model == 116 || rfArgs->exinfo->model == 120)
		{
			taq.GetTickSeries(rfArgs->sig[i].primExTicker,rfArgs->idt,&tsq);
			trd.GetTickSeries(rfArgs->sig[i].primExTicker,rfArgs->idt,&tst);
		}
		else
		{
			taqMap[rfArgs->sig[i].exchangeChar].GetTickSeries(rfArgs->sig[i].primExTicker,rfArgs->idt,&tsq);
			trdMap[rfArgs->sig[i].exchangeChar].GetTickSeries(rfArgs->sig[i].primExTicker,rfArgs->idt,&tst);
		}
		
		tsq.ReadSeries(&quotes,&nQuotes);
		tst.ReadSeries(&trades,&nTrades);

		if( nQuotes < MIN_QTS || nTrades < MIN_TRDS )  
		{
			if(quotes) delete quotes; 
			if(trades) delete trades; 
			rfArgs->sig[i].dayok = 0; // added this on 1/11/2007
			continue; 
		}

		//if( (rfArgs->market=="T"))  // eliminate lunch
		//{
		//	int startLunch = 11*3600*1000;
		//	int endLunch = 12.5*3600*1000;
		//	int lunchTime = 1.5*3600*1000;
		//	for(int k=0;k<nTrades;k++)
		//	{
		//		if(trades[k].msecs > startLunch && trades[k].msecs < endLunch)
		//			trades[k].msecs = startLunch;
		//		else if(trades[k].msecs >= endLunch)
		//			trades[k].msecs -= lunchTime;
		//	}

		//	for(int k=0;k<nQuotes;k++)
		//	{
		//		if(quotes[k].msecs > startLunch && quotes[k].msecs < endLunch)
		//			quotes[k].msecs = startLunch;
		//		else if(quotes[k].msecs >= endLunch)
		//			quotes[k].msecs -= lunchTime;
		//	}
		//}

		if((rfArgs->model==118 || (rfArgs->model==110 || rfArgs->model==112 || rfArgs->model==130) && setLunchPrices == 1) )  // eliminate lunch
		{
			int startLunch=0;
			int endLunch=0;
			if(rfArgs->model==110)
			{
				if(rfArgs->idt < 20111121)
				{	
					startLunch = 11*3600*1000;
					endLunch = 12.5*3600*1000;
				}
				else
				{	
					startLunch = 11.5*3600*1000;
					endLunch = 12.5*3600*1000;
				}
			}
			else if(rfArgs->model==112 || rfArgs->model==130)
			{
				if(rfArgs->idt < 20110307)
				{				
					startLunch = 12.5*3600*1000;
					endLunch = 14.5*3600*1000;
				}
				else if( rfArgs->idt >= 20110307 && rfArgs->idt < 20120305)
				{
					startLunch = 12*3600*1000;
					endLunch = 13.5*3600*1000;
				}
				else 
				{
					startLunch = 12*3600*1000;
					endLunch = 13*3600*1000;
				}
			}
			else if(rfArgs->model==118)
			{
				startLunch = 12.5*3600*1000;
				endLunch = 14*3600*1000;
			}

			int lastQtIdx = -1;

			for(int k=0;k<nQuotes;k++)
			{
				if(quotes[k].msecs <= startLunch)
					++lastQtIdx;
				else if(quotes[k].msecs > startLunch && quotes[k].msecs <= endLunch && lastQtIdx > -1)
				{
					quotes[k].bid = quotes[lastQtIdx].bid;
					quotes[k].ask = quotes[lastQtIdx].ask;
					quotes[k].bidSize = quotes[lastQtIdx].bidSize;
					quotes[k].askSize = quotes[lastQtIdx].askSize;
				}
			}
		}
		// Deal with Frankfurt auction
		//if( rfArgs->model==107 && rfArgs->sig[i].exchangeChar == "F" && setAuctionPrices == 1)  
		//{
		//	int startLunch = 43200000; //  12*3600*1000;
		//	int endLunch = 43620000;   // (12*60*60 + 7*60)*1000
		//	
		//	int lastQtIdx = -1;

		//	for(int k=0;k<nQuotes;k++)
		//	{
		//		if(quotes[k].msecs <= startLunch)
		//			++lastQtIdx;
		//		else if(quotes[k].msecs > startLunch && quotes[k].msecs <= endLunch && lastQtIdx > -1)
		//		{
		//			quotes[k].bid = quotes[lastQtIdx].bid;
		//			quotes[k].ask = quotes[lastQtIdx].ask;
		//			quotes[k].bidSize = quotes[lastQtIdx].bidSize;
		//			quotes[k].askSize = quotes[lastQtIdx].askSize;
		//		}
		//	}
		//}


//		if(rfArgs->exinfo->model == 120)
//		{
////			if(rfArgs->sig[i].ticker == "CVY")
////			{
////				int test=0;
////			}		   
//			
//			TickAccess<ReturnData> taR(etfCompRets,longISIN);
//			TickSeries<ReturnData> tsR;
//			taR.GetTickSeries(rfArgs->sig[i].ticker,rfArgs->sig[i].date,&tsR);
//			ReturnData *etfTrades = NULL;
//			int nEtfTrades = 0;
//			tsR.ReadSeries(&etfTrades,&nEtfTrades);
//			if(nEtfTrades!=4680)
//			{
//				rfArgs->sig[i].dayok = 0; 
//				rfArgs->sig[i].inUniv = 0;
//				rfArgs->sig[i].inUnivStChar=0;
//				cout << "i = " << "\t" << i << "\t" << countETFS << "\t" << rfArgs->sig[i].ticker << "\t" << "No Etfdata" << endl;
//				continue;
//			}
//			
//			rfArgs->sig[i].inUnivStChar=1;  //<---- very important if not in stockchar
//			countETFS++;
//			cout << "i = " << "\t" << i << "\t" << countETFS << "\t" << rfArgs->sig[i].ticker << endl;
//			rfArgs->sig[i].getETFRets(ex, etfTrades, nEtfTrades);
//			if(etfTrades) delete etfTrades; 
//		}

//		cout << rfArgs->sig[i].uid << "\t" << rfArgs->sig[i].ticker << endl;
//EXPER !! 
		int dumpQTS=0;
		/*if(dumpQTS && rfArgs->sig[i].uid == "MJ101357")
		{
			int test=0;

			cout << "warning: printing tick data to file" << endl; 
			char fsigs[BUFFSIZE];
			sprintf(fsigs,"%s%sQuotes.txt",DEBUG_DIR,rfArgs->sig[i].ticker.c_str());
			fstream fsq(fsigs,ios::out);
			sprintf(fsigs,"%s%sTrades.txt",DEBUG_DIR,rfArgs->sig[i].ticker.c_str());
			fstream fst(fsigs,ios::out);

			int openMsecs=ex.OpenTime().Days()*86400000;
			fsq << "msecs" << "\t" << "bidSize" << "\t" << "bid" << "\t" << "ask" << "\t" << "askSize" << endl;
			for(int z=0;z<nQuotes;z++)
				fsq << quotes[z].msecs - openMsecs << "\t" << quotes[z].bidSize << "\t" << quotes[z].bid << "\t" << quotes[z].ask << "\t" << quotes[z].askSize << endl;

			fst << "msecs" << "\t" << "price" << "\t" << "quantity" << endl;
			for(int z=0;z<nTrades;z++)
				fst << trades[z].msecs - openMsecs<< "\t" << trades[z].price << "\t" << trades[z].qty << "\t" << endl;

		}*/


		rfArgs->sig[i].getSI(ex, quotes, nQuotes, trades, nTrades);
	
		// free memory
		if(quotes) delete quotes; 
		if(trades) delete trades;  

		// do US TOB and BOOK
//		if(rfArgs->tobdOK > 0 && isUS)
		if ( isUS )
		{
			rfArgs->sig[i].getTOBSigs(ex, *(rfArgs->exCoding), tta[0]);
			if(rfArgs->research>=1)
			{
				rfArgs->sig[i].getBookSigsUS(obav,rfArgs->market);
				//sprintf(fname,"%sBooks%s%d.txt",DEBUG_DIR, ticker.c_str(), date);
				//fsWrite << rfArgs->sig[i].ticker << "\t" << rfArgs->sig[i].avgdlyvolume  << "\t" << 
				//rfArgs->sig[i].nOKPts << "\t" << rfArgs->sig[i].nOKTOBPts << "\t" << rfArgs->sig[i].nOKBkPts << endl;
			}
		}

		else if(rfArgs->exinfo->model == 105 || rfArgs->exinfo->model == 107 || rfArgs->exinfo->model == 109) // TSX TOB
		{
			rfArgs->sig[i].getTOBSigs(ex, *(rfArgs->exCoding), tta[0]);
			if(rfArgs->research>=1)
			{
				if(rfArgs->exinfo->model == 105)
					rfArgs->sig[i].getBookSigs(obav,rfArgs->market);//,*(rfArgs->exCoding), tta[0]); // ex, *(rfArgs->exCoding), tta[0]);
				else if (rfArgs->exinfo->model == 107 || rfArgs->exinfo->model == 109)
				{
					vector<string> bookExchanges; // for the EU ecn stuff
					bookExchanges.push_back(rfArgs->sig[i].exchangeChar);
					for(int u=0;u<okEuEcns.size();u++)
						bookExchanges.push_back(okEuEcns[u].c_str());
					rfArgs->sig[i].getBookSigs(obaMap,rfArgs->exinfo->model,bookExchanges);
				}
			}
		}

		// TSX is always book model now ! careful with this - could be a problem with the linear models
		else if(!isUS)
		{
			if(rfArgs->research>=1)
			{		
				if(rfArgs->exinfo->model < 111 )
					rfArgs->sig[i].getBookSigs(oba,rfArgs->market); 
				else 
					rfArgs->sig[i].getBookSigs(obaMap[rfArgs->sig[i].exchangeChar],rfArgs->exinfo->market2);
			}
		}
	} 

	//for(unsigned x=0;x<bookAccessVect.size();++x)
	//{	
	//	if(bookAccessVect[x])
	//		delete(bookAccessVect[x]);
	//}

	// new with event files 

	if(tta)
		delete tta; 
	rfArgs->finished = 1;
	return;
}


// EXPER ROB
int write_wts_to_text( long dt, long* Sflags, int nids, const SigC * sig, weights * wts )
{
	for ( int i = 0; i < nids; i++ )
	{
		string ticker = sig[i].ticker;
		strcpy(wts[0].stweight[i].ticker,ticker.c_str());

		wts[0].stweight[i].volume     = sig[i].avgdlyvolume;
		wts[0].stweight[i].volatility = sig[i].avdlyvolat;
 		wts[0].stweight[i].close      = sig[i].adjprevclose;
		wts[0].stweight[i].medSprd    = sig[i].medSprd;

		wts[0].stweight[i].exchange = sig[i].exchange;
		wts[0].stweight[i].nFFundRST = sig[i].northRST;
		wts[0].stweight[i].nFFundTRD = sig[i].northTRD;
		wts[0].stweight[i].nFFundBP = sig[i].northBP;
		strcpy(wts[0].stweight[i].exchangeChar,sig[i].exchangeChar.c_str());
		strcpy(wts[0].stweight[i].secType,sig[i].secType.c_str());
	}

	int osV, osS, osSprd;
	int ntsigs, nsigg, npsigs;
	double omwts[OM_NUM_BASIC_SIG];

	ntsigs = OM_NUM_SIG;         // eg 64
	npsigs = OM_NUM_BASIC_SIG;   // eg 16
	nsigg  = ntsigs/npsigs;      // eg 4
	
	osV = npsigs;
	osS = 2*npsigs;
	osSprd = 3*npsigs;

	// calculate time slices
	vector<int> timeSliceStart;
	timeSliceStart.push_back(0);
	int timeFac = ceil( float(wts[0].gpts-1) / NUM_TIME_SLICES );
	int tgrp = 0;
	for ( int z = 0; z < wts[0].gpts-1; z++ )
	{
		int timeGrp = z / timeFac;
		if ( timeGrp > tgrp )
		{
			tgrp++;
			timeSliceStart.push_back(30*z);
		}
	}

	if ( timeSliceStart.size() != NUM_TIME_SLICES )
	{ cout << "problem in HFWrite: timeSliceStart isn't correct length" << endl; }

	// file for writing
	char fname [1024];
	sprintf ( fname, "linweights_%d.txt", dt );
	std::ofstream out ( fname );
	out << "symbol itime idate qutImb fillImb "
		<< "ret hilo retMkt retFut lowcapIdx lowcapFut "
		<< "qutImb1 qutImb2 midOff1 midOff2 russIdx "
		<< "russLowcap mret300 mret300lag "
		<< std::endl;

	// loop through symbols
	for ( int n = 0; n < wts[0].nsyms; ++n )
	{	
		if ( wts[0].stweight[n].omweight[2] <= -100)
		{ continue; }

		if ( Sflags[0] != 110 && Sflags[0] != 112 && Sflags[0] != 118)
		{
			if ( wts[0].stweight[n].omweight[2] <= -100 || wts[0].stweight[n].omweight[0] == 0 )
			{ continue; }
		}

		if(wts[0].stweight[n].volume <= 1 || wts[0].stweight[n].close <= MIN_PRICE ||
				wts[0].stweight[n].volatility <= 0.00001 || wts[0].stweight[n].medSprd <= .00001)
		{ continue; }
		if( strcmp(wts[0].stweight[n].ticker,"")==0)
		{ continue; }

		double logV = log10(wts[0].stweight[n].volume);
		double logS = log10(wts[0].stweight[n].close);

		for ( int u=0; u < NUM_TIME_SLICES; u++ )
		{
			out << wts[0].stweight[n].ticker << " "
				<< (u*60*30) << " "
				<< dt << " ";

			// loop through the signals
			for ( int i=0; i < OM_NUM_BASIC_SIG; i++ )
			{
				// calculate the weight for this signal
				omwts[i] = wts[0].weight1[u][i]  + logV * wts[0].weight1[u][i+osV] + 
						logS * wts[0].weight1[u][i+osS];

				if ( Sflags[0] != 110 && Sflags[0] != 112 && Sflags[0]!= 118 )
				{
					omwts[i] += wts[0].stweight[n].omweight[i];
				}
				else if ( wts[0].valid1Err )
				{
					omwts[i] += wts[0].stweight[n].omweight[i];
				}

				out << omwts[i] << " ";

				if ( nsigg > 3 )  // write sprd weights
				{
					omwts[i] = wts[0].weight1[u][i+osSprd];
					//out << omwts[i] << " ";
				}
			}

			out << std::endl;
		}
	}

	out.close();

	return 0;
}

// Sflags[0]  =  1 ==> isNY;   
// Sflags[1]  == 1 ==> writeFilters;
// Sflags[2]  == 1 ==> writeWtsToDB
// Sflags[3] == 1 ==> write intra day xper wt
// Sflags[4] == 1 ==> write wts to DB for all days, not just on last day
// Sflags[5] == 1 ==> do OOS
// Sflags[6] == 1 ==> write to Debug DB
// Sflags[7] == 1 ==> calc trees
// Sflags[8] == 1 ==> write trees to DB
// Sflags[9] == 1 ==> do OOS cor for trees

void CALL_CONVENTION Shf(
				 long*   udate,  // use date
				 long*   ndts,   
				 long*   useOm,      // specifies which of the 1 min signals are to be used
				 long*   useTm,      // specifies which of the 10 min signals are to be used
				 long*   useSm,      // specifies which of the 60 min signals are to be used
				 long*   Sflags)       
{                                     									 				   													 
		char fsigs[BUFFSIZE];
		if(Sflags[6])
			sprintf(fsigs,"%shflog%d.txt",DEBUG_DIR, Sflags[0]);
		else
			sprintf(fsigs,"hflog%d.txt", Sflags[0]);

		// drive where output goes 
		string drive = output_drive( Sflags[16] );

		writeFile wLog(fsigs);
		wLog.startLog("Start Time");
		wLog.writeLog("Sflags",Sflags,10);
		float timea[20];
		QuoteTime qts,qte,qtsi,qtei,qtsi2,qtei2; 
		
	// Get days for which data is OK
		int model=int(Sflags[0]);
		string exchange;
		string market; 
		string market2; // needed because SA and CA are both J
		string timeZone="ET";
		Exchange ex; 
		vector<Exchange> vex;
		string country="US";
		string qaiCntry;
		TickerHistory *th =NULL;
		ExchangeInfo exinfo;
		string exchangeList;
		int minNids = 10;
		int gPts=0;
		int n1sec=0;
		bool longISIN=false;
		string hfstockdb;

		int	research=Sflags[13];// 1; 20081207
		if(model==101)  // US combined 
		{
			exchange="U";
			exchangeList="('U')";
			market=market2="U";
			th = new TickerHistory; 
			minNids = minNidsUS;
			n1sec = 60 * 60 * 6.5;
			hfstockdb = "hfstock";
		}
		else if(model==105)  // new CA
		{
			market=market2="J";
			exchangeList="('J')";
			country="CA";

			int nexchanges = 4;
			exchange= "J' or ( market IN ('P','C') ) or market = 'H";
			exinfo.exchanges.resize(nexchanges);

			exinfo.exchanges[0]="J";  
			exinfo.exchanges[1]="P";  
		//	exinfo.exchanges[2]="O";  
			exinfo.exchanges[2]="C";  
			exinfo.exchanges[3]="H";  

			minNids = minNidsCA;
			n1sec = 60 * 60 * 6.5;
			hfstockdb = "hfstocktsx";
		}
		else if(model==107) // Combined EN with the ECN data 
		{
			int nexchanges = 17;
			exchange= "A' or ( market IN ('B','F','I','P','Z','X','C','W','Y','M','D','O','L','H','T','G') ) or market = 'Y";

			exchangeList = "('A','B','F','I','P','Z','X','C','W','Y','M','D','O','L')";

			exinfo.exchanges.resize(nexchanges);

			exinfo.exchanges[0]="A";  
			exinfo.exchanges[1]="B";  
			exinfo.exchanges[2]="I";  
			exinfo.exchanges[3]="P";  
			exinfo.exchanges[4]="F";  
			exinfo.exchanges[5]="Z"; 
			exinfo.exchanges[6]="X";  
			exinfo.exchanges[7]="C";  
			exinfo.exchanges[8]="W";  
			exinfo.exchanges[9]="Y";  		
			exinfo.exchanges[10]="M";  
			exinfo.exchanges[11]="D";  
			exinfo.exchanges[12]="O"; 
			exinfo.exchanges[13]="L"; 
			exinfo.exchanges[14]="H"; 
			exinfo.exchanges[15]="T"; 
			exinfo.exchanges[16]="G";

			market=market2="E";
			timeZone="GMT";
			country="FR";
			qaiCntry="EFC";
			int nCountries = 14; 
			vex.resize(nCountries);

			exinfo.country.push_back("NL");
			exinfo.country.push_back("BE");
			exinfo.country.push_back("PT");
			exinfo.country.push_back("FR");
			exinfo.country.push_back("DE");
			exinfo.country.push_back("CH");
			exinfo.country.push_back("CH");
			exinfo.country.push_back("DK");
			exinfo.country.push_back("SE");
			exinfo.country.push_back("FI");
			exinfo.country.push_back("IT");
			exinfo.country.push_back("ES");
			exinfo.country.push_back("NO");
			exinfo.country.push_back("GB");
			for(int w=0;w<exinfo.country.size();w++)
			{
				vex[w].Set(exinfo.country[w]);
			}
			minNids = minNidsEU;
			n1sec = 60 * 60 * 8.5;
			longISIN=true;
			hfstockdb = "hfstockEU";
		}
		else if(model==109) // Combined EN with the ECN data 
		{
			int nexchanges = 3;
			vector<string> tmarket;
			int nTotExch = 14;
			if(Sflags[24] >= nTotExch)
				return;

			tmarket.resize(nTotExch);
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
			
			exchange = (string)tmarket[Sflags[24]] + string("' or ( market IN ('") + string("H','T') ) or market = 'T");
			exchangeList = string("('") + string(tmarket[Sflags[24]]) + string("')");
			exinfo.exchanges.resize(nexchanges);

			exinfo.exchanges[0]=string(tmarket[Sflags[24]]);  
			exinfo.exchanges[1]="H"; 
			exinfo.exchanges[2]="T"; 

			market=string(tmarket[Sflags[24]]);
			market2 = string("E") + market;
			timeZone="GMT";

			int nCountries = 1; 
			vex.resize(nCountries);

			vector<string> Tcountry;
			Tcountry.push_back("NL");
			Tcountry.push_back("BE");
			Tcountry.push_back("PT");
			Tcountry.push_back("FR");
			Tcountry.push_back("DE");
			Tcountry.push_back("CH");
			Tcountry.push_back("CH");
			Tcountry.push_back("DK");
			Tcountry.push_back("SE");
			Tcountry.push_back("FI");
			Tcountry.push_back("IT");
			Tcountry.push_back("ES");
			Tcountry.push_back("NO");
			Tcountry.push_back("GB");

			exinfo.country.push_back(Tcountry[Sflags[24]]);
			country= string(Tcountry[Sflags[24]]);
			qaiCntry="EFC";

			for(int w=0;w<exinfo.country.size();w++)
			{
				vex[w].Set(exinfo.country[w]);
			}
			minNids = minNidsEU_EX;
			n1sec = 60 * 60 * 8.5;
			longISIN=true;
			hfstockdb = "hfstockEU";
		}
		else if(model==110)  // Tokyo
		{
			exchange="T";
			exchangeList="('T')";
			market=market2="T";
			timeZone="JPT";
			country="JP";
			th = new TickerHistory("tickerHistoryAsia","T"); // don't think I need this 
			qaiCntry="FJT";	
			minNids = minNidsJP;
			n1sec = 60 * 60 * 6; // 4.5;  // 9->3; 9->11; 12:30->3
			hfstockdb = "hfstockAsia";
		}
		else if(model==112)  // HK
		{
			exchange="H";
			exchangeList = "('H')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="H";

			market=market2="H";
			timeZone="HKT";
			country="HK";
			minNids = minNidsHK;
	//		n1sec = 60 * 60 * 6;    // 10->4; 10->12:30; 2:30->4
			// starting 20110307
			n1sec = 60 * 60 * 6.5;  // 9:30 ->4; 9:30->12 ; 1:30 ->4
			// going to pretend the trading day was ALWAYS from 9:30 to 4:00 and set the data in the 
			// seconds greater than 60 * 60 * 6 after the open to zero for dates < 20110307
			hfstockdb = "hfstockAsia";
		}
		else if(model==113)  // Australia
		{
			exchange="S";
			exchangeList = "('S')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="S";

			market=market2="S";
			timeZone="AET";
			country="AU";
			minNids = minNidsAU;
			n1sec = 60 * (60 * 5 + 50 ); // 4;  // 10:10->4; // auction from 9:50->10:10
			hfstockdb = "hfstockAsia";
		}
		else if(model==114) // Korea
		{
			exchange= "K' or market = 'Q";
			exchangeList = "('K','Q')";
			exinfo.exchanges.resize(2);

			exinfo.exchanges[0]="K";
			exinfo.exchanges[1]="Q";
					
			market=market2="K";
			timeZone="JPT";
			country="KR";	
			minNids = minNidsKR;
			n1sec = 60 * (60 * 5 + 50) ; // 4.5;  // 9->2:50; 
			hfstockdb = "hfstockAsia";
		}
		else if(model==115)  // US CEFs 
		{
			exchange="F";
			exchangeList = "('F')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="F";

			market=market2="F";
			timeZone="ET";
			country="US";
			minNids = int(.1 * minNidsUS);
			n1sec = 60 * 60 * 6.5;
			hfstockdb = "hfstock";
		}
		else if(model==120)  // US ETFs 
		{
			exchange="X";
			exchangeList = "('X')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="X";

			market=market2="X";
			timeZone="ET";
			country="US";
//EXPER 
			//minNids = int(.1 * minNidsUS);
			minNids = 1;
			n1sec = 60 * 60 * 6.5;
			hfstockdb = "hfstock";

		/*	exchange="U";
			exchangeList = "('U')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="U";

			market=market2="U";
			timeZone="ET";
			country="US";
			minNids = int(.1 * minNidsUS);
			n1sec = 60 * 60 * 6.5;
			hfstockdb = "hfstock";*/
		}
		else if(model==116)  // US Prefs 
		{
			exchange="P";
			exchangeList = "('P')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="P";

			market=market2="P";
			timeZone="ET";
			country="US";
			minNids = int(.05 * minNidsUS);
			n1sec = 60 * 60 * 6.5;
			hfstockdb = "hfstock";
		}
		else if(model==117)  // South Africa
		{
			exchange="J";
			exchangeList = "('J')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="J";

			market="J";
			market2 = "MJ";
			timeZone="SAST";
			country="ZA";
			minNids = minNidsZA;
			n1sec = 60 * (60 * 7 + 50); // 9:00 -> 4:50
			hfstockdb = "hfstockMA";
		}
		else if(model==118)  // Singapore
		{
			exchange="G";
			exchangeList = "('G')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="G";

			market="G";
			market2 = "G";
			timeZone="HKT";
			country="SG";
			minNids = minNidsZA;
			n1sec = 60 * 60 * 8; // 4;  // 9->17; 9->12:30; 14->17
			hfstockdb = "hfstockAsia";
		}
		else if(model==119)  // Taiwan
		{
			exchange="W";
			exchangeList = "('W')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="W";

			market="W";
			market2 = "W";
			timeZone="HKT";
			country="TW";
			minNids = minNidsZA;
			n1sec = 60 * (60 * 4 + 25); // 9 -> 13:25
			hfstockdb = "hfstockAsia";
		}
		else if(model==121)  // Brazil
		{
			exchange="S";
			exchangeList = "('S')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="S";

			market="S";
			market2="SS";
			timeZone="BRST";
			country="BR";
			minNids = minNidsBR;
			n1sec = 60 * (60 * 6 + 55 ); // 4;  // 10:00->16:55; // auction from 9:50->10:10
			hfstockdb = "hfstocksa";
		}
		else if(model==130)  // HK warrants
		{
			exchange="H";
			exchangeList = "('H')";
			exinfo.exchanges.resize(1);
			exinfo.exchanges[0]="H";

			market=market2="H";
			timeZone="HKT";
			country="HK";
			minNids = minNidsHK;
			n1sec = 60 * 60 * 6; // 4;  // 10->4; 10->12:30; 2:30->4
			hfstockdb = "hfstockAsia";
		}
		else
			return;

		gPts = (int)(n1sec/GRID_INTERVAL + 1); 
		++n1sec;

		ex.Set(country);

		exinfo.ex=&ex;
		exinfo.model=model;
		exinfo.market=market;
		exinfo.market2=market2;
		exinfo.exchange = exchange;
		exinfo.th=th;
		exinfo.timeZone=timeZone; 
		cout << "Market = " << market << endl;
		cout << "udate  = " << *udate << endl; 

		makeSQLCommand sqlcmd;
		int nDates = *ndts, useDate = *udate;   
		vector<int> idts(nDates);
		getValidDates(useDate, nDates, &(idts[0]),market2);
		cout << "First fit date = " << idts[0] << endl;
		cout << "Last fit date  = " << idts[nDates-1]  << endl;

	// Calculate the filters and the index related signals
		gSig* gsig; 
		// gSigcalloc needs to be changed if you add new markets
		gsig = gSigcalloc(nDates,gPts,market2,n1sec);

		cout << "Start Calc Filters " << endl;
		int readFilts=1, writefilt=Sflags[1], fillgSig=1;
		for(int i=0;i<nDates;i++)
			calcFiltersAndGsigs(idts[i], readFilts, writefilt, &gsig[i], fillgSig, exinfo, n1sec);
	
		if(Sflags[1]>0) { fillgSig=0; 		// write filters for next trading day
			calcFiltersAndGsigs(useDate, readFilts, writefilt, &gsig[0], fillgSig, exinfo, n1sec);
		}

	// Make various ODBC connections and read in the universe of stocks 
		ODBCConnection odbcHF;
		if(exinfo.model==101 || exinfo.model == 115 || exinfo.model == 116|| exinfo.model == 120) // NASD or NY
			odbcHF.Set("hfStock","mercator1","DBacc101"); 
		else if(exinfo.market2=="J")
			odbcHF.Set("hfStocktsx","mercator1","DBacc101");
		else if(exinfo.timeZone=="GMT")
			odbcHF.Set("hfStockEU","mercator1","DBacc101");
		else if(exinfo.market2=="T" || exinfo.market2=="H" || exinfo.market2=="S"|| exinfo.market2=="K"
			|| exinfo.market2=="G" || exinfo.market2=="W")
			odbcHF.Set("hfStockAsia","mercator1","DBacc101");
		else if(exinfo.market2=="MJ")
			odbcHF.Set("hfStockMA","mercator1","DBacc101");
		else if(exinfo.market2=="SS")
			odbcHF.Set("hfStocksa","mercator1","DBacc101");
		odbcHF.Open();
		char sqlCmd[LARGEBUFFSIZE];

		cout << "Get Universe" << endl; 
		sqlcmd.getUniverse(exinfo,idts[0], idts[nDates-1]);
		vector<vector<string> > univ;
//		if(model!=120)
//		{
			odbcHF.ReadTable(sqlcmd.sqlCmd,&univ);
//		}
//		else
//		{
//			string etffile = "E:\\\\hfs\\fact_etfs_uid_wt1.txt";  // F etfs
//			ReadTable(etffile,&univ);
//		}
		int Nids = (int)univ.size();    // num syms that ever were in the universe in this time period
		cout << "NIDS = " << Nids << endl;

		if ( Nids < minNids )  // too few uids; something must be wrong with the table
			return;
		map<string,int> univUidMap;   // Make a map of (uid, index) 
		for(int i=0;i<Nids;i++)
		{
			string s = FirstWord(univ[i][0]); 
			univUidMap.insert(pair<string,int>(s,i));
		}

	// Allocate memory for the covariances; calloc the minimum and re-use if necessary
		coVar omCov(OM_FIT_DAYS, NUM_TIME_SLICES, OM_NUM_SIG, "om",Sflags[0]);
		coVar omErrCov(OM_FIT_DAYS, Nids, OM_NUM_ERR_SIG, "omerr",Sflags[0]);
		//EXPER PURE SS
		coVar omErrCov2(2*OM_FIT_DAYS, Nids, OM_NUM_ERR_SIG, "omerr2",Sflags[0]); // pure stock specific model
	
		// Longer Hori EXPER
//		coVar omCovL(OM_FIT_DAYS, NUM_TIME_SLICES, OM_NUM_SIG, "omL",Sflags[0]);
//		coVar omErrCovL(2*OM_FIT_DAYS, Nids, OM_NUM_ERR_SIG, "omerrL",Sflags[0]); // pure stock specific model
//		coVar omErrCov2L(2*OM_FIT_DAYS, Nids, OM_NUM_ERR_SIG, "omerr2L",Sflags[0]); // pure stock specific model

	// Allocate memory for the wts
		weights wts;	
		wts.stweight = (stWeights *)calloc(Nids,sizeof(stWeights));
		//EXPER
		wts.stweight2.resize(Nids);
		wts.nsyms=Nids;
		wts.market=exinfo.market;
		wts.gpts = gPts;
		for(int i=0;i<Nids;i++)   // changed this on 20060626 since we need the ticker mapping on 6/26
			strcpy(wts.stweight[i].uid,FirstWord(univ[i][0]).c_str());
		initWeights(&wts, useOm, useTm, useSm); 

	// EXPER LONGER HORI Allocate memory for the wts
//		weights wtsL;	
//		wtsL.stweight = (stWeights *)calloc(Nids,sizeof(stWeights));
		//EXPER
//		wtsL.stweight2.resize(Nids);
//		wtsL.nsyms=Nids;
//		wtsL.market=exinfo.market;
//		wtsL.gpts = gPts;
//		for(int i=0;i<Nids;i++)   // changed this on 20060626 since we need the ticker mapping on 6/26
//			strcpy(wtsL.stweight[i].uid,FirstWord(univ[i][0]).c_str());
//		initWeights(&wtsL, useOm, useTm, useSm); 
		
	// Allocate memory for signals;
		SigC *sigc = new SigC[Nids];
		for(int i=0;i<Nids;i++)
		{
			sigc[i].allocSI(gPts,n1sec);
			sigc[i].uid = FirstWord(univ[i][0]).c_str(); 
			//cout << sigc[i].uid << "\t"; 
			sigc[i].smodel=model;
			sigc[i].sresearch=research;
			sigc[i].usePrimExTicker = Sflags[21]; 
		}
	// Get the proper directories for the tick data
		ODBCConnection eqData("equityData","mercator1","DBacc101");
		string sqlstring;
		if(model==101 || model == 115 || model == 116 || model == 120)
			sqlstring = "SELECT switchDate,stocksDirectory,futuresDirectory,statsTable,oktable,tobDirectory,tobStatsTable,tobOKTable,nbboNDQ,tobNDQ FROM tickDataSources order by switchdate ";
		else if(model==105 || model == 107 || model == 109) // here "stocksDirectory means tobDirectory
			sqlstring = (string)"SELECT switchDate,nbboDirectory,futuresDirectory,statsTable,oktable, market, bookDirectory,stocksDirectory  FROM tickDataSources " + (string)" where market =  '" + exinfo.exchange + (string)"' order by switchdate, market ";
		else
			sqlstring = (string)"SELECT switchDate,stocksDirectory,futuresDirectory,statsTable,oktable, market, bookDirectory FROM tickDataSources " + (string)" where market =  '" + exinfo.exchange + (string)"' order by switchdate, market ";

		sprintf(sqlCmd,sqlstring.c_str());
		vector<vector<string> >   tDSources;
		if(model==101 || model == 115 || model == 116 || model == 120) // NASD and NY
			eqData.ReadTable(sqlCmd,&tDSources);
		else
			odbcHF.ReadTable(sqlCmd,&tDSources);
		int ntDSources = (int)tDSources.size();

	// Declare tick data holders and some grid variables
		int NidsD, nQuotes=0, nTrades=0;
		ExCoding exCoding;	//for printing the exchange labels
		wLog.writeLog("Start Loop over Days");

		// EXPER -- build a set of NYSE tickers.
		IntStringSetMap nyse_name_map;
		KSRand rng;

		// Start loop over days
		for(int n=0; n < nDates; n++) // first date is just starting date in table; table date lagged by 1; need to pass in n+1days now
		{
			int date = idts[n];
			cout << "Date = " << date << "    #" << n << endl;
			QuoteTime fDate(idts[n],120000,timeZone);  
			QuoteTime pDate=ex.PrevClose(fDate);
			QuoteTime ppDate=ex.PrevClose(pDate);
			QuoteTime nDate=ex.NextOpen(fDate);
			
			//NEW E
			vector<int> vpDate;
			vector<int> vppDate;
			vector<int> vnDate;
			vpDate.resize(exinfo.country.size());
			vppDate.resize(exinfo.country.size());
			vnDate.resize(exinfo.country.size());
			for(int w=0;w<exinfo.country.size();w++)
			{
				QuoteTime tmpDate; 
				tmpDate = vex[w].PrevClose(fDate);//.Date();
				vpDate[w]=(int)tmpDate.Date();
				vppDate[w]=(int)vex[w].PrevClose(tmpDate).Date();
				vnDate[w]=(int)vex[w].NextOpen(fDate).Date();
			}

			// EXPER -- only use top 200 stocks by volume.
			// UPDATE: Nevermind, using 200 random stocks instead.
			// See ~20 lines down from here.
			int top200MedVolUSCutOff = 0;
			/*if(model == 120 && Sflags[30] == 1)
			{
				sqlcmd.get200thLargestMedVolu(exinfo,idts[n]);
				vector<vector<string> > top200CutOff;
				odbcHF.ReadTable(sqlcmd.sqlCmd,&top200CutOff);
				if(top200CutOff.size() > 200)
					top200MedVolUSCutOff = atoi(top200CutOff[199][0].c_str());
			}*/

			// Get stocks in univ on day n and make uid, place map
			sqlcmd.getUniverse(exinfo, idts[n]);

			if(DO_TIMING){ qts=CurrentTime();for(int i=0;i<20;i++) timea[i]=0; }
			vector< vector<string> > stchar, stchar_inuniv, hfuniv_rows;
			odbcHF.ReadTable(sqlcmd.sqlCmd,&stchar);

			StockInfoMap stockinfo_map;

			if ( model == 120 )
			{
				char hfuniv_sql [LARGEBUFFSIZE];
				sprintf( hfuniv_sql, "SELECT idate, RTRIM(symbol), volatility, volume, close_, medsprd "
					"FROM hfUniverse WHERE idate=%d", idts[n] );
				odbcHF.ReadTable( hfuniv_sql, &hfuniv_rows );

				for ( size_t ri = 0; ri < hfuniv_rows.size(); ri++ )
				{
					std::string sym = hfuniv_rows[ri][1];
					
					StockInfo si;
					si.medVolatility = atof(hfuniv_rows[ri][2].c_str());
					si.medVolume     = atof(hfuniv_rows[ri][3].c_str());
					si.prevClose     = atof(hfuniv_rows[ri][4].c_str());
					si.medMedSprd    = atof(hfuniv_rows[ri][5].c_str());

					stockinfo_map[sym] = si;
				}
			}

			// Remove rows that are not in univUidMap.
			for ( long i = 0; i < stchar.size(); i++ )
			{
				std::string s = FirstWord( stchar[i][0] );

				if ( univUidMap.end() != univUidMap.find(s) )
				{
					stchar_inuniv.push_back( stchar[i] );
				}
			}

			std::swap( stchar, stchar_inuniv );
			stchar_inuniv.clear();

			// EXPER -- only use K random stocks
			/*while ( stchar.size() > 1000 )
			{
				size_t r = rng.rnd() % stchar.size();
				std::vector< std::vector<std::string> >::iterator it = stchar.begin();
				std::advance( it, r );
				stchar.erase( it );
			}*/

			NidsD =(int)stchar.size();
			cout << "NidsD " << NidsD << endl;
			if( NidsD < minNids)  
				continue;
			map<string,int> todaysUidMap;
			for ( int i=0; i < NidsD; i++ )
			{
				string s = FirstWord( stchar[i][0] );
				todaysUidMap.insert(pair<string,int>(s,i));
			}		
			if(DO_TIMING) { qte=CurrentTime(); timea[0]+=(qte-qts).Days()*86400; }
			wLog.writeLog("Finished reading db to get universe");

			// EXPER -- build list of NYSE names for this date
			if ( model == 120 )
			{
				if ( nyse_name_map.end() == nyse_name_map.find( date ) )
				{
					nyse_name_map[date] = StringSet();
				}

				StringSet & nyse_names = nyse_name_map[date];

				for ( int i=0; i < NidsD; i++ )
				{
					char exch = stchar[i][10].c_str()[0];

					if ( 'N' == exch )
					{
						string ticker = FirstWord( stchar[i][11] );
						nyse_names.insert( ticker );
					}
				}
			}

			cout << "Get Daily Data" << endl; 
			// info day t 
			sqlcmd.getStCharHLAdj(exinfo,idts[n]);
			vector<vector<string> > stCharHLAdjTm0;
			odbcHF.ReadTable(sqlcmd.sqlCmd,&stCharHLAdjTm0);   // m0 = minus 0; m1 = minus 1; p1 = plus 1
			map<string,int> stCharHLAdjTm0Map;
			for(unsigned i=0;i<stCharHLAdjTm0.size();i++)
			{
				string s = FirstWord(stCharHLAdjTm0[i][0]); 
				stCharHLAdjTm0Map.insert(pair<string,int>(s,i));
			}	
			// info day t-1 
			if(model==107) 
				sqlcmd.getStCharHLAdj(exinfo,vpDate);
			else
				sqlcmd.getStCharHLAdj(exinfo,(int)pDate.Date());
			vector<vector<string> > stCharHLAdjTm1;
			odbcHF.ReadTable(sqlcmd.sqlCmd,&stCharHLAdjTm1);
			map<string,int> stCharHLAdjTm1Map;
			for(unsigned i=0;i<stCharHLAdjTm1.size();i++)
			{
				string s = FirstWord(stCharHLAdjTm1[i][0]); 
				stCharHLAdjTm1Map.insert(pair<string,int>(s,i));
			}
			// info day t-2 
			if(model == 107)
				sqlcmd.getStCharHLAdj(exinfo,vppDate);
			else
				sqlcmd.getStCharHLAdj(exinfo,(int)ppDate.Date());
			vector<vector<string> > stCharHLAdjTm2;
			odbcHF.ReadTable(sqlcmd.sqlCmd,&stCharHLAdjTm2);
			map<string,int> stCharHLAdjTm2Map;
			for(unsigned i=0;i<stCharHLAdjTm2.size();i++)
			{
				string s = FirstWord(stCharHLAdjTm2[i][0]); 
				stCharHLAdjTm2Map.insert(pair<string,int>(s,i));
			}

			// info t+1
			if(model == 107) 
				sqlcmd.getStCharHLAdj(exinfo,vnDate);
			else
				sqlcmd.getStCharHLAdj(exinfo,(int)nDate.Date());
			vector<vector<string> > stCharHLAdjTp1;
			odbcHF.ReadTable(sqlcmd.sqlCmd,&stCharHLAdjTp1);
			map<string,int> stCharHLAdjTp1Map;
			for(unsigned i=0;i<stCharHLAdjTp1.size();i++)
			{
				string s = FirstWord(stCharHLAdjTp1[i][0]); 
				stCharHLAdjTp1Map.insert(pair<string,int>(s,i));
			}	

		// Find the correct data directory
   			int tdataidx = -1;//
			for(int i=0; i< ntDSources; i++)
			{
				if(idts[n] >= atof(tDSources[i][0].c_str()))
					tdataidx++;
			}
			if(tdataidx == -1)
				continue;
		
			// Read in the tickDataOK table ---> NEW FOR EU 20091203 
			map<string,int> tickDataOKmap;
			vector<vector<string> > tickDataOK;
			if(model==107 || model == 109)
			{
				sprintf(sqlCmd,"SELECT market, dataok, bookdataok FROM tickDataOK where idate = %d order by market ", idts[n] );
				odbcHF.ReadTable(sqlCmd,&tickDataOK);
				for(unsigned i=0;i<tickDataOK.size();i++)  // make a map of this table 
					tickDataOKmap.insert(pair<string,int>(tickDataOK[i][0].c_str(), i));
			}

		// Init Sigs; for additional speed, put data is alphabetical order by ticker  
			map<string,int> tickerMap;
			if( model == 101 || model == 110) 
			{
				for(int i=0;i<Nids;i++)
				{
					sigc[i].initSig();
					string ticker;

					ticker = th[0].UniqueToTicker(sigc[i].uid,idts[n]);
					sigc[i].date = idts[n];
					if(ticker == "")
					{
					//	cout << "uid = " << "\t" << sigc[i].uid << "\t";
						continue;
					}
					tickerMap[ticker]=i; 
					sigc[i].ticker = ticker.c_str();
					// EXPER 
			//		if(ticker == "PKT")
			//		{
			//			int junk = 0; 
			//		}
				}
	
			}
			else
			{
				for(int i=0;i<Nids;i++)
				{
					sigc[i].initSig();
					sigc[i].date = idts[n];
					string ticker;
					
					int idx=0;
					map<string,int>::const_iterator iteru = todaysUidMap.find(sigc[i].uid);
					if(iteru != todaysUidMap.end() )
						idx = iteru->second;
					else
						continue;

					ticker = FirstWord(stchar[idx][11].c_str()); 
					if(ticker == "")
						continue;
					//use ids rather than tickers 
					tickerMap[sigc[i].uid]=i; 				
					sigc[i].ticker = ticker.c_str(); 
				}
			}
			cout << endl;
			// get FX rate 
			vector<vector<string> > fx;
			//if(model == 107 && doFX)
			//{
			//	sprintf(sqlCmd,"SELECT * FROM  Gprcexr  WHERE (Date_ = (SELECT MAX(Date_) "
			//		" FROM Gprcexr where Date_ < '%d' )) AND "
			//		" (Currency_ IN (1454,1092,1072,1076,1079,1023)) ORDER BY Currency_ ASC",
			//		idts[n]);
			//		qai.ReadTable(sqlCmd, &fx);
			//}

		//   Prepare vaiables for multithreaded loop over ids
			wLog.writeLog("Entering loop over syms, n = ", n);
			wLog.writeLog("Date = ", idts[n]);

			// NEW	20090401
			int nGetDataThreads= max(1,Sflags[20]);
			if(nGetDataThreads > Nids)
				nGetDataThreads=Nids; 
			
			int nIdsPerThread = max(((int)tickerMap.size())/nGetDataThreads,1);
			
			vector<GetDataFuncArgs> rfa;
			rfa.resize(nGetDataThreads);
			
			map<string,int>::const_iterator tickerIter = tickerMap.begin();
			cout << "Fill Data Args" << endl; 
			
			for(int z=0;z<nGetDataThreads;z++)
			{
				GetDataFuncArgs & el = rfa[z];
				el.itStart = tickerIter;
				if ( z == nGetDataThreads-1  )
				{
					tickerIter = tickerMap.end();
				}
				else
				{
					int maxIter = Nids - tickerIter->second - 1;
					maxIter = min(maxIter, nIdsPerThread);
					advance(tickerIter,maxIter);
				}

				el.itEnd  = tickerIter;

				map<string,int>::const_iterator st = tickerMap.begin();

				cout << z
					<< " " << distance(st,el.itStart)
					<< " " << distance(st,el.itEnd)
					<< endl;

				el.tDSources = &tDSources;
				el.fxRate = &fx;
				el.gPts = gPts;
				el.idt = idts[n];
				el.sig = sigc;
				el.stCharHLAdjTm0 = &stCharHLAdjTm0;
				el.stCharHLAdjTm0Map = &stCharHLAdjTm0Map;
				el.stCharHLAdjTm1 =  &stCharHLAdjTm1;
				el.stCharHLAdjTm1Map = &stCharHLAdjTm1Map;
				el.stCharHLAdjTm2 = &stCharHLAdjTm2;
				el.stCharHLAdjTm2Map = &stCharHLAdjTm2Map;
				el.stCharHLAdjTp1 = &stCharHLAdjTp1;
				el.stCharHLAdjTp1Map = &stCharHLAdjTp1Map;
				el.tickDataOKmap  = &tickDataOKmap;
				el.tickDataOK	  = &tickDataOK;
				el.stchar = &stchar;
				el.stockinfoMap = &stockinfo_map;
				el.todaysUidMap = &todaysUidMap;
 				el.exCoding = &exCoding; 
				el.finished = 0;
				el.model = model;
				el.research = Sflags[13];
				el.market = exinfo.market;
				el.market2 = exinfo.market2;
				el.exinfo = &exinfo;
				el.n1sec = n1sec;
				el.doEventCalcs = Sflags[30];
				el.threadNumber = z;
				el.outDrive = drive;
				el.longISIN = longISIN;
				el.hfstockdb = hfstockdb;
				el.USHighVolumeCutoff = top200MedVolUSCutOff;


				// EXPER
				el.NyseNameMap = &nyse_name_map;
			}

			qts=CurrentTime();			
			// Start multithreaded loop over ids 
			cout << "Start MultiThread" << endl; 
			if(Sflags[20]<=1) // don't multi thread
			{
				for(int z=0;z<nGetDataThreads;z++)
					GetDataFunc((void*)&(rfa[z]));
			}
			else  // multi thread 
			{
				for(int z=0;z<nGetDataThreads;z++)
					_beginthread(GetDataFunc,0,(void*)&(rfa[z]));
			
				int finished=0;
				while(finished < nGetDataThreads)
				{
					Sleep(500); 
					finished=0;
					for(int z=0;z<nGetDataThreads;z++)
						finished+=rfa[z].finished;
				}
			}
			// calcuate event signals 
			for(int z=0;z<nGetDataThreads;z++)
					rfa[z].finished=0;
			if(Sflags[20]<=1 && Sflags[30]==1) // don't multi thread 
			{	
					for(int z=0;z<nGetDataThreads;z++)
						GetEventDataFunc((void*)&(rfa[z]));
			}
			else if(Sflags[20]>1 && Sflags[30]==1)  // multi thread 
			{
				for(int z=0;z<nGetDataThreads;z++)
					_beginthread(GetEventDataFunc,0,(void*)&(rfa[z]));
			
				int finished=0;
				while(finished < nGetDataThreads)
				{
					Sleep(500); 
					finished=0;
					for(int z=0;z<nGetDataThreads;z++)
						finished+=rfa[z].finished;
				}
			}
		
			qte=CurrentTime(); timea[4]=(qte-qts).Days()*86400; 
			cout << "End MultiThread" << endl; 
		
		// Calculate the basic signals
			wLog.writeLog("getsigs");
			if(DO_TIMING) qts=CurrentTime();

			for(int i=0;i<Nids;i++)
				sigc[i].getSignals(&gsig[n],model);
	
			if(Sflags[10] ) // only do these calcs if we are writing binaries 
			{
				calcMISigs mIObj(idts[n],model,mIBinsPerSampleTime*gPts,exchangeList);
				mIObj.doMICalcs(sigc,Nids);
			}

			if(DO_TIMING) qte=CurrentTime(); timea[5]+=(qte-qts).Days()*86400;
			wLog.writeLog("gotsigs");

		// Make a hedge object
			if(DO_TIMING) qts=CurrentTime();
			HedgeC hedge;
			if(model==101)
				hedge.Set(idts[n], Nids, sigc,1);

			else if(model >= 104 && useNFGData == 0) // market HEDGE
				hedge.Set(Nids, sigc,1);
			
			if(DO_TIMING) {qte=CurrentTime(); timea[6]+=(qte-qts).Days()*86400; }
			
			// get NF signals 
			if(model==101)
				hedge.getNFSignals(Nids,sigc);

		// Subtract covariance falling out of fitting window from total cov 
			if(DO_TIMING) qts=CurrentTime();
			int omc = n % OM_FIT_DAYS;
			int tmc = n % TM_FIT_DAYS;
			int fmc = n % FAC_FIT_DAYS;	
			int omc2 = n % (2*OM_FIT_DAYS);
		
		// set Dates 
			omCov.setDate(omc, idts[n]);
			omErrCov.setDate(omc, idts[n]);
			//EXPER
//			omErrCov2.setDate(omc2, idts[n]);
//			omCovL.setDate(omc, idts[n]);
//			omErrCovL.setDate(omc, idts[n]);
//			omErrCov2L.setDate(omc2, idts[n]);
		
		// subtract and reinit
			if(n >= OM_FIT_DAYS)
			{
				omCov.addupCov(-1, omc);
				omCov.reInitCovD(omc);	
				// EXPER
//				omCovL.addupCov(-1, omc);
//				omCovL.reInitCovD(omc);	
			}
			if(n >= OM_FIT_DAYS + OM_FIT_DAYS)  // should be OM_FIT_ERR_DAYS
			{
				omErrCov.addupCov(-1, omc);
				omErrCov.reInitCovD(omc);
				// EXPER
//				omErrCovL.addupCov(-1, omc);
//				omErrCovL.reInitCovD(omc);

			}
			//EXPER
			//if(n >= 2*OM_FIT_DAYS && DOPSS)  
			//{
			//	omErrCov2.addupCov(-1, omc2);
			//	omErrCov2.reInitCovD(omc2);
			//	//EXPER
			//	omErrCov2L.addupCov(-1, omc2);
			//	omErrCov2L.reInitCovD(omc2);
			//}
			if(DO_TIMING) {qte=CurrentTime(); timea[8]+=(qte-qts).Days()*86400; }
	
		// Loop over grid points k; calculate all sigs, preds and covs
			if(DO_TIMING) qts=CurrentTime();
			int timeFac =  ceil( float(gPts-1)/NUM_TIME_SLICES ); // added this 20070507 to deal with euronext
			for(int k=0;k<gPts;k++)
			{
			// Get the predictors from the inputs 
				if(DO_TIMING) qtsi=CurrentTime();
					for(int i=0;i<Nids; i++)
					{
						sigc[i].initPredictors(k);
						sigc[i].getPredictors(k);
					}
				if(DO_TIMING) {qtei=CurrentTime(); timea[15]+=(qtei-qtsi).Days()*86400; }
		
			// Hedge what we need to hedge, if anything 
				if(DO_TIMING) qtsi=CurrentTime();
					hedge.hedgePredictors(sigc,model);	
				if(DO_TIMING) {qtei=CurrentTime(); timea[6]+=(qtei-qtsi).Days()*86400; }
	
			// Make predictions and Calc covs
				int timeIdx =  k/timeFac;
				for(int i=0;i<Nids;i++)
				{
					if(DO_TIMING) qtsi=CurrentTime();
						sigc[i].getPredictions(k,i,timeIdx,&wts);
						//EXPER
//						sigc[i].getPredictionsL(k,i,timeIdx,&wtsL);

						sigc[i].getErrorTargets(k);

					if(DO_TIMING) {qtei=CurrentTime(); timea[12]+=(qtei-qtsi).Days()*86400; }

					if(DO_TIMING) qtsi=CurrentTime();
						if(sigc[i].sI[k].validq && sigc[i].sI[k].validt && sigc[i].dayok && k >=  SKIP_FIRST_SECS/GRID_INTERVAL)
						{
							if( sigc[i].inUniv )
							{
								omCov.getCov(omc, timeIdx, sigc[i].p.om, sigc[i].p.tar1, 0);
								//EXPER
	//							omCovL.getCov(omc, timeIdx, sigc[i].p.om, sigc[i].p.tar1L, 0);
							}
							}
							if(n >= OM_FIT_DAYS )
							{
								omErrCov.getCov(omc, i, sigc[i].p.omErr, sigc[i].p.tar1Err, 0);
								//EXPER
//								omErrCovL.getCov(omc, i, sigc[i].p.omErr, sigc[i].p.tar1ErrL, 0);
							}
							
							//EXPER
//							if(DOPSS)
//							{
//								omErrCov2.getCov(omc2, i, sigc[i].p.omErr, sigc[i].p.tar1, 0);
//								omErrCov2L.getCov(omc2, i, sigc[i].p.omErr, sigc[i].p.tar1L, 0);
//							}
						}
				if(DO_TIMING) {qtei=CurrentTime(); timea[10]+=(qtei-qtsi).Days()*86400; }
			}
			if(DO_TIMING) {qte=CurrentTime(); timea[14]+=(qte-qts).Days()*86400; }

		// Add just calculated day covs to total covs 
			if(DO_TIMING) qts=CurrentTime();
			omCov.addupCov(1, omc);
			//EXPER
//			omCovL.addupCov(1, omc);
			if(n >= OM_FIT_DAYS )
			{
				omErrCov.addupCov(1, omc);
//				omErrCovL.addupCov(1, omc);
			}
			//EXPER
			//if(DOPSS)
			//{
			//	omErrCov2.addupCov(1, omc2);
			//	omErrCov2L.addupCov(1, omc2);
			//}

			if(DO_TIMING) {qte=CurrentTime(); timea[8]+=(qte-qts).Days()*86400;}
		  
		// Calculate the weights 
			wLog.writeLog("getweights");
			if(DO_TIMING) qts=CurrentTime();
				wts.date = (int)ex.NextOpen(QuoteTime(idts[n],120000,timeZone)).Date();
				calcWeights(&wts,n,omErrCov.cov,omCov.cov,model,omErrCov2.cov); 

				//EXPER
				//if(DOJEDONGTEST && model == 113)
				//{
				//wtsL.date = (int)ex.NextOpen(QuoteTime(idts[n],120000,timeZone)).Date();
				//calcWeights(&wtsL,n,omErrCovL.cov,omCovL.cov,model,omErrCov2L.cov); 
				//}
			if(DO_TIMING){qte=CurrentTime(); timea[9]+=(qte-qts).Days()*86400;}

		// Write bin signal files for trees etc 
			//string drive="e";
			//if(Sflags[16]>0)
			//	drive="f";
			int txtSamplePeriod = 300;
			if(Sflags[23] >= 30)
				txtSamplePeriod = Sflags[23];
// EXPER; = 0 in production
int writeOMBinSigs = 0; 

			if( Sflags[10] ) 
			{
				if(DO_TIMING) qts=CurrentTime();
				sigFInOut sigWr;
				int ok = 0,bFRows=0,bFCols=0;
				string tstring = "\\om\\us\\";
				if(model==105)
					tstring = "\\om\\tsx\\";
				else if(model==107)
					tstring = "\\om\\lseEuEcn\\";
				else if(model==108)
					tstring = "\\om\\lseECN\\";
				else if(model==109)
					tstring = string("\\om\\") + exinfo.market2 + string("\\");
				else if(model==110)
					tstring = "\\om\\jp\\";
				else if(model==112)
					tstring = "\\om\\hk\\";
				else if(model==113)
					tstring = "\\om\\au\\";
				else if(model==114)
					tstring = "\\om\\kr\\";
				else if(model==115)
					tstring = "\\om\\uscef\\";
				else if(model==116)
					tstring = "\\om\\uspref\\";
				else if(model==120)
					tstring = "\\om\\usetf\\";
				else if(model==117)
					tstring = "\\om\\za\\";
				else if(model==118)
					tstring = "\\om\\sg\\";
				else if(model==119)
					tstring = "\\om\\tw\\";
				else if(model==130)
					tstring = "\\om\\hkw\\";
				else if(model==121)
					tstring = "\\om\\br\\";

				string omdir=drive+hfStockBinSigDir+tstring;
				if(research)
				{
					omdir=drive+hfStockResBinSigDir+tstring;
				}
				if( n > (OM_FIT_DAYS + OM_FIT_DAYS) || writeOMBinSigs == 1 )
				{
					ok=sigWr.gSigBinaryFileSize(idts[n],OM_TREE_MODEL,wts.market,omdir, &bFRows,&bFCols);			
					if(ok==0)  // write binary signals, targets, and preds if it does not already exist
						sigWr.wSigBinary(sigc,Nids,OM_TREE_MODEL,wts.market,omdir);
				}
				omdir=drive+hfStockTxtSigDir+tstring;
				if(idts[n]>=Sflags[10])
				{
					sigWr.writeSigTxtTB(sigc, Nids, "om", wts.market,2*txtSamplePeriod,omdir);
					//if(model==105 && calcNewsSigs)
					//{
					//	tstring = "\\om\\tsxNews\\";
					//	omdir=drive+hfStockTxtSigDir+tstring;
					//	sigWr.writeSigTxtTB(sigc, Nids, "om", wts.market,txtSamplePeriod,omdir);
					//}
				}

				if(DO_TIMING){qte=CurrentTime(); timea[17]+=(qte-qts).Days()*86400;}
			}	
			if(Sflags[10])  
			{
				if(DO_TIMING) qts=CurrentTime();
				sigFInOut sigWr;
				int ok = 0,bFRows=0,bFCols=0;
				string tstring = "\\tm\\us\\";
				if(model==105)
					tstring = "\\tm\\tsx\\";
				else if(model==107)
					tstring = "\\tm\\lseEuEcn\\";
				else if(model==108)
					tstring = "\\tm\\lseECN\\";
				else if(model==109)
					tstring = string("\\tm\\") + exinfo.market2 + string("\\");
				else if(model==110)
					tstring = "\\tm\\jp\\";
				else if(model==112)
					tstring = "\\tm\\hk\\";
				else if(model==113)
					tstring = "\\tm\\au\\";
				else if(model==114)
					tstring = "\\tm\\kr\\";
				else if(model==115)
					tstring = "\\tm\\uscef\\";
				else if(model==116)
					tstring = "\\tm\\uspref\\";
				else if(model==120)
					tstring = "\\tm\\usetf\\";
				else if(model==117)
					tstring = "\\tm\\za\\";
				else if(model==118)
					tstring = "\\tm\\sg\\";
				else if(model==119)
					tstring = "\\tm\\tw\\";
				else if(model==130)
					tstring = "\\tm\\hkw\\";
				else if(model==121)
					tstring = "\\tm\\br\\";

				string tmdir = drive+hfStockBinSigDir + tstring;
				if(research)
				{
					tmdir=drive+hfStockResBinSigDir+tstring;
				}
						
				ok=sigWr.gSigBinaryFileSize(idts[n],TM_TREEBOOST_MODEL,wts.market,tmdir,&bFRows,&bFCols);			
				if(ok==0)  // write binary signals, targets, and preds if it does not already exist
					sigWr.wSigBinary(sigc,Nids,TM_TREEBOOST_MODEL,wts.market,tmdir);

				// write txt files 
				tmdir = drive+ hfStockTxtSigDir + tstring;
				if(idts[n]>=Sflags[10])
				{
					sigWr.writeSigTxtTB(sigc, Nids, "tm", wts.market,txtSamplePeriod,tmdir);
					//if(model==105 && calcNewsSigs)
					//{
					//	tstring = "\\tm\\tsxNews\\";
					//	tmdir=drive+hfStockTxtSigDir+tstring;
					//	sigWr.writeSigTxtTB(sigc, Nids, "tm", wts.market,txtSamplePeriod,tmdir);
					//}
				}
				if(DO_TIMING){qte=CurrentTime(); timea[17]+=(qte-qts).Days()*86400;}
			}

			if(Sflags[4] && n>TM_FIT_DAYS)  // write wts to db each day 
			{
				if(DO_TIMING) qts=CurrentTime();	

//if(DOJEDONGTEST)
//	writeWtsToDBNewTMP(ex, wts.date, Sflags, Nids, sigc, &wts, &wtsL);
else
	writeWtsToDBNew(ex, wts.date, Sflags, Nids, sigc, &wts);
				if(DO_TIMING){qte=CurrentTime(); timea[18]+=(qte-qts).Days()*86400;}

				ODBCConnection odbcHFC;
				int nminrows=1000;
				if(model==105)
				{
					if(Sflags[6] == 1)
						odbcHFC.Set("hfStockTsx_debug","mercator1","DBacc101");
					else
						odbcHFC.Set("hfStockTsx","mercator1","DBacc101");
					nminrows=500;
				}
				else if(model == 101 || model ==115 || model ==116 || model ==120)
				{
					odbcHFC.Set("hfdebug","mercator1","DBacc101");
					if(model == 115 || model == 116 || model ==120)
						nminrows=100;
					else
						nminrows=15000;
				}
				else if(exinfo.timeZone=="GMT")
				{
					if(Sflags[6] == 1)
						odbcHFC.Set("hfStockEU_debug","mercator1","DBacc101");
					else
						odbcHFC.Set("hfStockEU","mercator1","DBacc101");
					nminrows=500;

				}	
				else if(model==110 || model == 112|| model == 113|| model == 114|| model == 118|| model == 119)
				{
					if(Sflags[6] == 1)
						odbcHFC.Set("hfstockasia_debug","mercator1","DBacc101");
					else
						odbcHFC.Set("hfstockasia","mercator1","DBacc101");
					nminrows=200;
				}	
				else if(model==117)
				{
					if(Sflags[6] == 1)
						odbcHFC.Set("hfstockma_debug","mercator1","DBacc101");
					else
						odbcHFC.Set("hfstockma","mercator1","DBacc101");
					nminrows=30;
				}
				else if(model==121)
				{
					if(Sflags[6] == 1)
						odbcHFC.Set("hfstocksa_debug","mercator1","DBacc101");
					else
						odbcHFC.Set("hfstocksa","mercator1","DBacc101");
					nminrows=40;
				}
				odbcHFC.Open();
				if(exinfo.timeZone =="ET")
					sprintf(sqlCmd,"delete from stockParamsOK where idate=%d  ",wts.date);
				else
					sprintf(sqlCmd,"delete from stockParamsOK where idate=%d and exchange = '%s' ",wts.date, exinfo.market.c_str());

				odbcHFC.ExecDirect(sqlCmd);
				if(exinfo.timeZone =="ET")
					sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d  ",wts.date);
				else
					sprintf(sqlCmd,"select Count(symbol) from stockParams1bySymbol where idate = %d and exchange = '%s' ",wts.date, exinfo.market.c_str());
				
				vector<vector<string>> rowInfoC;
				odbcHFC.ReadTable(sqlCmd,&rowInfoC);
				int nrows=0;
				if(rowInfoC.size()==1)
				nrows=atoi(rowInfoC[0][0].c_str());

				int paramsOK=0;
				if(nrows>nminrows) paramsOK=1;
				if(exinfo.timeZone =="ET")
					sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo)"
						"VALUES (%d,%d,%d,%d,%d,%d)",wts.date,nrows,nrows,1,1,paramsOK);
				else
					sprintf(sqlCmd,"insert into stockParamsOK (idate,expectedRows,actualRows,stockParams10OK,stockParams10NDOK,paramsGoodToGo,exchange)"
					"VALUES (%d,%d,%d,%d,%d,%d,'%s')",wts.date,nrows,nrows,1,1,paramsOK,exinfo.market.c_str());

				odbcHFC.ExecDirect(sqlCmd); 
			}
		// Write timing info
			if(DO_TIMING)
			{
				wLog.writeLog("tUniv         ",timea[0]);
				wLog.writeLog("tTobMap       ",timea[1]);
				wLog.writeLog("tGetData      ",timea[4]);
				wLog.writeLog("tSigs         ",timea[5]);
				wLog.writeLog("tHedge        ",timea[6]);
				wLog.writeLog("tQmeasure     ",timea[7]);
				wLog.writeLog("tInitAddCovs  ",timea[8]);
				wLog.writeLog("tWts          ",timea[9]);
				wLog.writeLog("tCalcCovs     ",timea[10]);
				wLog.writeLog("tgetPreds     ",timea[12]);
				wLog.writeLog("tkLoop        ",timea[14]);
				wLog.writeLog("tgetPredictors",timea[15]);
				wLog.writeLog("tCalcRBFCovs  ",timea[16]);
				wLog.writeLog("twriteBinsFs  ",timea[17]);
				wLog.writeLog("twriteWtsDB   ",timea[18]); 
			}
		} // End loop over days

	// Write wts to db
	if(Sflags[2]==1)
		writeWtsToDBNew(ex, *udate, Sflags, Nids, sigc, &wts);	
//	if(DOJEDONGTEST && model == 113)
//		writeWtsToDBNewTMP(ex, wts.date, Sflags, Nids, sigc, &wts, &wtsL);
	
	//write_wts_to_text( *udate, Sflags, Nids, sigc, &wts );

	if(th != NULL)
		delete th;
	delete [] sigc;

	free(wts.stweight);

//	free(wtsL.stweight);

	gSigfree(gsig,nDates);    
	return;
}


//////////////////////////////////////////////////////////////////////

