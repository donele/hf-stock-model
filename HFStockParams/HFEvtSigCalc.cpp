#include "precompile.h"
#include "TickData.h"
#include "HFStockParams.h"
#include <sstream>
#include <direct.h>


using namespace std;

/*
class FUNC_DECLSPEC SignalCalculator : public TickConsumer<TradeInfo,QuoteInfo,OrderData>
{
	public:
		int openMsecs;
		int closeMsecs; 
		double maxValidSpread;
		double fillImb;
		float high, low; 
		int nTrdsD, nTrds300, nTrds900;
		float sumTrdsPriceD, sumTrdsPrice300, sumTrdsPrice900; 
		float trPrice;
//		int wasATrd;
		int trMsecs;
		float lastEvTime;

		double quoteSampleProbability;
		double tradeSampleProbability;

		int sampleType; // 0 reg; 1 trd; 2 qt
		int hasBeenPriorTrd;

		float meanTrdPriceD, meanTrdPrice300, meanTrdPrice900;
		SigC *sig;
		treeInputs tI;

		KSRand rng;

		tInfo trdInfo;
		list<tInfo> trdHistory;
		list<tInfo>::iterator w300, w900;

		vector<vector<double> > sigs;
		QuoteInfo firstQuote;
		vector<treeInputs> tIv;

		SignalCalculator(int openMsecs_, int closeMsecs_, double maxValidSpread_, SigC *sig_);
		void NewSig(int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider);
		void getBookSigs(int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider, QuoteInfo & nbbo);

		double LaggedMret ( int, int, const QuoteInfo &,TickProvider<TradeInfo,QuoteInfo,OrderData>* ) const;
		double Rand01 ();

		//these four functions always need to be defined, even if they do nothing
		virtual ~SignalCalculator(void);
		virtual void NbboCB (int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider);
		virtual void TradeCB (int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider);
		virtual void BookTradeCB (int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider);
		virtual void RegularCB (int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider);
		virtual void TimeCB (int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider, void* ref);
};*/

// EXPER
// Get a map of TICKER -> MSECS for the first trade time for all _names on _date on the exchange
// with code _excode.  (NOTE: NYSE has _excode=1)
std::map<std::string,int> FirstTradeTimes ( const StringSet & _names, int _date, int _excode )
{
	std::map<std::string,int> m;

	std::vector<std::string> name_vector ( _names.begin(), _names.end() );

	char sqlCmd [LARGEBUFFSIZE];
    vector< vector<string> > records;
	TickAccessMulti<TradeInfo> * ta = NULL;

	if ( 1 == _excode )
	{
		ODBCConnection odbcEQ ( "equityData", "mercator1", "DBacc101" );

		sprintf(sqlCmd,"select nbboBook from tickDataSources where "
					  "switchDate=(select max(switchDate) "
					  "from tickDataSources where switchDate<=%d)",
					  _date);

		odbcEQ.ReadTable( sqlCmd, &records );

		if ( records.size() > 0 )
		{
			string tradeDir = records[0][0] + "\\1";
			ta = new TickAccessMulti<TradeInfo>();
			ta->AddRoot( tradeDir, false );
		}
	}
	else
	{
		std::cout << "*** Error: FirstTradeTimes: excode " << _excode
			<< " is not supported." << std::endl;
		assert(0);
	}

	if ( ta )
    {
        GetFirstTradeTime ( _date, _excode, *ta, name_vector, &m );
		delete( ta );
    }
	else
	{
		std::cout << "*** Error: FirstTradeTimes: could not find tickDataSources on "
			<< _date << std::endl;
		assert(0);
	}

	return ( m );
};


std::map<std::string, double> GetMedianBooktrades ( int _date )
{
	std::map<std::string, double> m;

	std::ostringstream ss;
	ss << "L:\\booktradestats\\bts" << _date << ".txt";

	std::ifstream f ( ss.str().c_str() );
	int ln = 0;
	std::string line, symbol;
	double ntrades, medNtrades, avgNtrades, nDays;

	while ( f.good() )
	{
		if ( ln )
		{
			f >> symbol >> ntrades >> medNtrades >> avgNtrades >> nDays;
			m[symbol] = medNtrades;
		}
		else
		{
			std::getline( f, line );
		}
		++ln;
	}

	f.close();

	return ( m );
};



void GetEventDataFunc(void* args)
{	
	GetDataFuncArgs* rfArgs = (GetDataFuncArgs*)args;

	string outdir, outdir2;
	//char evfname[BUFFSIZE];
	//char evfname2[BUFFSIZE];

	string tmpDir = ""; // ""
	string tstring = string("\\om\\") + rfArgs->market2 + tmpDir + string("\\");
	string omdir=rfArgs->outDrive + string(":\\hfs\\eventBinSigsNew\\") + tstring;

	tmpDir = "E";
	string tstring2 = string("\\om\\") + rfArgs->market2 + tmpDir + string("\\");
	string omdir2 = rfArgs->outDrive + string(":\\hfs\\eventBinSigsNew\\") + tstring2;

	std::ostringstream fp_reg, fp_nbbo, fp_tbev, fn_reg, fn_nbbo, fn_tbev;

	// Regular sampled files
	fp_reg << omdir2 << "reg_samples\\";
	_mkdir( fp_reg.str().c_str() );
	fn_reg << fp_reg.str() << "sig" << rfArgs->idt << "-" << rfArgs->threadNumber;

	std::string fn_reg_bin = fn_reg.str() + ".bin";
	std::string fn_reg_txt = fn_reg.str() + ".txt";

	std::ofstream fs_reg_bin ( fn_reg_bin.c_str(), ios::binary );
	std::ofstream fs_reg_txt ( fn_reg_txt.c_str() );

	writeFileHeaders( &fs_reg_bin, &fs_reg_txt );

	fs_reg_bin.precision(10);
	fs_reg_txt.precision(10);

	// NBBO files
	fp_nbbo << omdir2 << "nbbo_events\\";
	_mkdir( fp_nbbo.str().c_str() );
	fn_nbbo << fp_nbbo.str() << "sig" << rfArgs->idt << "-" << rfArgs->threadNumber;

	std::string fn_nbbo_bin = fn_nbbo.str() + ".bin";
	std::string fn_nbbo_txt = fn_nbbo.str() + ".txt";

	std::ofstream fs_nbbo_bin ( fn_nbbo_bin.c_str(), ios::binary );
	std::ofstream fs_nbbo_txt ( fn_nbbo_txt.c_str() );

	writeFileHeaders( &fs_nbbo_bin, &fs_nbbo_txt );

	fs_nbbo_bin.precision(10);
	fs_nbbo_txt.precision(10);

	// Book trade event files
	fp_tbev << omdir2 << "trdbk_events\\";
	_mkdir( fp_tbev.str().c_str() );
	fn_tbev << fp_tbev.str() << "sig" << rfArgs->idt << "-" << rfArgs->threadNumber;

	std::string fn_tbev_bin = fn_tbev.str() + ".bin";
	std::string fn_tbev_txt = fn_tbev.str() + ".txt";

	std::ofstream fs_tbev_bin ( fn_tbev_bin.c_str(), ios::binary );
	std::ofstream fs_tbev_txt ( fn_tbev_txt.c_str() );

	writeFileHeaders( &fs_tbev_bin, &fs_tbev_txt );

	fs_tbev_bin.precision(10);
	fs_tbev_txt.precision(10);


	//sprintf(evfname,"%ssig%d",omdir.c_str(),rfArgs->idt);
	//outdir = evfname;
	//sprintf(evfname2,"%ssig%d",omdir2.c_str(),rfArgs->idt);
	//outdir2 = evfname2;

	//sprintf(evfname,"%s-%d.bin",outdir.c_str(),rfArgs->threadNumber);
	//string filename = evfname;	
	//sprintf(evfname2,"%s-%d.bin",outdir2.c_str(),rfArgs->threadNumber);
	//string filename2 = evfname2;	
	//sprintf(evfname,"%s-%d.txt",outdir.c_str(),rfArgs->threadNumber);
	//string textFile = evfname;
	//sprintf(evfname2,"%s-%d.txt",outdir2.c_str(),rfArgs->threadNumber);
	//string textFile2 = evfname2;

	//fstream fsWriteEV(filename.c_str(),ios::out|ios::binary);
	//fstream fsWriteEVPure(filename2.c_str(),ios::out|ios::binary);
	//fstream fsWriteTxtEV(textFile.c_str(),ios::out);
	//fstream fsWriteTxtEVPure(textFile2.c_str(),ios::out);

	//writeFileHeaders(&fsWriteEV,&fsWriteTxtEV); 
	//writeFileHeaders(&fsWriteEVPure,&fsWriteTxtEVPure); 

	//fsWriteEV.precision(10);
	//fsWriteTxtEV.precision(10);
	//fsWriteEVPure.precision(10);
	//fsWriteTxtEVPure.precision(10);
//	sprintf(evfname,"%sOLDsig%d-%d.txt",omdir.c_str(),rfArgs->idt, rfArgs->threadNumber);
//	fstream fs(evfname,ios::out);
//	fs.precision(10);
//	fs << "date	symbol	time	isEvt	fillImb	spxPspx	mret300	mret300lag	midOffs1	sRat1	tgt	msec" << endl;

	int stepMsecsSigs = 1000 * OM_BIN_SAMPLE_FREQ;    // time step in msecs between regular sample points
	int openMsecs = rfArgs->exinfo->ex->OpenTime().Days()*86400000;
	int closeMsecs = rfArgs->exinfo->ex->CloseTime().Days()*86400000;
	vector<int> sampleMsecsVect;    // define the sample points
	
	for ( int msecs = openMsecs+stepMsecsSigs; msecs < closeMsecs; msecs += stepMsecsSigs )
	{ sampleMsecsVect.push_back(msecs); }
	
	int idate = rfArgs->idt;

	//this object handles everything related to idx and future predictions
	IdxFuturePred idxfp;
// not us compatible
	int nexchanges = (int) rfArgs->exinfo->exchanges.size();
	vector<int> vtdataidx;
	for(int u=0;u<nexchanges;u++)
		vtdataidx.push_back(-1);
	if(rfArgs->model == 101 || rfArgs->model == 120)
	{
		for(int i=0; i< (*rfArgs->tDSources).size(); i++)
		{
			if(rfArgs->idt >= atof((*rfArgs->tDSources)[i][0].c_str() ))
				++vtdataidx[0];
			//	tdataidx++;
		}
		if(vtdataidx[0] < 0)
			return; 
	}
	else
	{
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
	}

	// find the correct index for the 1 second return data 
	int indexRetidx = -1; 
	if(rfArgs->model == 101 || rfArgs->model == 120)
	{
		indexRetidx = vtdataidx[0];
	}
	else
	{
		for(int u=0;u<nexchanges;u++)
		{
			if(vtdataidx[u] >= 0 &&  (*rfArgs->tDSources)[vtdataidx[u]][5].c_str() == rfArgs->market)
				indexRetidx = vtdataidx[u];
		}
		if(indexRetidx==-1)
			cout << "warning - indexRetidx - no 1 second ret data for exchange " << rfArgs->market
					<< "on date " << rfArgs->idt << endl;
	}
//	string oneSecRets = rfArgs->tDSources
// NEEDS WORK - NOT GENERALIZED
	string indexRetDir;
	if(indexRetidx > -1)
	{
		if(rfArgs->model == 105)
			indexRetDir = (*rfArgs->tDSources)[indexRetidx][7];
		else
			indexRetDir = (*rfArgs->tDSources)[indexRetidx][1];
	}

	idxfp.LoadData( rfArgs->exinfo->ex[0], idate, indexRetDir,
		rfArgs->longISIN, IDX_1S_LIMIT_DEFAULT, FUT_1S_LIMIT_DEFAULT);
	idxfp.LoadFilters(idate,rfArgs->hfstockdb,rfArgs->exinfo->ex[0]);

	//this object reads in the tick data, maintains the order books nbbo etc and notifies the SignalCalculator
	//whenever the nbbo updates

	TickProvider<TradeInfo,QuoteInfo,OrderData> tp ( idate, openMsecs, closeMsecs, &idxfp );
	tp.SkipTransient(-1);  // unbundle quotes in same millisecond.

	if ( rfArgs->model == 101 || rfArgs->model == 120 )
	{
		string nbboDir1 = "\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\nbbo\\1";
		string nbboDir2= "\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\nbbo\\2";
//		string tobDir =  "\\\\smrc-ltc-mrct50\\gf1\\tickC\\us\\book\\tob";

		tp.AddNbboRoot(nbboDir1,rfArgs->longISIN);
		tp.AddNbboRoot(nbboDir2,rfArgs->longISIN);

//		TickAccessMulti<TradeInfo> tat;
		// EXPER
		// This code will use trades from the NASDAQ feed.
		//vector<string> bkDirs=FindAllSubdirs("\\\\smrc-ltc-mrct50\\gf0\\book_us\\inetbook");
		//for(unsigned u=0;u<bkDirs.size();++u)
		//{
		//	// tat.AddRoot(bkDirs[u]);
		//	tp.AddTradeRoot(bkDirs[u],rfArgs->longISIN);
		//}

		// This code will use the trades from the CQS feed.
		tp.AddTradeRoot(nbboDir1,rfArgs->longISIN);
		tp.AddTradeRoot(nbboDir2,rfArgs->longISIN);

//		string usbookdir = "\\\\smrc-ltc-mrct50\\gf0\\book_us\\"; // 20120117
//		string nysebookdir = "nysebook\\";
//		if(rfArgs->idt >= 20080602)
//			nysebookdir = "nyseultrabook\\";
//
//		int nUSDirs=20;
//		int nUSBooks=5;
//		vector<string> dirNum; 
//		dirNum.resize(nUSDirs); 
//		dirNum[0]="1"; dirNum[1]="2"; dirNum[2]="3"; dirNum[3]="4"; dirNum[4]="5"; 
//		dirNum[5]="6"; dirNum[6]="7"; dirNum[7]="8"; dirNum[8]="9"; dirNum[9]="10"; 
//		dirNum[10]="11"; dirNum[11]="12"; dirNum[12]="13"; dirNum[13]="14"; dirNum[14]="15"; 
//		dirNum[15]="16"; dirNum[16]="17"; dirNum[17]="18"; dirNum[18]="19"; dirNum[19]="20"; 
//		vector<string> dirName; 
//		dirName.resize(nUSBooks); 
//		dirName[0]="inetbook\\"; dirName[1]="arcabook\\"; dirName[2]=nysebookdir; dirName[3]="batsbook\\"; dirName[4]="edgx\\"; 
//		char* exLetters="QPNZD";
////		if(strlength(exletters)!=nUSBooks)
////		{	ERROR_HANDLER("wrong number of ex letters",EL_FATAL);
////		}
//	//	obav.resize(nUSBooks);
//		for(int s=0;s<nUSBooks;s++)
//		{
//			char x = exLetters[s];
//			for(int b=0;b<nUSDirs;b++)
//			{
//				tp.AddBookRoot(x,usbookdir + dirName[s] + dirNum[b],rfArgs->longISIN);
//			}
//		}

		map<char,string> bookRoots;
		bookRoots['C']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\batsbook";
		bookRoots['D']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\edgx";
		bookRoots['J']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\edga";
		bookRoots['N']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\nyseultrabook";
		bookRoots['P']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\arcabook";
		bookRoots['Q']="\\\\smrc-ltc-mrct50\\gf0\\book_us\\inetbook";

		for ( map<char,string>::iterator it = bookRoots.begin();
			it != bookRoots.end(); ++it )
		{
			vector<string> bkDirs = FindAllSubdirs(it->second);
			
			for ( unsigned u=0; u < bkDirs.size(); ++u )
			{
				tp.AddBookRoot( it->first, bkDirs[u] );
				tp.AddBookTradeRoot( it->first, bkDirs[u] );
			}
		}
	}
	else
	{
		tp.AddNbboRoot((*rfArgs->tDSources)[vtdataidx[0]][1].c_str(),rfArgs->longISIN);
		tp.AddTradeRoot((*rfArgs->tDSources)[vtdataidx[0]][1].c_str(),rfArgs->longISIN);

		for(int s=0;s<vtdataidx.size();s++)
			if(vtdataidx[s]>=0)
			{
				char x = rfArgs->exinfo->exchanges[s].c_str()[0];
				tp.AddBookRoot(x,(*rfArgs->tDSources)[vtdataidx[s]][6].c_str(),rfArgs->longISIN);
			}		
	}

	// EXPER -- map of first trade times for NYSE names
	std::map<std::string,int> first_trades;
	StringSet nyse_names_today;

	if ( rfArgs->model == 120 )
	{
		int NyseExCode = 1;

		IntStringSetMap::const_iterator nmi = rfArgs->NyseNameMap->find(idate);
		assert( nmi != rfArgs->NyseNameMap->end() );

		nyse_names_today = nmi->second;
		first_trades = FirstTradeTimes( nyse_names_today, idate, NyseExCode );
	}

	// EXPER -- get medNtrades, from the book trades only.
	std::map<std::string, double> medNbooktradesmap = GetMedianBooktrades( idate );

	int totEvPts = 0;
	int totEvPts2 = 0;
	long transitoryRegSamples = 0;
	long transitoryNbboEvents = 0;
	long transitoryBooktradeEvents = 0;

	int totRegSamplePts = 0;
	int totNbboEventPts = 0;
	int totBooktradePts = 0;

	for ( map<string,int>::const_iterator itIdx = rfArgs->itStart;
		itIdx != rfArgs->itEnd; ++itIdx )
	{
		int i = itIdx->second;
		int idx = -1;
		map<string,int>::const_iterator iteru = rfArgs->todaysUidMap->find( rfArgs->sig[i].uid );
		if ( iteru != rfArgs->todaysUidMap->end() )
		{ idx = iteru->second; }
		else
		{ continue; }

		string symbol = rfArgs->sig[i].ticker;
		string uid = rfArgs->sig[i].uid;

		if ( uid == "CIEN" )
		{
			std::cout << "REACHED SYMBOL: " << symbol << std::endl;
		}

		SignalCalculator sigc ( openMsecs, closeMsecs, 0.05, &(rfArgs->sig[i]) );

		// EXPER -- probabalistic sampling.  we want roughly the same number of
		// samples as the regular 30s sampling scheme will provide.
		double medNquotes = rfArgs->sig[i].medNquotes;
		double medNtrades = rfArgs->sig[i].medNtrades;
		double medNbooktrades = medNbooktradesmap[symbol];
		sigc.desiredSamples = (closeMsecs - openMsecs) / (30*SECONDS);

		if ( medNquotes == 0 )
		{ std::cerr << "Warning: medNquotes == 0 for " << symbol << " on " << idate << std::endl; }
		if ( medNtrades == 0 )
		{ std::cerr << "Warning: medNtrades == 0 for " << symbol << " on " << idate << std::endl; }
		if ( medNtrades == 0 )
		{ std::cerr << "Warning: medNbooktrades == 0 for " << symbol << " on " << idate << std::endl; }

		sigc.quoteSampleProbability = (medNquotes > 0) ? (sigc.desiredSamples / medNquotes) : -1;
		sigc.tradeSampleProbability = (medNtrades > 0) ? (sigc.desiredSamples / medNtrades) : -1;
		sigc.booktradeSampleProbability = (medNbooktrades > 0) ? (sigc.desiredSamples / medNbooktrades) : -1;

		std::cout << "Setting sample probabilities " << symbol << "  " << sigc.desiredSamples << std::endl;
		std::cout << "    Quotes: " << medNquotes << "    " << sigc.quoteSampleProbability << std::endl;
		std::cout << "    Trades: " << medNtrades << "    " << sigc.tradeSampleProbability << std::endl;
		std::cout << "    BookTrades: " << medNbooktrades << "    " << sigc.booktradeSampleProbability << std::endl;

		tp.SetConsumer(&sigc);

		tp.StartSymbol(symbol,sampleMsecsVect);

		// EXPER
		if ( rfArgs->model == 120 &&
			!first_trades.empty() &&  // we have a valid set of first trade times
			nyse_names_today.end() != nyse_names_today.find(symbol) )  // this is a NYSE name
		{
			// Set the end of the NYSE auction.
			std::map<std::string,int>::const_iterator fti = first_trades.find(symbol);
			if ( first_trades.end() != fti )
			{
				int first_trade_time = fti->second;
				tp.SetEndOfAuction( 'N', first_trade_time );
			}
		}

		tp.Run();

		// fill in 
	/*	for(int u=0; u<sigc.tIv.size(); u++)
		{
			if(rfArgs->sig[i].adjprevclose > 0)
				sigc.tIv[u].logPrice = log10(rfArgs->sig[i].adjprevclose);
			sigc.tIv[u].exchange = rfArgs->sig[i].exchange;
			sigc.tIv[u].TOBoff1 = 0;
			if(rfArgs->sig[i].avgdlyvolume > 0)
				sigc.tIv[u].logVolu     = log10(rfArgs->sig[i].avgdlyvolume);
			sigc.tIv[u].medVolat    = rfArgs->sig[i].avdlyvolat; 
			sigc.tIv[u].hiloLag1Rat = rfArgs->sig[i].hiloLag1Rat;	
		}*/

	/*	for(unsigned x=0;x<sigc.sigs.size();++x)
		{	 fs << idate << "	" << uid;
			{
				for(unsigned y=0;y<sigc.sigs[x].size();++y)
					fs << "	" << sigc.sigs[x][y];
				fs << " " << 1000*sigc.sigs[x][0];
			}
			fs << endl;
		} */

		// check something 
		//float nTransB = 0, nTransA = 0;
		//int tmpsize = int(sigc.tIv.size());
		//for(int kt =0; kt < sigc.tIv.size(); kt++)
		//{
		//	if(sigc.tIv[kt].askPersists == 0)
		//		nTransA++;
		//	if(sigc.tIv[kt].bidPersists == 0)
		//		nTransB++;
		//}
		//nTransA /= tmpsize;
		//nTransB /= tmpsize;
		//cout << "nTot" << "\t" << sigc.tIv.size() << "\t" << "nTransA" << "\t" << nTransA << "\t" << 
		//	"nTransB" << "\t" << nTransB << endl; 

		// write mixed regular and ev samples 
		//wEventSigBinary(rfArgs->sig[i],sigc.tIv, &fsWriteEV, &fsWriteTxtEV, totEvPts, -1); // totEvPts);   
		//wEventSigBinary(rfArgs->sig[i],sigc.tIv, &fsWriteEV, &fsWriteTxtEV, totEvPts,-1)
		// just write ev samples 
		//wEventSigBinary(rfArgs->sig[i],sigc.tIv, &fsWriteEVPure, &fsWriteTxtEVPure, totEvPts2, 2); // totEvPts); 

		// Write binary signal files.  To write multiple sampleTypes, bitwise "or".
		// e.g. REGULAR_SAMPLE|NBBO_EVENT|TRADE_EVENT
		// EXPER -- writing all 3 sampling types at once, need a directory for each.
		int filesToWrite = REGULAR_SAMPLE|NBBO_EVENT|BOOK_TRADE_EVENT;
		//int filesToWrite = BOOK_TRADE_EVENT;

		if ( REGULAR_SAMPLE & filesToWrite )
		{
			std::cout << "REGULAR\t";
			wEventSigBinary ( sigc, rfArgs->sig[i], &fs_reg_bin, &fs_reg_txt,
				totRegSamplePts, transitoryRegSamples, REGULAR_SAMPLE );
		}

		if ( NBBO_EVENT & filesToWrite )
		{
			std::cout << "NBBO\t";
			wEventSigBinary ( sigc, rfArgs->sig[i], &fs_nbbo_bin, &fs_nbbo_txt,
				totNbboEventPts, transitoryNbboEvents, NBBO_EVENT );
		}

		if ( BOOK_TRADE_EVENT & filesToWrite )
		{
			std::cout << "BOOKTRADE\t";
			wEventSigBinary ( sigc, rfArgs->sig[i], &fs_tbev_bin, &fs_tbev_txt,
				totBooktradePts, transitoryBooktradeEvents, BOOK_TRADE_EVENT );
		}
	}

	std::cout << "Transitory ratios:    "
		<< "regular: " << (double(transitoryRegSamples)/double(totRegSamplePts))
		<< "  nbbo: " << (double(transitoryNbboEvents)/double(totNbboEventPts))
		<< "  booktrade: " << (double(transitoryBooktradeEvents)/double(totBooktradePts))
		<< std::endl;
	std::cout << "Transitory counts:    "
		<< "regular: " << transitoryRegSamples << " " << totRegSamplePts
		<< "  nbbo: " << transitoryNbboEvents << " " << totNbboEventPts
		<< "  booktrade: " << transitoryBooktradeEvents << " " << totBooktradePts
		<< std::endl;

	rfArgs->finished = 1;

	return;
}


//initialize member variables
SignalCalculator::SignalCalculator(int openMsecs_,int closeMsecs_, double maxValidSpread_, SigC *sig_)
{	openMsecs=openMsecs_;
	closeMsecs=closeMsecs_;
	maxValidSpread=maxValidSpread_;
	fillImb=0.;
	firstQuote.Clear();
	sig = sig_;
	high = 0.;
	low = FLT_MAX;
	nTrdsD=nTrds300=nTrds900=0;;
	sumTrdsPriceD=sumTrdsPrice300=sumTrdsPrice900=0.; 
	w300 = w900 = trdHistory.end();
//	wasATrd=0;
	trPrice=0;
	trMsecs=0; //?

	sampleType = -1;  // 0 reg; 1 trd; 2 qt; -1 don't know 
	hasBeenPriorTrd = 0; // not initialized   
//	eventWasTrdEvent=0;
//	hasBeenPriorTrd=0; 

	meanTrdPriceD = 0; 
	meanTrdPrice300 = 0; 
	meanTrdPrice900 = 0; 
	lastEvTime = 0; 
}

//clean up (nothing to do)
SignalCalculator::~SignalCalculator(void)
{
}


// EXPER
double SignalCalculator::Rand01()
{
	// return a random number in [0,1]
	return ( rng.rnd() / (double)KS_RAND_MAX );
}


// EXPER
double SignalCalculator::LaggedMret
(
    int msecs,
    int lag,
    const QuoteInfo & nbbo,
    TickProvider<TradeInfo,QuoteInfo,OrderData>* provider
) const
{
    // NbboAhead adds 999ms to the time, so that a standard lag
    // is used for lags based on events.
	QuoteInfo qi = ( msecs-lag >= firstQuote.msecs ) ?
        provider->NbboAhead( msecs-lag ) :
        firstQuote;

    double mret = ( qi.bid > 0 &&
                    qi.ask > 0 &&
                    fabs( sprd_bps(qi) ) < SKIP_QT ) ?
        ( BASIS_PTS * ( mid(nbbo) / mid(qi) - 1. ) ) :
        0.;

    return ( mret );
}


//this function is called by NbboCB and RegularCB and does the actual calculations 
void SignalCalculator::NewSig( int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider )
{
	// EXPER 
	if ( 0 == firstQuote.msecs )
	{ return; }

	double spxPspx=0;
	double mret300=0;
	double mret300lag=0;
	double midOffs=0;
	double sRat=0;
	double target=0.;

	tIInit(tI);
	tI.msecs = msecs - openMsecs;
	if(tI.msecs == 120000)
	{
		int junk = 0; 
	}

	tI.time = float(tI.msecs) / 1000.0;

	tI.tsincelastevent = tI.time - lastEvTime;

	if(sig->adjprevclose > 0)
		tI.logPrice = log10(sig->adjprevclose);
	tI.exchange = sig->exchange;
	tI.TOBoff1 = 0;
	if(sig->avgdlyvolume > 0)
		tI.logVolu     = log10(sig->avgdlyvolume);
	tI.medVolat    = sig->avdlyvolat; 
	tI.hiloLag1Rat = sig->hiloLag1Rat;	
	// EXPER
	tI.hiloQAI = sig->hiloQAI;
	tI.hiloLag1Open = sig->hiloLag1Open; 

	// tradeInfo
//	tI.wasATrd = wasATrd;

	tI.hasBeenPriorTrd = hasBeenPriorTrd; 
	tI.sampleType = sampleType; 
// unset wasATrd
//	if(wasATrd)
//	{
//		int junk = 0; 
//	}
// wasATrd = 0; 

	double hiLoD=0;
	if(high+low>0)
		hiLoD=BASIS_PTS*(high-low)/(high+low);
	if(hiLoD > minHiLoD)
		tI.relativeHiLo = (2*trPrice - high - low)/(high-low);

	double hiLoDL1=0;
	if(sig->hiLag1+sig->loLag1>0)
		hiLoDL1=BASIS_PTS*(sig->hiLag1-sig->loLag1)/(sig->hiLag1+sig->loLag1);
	if(hiLoDL1>minHiLoD)
		tI.hiloLag1 = (2*trPrice - sig->hiLag1 - sig->loLag1)/(sig->hiLag1-sig->loLag1);

	// update the iterators which point to the appropriate lagged times  
	for ( ; trdHistory.end() != w900 && ( w900->msec <= (msecs - 900000) ); ++w900 )
	{
		nTrds900--;
		sumTrdsPrice900 -= w900->tradep;
	}

	for ( ; trdHistory.end() != w300 && ( w300->msec <= (msecs - 300000) ); ++w300 )
	{
		nTrds300--;
		sumTrdsPrice300 -= w300->tradep;
	}
		
	if(nTrdsD>0)
		meanTrdPriceD = sumTrdsPriceD/nTrdsD; 

	if(nTrds300>0)
		meanTrdPrice300 = sumTrdsPrice300/nTrds300; 

	if(nTrds900>0)
		meanTrdPrice900 = sumTrdsPrice900/nTrds900; 

	// dump stuff that we don't need any more 
	if ( trdHistory.end() != w900 )
	{
		trdHistory.erase(trdHistory.begin(),w900);
	}

	if(meanTrdPriceD > 0)
	{
		if(nTrds300 > 9)
			tI.bollinger300 = meanTrdPrice300/meanTrdPriceD - 1; 
		if(nTrds900 > 9)
			tI.bollinger900 = meanTrdPrice900/meanTrdPriceD - 1;
	}

	if( msecs - trMsecs <= 1000 * OM_STALE_TRD )
		tI.fillImb = fillImb; 

	QuoteInfo nbbo = provider->Nbbo();

//	double midPrice=0.5*(nbbo.ask+nbbo.bid);
//	double spread=nbbo.ask -nbbo.bid;
//	if(spread<0.0001)
//		spread=0.0001;

	tI.midP = 0.5 * (nbbo.ask + nbbo.bid);
	tI.spreadD = nbbo.ask - nbbo.bid;  // BASIS_PTS * 2.0 * float((nbbo.ask - nbbo.bid))/(nbbo.ask + nbbo.bid);
	tI.bid = nbbo.bid;
	tI.ask = nbbo.ask;

	if ( tI.spreadD < minSprdOff )
	{ tI.spreadD = float(minSprdOff); }

	if ( tI.midP <= 0.0001 || tI.spreadD > maxValidSpread*tI.midP )  //nbbo invalid: no signal calc.
	{ return; }

//	if(!provider->CalcReturn(msecs+1000,msecs+61000,&target))//use this funtion calulate targets, will return false if target is invalid
//	if(!provider->CalcReturn(msecs+1000,msecs+61000,&target))//use this funtion calulate targets, will return false if target is invalid
//		return;

//	if(!provider->CalcReturn(msecs,msecs+60000,&target))//use this funtion calulate targets, will return false if target is invalid
//		return;

//	cout << msecs-openMsecs << "\t" <<  nbbo.msecs << endl;

	tI.qI = ((float)(nbbo.bidSize - nbbo.askSize))/(nbbo.bidSize + nbbo.askSize);
	tI.sprd = BASIS_PTS * tI.spreadD/tI.midP; 

	QuoteInfo qu60Fut;
	if(msecs+60000 <= closeMsecs)
		qu60Fut=provider->NbboAt(msecs+60000);
	else
		qu60Fut=provider->NbboAt(closeMsecs-1);

	// EXPER
	if ( qu60Fut.bid > 0 && qu60Fut.ask > 0 )
	{	
		target = BASIS_PTS * ( mid(qu60Fut) / tI.midP - 1. );
		tI.target60sec =  target;
		
		// EXPER
		if ( fabs(tI.target60sec) > OM_MAX_RET )
		{
			tI.target60sec = 0;
		}

		// EXPER should be clipped?
		if(fabs(tI.target60sec) > OM_MAX_CLIP )
		{
			tI.target60sec = OM_MAX_CLIP  * sgn(tI.target60sec);
		}
	}

	// checking to see if bid or ask are transitory
	// This is done in the TimeCB().
	/*
	QuoteInfo qu5msFut;
	if(msecs+5 <= closeMsecs)
		qu5msFut=provider->NbboAt(msecs+5);
	else
		qu5msFut=provider->NbboAt(closeMsecs-1);

	if(qu5msFut.bid>0&&qu5msFut.ask>0)
	{	
		if(qu5msFut.ask > nbbo.ask)
			tI.askPersists = 0;
		if(qu5msFut.bid < nbbo.bid)
			tI.bidPersists = 0;
	}*/

	IdxFutForec iff=provider->IdxFutForecast(msecs);    //extract the current idx/future predictions
	tI.spxPspx= BASIS_PTS*iff.spxPspx;
	tI.spfPspx = BASIS_PTS*iff.spfPspx; 
	tI.rusfPspx = BASIS_PTS*iff.rusfPspx; 

	tI.lcPlc = BASIS_PTS*iff.lcPlc;
	tI.spfPlc = BASIS_PTS*iff.spfPlc; 
	tI.rusfPlc = BASIS_PTS*iff.rusfPlc;

	// Calculate lagged returns, use stored sampled nbbo data for the past and current nbbo
	
	// EXPER
	tI.mret5   = LaggedMret( msecs, 5*SECONDS, nbbo, provider );
	tI.mret15  = LaggedMret( msecs, 15*SECONDS, nbbo, provider );
	tI.mret30  = LaggedMret( msecs, 30*SECONDS, nbbo, provider );
	tI.mret60  = LaggedMret( msecs, 60*SECONDS, nbbo, provider );
	tI.mret120 = LaggedMret( msecs, 120*SECONDS, nbbo, provider );
	tI.mret300 = LaggedMret( msecs, 300*SECONDS, nbbo, provider );
	tI.mret600 = LaggedMret( msecs, 600*SECONDS, nbbo, provider );

	tI.mret300L = tI.mret600 - tI.mret300;

	if ( fabs(tI.mret60) > OM_MAX_RET )  // too large a return
	{ return; }

	// clip 60, 300, and 300L since they are in the linear model	
	if ( fabs(tI.mret60) > OM_MAX_CLIP )
	{ tI.mret60 = OM_MAX_CLIP * sgn(tI.mret60); }
	
	if ( fabs(tI.mret300) > TM_RET300_SIG_CLIP )
	{ tI.mret300 = TM_RET300_SIG_CLIP * sgn(tI.mret300); }    // EXPER
	
	if ( fabs(tI.mret300L) > TM_RET300_SIG_CLIP )
	{ tI.mret300L = TM_RET300_SIG_CLIP * sgn(tI.mret300L); }    // EXPER

	//for lagged returns just use the same function as for the target
//	provider->CalcReturn(msecs-300000,msecs-600000,&mret300lag);

	getBookSigs( msecs, provider, nbbo );

	//example how calculate tob signals
	TobSnapshot<QuoteInfo>* tob=provider->Tob();
//EXPER - DIFFERENT FOR US?
	const int maxLevels=10;
	const QuoteInfo* bidSideTob[maxLevels],*askSideTob[maxLevels];
	int nTobMarkets;
	tob->BidSide((const QuoteBinInfo**)bidSideTob,&nTobMarkets,N_BOOK_LEVELS);
	tob->AskSide((const QuoteBinInfo**)askSideTob,&nTobMarkets,N_BOOK_LEVELS);
	if(nTobMarkets>=2)
	{	if(fabs(askSideTob[0]->ask-nbbo.ask)<0.002 && fabs(bidSideTob[0]->bid-nbbo.bid)<0.002)
		{	
			for(int m=1;m<nTobMarkets;m++)
			{
				if(askSideTob[m]->askSize > 0 && bidSideTob[m]->bidSize > 0)
				{
					double spreadm=askSideTob[m]->ask-bidSideTob[m]->bid;
					double midm = .5*(askSideTob[m]->ask+bidSideTob[m]->bid); 
					if(fabs(spreadm/tI.midP)<maxValidSpread && midm >= MIN_PRICE)
					{	
						if(spreadm<minSprdOff)
							spreadm=minSprdOff;
						midOffs=(midm/tI.midP -1.)*(tI.spreadD/spreadm);
						
						double qtSize = askSideTob[m]->askSize + bidSideTob[m]->bidSize;			
						double quimM=(bidSideTob[m]->bidSize - askSideTob[m]->askSize)/qtSize;
						if(m==1)
						{
							tI.TOBoff1 = BASIS_PTS*midOffs;	
							tI.TOBqI2 = quimM; 
						}
						else if(m==2)
						{
							tI.TOBoff2 = BASIS_PTS*midOffs;
							tI.TOBqI3 = quimM;
						}
					}
				}
			}


		}
	}

	//store the signals for this data point in a vector
	vector<double> sigVect;
////	sigVect.push_back(0.001*(msecs-openMsecs)); // changed this to be able to line up ticks for signal comps
//	sigVect.push_back(.001*(msecs-openMsecs));
//	sigVect.push_back((double)isEvt);
//	sigVect.push_back(fillImb);
//	sigVect.push_back(spxPspx);
//	sigVect.push_back(mret300);
//	sigVect.push_back(mret300lag);
//	sigVect.push_back(midOffs);
//	sigVect.push_back(sRat);
//	sigVect.push_back(target);

	sigs.push_back(sigVect);
	tIv.push_back(tI);

	// Set a time callback for this sample.
	// We need to know if the quote is still around 5ms later.
	// This test for transitory quotes is done in TimeCB().
	provider->SetTimeCB( msecs+5, (void*)(tIv.size()-1) );
}


void SignalCalculator::getBookSigs
(
    int msecs,
	TickProvider<TradeInfo,QuoteInfo,OrderData>* provider,
	QuoteInfo & nbbo
)
{
//	example how to calculate book signals
// EXPER what should maxLevels be? 
	// some variables we need for the book signals 
	const unsigned nVolFrac=6;
	double bookDepthMO[nVolFrac]={0,0,0,0,0,0};
	const unsigned nSprdBins=7;
	double bookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	double vBookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
	const double volumeFrac[nVolFrac]={0.01,0.02,0.04,0.08,0.16,0.32};
	const double sprdBins[nSprdBins]={0.25,0.5,1.,2.,4.,8.,16.};
//EXPER - DIFFERENT FOR US?
	int maxLevels = 10;

	if ( sig[0].smodel == 101 || sig[0].smodel == 120 )
	{
		maxLevels = 1000;
	}

	OrderBk<OrderData>* compBk=provider->CompBk();
	//const OrderData* bidSideBook[maxLevels],*askSideBook[maxLevels];
	std::vector<OrderData*> bsb ( maxLevels );
	std::vector<OrderData*> asb ( maxLevels );

	const OrderData ** bidSideBook = (const OrderData **) &bsb[0];
	const OrderData ** askSideBook = (const OrderData **) &asb[0];

	int nBidLevels,nAskLevels;
	// EXPER lot size 
int lotSize = 1; // or 100?
	compBk->GetBidSideBook(maxLevels,bidSideBook,&nBidLevels,lotSize);
	compBk->GetAskSideBook(maxLevels,askSideBook,&nAskLevels,lotSize);

	if(nBidLevels>=2 && nAskLevels>=2 && fabs(bidSideBook[0]->RealPrice()-nbbo.bid)<0.001 && 
		fabs(askSideBook[0]->RealPrice()-nbbo.ask)<0.001   
		&& bidSideBook[0]->size > 0 && askSideBook[0]->size > 0 )	
	{	
		//double midPrice1=0.5*(askSideBook[1]->RealPrice() +bidSideBook[1]->RealPrice());
		//double spread1=askSideBook[1]->RealPrice() -bidSideBook[1]->RealPrice();
		//if(spread1<0.0001)
		//	spread1=0.0001;
		//if(midPrice1>0.&&spread1< maxValidSpread*tI.midP)
		//{
		//	tI.BsRat1=tI.spreadD/spread1;
		//}
	


			//		double spreadOff=askSide[0]->RealPrice() - bidSide[0]->RealPrice();
			//		spreadOff = max(minSprdOff, spreadOff);

					double bbboSize = askSideBook[0]->size + bidSideBook[0]->size;
			//		if(bbboSize <= 0)
			//			continue; 
			//		double spreadper = spreadOff;

			//		if(midPrice>0)G
			//			spreadper = BASIS_PTS * spreadOff/midPrice;

			//		if( fabs(spreadper) > SKIP_QT ||  midPrice <= MIN_PRICE)  // added on 1/6/2005 
			//			continue;
	
					// EXPER
					double mid0 = 0.5 * (askSideBook[0]->price + bidSideBook[0]->price);
					
					int nLevels = (nBidLevels < nAskLevels) ? nBidLevels : nAskLevels;
					// EXPER	
					float pmedmedSprd= sig->medSprd * mid0 / 10000.;
					float avgdlyvolume = sig->avgdlyvolume;
					// EXPER
					calcBookDepthSigsMO(nLevels,bidSideBook,nLevels,askSideBook,mid0/10000.,tI.spreadD,avgdlyvolume,nVolFrac,volumeFrac,bookDepthMO);
					calcBookDepthSigsQI(nLevels,bidSideBook,nLevels,askSideBook,mid0/10000.,pmedmedSprd,nSprdBins,sprdBins,bookDepthQI,vBookDepthQI,avgdlyvolume);

					tI.BOffmedVol01 = bookDepthMO[0]; 
					tI.BmedSprdqI1  = bookDepthQI[2]; 
					tI.BmedSprdqI2  = bookDepthQI[3]; 
					tI.BmedSprdqI4  = bookDepthQI[4]; 

					double inputs[maxBookSigs];// array for the input signals
					memset((void*)inputs,0,(maxBookSigs)*sizeof(double));

					int nLevelsUsed = min(nLevels, N_BOOK_LEVELS);
					double sizeratMax = 20;

					for(int x=0;x<nLevelsUsed;++x)
					{	
						double qtSize = askSideBook[x]->size + bidSideBook[x]->size;
						double midX=0.5*(askSideBook[x]->price + bidSideBook[x]->price);
						double spreadX=askSideBook[x]->price - bidSideBook[x]->price;
						double spreadOffX = max(minSprdOff*10000., spreadX);

						double spreadOffXper;
						// EXPER
						//spreadOffXper = BASIS_PTS * spreadOffX/tI.midP;
						spreadOffXper = BASIS_PTS * spreadOffX / mid0;
						// if the sprd is too wide continue (slightly redundant)
						if(spreadOffXper > SKIP_QT || midX <= MIN_PRICE * 10000)
							continue; 

						if(askSideBook[x]->size > 0 && bidSideBook[x]->size > 0)
						{	
							double quimX=((double)bidSideBook[x]->size - (double)askSideBook[x]->size)/qtSize;
							inputs[4*x]=quimX;//quote imbalance
							if(x>0 && spreadX > 0)
							{
								// EXPER
								//inputs[4*x-3]=BASIS_PTS * (midX/tI.midP-1.)*(tI.spreadD/spreadOffX); // offset
								inputs[4*x-3] = BASIS_PTS * (midX/mid0-1.)*(10000.*tI.spreadD/spreadOffX); // offset
								inputs[4*x-2]=qtSize/bbboSize;   // qutRat
								if(sizeratMax > 0.0 && inputs[4*x-2] >  sizeratMax) inputs[4*x-2]=sizeratMax;
								inputs[4*x-1]=10000.*tI.spreadD/spreadX;
							}
						}
					}
					
					tI.BsRat1  = inputs[3];	
					tI.BsRat2  = inputs[7];
					tI.BqI2  = inputs[4];    //  qutImb  
					tI.Boff1 = inputs[1];
					tI.Boff2 = inputs[5]; 
	}

	return;
}

// this function will be called whenever (right after) the nbbo changes during regular trading hours
void SignalCalculator::NbboCB(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider)
{	
	if ( firstQuote.msecs == 0 && msecs > openMsecs )
	{
		QuoteInfo newNbbo = provider->Nbbo(); 

		// EXPER
		if ( newNbbo.bidSize > 0 &&
			newNbbo.askSize > 0 &&
			newNbbo.ask > 0 &&
			newNbbo.bid > 0 && 
			sprd_bps(newNbbo) >= 0 &&
			sprd_bps(newNbbo) < SKIP_QT )
		{ firstQuote = newNbbo; }
	}

	sampleType = NBBO_EVENT;
	lastEvTime = (msecs - openMsecs) / SECONDS;

	if ( Rand01() > quoteSampleProbability )
	{
		return;
	}

	NewSig( msecs, provider );
}

// this function will be called right after each trade
void SignalCalculator::TradeCB(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider)
{
	trdInfo.validt = 0;

	QuoteInfo nbbo = provider->Nbbo();
	TradeInfo trade = provider->LastTrade();
	double mid = 0.5 * (nbbo.bid + nbbo.ask);
	double spread = nbbo.ask - nbbo.bid;

	if ( mid > 0. && spread <= maxValidSpread*mid && trade.price>0. && spread > 0.00005 )
	{
		// EXPER -- move fillImb calculations to BookTradeCB().
		//fillImb = 2.*(trade.price - mid)/spread;
		trdInfo.validt = 1; 
	}
	//else
	//	fillImb=0.;

	// EXPER
	//if ( fabs(fillImb) > OM_FILL_IMB_CLIP )
	//{
	//	fillImb = OM_FILL_IMB_CLIP * sgn( fillImb );
	//}

	trPrice = trade.price;
	trMsecs = msecs; 
	lastTrade = trade;
	
//	if(wasATrd == 0) // no prior trades
	//if(hasBeenPriorTrd == 0) // no prior trades
	//{
	//	high = low = trade.price; 
	//}

	if(trade.price > high)
		high = trade.price;
	if(trade.price < low)
		low = trade.price; 

	//double hiLoD=0;
	//if(high+low>0)
	//	hiLoD=BASIS_PTS*(high-low)/(high+low);
	//if(trade.price >= high - OM_HILO_TOL && hiLoD > minHiLoD ) 
	//{
	//	tI.hilo = 1.;
	//}
	//if(trade.price <= low + OM_HILO_TOL &&  hiLoD > minHiLoD )   
	//{
	//	tI.hilo = -1.;
	//} 
	//if(hiLoD > minHiLoD)
	//	relativeHiLo = (2*trade.price - high - low)/(high-low);
	//else
	//	relativeHiLo =	0;

	// 
	trdInfo.msec = msecs;
	trdInfo.time = (msecs - openMsecs)/1000.; 
	trdInfo.tradep = trade.price;
	trdHistory.push_back(trdInfo); 

	nTrdsD++; 
	sumTrdsPriceD += trade.price; 
	nTrds300++;
	sumTrdsPrice300 += trade.price;
	nTrds900++;
	sumTrdsPrice900 += trade.price;

	//if(nTrdsD == 1)
	//{
	//	w300 = w900 = trdHistory.begin();
	//}

	if( w300 == trdHistory.end() )
	{
		list<tInfo>::reverse_iterator ri = trdHistory.rbegin();
		advance(ri,1);
		w300 = ri.base();
	}
	if( w900 == trdHistory.end() )
	{
		list<tInfo>::reverse_iterator ri = trdHistory.rbegin();
		advance(ri,1);
		w900 = ri.base();
	}

//	wasATrd = 1;

	sampleType = TRADE_EVENT;
	hasBeenPriorTrd = 1; // not initialized
	lastEvTime = (msecs - openMsecs) / SECONDS;

	if ( Rand01() > tradeSampleProbability )
	{
		return;
	}

	NewSig( msecs, provider );
}

// A trade from the actual book/exchange, not from consolidated feed.
void SignalCalculator::BookTradeCB(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider)
{
	//EXPER -- move fillImb calculations to BookTradeCB().
	TradeInfo trade = provider->LastBookTrade();
	QuoteInfo bbo = provider->Bbo( (unsigned char)trade.flags );
	double mid = 0.5 * (bbo.bid + bbo.ask);
	double spread = bbo.ask - bbo.bid;

	fillImb = 0.;
	trdInfo.validt = 0;

	if ( mid > 0. &&
		spread <= (maxValidSpread * mid) &&
		trade.price > 0. &&
		spread > 0.00005 )
	{
		trdInfo.validt = 1;

		lastBookTrade = trade;

		// Only set the fillImb to -1, 0 or 1.
		if ( fabs(bbo.ask - trade.price) < 0.00005 )
		{ fillImb = 1.; }
		else if ( fabs(bbo.bid - trade.price) < 0.00005 )
		{ fillImb = -1.; }
	}

	sampleType = BOOK_TRADE_EVENT;
	hasBeenPriorTrd = 1;
	lastEvTime = (msecs - openMsecs) / SECONDS;

	if ( Rand01() > booktradeSampleProbability )
	{
		return;
	}

	NewSig( msecs, provider );
}

// this function will be called when a regular sample point is reached
void SignalCalculator::RegularCB(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider)
{
	sampleType = REGULAR_SAMPLE;
	NewSig( msecs, provider );
}

// The time msecs has been reached.
void SignalCalculator::TimeCB (int msecs, TickProvider<TradeInfo,QuoteInfo,OrderData>* provider, void* ref)
{
	// Check if the bid and ask persist now that it is some time later.
	int tii = (int)ref;
	treeInputs & ti = tIv[tii];

	QuoteInfo nbbo = provider->Nbbo();
	
	if ( nbbo.bid < ti.bid - 0.0001 )
	{
		ti.bidPersists = 0;
	}

	if ( nbbo.ask > ti.ask + 0.0001 )
	{
		ti.askPersists = 0;
	}
}
