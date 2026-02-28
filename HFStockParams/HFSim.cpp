#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>
#include <sys/types.h>
#include <sys/timeb.h>

using namespace std;
//////////////////     PRODUCTION 

/* this function will get a grid of prices for a specidied date */ 

//#define HF_NUM_MINS 391
#define HF_NUM_MINS 781
#define HF_GRID_INTER 30   // was 60

typedef struct    // add in some new signals
	{
	char ticker[15];   // in this context, an id rather than a return 
	char uid[15];
	float mqut;
	float sprd;
	} HFGridMQ;


void  initHFGridMQ(HFGridMQ *sig)
{
	// need to keep gPts and gOffset and not initialize them
	for(int i=0;i<HF_NUM_MINS;i++)
	{
		strcpy(sig[i].ticker, "");
		strcpy(sig[i].uid, "");
		sig[i].mqut = 0.;
		sig[i].sprd = 0.;
	}
	return;	
}


void  fillHFGridMQ(Exchange ex, QuoteBinInfo *quotes, int nQuotes, HFGridMQ *sig)
{
	int openMsecs=ex.OpenTime().Days()*86400000;
	int closeMsecs=ex.CloseTime().Days()*86400000;

	int gPts = HF_NUM_MINS;
	int timeIdx = 0;
	// skip over quotes that occur before the open

	while ( (quotes[timeIdx].msecs-openMsecs)*0.001 <= 0 )
		{
		++timeIdx;
		if (timeIdx >= nQuotes ) break;
		}

	// loop through all the grid points
	int newQuotes = 0;
	for(int i=1; i<gPts; i++)
	{
		newQuotes = 0;
		while ( (timeIdx < nQuotes) && ((quotes[timeIdx].msecs-openMsecs)*0.001 < i * HF_GRID_INTER) ) 
		{
			++newQuotes;
			++timeIdx;
			if (timeIdx >= nQuotes) break;
		}
		// two possibilities: no quotes in interval, or some quotes
		if (newQuotes == 0)
		{
			sig[i].mqut = sig[i-1].mqut;
			sig[i].sprd = sig[i-1].sprd;
		}
		else
		{
			sig[i].mqut = .5 * (quotes[timeIdx-1].ask + quotes[timeIdx-1].bid);
			double dolsprd = (quotes[timeIdx-1].ask-quotes[timeIdx-1].bid);
			if(sig[i].mqut > 0)
				sig[i].sprd = BASIS_PTS * dolsprd/sig[i].mqut;

			if(sig[i].sprd > 300 && dolsprd > .1)
				sig[i].mqut = 0;
		}

	}
	return;
	}


void CALL_CONVENTION getOMPriceGrid(long*   dts	)
{
	QuoteBinInfo *quotes=NULL;
	int nQuotes=0, i;
	Exchange ex("US");
	TickerHistory th;

	/////////////////   I    set the dates  
	int idts;
	int nDates = 1;   // number of days used to fit the model
	idts = dts[0];
	
	/////////////////// II      get all the ids that were in the universe in the whole time period

	ODBCConnection odbcHF("hfStock","mercator1","DBacc101");   
	char sqlCmd[LARGEBUFFSIZE];	

	//////////////////// III  get the proper directories for the data

	ODBCConnection eqData("equityData","mercator1","DBacc101");
	sprintf(sqlCmd,"SELECT * FROM tickDataSources ");
	vector<vector<string> >   tDSources;
	eqData.ReadTable(sqlCmd,&tDSources);
	int ntDSources = (int)tDSources.size();

	////////////////// IV enter loop over fitting days 

	int nids; 
	// outer loop over days; 
	QuoteTime fDate(idts,120000,"ET");    // fit date; date of tick data, signals etc  
	QuoteTime pDate=ex.PrevClose(fDate);  // previous trade date; from which get volume, volat, universe, close, etc

	// get the universe and stock characteristics
	sprintf(sqlCmd,"SELECT uniqueID, idate "
					"FROM stockCharacteristics "
					"WHERE idate = %d and inUniverse = 1 "
					" ORDER BY uniqueID ",
 					 (int)pDate.Date());
		
	vector<vector<string> > stchar;
	odbcHF.ReadTable(sqlCmd,&stchar);
	nids = (int)stchar.size();
	
	// find the correct data directory
	int tdataidx = -1;
	for(int m=0; m< ntDSources; m++)
		if(idts >= atof(tDSources[m][0].c_str()) )
			tdataidx++;

	string tdataDir;
	tdataDir = tDSources[tdataidx][1];
//	TickBinAcc tba(tdataDir);
// new 
	TickAccess<QuoteInfo> taq(tdataDir);
//end new 
	// allocate memory for reg spaced TS of signals;
	HFGridMQ **sig;
	sig  = (HFGridMQ **) calloc(nids, sizeof(HFGridMQ*));
	for(i=0;i<nids;i++)
		sig[i] = (HFGridMQ *) calloc(HF_NUM_MINS, sizeof(HFGridMQ));

	////////////////////////  V ENTER loop over ids 	
	char dbg[BUFFSIZE];
	sprintf(dbg,"%s%d-.txt","c:\\hfs\\hfdebug\\",idts);
	fstream fdbg(dbg,ios::out);
	fdbg.precision(10);

	
	for(i = 0; i < nids; i++)
	{
		// initialize signal 
		initHFGridMQ(sig[i]);

		// assign the uid and ticker 

		string uid=FirstWord(stchar[i][0]);
		strcpy(sig[i][0].uid,uid.c_str());
		strcpy(sig[i][0].ticker, th.UniqueToTicker(sig[i][0].uid,idts).c_str());

		if( sig[i][0].ticker == "")
			continue;
		
		// get data
//		tba.GetQuotes(sig[i][0].ticker,idts,&quotes,&nQuotes);

// new 
//		tba.GetQuotes(rfArgs->sig[i].ticker,rfArgs->idt,&quotes,&nQuotes);   // old 
		TickSeries<QuoteInfo> tsq;
		taq.GetTickSeries(sig[i][0].ticker,idts,&tsq);
		tsq.ReadSeries(&quotes,&nQuotes);
// end new 


		if(nQuotes > 10)
			fillHFGridMQ(ex, quotes, nQuotes, sig[i]); 
		fdbg << i << "\t" << sig[i][0].uid << "\t" << sig[i][0].ticker << "\t" << nQuotes << endl;
		

		// free memory
		if(quotes)
			delete quotes;
		}  

	// write the stuff to a file 			
	char fsigs[BUFFSIZE];
	sprintf(fsigs,"%s%d.txt","e:\\griddata\\oneMinPrices\\",idts);
	fstream fsTMSPCov(fsigs,ios::out);
	fsTMSPCov.precision(10);

	fsTMSPCov << "ticker" << "\t" << "uid";
	for(int j=0;j<HF_NUM_MINS;j++)
		 fsTMSPCov << "\t" <<  j ;
	fsTMSPCov << endl;

	for( int L =0; L< nids;L++)
	{
		fsTMSPCov << sig[L][0].ticker << "\t" << sig[L][0].uid ;
		for(int j=0;j<HF_NUM_MINS;j++)
			fsTMSPCov <<  "\t" << sig[L][j].mqut;
		fsTMSPCov << endl;
	}

	for(i=0;i<nids;i++)
		free(sig[i]);  
	free(sig); 


	return;
}























