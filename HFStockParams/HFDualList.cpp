#include "precompile.h"
#include "TickData.h"
#include <algorithm>
#include <stdlib.h> 
#include <fcntl.h>
#include <io.h>



using namespace std;



//this class can receive and handle tick data (here it just stores the most recent quote)
//class QuoteLogger : public TickDataConsumer<TradeInfo,QuoteInfo,OrderData>
//{	private:
//		QuoteInfo _lastQuote;
//
//
//	public:
//		QuoteLogger(void)
//		{	memset((void*)&_lastQuote,0,sizeof(QuoteInfo));
//			_lastQuote.ask=1E7;
//		};
//		~QuoteLogger(void){};
//
//
//		const QuoteInfo* LastQuote(void) const
//		{	return &_lastQuote;
//		}
//
//		virtual void QuoteCB(const std::string& symbol,const QuoteInfo& quote)
//		{	_lastQuote=quote;
//		}
//		virtual void TradeCB(const std::string& symbol,const TradeInfo& trade){}
//		virtual void TobQuoteCB(const std::string& symbol,const QuoteInfo& quote){}
//		virtual void BookCB(const std::string& symbol,unsigned char ex,const OrderData& ord){}
//};



//int main(void)
//{	
//	TickerHistory thCA("tickerHistoryTsx");
//	TickerHistory thUS;
//	Exchange ex("US");
//	
//	ODBCConnection odbcTsx("hfStockTsx","mercator1","DBacc101");
//	ODBCConnection odbcHF("hfStock","mercator1","DBacc101");
//	ODBCConnection odbcEQ("equityData","mercator1","DBacc101");
//	vector<vector<string> > records;
//	char sqlCmd[LARGEBUFFSIZE];
//
//
//	int idate=20090205;
//
//	sprintf(sqlCmd,"select RTRIM(uniqueid) from stockcharacteristics where idate=%d and inuniverse=1",idate);
//	odbcTsx.ReadTable(sqlCmd,&records);
//	set<string> uniCA,uniUS;
//	for(unsigned u=0;u<records.size();++u)//load CA universe
//		uniCA.insert(records[u][0]);
//
//
//	odbcHF.ReadTable(sqlCmd,&records);//load US universe
//	for(unsigned u=0;u<records.size();++u)
//		uniUS.insert(records[u][0]);
//
//	//load uid match
//	ReadTable("e:\\backtest\\ca_us_match2.txt",&records);
//	map<string,string> uidMap;
//	for(unsigned u=0;u<records.size();++u)
//	{	bool trCA=uniCA.find(records[u][0])!=uniCA.end();
//		bool trUS=uniUS.find(records[u][1])!=uniUS.end();
//		if(trCA&&trUS)
//			uidMap[records[u][0]]=records[u][1];
//	}
//
//
//	//create list of ticker matches
//	vector<pair<string,string> > tickerVect;
//	for(map<string,string>::iterator it=uidMap.begin();it!=uidMap.end();++it)
//	{	tickerVect.push_back(pair<string,string>(thCA.UniqueToTicker(it->first,idate),thUS.UniqueToTicker(it->second,idate)));
//	}
//
//
//	//The tick simulator loads tick data for a set of stocks and serve it up ordered by time 
//	TickSimulator<TradeInfo,QuoteInfo,OrderData> usSim,caSim;
//	caSim.Init(idate);//set date and tick data directories
//	caSim.AddNbboRoot("\\\\smrc-chi-mrct10\\f\\tickC\\ca\\tsx\\binLogL2",false);
//	usSim.Init(idate);
//	usSim.AddNbboRoot("\\\\smrc-ltc-nas01\\data00\\tickC\\us\\cqs\\nbbo",false);
//	usSim.AddNbboRoot("\\\\smrc-ltc-nas01\\data00\\tickC\\us\\uqdf\\nbbo",false);
//
//	//define data structure to hold most recent quotes and connect them to the tick simulator
//	vector<pair<QuoteLogger*,QuoteLogger*> > logVect(tickerVect.size()); 
//	for(unsigned x=0;x<tickerVect.size();++x)
//	{	logVect[x].first=new QuoteLogger;
//		logVect[x].second=new QuoteLogger;
//		caSim.InsertUniverse(tickerVect[x].first,logVect[x].first);
//		usSim.InsertUniverse(tickerVect[x].second,logVect[x].second);
//	}
//
//	caSim.LoadData();//load tick data
//	usSim.LoadData();
//
//
//	vector<double> sigsCA(tickerVect.size()),sigsUS(tickerVect.size()),midCAOld(tickerVect.size()),midUSOld(tickerVect.size());
//	for(int msecs=ROUND(9.6*3600000);msecs<=16*3600000;msecs+=2400000)//loop through the day in timesteps of 40m
//	{	caSim.RunTo(msecs);//update tick data
//		usSim.RunTo(msecs);
//
//
//		//first step calculate implied fx rate
//		vector<double> fxVect(tickerVect.size()),wtVect(tickerVect.size());
//		double nom=0.,denom=0;
//		for(unsigned x=0;x<tickerVect.size();++x)//loop over stocks
//		{	const QuoteInfo* caQuote=logVect[x].first->LastQuote();//most recent CA quote
//			const QuoteInfo* usQuote=logVect[x].second->LastQuote();//most recent US quote
//
//			double caMid=0.5*(caQuote->ask+caQuote->bid);//midpoints and spreads
//			double caSprd=(caQuote->ask-caQuote->bid);
//			double usMid=0.5*(usQuote->ask+usQuote->bid);
//			double usSprd=(usQuote->ask-usQuote->bid);
//			fxVect[x]=1.;//default values 
//			wtVect[x]=0.;
//			if(caMid>0.&&usMid>0.)
//			{	caSprd/=caMid;
//				usSprd/=usMid;
//				if(caSprd<0.0002)// limit spread to 2bpts
//					caSprd=0.0002;
//				if(usSprd<0.0002)
//					usSprd=0.0002;
//
//				//calculate weights and price ratios
//				fxVect[x]=caMid/usMid;
//				wtVect[x]=1./(SQR(caSprd)+SQR(usSprd));
//				nom+=fxVect[x]*wtVect[x];
//				denom+=wtVect[x];
//			}
//		}
//		double fx=nom/denom;//fx rate
//
//		//calculate forecasts and targets
//		for(unsigned x=0;x<tickerVect.size();++x)
//		{	const QuoteInfo* caQuote=logVect[x].first->LastQuote();//most recent CA quote
//			const QuoteInfo* usQuote=logVect[x].second->LastQuote();//most recent US quote
//
//			double caMid=0.5*(caQuote->ask+caQuote->bid);//midpoints and spreads
//			double caSprd=(caQuote->ask-caQuote->bid);
//			double usMid=0.5*(usQuote->ask+usQuote->bid);
//			double usSprd=(usQuote->ask-usQuote->bid);
//			
//			
//			double newSigCA=0.,newSigUS=0.;
//			if(caMid>0.&&usMid>0.)
//			{	caSprd/=caMid;
//				usSprd/=usMid;
//				if(caSprd<0.0002)
//					caSprd=0.0002;
//				if(usSprd<0.0002)
//					usSprd=0.0002;
//
//				if(fabs(fx/fxVect[x]-1)/(caSprd+usSprd)<2.)//limit midpoint price diff to 2*sum of spreads
//				{	newSigCA=(fx/fxVect[x]-1)*caSprd/(caSprd+usSprd);//CA forecast
//					newSigUS=(fxVect[x]/fx-1)*usSprd/(caSprd+usSprd);//US forecast
//
//					if(midCAOld[x]>0.&&fabs(sigsCA[x])<0.01)//limit forecast to 1%
//					{	double ret=caMid/midCAOld[x]-1.;//calculate target using the lagged midprice
//						if(fabs(ret)<0.1)//limit target to 10%
//							cout << sigsCA[x] << "	" << ret << endl;//output lagged forecast and lagged target							
//					}
//					if(midUSOld[x]>0.&&fabs(sigsUS[x])<0.01)//repeat same for US
//					{	double ret=usMid/midUSOld[x]-1.;
//						if(fabs(ret)<0.1)
//							cout << sigsUS[x] << "	" << ret << endl;
//					}
//				}
//			}
//			sigsCA[x]=newSigCA;//store mid prices and forecasts
//			midCAOld[x]=caMid;
//			sigsUS[x]=newSigUS;
//			midUSOld[x]=usMid;
//		}
//	}
//	return 0;
//}


