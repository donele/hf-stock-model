#include "precompile.h"
#include "HFStockParams.h"
#include <algorithm>

using namespace std;


void FilteredReturns(const hfoLinFrc<LinInput26>& lfrc,const HFOptInputs& hfoInputs,double *uRet,double *parRet,double *volRet,double *cntrRet)
{     *uRet=*parRet=*volRet=*cntrRet=0.;
   //   if(hfoInputs.term>=0 && hfoInputs.term<(int)lfrc.Weights().size())
   //   {     
		 // const vector<double>& wts=lfrc.Weights()[hfoInputs.term][hfoInputs.delta];
   //       for(unsigned u=0;u<HFO_RET_NSTEPS;++u)
   //       {  
			//*uRet+=wts[u]*hfoInputs.uRets[u];
			//*parRet+=wts[u+HFO_RET_NSTEPS]*hfoInputs.parRets[u];
			//*volRet+=wts[u+2*HFO_RET_NSTEPS]*hfoInputs.volRets[u];
			//*cntrRet+=wts[u+3*HFO_RET_NSTEPS]*hfoInputs.cntrRets[u];
   //       }     
   //  }
}

//void LoadTomData(int tomDate,const ContractMasks& cm,const TickerHistory& th,map<int,pair<double,double> >* tomData)
//{	tomData->clear();
//
//	ODBCConnection odbcHfo("hfOptions","mercator1","DBacc101");
//	ODBCConnection odbcChara("hfStock","mercator1","DBacc101");
//	vector<vector<string> > records;
//	char sqlCmd[LARGEBUFFSIZE];
//
//	vector<string> uSyms=cm.UnderSyms();
//
//	//skip all names that have corporate action adjustments
//	sprintf(sqlCmd,"select distinct(RTRIM(uniqueID)) FROM stockCharacteristics "
//		"where idate=(select max(idate) from stockCharacteristics where idate <%d) "
//					"AND abs(1.-adjust)>0.003",tomDate);
//	odbcChara.ReadTable(sqlCmd,&records);
//	vector<string> caSyms;
//	for(unsigned u=0;u<records.size();++u)
//	{	string symbol=th.UniqueToTicker(records[u][0],tomDate);
//		if(symbol!=""&&binary_search(uSyms.begin(),uSyms.end(),symbol))
//			caSyms.push_back(symbol);
//	}
//	sort(caSyms.begin(),caSyms.end());
//
//	//load data from DB
//	sprintf(sqlCmd,"SELECT cntrID,spot,mid "
//					"FROM optDly "
//					"WHERE idate=%d AND validRatio>0.4",tomDate);
//	odbcHfo.ReadTable(sqlCmd,&records);
//
//	for(unsigned u=0;u<records.size();++u)
//	{	int cntrID=cm.DB_to_CntrID(atoi(records[u][0].c_str()));
//		Option opt;
//		cm.FindContract(cntrID,&opt);
//		if(cntrID>=0&&!binary_search(caSyms.begin(),caSyms.end(),opt.Under().Symbol()))
//			(*tomData)[cntrID]=pair<double,double>(atof(records[u][1].c_str()),atof(records[u][2].c_str()));
//	}
//}

void dataHandler::getFitDatesOpt(int udate, int nfitdays)
{
	vector<int> tDts=olsParams.ValidDates(1); // this is ALL OK dates 

	vector<vector<string> > fileDts;
	if(tDts.size()==0)
	{
		string optDtsFile = "F:\\\\optionsample\\tmp_ost.txt";  // F etfs
		ReadTable(optDtsFile,&fileDts);
		for(int z=1;z<fileDts.size();z++)
			if( atoi( fileDts[z][6].c_str() ) > 1000000)
				tDts.push_back( atoi(fileDts[z][0].c_str() )  );
	}

	uDate=udate;
	nFitDays=nfitdays;

	// sort with most recent being first
	sort(tDts.begin(),tDts.end(), std::greater<int>() ); 
	int idx=0;
	for(int i=0;i<(int)tDts.size();i++)
	{
		if(tDts[i] < uDate && idx < nFitDays)
		{
			fitDates.push_back(tDts[i]);
			++idx;
		}
	}
	return;
}

void dataHandler::getOLSParams(string olsdir,vector<long> &Sflags)
{
	const int firstdate= 20071001;// 20080818;
	const int lastdate =20110105; // 20100818;

	const int ndaysfit=100;
	const int nuniverse=1500;
	const double inplimit=6.;//restrict inputs to 6 stddev
	const int ngroups=10;

	TickerHistory thist;

	if(Sflags[29]==0)
		olsParams.LoadData(olsdir,nuniverse,ndaysfit,firstdate,lastdate);
	nUniverse = nuniverse;
	th = thist; 

	nGroups = ngroups;
	nDaysFit = ndaysfit;
	lastDate = lastdate;
	inpLimit = inplimit;
}

void dataHandler::getTestDatesOpt(int lasttestdate)
{
	lastTestDate=lasttestdate;
	Exchange ex("US"); 
	if(lastTestDate <= uDate) 
		lastTestDate = (int)ex.NextOpen(QuoteTime(uDate,120000,"ET")).Date();
	
	//get all days that have valid data 
	vector<int> tDts=olsParams.ValidDates(1); // this is ALL OK dates 
	
	vector<vector<string> > fileDts;
	if(tDts.size()==0)
	{
		string optDtsFile = "F:\\\\optionsample\\tmp_ost.txt";  // F etfs
		ReadTable(optDtsFile,&fileDts);
		for(int z=1;z<fileDts.size();z++)
			if( atoi( fileDts[z][6].c_str() ) > 1000000)
				tDts.push_back( atoi(fileDts[z][0].c_str() )  );
	}



	sort(tDts.begin(),tDts.end(), std::less<int>() );
	int idx=0;
	for(int i=0;i<(int)tDts.size();i++)
	{
		if(tDts[i] >= uDate && tDts[i] < lasttestdate)
		{
			testDates.push_back(tDts[i]);
			++idx;
		}
	}
	nTestDays=(int)testDates.size();
	return;
}

void dataHandler::getNormDatesOpt(int nnormdays)
{
	string allFiles = "*.bin";
	allFiles=binDir+allFiles;
	vector<string> fileNames=GetFiles(allFiles);
	vector<int> tDts;
	tDts.resize(fileNames.size());
	for(unsigned u=0;u<fileNames.size();++u)
		tDts[u]=atoi(fileNames[u].substr(4,8).c_str());
		
	sort(tDts.begin(),tDts.end(), std::greater<int>() );
	int idx=0;
	int firstFitDate=fitDates[fitDates.size()-1];
	for(int i=0;i<(int)tDts.size();i++)
	{
		if(tDts[i] < firstFitDate && idx < nnormdays)
		{
			normDates.push_back(tDts[i]);
			++idx;
		}
	}
	nNormDays = (int)normDates.size();
	return; 
}

// Option data 
#define MAX_OPT_SPRD 500

//int ReadBinInputs(void)
//{	Exchange ex("US");
//	const int firstDate=20071001;
//	const int lastDate=20090701;
//	const int nDaysFit=90;
//	const int nUniverse=1500;
//	const double inpLimit=6.;//restrict inputs to 6 stddev
//	const int nGroups=10;
//	const string sampleDir="\\\\smrc-ltc-mrct47\\f\\optionSample\\20090304";
//	char fname[LARGEBUFFSIZE];
//	TickerHistory th;
// 
//	//2x24 input model fit to on returns
//	HfoForecParams<hfoLinFrc<BilinInput41Trd> > olsParams;
//	//NEW
//	olsParams.LoadData("\\\\smrc-ltc-mrct47\\f\\optionSample\\OLS0903\\on\\hybrid\\bil41trd",nUniverse,nDaysFit,firstDate,lastDate);
// 
//
//	//get all days that have valid data 
//	vector<int> validDates=olsParams.ValidDates(1);
//
//	//first date with nDaysFit days of valid past data
//	int oosStartDate=olsParams.ValidDates(nDaysFit).front();
//	for(unsigned dt=0;dt<validDates.size();++dt)
//	{	int idate=validDates[dt];
//
//		//load today's index returns
//		MarketReturn mRet(idate);
//
//		//extract parameters
//		hfoLinFrc<BilinInput41Trd> lfc(BilinInput41Trd(),10);
//		bool paramsLoaded=false;
//		if(idate<oosStartDate)//before oosStartDate use in-sample forecast
//			paramsLoaded=olsParams.ExtractParams(oosStartDate,nDaysFit,&lfc);
//		else
//			paramsLoaded=olsParams.ExtractParams(idate,nDaysFit,&lfc);
//
//		//init forecast with input limit
//		lfc.InitForecast(inpLimit);
//
//
//		for(int grp=0;grp<nGroups;++grp)
//		{
//
//			//open the file with sample data
//			sprintf(fname,"%s\\smpl%d_%d_%d.bin",sampleDir.c_str(),idate,nUniverse,grp);
//			fstream fs2(fname,ios::in|ios::binary);
//			if(fs2.is_open())
//			{   //load contract mask information for idate
//				sprintf(fname,"%s\\cm%d_%d_%d.txt",sampleDir.c_str(),idate,nUniverse,grp);
//				ContractMasks cm;
//				cm.LoadFromTextFile(idate,fname,ex);
//
//				//extract universe of underlying stocks
//				vector<string> uni=cm.UnderSyms();
//
//				//load tomorrow's data (average spot and average mid premium)
//				map<int,pair<double,double> > tomData;
//				int tomDate=(int)ex.NextClose(QuoteTime(idate,200000,ex.TZ())).Date();
//				LoadTomData(tomDate,cm,th,&tomData);
//
//				//load today's stock price data (need for delta hedging)
//				StockReturn sRet(idate);
//				for(unsigned u=0;u<uni.size();++u)
//					sRet.InsertUniverse(uni[u]);
//				sRet.DoneUniverse();
//
//				
//				while(true)
//				{   OptionDataPoint odp;
//					fs2.read((char*)&odp,sizeof(OptionDataPoint));
//					if(!(fs2.rdstate()==0))
//						break;
//				
//
//					//check for data validity
//					if(odp.inputs.spot<=0.||odp.inputs.midPrice<=0.||odp.fwdPrice120<=0.||odp.fwdPrice180<=0.||odp.closePrice<=0.)
//						continue;
//
//					//retrieve contract mask information for contract ID
//					Option opt;
//					if(!cm.FindContract(odp.inputs.contractID,&opt))
//					{	ERROR_HANDLER("unknown contract ID",EL_WARNING);//this should not happen
//						continue;
//					}
//
//
//					//calculate days to expiration
//					int tradeDaysToExp=ROUND(ex.TradeTimeDiff(idate,opt.ExpTime()));
//
//
//					int uSymID=HFO_CM_USYM_ID(odp.inputs.contractID);
//
////Calculate all the pieces needed for the target:
////The over-night target is defined as the price difference between now and tomorrow's average price,
////market-hedged between 1m and 120m and delta-hedged between 120m and tomorrow.
////The different hedging period are used to avoid hedging away the underlying forecast
//
//					//market return between now +1m and now +120m
//					double mRet120=mRet.GetReturn(odp.inputs.msecs+60000,odp.inputs.msecs+7200000);
//
//					//underlying return between now and now +120m
//					double stockRet120=sRet.GetReturn(uSymID,odp.inputs.msecs,odp.inputs.msecs+7200000);
//
//					//market hedged underlying return (no hedge in the first minute)
//					double stockRet120H=stockRet120 -mRet120;
//
//					//underlying return between now and now and the close
//					double stockRetCls=sRet.GetReturn(uSymID,odp.inputs.msecs,NYSE_CLOSE_MSECS);
//
//					//market hedged 120m target
//					double tgt120H=(odp.fwdPrice120-odp.inputs.midPrice)/odp.inputs.spot -odp.inputs.delta*mRet120;
//
//					//target to close
//					double tgtClose=(odp.closePrice-odp.inputs.midPrice)/odp.inputs.spot;
//
//					//hedged target to close (no hedge between 0 and 1m, market hedge between 1m and 120m, delta hedge between 120m and close)
//					double tgtCloseHD=tgtClose-odp.inputs.delta*(stockRetCls -stockRet120H);
//					
//					//overnight target defaults to close target
//					double tgtTom=tgtClose;
//
//					//hedged overnight target defaults to hedged close target
//					double tgtTomHD=tgtCloseHD;
//					map<int,pair<double,double> >::iterator itTom=tomData.find(odp.inputs.contractID);
//					if(itTom!=tomData.end())//calculate overnight target (if not available use close target)
//					{	double fwdSpot=itTom->second.first;
//						double fwdMid=itTom->second.second;
//						double stockRetTom=fwdSpot/odp.inputs.spot -1.;			
//						tgtTom=(fwdMid-odp.inputs.midPrice)/odp.inputs.spot;
//						tgtTomHD=tgtTom -odp.inputs.delta*(stockRetTom -stockRet120H);
//					}
//
//					//skip outliers
//					if(fabs(tgtTom)>0.15 || fabs(tgtTomHD)>0.15 || fabs(tgt120H)>0.15)
//					{	continue;
//					}
//
//					//calculate linear forecast (fit to tgtTomHD)
//					double forec=lfc.Forecast(odp.inputs);
//
//
////At this point all neccessary info should be available:
////	opt has all contract information:
////		underlying: opt.Under().Smybol()
////		expDate:	(int)opt.ExpTime().Date()
////		strike:		opt.Strike()
////		put/call:	opt.Type()
////	forec is the linear forecast
////	tgtTomHD is target
////	odp.inputs contains all inputs as follows:
////
////struct HFOptInputs
////{	int contractID;
////	int msecs;
////	float spot;
////	float midPrice;
////	float spread;
////	int term;
////	float delta;
////	float quim;
////	float ufc;
////	float quim1;
////	float quim2;
////	float midOffs1;	
////	float midOffs2;
////	float realVol;
////
////	float uRets[HFO_RET_NSTEPS];
////	float trimVolRets[HFO_RET_NSTEPS];
////	float volRets[HFO_RET_NSTEPS];
////	float trimRets[HFO_RET_NSTEPS];
////	float cntrRets[HFO_RET_NSTEPS];
////
////	float uRetON;
////	float parRetON;
////	float volRetON;
////	float cntrRetON;
////
////	float ltForec;
////	float vega;
////};
//
//
//
//				}
//			}
//		}
//	}
//    return 0;
//}


void dataHandler::getDataTransposeOpt2(MATRIXSHORT &data, int nsigs, int &npts, vector<int> &dates, vector<int> &whichIdx)
{
	// if npts = 0, count how many points there are; otherwise fill the data
	if(npts>0)
	{
		data.rows = nsigs+1;
		data.elemF = fmatcalloc(data.rows, npts);
 		data.cols = npts;
		data.rpartSorts = NULL;   
		data.rpartWhich = lvcalloc(npts);
		data.target = NULL;   
		data.elem   = NULL;    
		data.rowlabel = (char **) calloc(data.rows, sizeof(char *));

		if(nsigs == 35) 
		{
			data.rowlabel[0] = "ufc";		
			data.rowlabel[1] = "quim";		

			data.rowlabel[2] = "msecs";    
			data.rowlabel[3] = "spot";     
			data.rowlabel[4] = "midPrice";  
			data.rowlabel[5] = "spread";  
			data.rowlabel[6] = "daysToExp";   
			data.rowlabel[7] = "delta"; 
			data.rowlabel[8] = "realVol"; 
			data.rowlabel[9] = "spreadopt"; 
			data.rowlabel[10] = "midoff1";
			data.rowlabel[11] = "midoff2";

			data.rowlabel[12] = "uretON"; 
			data.rowlabel[13] = "cretON"; 
			data.rowlabel[14] = "trImbON"; 
			data.rowlabel[15] = "vretON"; 
			data.rowlabel[16] = "ltforec"; 
			data.rowlabel[17] = "abslinforecOsprd"; 

			data.rowlabel[18] = "uret0"; 
			data.rowlabel[19] = "uret1";  // underlying ret 
			data.rowlabel[20] = "uret2";
			data.rowlabel[21] = "uret3";
			data.rowlabel[22] = "uret4";
			data.rowlabel[23] = "uret5"; 

			data.rowlabel[24] = "cret0"; 
			data.rowlabel[25] = "cret1";  // contract  ret 
			data.rowlabel[26] = "cret2";
			data.rowlabel[27] = "cret3";
			data.rowlabel[28] = "cret4";
			data.rowlabel[29] = "cret5";  
			data.rowlabel[30] = "vret0"; 
			data.rowlabel[31] = "uVolume";   // filtered  volatility ret

			data.rowlabel[32] = "quim1";
			data.rowlabel[33] = "quim2";
			data.rowlabel[34] = "vega";
			data.rowlabel[nsigs] = "target"; 
		}	
		else if(nsigs == 52) 
		{
			data.rowlabel[0] = "ufc";		
			data.rowlabel[1] = "quim";		

			data.rowlabel[2] = "msecs";    
			data.rowlabel[3] = "spot";     
			data.rowlabel[4] = "midPrice";  
			data.rowlabel[5] = "spread";  
			data.rowlabel[6] = "daysToExp";   
			data.rowlabel[7] = "delta"; 
			data.rowlabel[8] = "realVol"; 
			data.rowlabel[9] = "spreadopt"; 

			data.rowlabel[10] = "midoff1";
			data.rowlabel[11] = "midoff2";

			data.rowlabel[12] = "uretON"; 
			data.rowlabel[13] = "cretON"; 
			data.rowlabel[14] = "trImbON"; 
			data.rowlabel[15] = "vretON"; 
			data.rowlabel[16] = "ltforec"; 
			data.rowlabel[17] = "linforec"; 

			data.rowlabel[18] = "uret0"; 
			data.rowlabel[19] = "uret1";  // underlying ret 
			data.rowlabel[20] = "uret2";
			data.rowlabel[21] = "uret3";
			data.rowlabel[22] = "uret4";
			data.rowlabel[23] = "uret5";  

			data.rowlabel[24] = "cret0"; 
			data.rowlabel[25] = "cret1";  // contract  ret 
			data.rowlabel[26] = "cret2";
			data.rowlabel[27] = "cret3";
			data.rowlabel[28] = "cret4";
			data.rowlabel[29] = "cret5";  

			data.rowlabel[30] = "vret0"; 
			data.rowlabel[31] = "vret1";  // contract  ret 
			data.rowlabel[32] = "vret2";
			data.rowlabel[33] = "vret3";
			data.rowlabel[34] = "vret4";
			data.rowlabel[35] = "vret5";  

			data.rowlabel[36] = "trImb0"; 
			data.rowlabel[37] = "trImb1";  // contract  ret 
			data.rowlabel[38] = "trImb2";
			data.rowlabel[39] = "trImb3";
			data.rowlabel[40] = "trImb4";
			data.rowlabel[41] = "trImb5";  

			data.rowlabel[42] = "trImbW0"; 
			data.rowlabel[43] = "trImbW1";  // contract  ret 
			data.rowlabel[44] = "trImbW2";
			data.rowlabel[45] = "trImbW3";
			data.rowlabel[46] = "trImbW4";
			data.rowlabel[47] = "trImbW5"; 

			data.rowlabel[48] = "uVolume";   // filtered  volatility ret

			data.rowlabel[49] = "quim1";
			data.rowlabel[50] = "quim2";
			data.rowlabel[51] = "vega";

			data.rowlabel[nsigs] = "target"; 

	//		data.rowlabel[21] = "uVolat";   // filtered  volatility ret
		}	
		else if(nsigs==6)
		{
			data.rowlabel[0] = "target";
			data.rowlabel[1] = "bmpred";
			data.rowlabel[2] = "tbpred";	
			data.rowlabel[3] = "spread";
			data.rowlabel[4] = "term";
			data.rowlabel[5] = "delta";
			data.rowlabel[6] = "spot";
		}
	
	}

	Exchange ex("US");
	char fname[LARGEBUFFSIZE];
 
	//get all days that have valid data 
	int idx=0;
	int tmpOLS = olsParams.NDaysLoaded();
	int firstLinParamsDate = 0; 
	if(tmpOLS>0)
		firstLinParamsDate = olsParams.ValidDates(nDaysFit).front(); // first date on which we have params
	for(unsigned dt=0;dt<dates.size();++dt)
	{	
		int idate=dates[dt];

		//load today's index returns
		MarketReturn mRet(idate);

		//extract parameters
		hfoLinFrc<BilinInput41Trd> lfc(BilinInput41Trd(),10);
		bool paramsLoaded=false;
		if(idate<firstLinParamsDate)//before oosStartDate use in-sample forecast
			paramsLoaded=olsParams.ExtractParams(firstLinParamsDate,nDaysFit,&lfc);
		else
			paramsLoaded=olsParams.ExtractParams(idate,nDaysFit,&lfc);

		if(!paramsLoaded && tmpOLS > 0)
			continue;

		//unit forecast with input limit
		lfc.InitForecast(inpLimit);

		// read in stockparams to get volume, volatility etc

		char sqlCmd[LARGEBUFFSIZE];
		sprintf(sqlCmd,"SELECT uniqueID, medVolume, medVolatility, medmedSprd "
					"FROM stockCharacteristics "
					"WHERE idate = %d and uniqueID IS NOT NULL "
					"ORDER BY uniqueID ",
					idate);
		ODBCConnection odbcHF("hfStock","mercator1","DBacc101"); 
		vector<vector<string> > stchar;
		odbcHF.ReadTable(sqlCmd,&stchar);
		int Nids =(int)stchar.size();
		if(Nids < 2000)
			continue;
		map<string,int> tickerMap;
		for(int i=0;i<Nids;i++)
		{
			string s = FirstWord(stchar[i][0]); 
			string ticker = th.UniqueToTicker(s,idate);
			if(ticker == "")
				continue;
			tickerMap[ticker]=i; 
		}

		for(int grp=0;grp < nGroups;grp++)
		{
			//open the file with sample data
			sprintf(fname,"%s\\smpl%d_%d_%d.bin",binDir.c_str(),idate,nUniverse,grp);
			fstream fs2(fname,ios::in|ios::binary);
			if(fs2.is_open())
			{   
				//load contract mask information for idate
				sprintf(fname,"%s\\cm%d_%d_%d.txt",binDir.c_str(),idate,nUniverse,grp);
				ContractMasks cm;
				cm.LoadFromTextFile(idate,fname,ex);

				//extract universe of underlying stocks
				vector<string> uni=cm.UnderSyms();
				if(uni.size()==0)
				{	ERROR_HANDLER("no cntract mask data",EL_WARNING);
				}

				//load tomorrow's data (average spot and average mid premium)
				map<int,pair<double,double> > tomData;
				int tomDate=(int)ex.NextClose(QuoteTime(idate,200000,ex.TZ())).Date();
				LoadTomData(tomDate,cm,th,&tomData);

				//load today's stock price data (need for delta hedging)
				StockReturn sRet(idate);
				for(unsigned u=0;u<uni.size();++u)
					sRet.InsertUniverse(uni[u]);
				//sRet.DoneUniverse();// needs access to stock tick data to work properly

				while(true)
				{  	
					OptionDataPoint odp;
					fs2.read((char*)&odp,sizeof(OptionDataPoint));
					if(!(fs2.rdstate()==0))
						break;

					//check for data validity
					if(odp.inputs.spot<=0.||odp.inputs.midPrice<=0.||odp.fwdPrice120<=0.||odp.fwdPrice180<=0.||odp.closePrice<=0.)
						continue;

					//retrieve contract mask information for contract ID
					Option opt;
					if(!cm.FindContract(odp.inputs.contractID,&opt))
					{	char msg[LARGEBUFFSIZE];
						sprintf(msg,"unknown contract ID %d on %d",odp.inputs.contractID,idate);
						ERROR_HANDLER(msg,EL_WARNING);//this should not happen
						continue;
					}
					//calculate days to expiration
					int tradeDaysToExp=ROUND(ex.TradeTimeDiff(idate,opt.ExpTime()));
					int uSymID=HFO_CM_USYM_ID(odp.inputs.contractID);

					// just added this back in on 20080610 to get underlying volume 
					  string symbol=opt.Under().Symbol();

					  map<string,int>::const_iterator iteru = tickerMap.find(symbol);
					  int tickRow = 0;
					  if( iteru != tickerMap.end() )
							tickRow = iteru->second;
					  else
						continue;

					double uVolume = 0;
					double uVolat  = 0;
					double uSprd   = 0;

					  uVolume = atof(stchar[tickRow][1].c_str());
					  uVolat  = atof(stchar[tickRow][2].c_str());
					  uSprd   = atof(stchar[tickRow][3].c_str());
					  if(uVolume <= 0 || uVolat<=0)
							continue;

					//Calculate all the pieces needed for the target:
					//The over-night target is defined as the price difference between now tomorrow's average price,
					//market-hedged between 1m and 120m and delta-hedged between 120m and tomorrow.
					//The different hedging period are used to avoid hedging away the underlying forecast

					//market return between now +1m and now +120m
					double mRet120=mRet.GetReturn(odp.inputs.msecs+60000,odp.inputs.msecs+7200000);
					double mRet60 =mRet.GetReturn(odp.inputs.msecs,odp.inputs.msecs+3600000);
					double mRet1to5 = mRet.GetReturn(odp.inputs.msecs + 60000,odp.inputs.msecs+300000);

					//underlying return between now and now +120m
					double stockRet120=sRet.GetReturn(uSymID,odp.inputs.msecs,odp.inputs.msecs+7200000);
					double stockRet60 =sRet.GetReturn(uSymID,odp.inputs.msecs,odp.inputs.msecs+3600000);

					//market hedged underlying return (no hedge in the first minute)
					double stockRet120H=stockRet120 -mRet120;
					//underlying return between now and now and the close
					double stockRetCls=sRet.GetReturn(uSymID,odp.inputs.msecs,NYSE_CLOSE_MSECS);
					//market hedged 120m target
					double tgt120H=(odp.fwdPrice120-odp.inputs.midPrice)/odp.inputs.spot -odp.inputs.delta*mRet120;
					//target to close

					double tgt60=(odp.fwdPrice60-odp.inputs.midPrice)/odp.inputs.spot;
					double tgt60DeltaH    =tgt60 - odp.inputs.delta*stockRet60;
					double tgt60MktDeltaH =tgt60 - odp.inputs.delta*mRet60;

					double tgtClose=(odp.closePrice-odp.inputs.midPrice)/odp.inputs.spot;
					//hedged target to close (no hedge between 0 and 1m, market hedge between 1m and 120m, delta hedge between 120m and close)
					// this is the same as subtracting delta*(stockRet(t+120,close) + marketRet(t+1,t+120))					
					double tgtCloseHD=tgtClose-odp.inputs.delta*(stockRetCls -stockRet120H);
					//overnight target defaults to close target
					double tgtTom=tgtClose;
					//hedged overnight target defaults to hedged close target
					
					double tgt5 = (odp.fwdPrice5-odp.inputs.midPrice)/odp.inputs.spot;
					double tgt5HD = tgt5 - odp.inputs.delta*(mRet1to5);
			

// BM TARGET					
				//	double tgtTomHD=tgtCloseHD;
// 5 min target     
					double tgtTomHD=tgt5HD;
				

					// skip ON part
					//map<int,pair<double,double> >::iterator itTom=tomData.find(odp.inputs.contractID);
					//if(itTom!=tomData.end())//calculate overnight target (if not available use close target)
					//{	double fwdSpot=itTom->second.first;
					//	double fwdMid=itTom->second.second;
					//	double stockRetTom=fwdSpot/odp.inputs.spot -1.;			
					//	tgtTom=(fwdMid-odp.inputs.midPrice)/odp.inputs.spot;
					//	tgtTomHD=tgtTom -odp.inputs.delta*(stockRetTom -stockRet120H);
					//}
										
					//skip outliers
//					if(fabs(tgtTom)>0.15 || fabs(tgtTomHD)>0.15 || fabs(tgt120H)>0.15)
					if(fabs(tgtTom)>0.15 || fabs(tgtTomHD)>0.15 || fabs(tgt120H)>0.15 || fabs(tgt60)>0.15 )
						continue;
				
					if(npts>0) // we fill in the data
					{
						//calculate linear forecast (fit to tgtTomHD)
						double forec=lfc.Forecast(odp.inputs);
						if(nsigs==35)
						{
							data.elemF[0][idx]  = odp.inputs.ufc; 
							data.elemF[1][idx]  = odp.inputs.quim; 
							data.elemF[2][idx]  = odp.inputs.msecs; 
							data.elemF[3][idx]  = odp.inputs.spot; 
							data.elemF[4][idx]  = odp.inputs.midPrice; 
							data.elemF[5][idx]  = odp.inputs.spread/odp.inputs.spot; 

							data.elemF[6][idx]  = tradeDaysToExp; 
							data.elemF[7][idx]  = odp.inputs.delta; 
							data.elemF[8][idx]  = odp.inputs.realVol; 
							data.elemF[9][idx] = odp.inputs.spread/odp.inputs.midPrice;

							data.elemF[10][idx]  = odp.inputs.midOffs1; 
							data.elemF[11][idx]  = odp.inputs.midOffs2; 
							data.elemF[12][idx]  = odp.inputs.uRetON;
							data.elemF[13][idx]  = odp.inputs.cntrRetON; 
							data.elemF[14][idx]  = odp.inputs.parRetON;
							data.elemF[15][idx]  = odp.inputs.volRetON;
							data.elemF[16][idx]  = odp.inputs.ltForec;
							if((dHmodel==48 || dHmodel==49) && data.elemF[5][idx] > 0)
								data.elemF[17][idx]  = fabs(forec)/data.elemF[5][idx];
							else
								data.elemF[17][idx]  = 0;

							for(int i=0;i<HFO_RET_NSTEPS;i++)
							{
								data.elemF[18+i][idx]  = odp.inputs.uRets[i];// + odp.inputs.cntrRets[i]; 
								data.elemF[24+i][idx]  = odp.inputs.cntrRets[i];//odp.inputs.uRets[i] - odp.inputs.cntrRets[i]; 
							}
							data.elemF[30][idx]  = odp.inputs.volRets[0];  												
							data.elemF[31][idx] = uVolume;   // filtered  volatility ret
							data.elemF[32][idx]  = odp.inputs.quim1; 
							data.elemF[33][idx]  = odp.inputs.quim2; 
							data.elemF[34][idx] = odp.inputs.vega;											

							// EC
							if(dHmodel==47)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgtTomHD - forec);
							// PURE
							if(dHmodel==48)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgtTomHD);
				//			if(dHmodel==49)
				//				data.elemF[nsigs][idx] = BASIS_PTS*(tgt60);
							if(dHmodel==49)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgt5HD);
							if(dHmodel==50)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgt60 - forec);
		//					data.elemF[39][idx] = uVolat;
						}
						else if(nsigs==6)
						{
							if(dHmodel==47)
								data.elemF[0][idx]  = BASIS_PTS*(tgtTomHD - forec); 
							if(dHmodel==48)
								data.elemF[0][idx]  = BASIS_PTS*(tgtTomHD); 
							if(dHmodel==49 ||dHmodel==51)
								data.elemF[0][idx] = BASIS_PTS*(tgt60);
							if(dHmodel==50)
								data.elemF[0][idx] = BASIS_PTS*(tgt60 - forec);

							if(dHmodel==52)
								data.elemF[0][idx] = BASIS_PTS*(tgt60DeltaH); 
							if(dHmodel==53)
								data.elemF[0][idx] = BASIS_PTS*(tgt60MktDeltaH);

							data.elemF[1][idx]  = BASIS_PTS*forec; // BASIS_PTS*ftd.linForec; 
							data.elemF[2][idx]  = 0; 
							data.elemF[3][idx]  =  BASIS_PTS * odp.inputs.spread/odp.inputs.spot;  
							data.elemF[4][idx]  = odp.inputs.term; 				
							data.elemF[5][idx]  = odp.inputs.delta;  
							data.elemF[6][idx]  = odp.inputs.spot;  
						} // end n == 6 or n == nsigs
						else if(nsigs == 52 )
						{
							data.elemF[0][idx]  = odp.inputs.ufc; 
							data.elemF[1][idx]  = odp.inputs.quim; 
							data.elemF[2][idx]  = odp.inputs.msecs; 
							data.elemF[3][idx]  = odp.inputs.spot; 
							data.elemF[4][idx]  = odp.inputs.midPrice; 
							data.elemF[5][idx]  = odp.inputs.spread/odp.inputs.spot; 
							data.elemF[6][idx]  = tradeDaysToExp; 
							data.elemF[7][idx]  = odp.inputs.delta; 
							data.elemF[8][idx]  = odp.inputs.realVol; 
							data.elemF[9][idx] = odp.inputs.spread/odp.inputs.midPrice;

							data.elemF[10][idx]  = odp.inputs.midOffs1; 
							data.elemF[11][idx]  = odp.inputs.midOffs2; 
							data.elemF[12][idx]  = odp.inputs.uRetON;
							data.elemF[13][idx]  = odp.inputs.cntrRetON; 
							data.elemF[14][idx]  = odp.inputs.parRetON;
							data.elemF[15][idx]  = odp.inputs.volRetON;
							data.elemF[16][idx]  = odp.inputs.ltForec;
							data.elemF[17][idx]  = 0; // forec

							for(int i=0;i<HFO_RET_NSTEPS;i++)
							{
								data.elemF[18+i][idx]  = odp.inputs.uRets[i];// + odp.inputs.cntrRets[i]; 
								data.elemF[24+i][idx]  = odp.inputs.cntrRets[i];//odp.inputs.uRets[i] - odp.inputs.cntrRets[i]; 
							    data.elemF[30+i][idx]  = odp.inputs.volRets[i];  
								data.elemF[36+i][idx]  = odp.inputs.trimRets[i];  // trade
								data.elemF[42+i][idx]  = odp.inputs.trimVolRets[i]; //trade
							}

							data.elemF[48][idx] = uVolume;   // filtered  volatility ret
							data.elemF[49][idx]  = odp.inputs.quim1; 
							data.elemF[50][idx]  = odp.inputs.quim2; 
							data.elemF[51][idx] = odp.inputs.vega;											

							// EC
							if(dHmodel==47)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgtTomHD - forec);
							// PURE
							if(dHmodel==48)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgtTomHD);

				//			if(dHmodel==49)
				//				data.elemF[nsigs][idx] = BASIS_PTS*(tgt60);
							if(dHmodel==49)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgt5HD);

							if(dHmodel==51)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgt60);

							if(dHmodel==52)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgt60DeltaH); 

							if(dHmodel==53)
								data.elemF[nsigs][idx] = BASIS_PTS*(tgt60MktDeltaH);
		
						}
					}     // end if npts == 0 
					++idx; // because we are in the while loop, we are reading a new data point and must increase idx by 1
				} // close the while true loop ==> all the data has been read
			} // close the is file if statement
		} // close the loop over ngroup
		cout << "date = " << "\t" << idate <<  "\t" << "idx = " << idx << endl; 
	} // close the loop over dates 
	if(npts == 0)
		npts = idx;
	return;
}


#undef MAX_OPT_SPRD
void dataHandler::getDataOpt(MATRIXSHORT &data, int nsigs, int npts, vector<int> &dates)
{
	return;
}




 









