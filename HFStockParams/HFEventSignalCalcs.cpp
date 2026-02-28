#include "precompile.h"
#include "HFStockParams.h"
#include "TickData.h"
#include <algorithm>

using namespace std;

void CALL_CONVENTION tIInit(treeInputs &tI)
{
	    tI.msecs=0;
		tI.time=0;  
	 	tI.sprd=0; 
	 	tI.logVolu=0; 
	 	tI.logPrice=0;    
	 	tI.qI=0; 
	 	tI.mret60=0; 
	 	tI.TOBoff1=0; 
	 	tI.mretp5=0;  
	 	tI.mret5=0; 
	 	tI.exchange=0; 
	 	tI.medVolat=0;   
	 	tI.hilo=0; 
		// EXPER
		tI.hiloQAI=0; 
		tI.hiloLag1Open=0; 
		tI.hilo900=0; 
	 	tI.mret30=0; 
	 	tI.BsRat1=0; 
		tI.BsRat2=0;   
		tI.BqI2=0;  
		tI.Boff1=0;
		tI.Boff2=0;
		tI.BOffmedVol01=0;
		tI.mret15=0;
		tI.BmedSprdqI1=0;
		tI.BmedSprdqI2=0;
		tI.BmedSprdqI4=0;
		tI.mret120=0;
		tI.mret1=0;
		tI.hiloLag1Rat=0;
		tI.hiloLag1=0;
		tI.bollinger300=0; 
		tI.bollinger900=0;
		tI.relativeHiLo=0;

//		tI.wasATrd = 0;
		tI.tsincelastevent = 0;

		tI.sampleType = -1; // 0 reg; 1 trd; 2 qt ; -1 not set
		tI.hasBeenPriorTrd = 0;  // to replace was a trd

		tI.askPersists = 1; // default is 1
		tI.bidPersists = 1; // default is 1

		tI.fillImb = 0; 
		tI.spxPspx = 0;    
		tI.spfPspx = 0;
	    tI.lcPlc = 0;
        tI.spfPlc = 0;
        tI.rusfPspx = 0;   //  Russell
		tI.rusfPlc = 0;
		tI.TOBqI2 = 0;
		tI.TOBqI3 = 0;
		tI.TOBoff2 = 0;

		tI.midP = 0; 
		tI.spreadD = 0; 
		tI.mret5check = 0;
		tI.mret15check = 0;
		tI.mret30check = 0;
		tI.mret60check = 0; 
		tI.mret120check = 0; 

		tI.target1sec = 0; 
		tI.target60sec = 0; 

		tI.mret300 = 0;
		tI.mret300L = 0; 
		tI.mret600 = 0;
		tI.tsinceq = 0; 
}

void CALL_CONVENTION tIWrite(string outfilename, vector<treeInputs> & tIv)
{
			char fsigs[BUFFSIZE];
			sprintf(fsigs,outfilename.c_str());
			fstream fsq(fsigs,ios::out);

			fsq << "msecs" << "\t" 
				<< "time" << "\t" 
				<< "sprd" << "\t" 
				<< "logVolu" << "\t" 
				<< "logPrice" << "\t" 
				<< "qI" << "\t" 
				<< "mret60"  << "\t" 
				<< "TOBoff1" << "\t" 
				<< "mretp5" << "\t"   
				<< "mret5"  << "\t" 
				<< "exchange" << "\t" 
				<< "medVolat" << "\t"  		
				<< "hilo"  << "\t" 
				<< "mret30" << "\t" 
				<< "BsRat1" << "\t"  			 
				<< "BsRat2"  << "\t" 
				<< "BqI2" << "\t" 
				<< "Boff1" << "\t"  
	
				<< "Boff2"  << "\t" 
				<< "BOffmedVol01" << "\t" 
				<< "mret15" << "\t"  

				<< "BmedSprdqI1"  << "\t" 
				<< "BmedSprdqI2" << "\t" 
				<< "BmedSprdqI4" << "\t"  	

				<< "mret120"  << "\t" 
				<< "mret1" << "\t" 
				<< "hiloLag1Rat" << "\t" 

				<< "hiloLag1"  << "\t" 
				<< "bollinger300" << "\t" 
				<< "bollinger900" << "\t" 	


				<< "midP" << "\t"
				<< "mret5check" << "\t"
				<< "mret15check" << "\t"
				<< "mret30check" << "\t"
				<< "mret60check" << "\t" 
				<< "mret120check" << "\t"  
				<< "target1s" << "\t"  
				<< "target60s" << endl;  

				for(int i =0; i < tIv.size(); i++)
				{
					fsq << tIv[i].msecs << "\t"
					<< tIv[i].time << "\t" 
					<< tIv[i].sprd << "\t" 
					<< tIv[i].logVolu << "\t" 
					<< tIv[i].logPrice << "\t" 
					<< tIv[i].qI << "\t" 
					<< tIv[i].mret60  << "\t" 
					<< tIv[i].TOBoff1 << "\t" 
					<< tIv[i].mretp5 << "\t"   
					<< tIv[i].mret5  << "\t" 
					<< tIv[i].exchange << "\t" 
					<< tIv[i].medVolat << "\t"  		
					<< tIv[i].hilo  << "\t" 
					<< tIv[i].mret30 << "\t" 
					<< tIv[i].BsRat1 << "\t"  			 
					<< tIv[i].BsRat2  << "\t" 
					<< tIv[i].BqI2 << "\t" 
					<< tIv[i].Boff1 << "\t"  
		
					<< tIv[i].Boff2  << "\t" 
					<< tIv[i].BOffmedVol01 << "\t" 
					<< tIv[i].mret15 << "\t"  

					<< tIv[i].BmedSprdqI1  << "\t" 
					<< tIv[i].BmedSprdqI2 << "\t" 
					<< tIv[i].BmedSprdqI4 << "\t"  	

					<< tIv[i].mret120  << "\t" 
					<< tIv[i].mret1 << "\t" 
					<< tIv[i].hiloLag1Rat << "\t" 

					<< tIv[i].hiloLag1  << "\t" 
					<< tIv[i].bollinger300 << "\t" 
					<< tIv[i].bollinger900 << "\t"  	


					<< tIv[i].midP << "\t" 
					<< tIv[i].mret5check << "\t"
					<< tIv[i].mret15check << "\t"
					<< tIv[i].mret30check << "\t"
					<< tIv[i].mret60check << "\t" 
					<< tIv[i].mret120check << "\t"
					<< tIv[i].target1sec <<  "\t" 
					<< tIv[i].target60sec << endl; 
				}				
}



void CALL_CONVENTION calcEventStates(vector<OrderBkAcc<OrderData>* > & bookAccessVect, 
	Exchange & ex, const SigC & sig, bool longISIN, outDirs & eventOut, fstream *fsWrite, fstream * fsWriteTxt, int & totEvPts)
{
//		//restrict the analysis to times between startMsecs and endMsecs
 		int startMsecs=ex.OpenTime().Days()*86400000;
		int endMsecs=ex.CloseTime().Days()*86400000;
		int idate= sig.date; 
		string symbol = sig.ticker; 
		const int qhistory_sec = 160; //60; 

////		if(rfArgs->sig[i].ticker == "SIP" )
////		{
////			int test=0;
//
//			cout << "warning: printing tick data to file" << endl; 
//			char fsigs[BUFFSIZE];
			char fsigsv[BUFFSIZE];
////			sprintf(fsigs,"%s%sEVENTQuotes.txt",DEBUG_DIR,rfArgs->sig[i].ticker.c_str());
//			sprintf(fsigs,"%s%d-%s-EventSigs.txt",DEBUG_DIR,idate, sig.ticker.c_str());
			sprintf(fsigsv,"%s%d-%s-EventSigsALL.txt",DEBUG_DIR,idate, sig.ticker.c_str());
//
//			fstream fsq(fsigs,ios::out);
////			sprintf(fsigs,"%s%sEVENTTrades.txt",DEBUG_DIR,rfArgs->sig[i].ticker.c_str());
////			fstream fst(fsigs,ios::out);
//
//			fsq << "msecs" << "\t" << "secs" << "\t" << "bidSize" << "\t" << "bid" << "\t" << "ask" << "\t" << "askSize" << 
//				 "\t" << "midP"  << "\t" << "validq" << "\t" << "mret1" << endl;  // "\t" << "mretp5"
////				 << "\t" << "mret5"<< "\t" << "mret30" << "\t" << "mret30Rough"<< "\t" << "mret300"<<  endl;
//	
////			fst << "msecs" << "\t" << "price" << "\t" << "quantity" << endl;
////			for(int z=0;z<nTrades;z++)
////				fst << trades[z].msecs - startMsecs<< "\t" << trades[z].price << "\t" << trades[z].qty << "\t" << endl;
//
////		}

		// some variables we need for the book signals 
		const unsigned nVolFrac=6;
		double bookDepthMO[nVolFrac]={0,0,0,0,0,0};
		const unsigned nSprdBins=7;
		double bookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
		double vBookDepthQI[nSprdBins]={0,0,0,0,0,0,0};
		const double volumeFrac[nVolFrac]={0.01,0.02,0.04,0.08,0.16,0.32};
		const double sprdBins[nSprdBins]={0.25,0.5,1.,2.,4.,8.,16.};
	
		//vector<OrderBkAcc<OrderData>* > bookAccessVect;
		//for(unsigned x=0;x<bookDescriptionVect.size();++x)
		//{	
		//	bookAccessVect.push_back(new OrderBkAcc<OrderData>("",longISIN,bookDescriptionVect[x].first));
		//	if(sig.smodel == 101)
		//	{
		//		vector<string> subdirs=FindAllSubdirs(bookDescriptionVect[x].second);
		//		for(unsigned y=0;y<subdirs.size();++y)
		//			bookAccessVect.back()->AddRoot(subdirs[y]);
		//	}
		//	else
		//		bookAccessVect.back()->AddRoot(bookDescriptionVect[x].second); 
		//}


		// object that will hold signals

		vector<treeInputs> tIv; 

		// object that will store event midPrices in recent past (last minute) 
		// 	and several iterators for the lagged ret calcs
		qInfo q;
		list<qInfo> qhistory;
		list<qInfo>::iterator 
			w120= qhistory.begin(), 
			w60= qhistory.begin() , 
			w30= qhistory.begin() , 
			w15= qhistory.begin() , 
			w5= qhistory.begin()  , 
			w1= qhistory.begin()  , 
			w05 = qhistory.begin(),
			w = qhistory.begin();

		// vector that will store midPrices for longer return calcs
		vector<double> midP; // store mid prices at a second resolution
		midP.resize(sig.n1sec);
		vector<int> validq; // store mid prices at a second resolution
		validq.resize(sig.n1sec);

		// variables to hold bbo, tob, and book data
		TobMarkets tob(longISIN,0,86400000);//variable to handle the BBO (top of each book) information
		QuoteInfo nbbo; //variable to handle NBBO (best of all books) information
		OrderBk<OrderData> compBk;//variable to handle the composite book (all the order book merged together)

		//initialization
		multimap<int,int> queueOfBooks;//stores time of next update for each book 
		for(unsigned bk=0;bk<bookAccessVect.size();++bk)
		{	bookAccessVect[bk]->LoadData(symbol,idate);//load the data for each order book

			int nextMsecs=bookAccessVect[bk]->NextMsecs();//extract time of next (first) update
			if(nextMsecs<=endMsecs)
			queueOfBooks.insert(pair<int,int>(nextMsecs,bk));//add to queue if before end of sample period
		}
		tob.ClearMarkets();
		compBk.ClearBook();

		bool newNbbo=false;//to remember NBBO updates
	    bool newTob=false;//to remember BBO updates
		int currentSec = 0;
		int firstQtGpt = 0; 
		while(queueOfBooks.size()>0)//loop until queue is empty
		{	
			unsigned nextBk=queueOfBooks.begin()->second;//identify next book in queue
			queueOfBooks.erase(queueOfBooks.begin());//erase entry in queue

			OrderBkAcc<OrderData>* bookPtr=bookAccessVect[nextBk];//ptr to book that is updating next
			OrderData od;
			bookPtr->GetNextUpdate(&od);//extract the next update
			compBk.Update(od);//update composite book
			unsigned currentMsecs=od.msecs;//remember time

			bookPtr->NextIterate();//update individual book
     
 			int nextMsecs=bookPtr->NextMsecs();//extract time of next update for individual book
			if(nextMsecs<=endMsecs)//if past end time, disragard
				queueOfBooks.insert(pair<int,int>(nextMsecs,nextBk));//insert into queue

			 int nextMsecsAny=INT_MAX;
             if(queueOfBooks.size()>0)//extract time of next update for ANY book
				 nextMsecsAny=queueOfBooks.begin()->first;

             bool isTransient=(nextMsecsAny==currentMsecs);//next update in same ms: transient state     

			 if(bookPtr->IsNewTob())//check whether the BBO changed
				newTob=true;//remember that BBO has changed, but keep going until a non-transient state is reached
			 if(newTob)
		     {   
				QuoteInfo bbo;
				bookPtr->GetCurrentTOB(&bbo);//extract new BBO
				tob.Update(bbo);//add to TOB information
				tob.MakeBook(INT_MAX);//prepare tob for data analysis

                if(tob.NewNBBO())//check whether the BBO changed
                        newNbbo=true; //remember that NBBO has changed, but keep going until a non-transient state is reached
                if(newNbbo)
				{
					tob.GetCurrentNBBO(&nbbo);//calculate new NBBO
					if(int(currentMsecs)<startMsecs)
						continue;
					
					// check for transience
					if(isTransient)
						continue;//keep going until non-transient
                    else
						newNbbo=newTob=false;//reset the BBO/NBBO memory

					// basic checks
					if(nbbo.bidSize <= 0 || nbbo.askSize <= 0 || nbbo.bid <= 0 || nbbo.ask <= 0)
						continue; 
					float sprd = BASIS_PTS * 2.0 * float((nbbo.ask - nbbo.bid))/(nbbo.ask + nbbo.bid);
					if(sprd > SKIP_QT)
						continue; 

					//this is an "event" which we would attempt to trade on 

					// fill data structures
					treeInputs tI;
					tIInit(tI);

					if(sig.adjprevclose > 0)
						tI.logPrice = log10(sig.adjprevclose);
					tI.exchange = 0;
					tI.TOBoff1 = 0;
					if(sig.avgdlyvolume > 0)
						tI.logVolu     = log10(sig.avgdlyvolume);
					tI.medVolat    = sig.avdlyvolat; 
					tI.hiloLag1Rat = sig.hiloLag1Rat; 	
					tI.time = float(currentMsecs-startMsecs)/1000.0;
					tI.qI = ((float)(nbbo.bidSize - nbbo.askSize))/(nbbo.bidSize + nbbo.askSize);
					tI.sprd = sprd; 
					tI.msecs = nbbo.msecs - startMsecs;

					q.mid = .5*(nbbo.bid + nbbo.ask);
					tI.midP = q.mid; 
					q.sec = nbbo.msecs/1000.;
					q.validq = 1;
					qhistory.push_back(q);

					// update the iterators which point to the appropriate lagged times  
					for ( list<qInfo>::iterator it = (qhistory.end() == w ? qhistory.begin() : w);
						qhistory.end() != it; ++it )
					{
						if ( it->sec <= (q.sec - qhistory_sec) )
							w = it;
						else
							break;
					}

					if ( qhistory.end() == w120 )
						w120 = w;

					for ( list<qInfo>::iterator it = w120; qhistory.end() != it; ++it )
					{
						if ( it->sec <= (q.sec - 120) )
							w120 = it;
						else
							break;
					}

					if ( qhistory.end() == w60 )
						w60 = w120;

					for ( list<qInfo>::iterator it = w60; qhistory.end() != it; ++it )
					{
						if ( it->sec <= (q.sec - 60) )
							w60 = it;
						else
							break;
					}

					if ( qhistory.end() == w30 )
						w30 = w60;

					for ( list<qInfo>::iterator it = w30; qhistory.end() != it; ++it )
					{
						if ( it->sec <= (q.sec - 30) )
							w30 = it;
						else
							break;
					}

					if ( qhistory.end() == w15 )
						w15 = w30;

					for ( list<qInfo>::iterator it = w15; qhistory.end() != it; ++it )
					{
						if ( it->sec <= (q.sec - 15) )
							w15 = it;
						else
							break;
					}

					if ( qhistory.end() == w5 )
						w5 = w15;

					for ( list<qInfo>::iterator it = w5; qhistory.end() != it; ++it )
					{
						if ( it->sec <= (q.sec - 5) )
							w5 = it;
						else
							break;
					}

					if ( qhistory.end() == w1 )
						w1 = w5;

					for ( list<qInfo>::iterator it = w1; qhistory.end() != it; ++it )
					{
						if ( it->sec <= (q.sec - 1) )
							w1 = it;
						else
							break;
					}
			
					if ( qhistory.end() == w05 )
						w05 = w1;
		
					for ( list<qInfo>::iterator it = w05; qhistory.end() != it; ++it )
					{
						if ( it->sec <= (q.sec - 0.5) )
							w05 = it;
						else
							break;
					}

					// calculate returns 

					if ( qhistory.end() != w120 && w120->mid > 0)
					{
						tI.mret120 = BASIS_PTS * (q.mid - w120->mid)/w120->mid;
					}
					if ( qhistory.end() != w60 && w1->mid > 0)
					{
						tI.mret60 = BASIS_PTS * (q.mid - w60->mid)/w60->mid;
					}
					if ( qhistory.end() != w30 && w30->mid > 0)
					{
						tI.mret30 = BASIS_PTS * (q.mid - w30->mid)/w30->mid;
					}
					if ( qhistory.end() != w15 && w15->mid > 0)
					{
						tI.mret15 = BASIS_PTS * (q.mid - w15->mid)/w15->mid;
					}
					if ( qhistory.end() != w5 && w5->mid > 0)
					{
						tI.mret5 = BASIS_PTS * (q.mid - w5->mid)/w5->mid;
					}
					if ( qhistory.end() != w1 && w1->mid > 0)
					{
						tI.mret1 = BASIS_PTS * (q.mid - w1->mid)/w1->mid;
					}
					if ( qhistory.end() != w05 && w05->mid > 0)
					{
						tI.mretp5 = BASIS_PTS * (q.mid - w05->mid)/w05->mid;
					}

					if ( qhistory.end() != w )
					{
						qhistory.erase(qhistory.begin(),w);
					}

					// fill in midprice values
					int nextSecond = (currentMsecs-startMsecs)/1000 + 1;
					if(nextSecond >= sig.n1sec)
						break;
					// back fill 
					if(nextSecond > currentSec + 1)
					{
						for(int z = 1; z< nextSecond - currentSec ; z++)
						{
							midP[currentSec+z] = midP[currentSec];
							validq[currentSec+z] = validq[currentSec];
						}
					}
					currentSec = nextSecond; 
					if(nextSecond > -1 && nextSecond < sig.n1sec)
					{
						midP[nextSecond] = .5*(nbbo.bid + nbbo.ask);
						validq[nextSecond] = 1; 
						if(firstQtGpt == 0)
							firstQtGpt = nextSecond;
					}
					// calculate returns 
//					tI.mretp5 = 0; 

					int K=max(currentSec-1,0);
					K=max(K,firstQtGpt);
					
					K=max(currentSec-5,0);
					K=max(K,firstQtGpt);
					if(currentSec > K && K >= firstQtGpt && validq[K])
						tI.mret5check = BASIS_PTS * (midP[nextSecond]/midP[K] - 1);
	
					K=max(currentSec-15,0);
					K=max(K,firstQtGpt);
					if(currentSec > K && K >= firstQtGpt && validq[K])
						tI.mret15check = BASIS_PTS * (midP[nextSecond]/midP[K] - 1);
	
					K=max(currentSec-30,0);
					K=max(K,firstQtGpt);
					if(currentSec > K && K >= firstQtGpt && validq[K])
						tI.mret30check = BASIS_PTS * (midP[nextSecond]/midP[K] - 1);
	
					K=max(currentSec-60,0);
					K=max(K,firstQtGpt);
					if(currentSec > K && K >= firstQtGpt && validq[K])
						tI.mret60check = BASIS_PTS * (midP[nextSecond]/midP[K] - 1);

					K=max(currentSec-120,0);
					K=max(K,firstQtGpt);
					if(currentSec > K && K >= firstQtGpt && validq[K])
						tI.mret120check = BASIS_PTS * (midP[nextSecond]/midP[K] - 1);
	
					K=max(currentSec-300,0);
					K=max(K,firstQtGpt);
					if(currentSec > K && K >= firstQtGpt && validq[K])
						tI.mret300 = BASIS_PTS * (midP[nextSecond]/midP[K] - 1);
	
					K=max(currentSec-600,0);
					K=max(K,firstQtGpt);
					if(currentSec > K && K >= firstQtGpt && validq[K])
						tI.mret600 = BASIS_PTS * (midP[nextSecond]/midP[K] - 1);
	

					// fill in quoteOK	values 
					const int maxNTobLevels=5;
					const QuoteInfo* bidSideBook[maxNTobLevels],*askSideBook[maxNTobLevels];
					int nTobMarkets;
					tob.BidSide((const QuoteBinInfo**)bidSideBook,&nTobMarkets,maxNTobLevels);
					tob.AskSide((const QuoteBinInfo**)askSideBook,&nTobMarkets,maxNTobLevels);

					const int maxBookLevels=1000;
					const OrderData* bidSide[maxBookLevels],*askSide[maxBookLevels];
					int nBidLevels,nAskLevels;

					bookPtr->GetBidSideBook(maxBookLevels,bidSide,&nBidLevels);
					bookPtr->GetAskSideBook(maxBookLevels,askSide,&nAskLevels);
				
					compBk.GetBidSideBook(maxBookLevels,bidSide,&nBidLevels);
					compBk.GetAskSideBook(maxBookLevels,askSide,&nAskLevels);
			
//	BOOK SIGNALS
//	if inside sprd is too wide, continue 

					double midPrice = 0.5*(askSide[0]->RealPrice() + bidSide[0]->RealPrice());

					double spreadOff=askSide[0]->RealPrice() - bidSide[0]->RealPrice();
					spreadOff = max(minSprdOff, spreadOff);

					double bbboSize = askSide[0]->size + bidSide[0]->size;
					if(bbboSize <= 0)
						continue; 
					double spreadper = spreadOff;

					if(midPrice>0)
						spreadper = BASIS_PTS * spreadOff/midPrice;

					if( fabs(spreadper) > SKIP_QT ||  midPrice <= MIN_PRICE)  // added on 1/6/2005 
						continue;
	
					int nLevels=nBidLevels<nAskLevels?nBidLevels:nAskLevels;
					if(nLevels < 2)
						continue; 					

					float pmedmedSprd= sig.medSprd*midPrice;
					float avgdlyvolume = sig.avgdlyvolume;
					calcBookDepthSigsMO(nLevels,bidSide,nLevels,askSide,midPrice,spreadOff,avgdlyvolume,nVolFrac,volumeFrac,bookDepthMO);
					calcBookDepthSigsQI(nLevels,bidSide,nLevels,askSide,midPrice,pmedmedSprd,nSprdBins,sprdBins,bookDepthQI,vBookDepthQI,avgdlyvolume);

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
						double qtSize = askSide[x]->size + bidSide[x]->size;
						double midX=0.5*(askSide[x]->RealPrice() + bidSide[x]->RealPrice());
						double spreadX=askSide[x]->RealPrice() - bidSide[x]->RealPrice();
			//			double spreadOffX = max(.01, spreadX);	
						double spreadOffX = max(minSprdOff, spreadX);	

						double spreadOffXper;
						spreadOffXper = BASIS_PTS * spreadOffX/midPrice;
						// if the sprd is too wide continue (slightly redundant)
						if(spreadOffXper > SKIP_QT || midX <= MIN_PRICE)
							continue; 

						if(askSide[x]->size > 0 && bidSide[x]->size > 0)
						{	
							double quimX=((double)bidSide[x]->size - (double)askSide[x]->size)/qtSize;
							inputs[4*x]=quimX;//quote imbalance
							if(x>0 && spreadX > 0)
							{
								inputs[4*x-3]=BASIS_PTS * (midX/midPrice-1.)*(spreadOff/spreadOffX); // offset
								inputs[4*x-2]=qtSize/bbboSize;   // qutRat
								if(sizeratMax > 0.0 && inputs[4*x-2] >  sizeratMax) inputs[4*x-2]=sizeratMax;
								inputs[4*x-1]=spreadOff/spreadX;
							}
						}
					}
					
					tI.BsRat1  = inputs[3];	
					tI.BsRat2  = inputs[7];
					tI.BqI2  = inputs[4];    //  qutImb  
					tI.Boff1 = inputs[1];
					tI.Boff2 = inputs[5]; 


//fsq << nbbo.msecs << "\t" << tI.time << "\t" << nbbo.bidSize << "\t" << nbbo.bid << "\t" << nbbo.ask << "\t" << nbbo.askSize << 
//"\t" << q.mid  << "\t" << q.validq << "\t" << tI.mret1 << endl ; // "\t" << "mretp5"
//	//			 << "\t" << "mret5"<< "\t" << "mret30" << "\t" << "mret30Rough"<< "\t" << "mret300"<<  endl;
//	
//					
					tIv.push_back(tI);
	
				//}

			}
		}
	}
	// calculate the targets 
	int targetPointer1 = 0;
	int targetPointer60 = 0;
	for(int z =0; z < tIv.size(); z++)
	{
//		if(tIv[z].time > 2956)
//			int tmp = 0; 
		
		for(int w = targetPointer1; w < tIv.size()-1; w++)
		{
			if(tIv[w].time < tIv[z].time + 1) 
				++targetPointer1; 
			else
				break;
		}
		if(targetPointer1 >= tIv.size() || targetPointer1 < 1)
			break;
		if(tIv[z].midP > 0)
		{
			tIv[z].target1sec = BASIS_PTS * (tIv[targetPointer1-1].midP - tIv[z].midP)/tIv[z].midP; 
			if( fabs(tIv[z].target1sec) > OM_MAX_CLIP)
				tIv[z].target1sec = OM_MAX_CLIP * tIv[z].target1sec/fabs(tIv[z].target1sec);
		}

		targetPointer60 = max(targetPointer60, targetPointer1-1); 
		for(int w = targetPointer60; w < tIv.size()-1; w++)
		{
			if(tIv[w].time < tIv[z].time + 60) 
				++targetPointer60; 
			else
				break;
		}
		if(targetPointer60 >= tIv.size() || targetPointer60 < 1)
			break;
		if(tIv[z].midP > 0)
		{
			tIv[z].target60sec = BASIS_PTS * (tIv[targetPointer60-1].midP - tIv[z].midP)/tIv[z].midP; 
//			if( fabs(tIv[z].target60sec) > OM_MAX_CLIP)
//				tIv[z].target60sec = OM_MAX_CLIP * tIv[z].target60sec/fabs(tIv[z].target60sec);
		}


	}

//  write to a text file
//	tIWrite(fsigsv, tIv); 
//	wEventSigBinarySym(sig,tIv, OM_TREE_MODEL,"S",eventOut);   
//	cout << "write data for sym = " << "\t" << symbol << "\t" << "n = " << "\t" << tIv.size() << endl; 
	//wEventSigBinary(sig,tIv, fsWrite, fsWriteTxt,totEvPts, REGULAR_SAMPLE);
	
	return;
}

// EXPER -- switch these integer codes to use the new bitwise macros: REGULAR_SAMPLE, TRADE_EVENT, NBBO_EVENT, etc.
// justEV = -1  reg
// justEV =  0  all
// justEV =  1  all ev
// justEV =  2  just trades
void CALL_CONVENTION wEventSigBinary
(
	SignalCalculator & sc,
    const SigC & sig,
	ofstream * fsWrite,
	ofstream * fsWriteTxt,
	int & totEvPts,
	long & totTransitory,
	int types_to_write
)
{
	int sampleRate = 1;

	// new for sampling of 
	int evSampRate = 25;    // ie take 1/evSampRate of the ev pts

	if ( sig.smodel == 113 )
	{ evSampRate = 5; }

	if ( sig.smodel == 120 )
	{ evSampRate = 1; }

	int evSeen = 0;
	int totWritten = 0;

	vector<treeInputs> & tIv = sc.tIv;

	// EXPER -- only write 10x the median number of quotes / trades.
	size_t nbbo_sample_limit = 10 * sig.medNquotes;
	size_t booktrade_sample_limit = 10 * sig.medNtrades;

	size_t nbbo_sample_count = 0;
	size_t booktrade_sample_count = 0;

	int nVPts = int(tIv.size());
	nVPts /= sampleRate;  // number of rows that we write;
	if ( nVPts == 0 )
	{ return; }

//	totEvPts += nVPts;

//	fsWrite[0].seekp(0,ios_base::beg);
//	fsWrite[0].write((char*)&(totEvPts), sizeof(int));
	fsWrite->seekp(0,ios_base::end);

	// write line by line
	float tmp = 0;
	int tnpts = int(tIv.size());
	int lastTimeWritten = 0;

	// set the required delay between samples, in seconds.
	float sampleDelay = 0.;

	long transitory = 0;

	for ( int i = 0; i < tIv.size(); i++ )
	{
		treeInputs & ti = tIv[i];

		// EXPER -- we've written enough points for
		// this symbol today, stop.
		if ( totWritten > 10*sc.desiredSamples )
		{
			break;
		}

		// EXPER
		if ( !( ti.sampleType & types_to_write ) )
		{
			// This is not of a type we want to write.
			continue;
		}

		// EXPER -- handle transient states.
		if ( (!ti.bidPersists) || (!ti.askPersists) )
		{
			++transitory;
			continue;
			/*std::cout << "transitory sample: "
				<< ti.msecs << " "
				<< sig.ticker << " "
				<< ti.bidPersists << " "
				<< ti.askPersists << " "
				<< ti.bid << " "
				<< ti.ask
				<< std::endl;*/
		}

		if ( ti.sampleType & (NBBO_EVENT|TRADE_EVENT|BOOK_TRADE_EVENT) )
		{
			++evSeen;
		}

		//int sampOK = 1;
		//if(sampleType == 1) // buy
		//{
		//	if(i < tnpts-1 &&  tIv[i].askPrice )
		//		sampOK = 0; 
		//}
		//else if(sampleType == -1) // sell 
		//{
		//	if(i < tnpts-1 &&  )
		//		sampOK = 0;
		//}

		// EXPER -- clean up this if statement.
		if ( (i+1) % sampleRate != 0 )
		{ continue; }

		if ( ti.sampleType & REGULAR_SAMPLE ||
			evSeen % evSampRate == 0 )
		{
			++totWritten;
			lastTimeWritten = ti.time;

			fsWriteTxt[0] << sig.uid << "\t" 
				<< sig.ticker << "\t"
				<< ti.time << "\t"  
				<< ti.msecs << endl;
			
			fsWrite->write((char*)(&(tIv[i].time)), sizeof(float)); // 0
			fsWrite->write((char*)(&(tIv[i].sprd)), sizeof(float)); // 1
			fsWrite->write((char*)(&(tIv[i].logVolu)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].logPrice)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].qI)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].mret60)), sizeof(float)); // 5

			fsWrite->write((char*)(&(tIv[i].TOBoff1)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].mret300)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].mret300L)), sizeof(float)); 
//					fsWrite->write((char*)(&(tIv[i].restar)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
//					fsWrite->write((char*)(&(tIv[i].bmpred)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float));  // 10 

//					fsWrite->write((char*)(&(tIv[i].sprdDiff100ms)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
//					fsWrite->write((char*)(&(tIv[i].sprdDiff500ms)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].BsRat1)), sizeof(float)); 	
			fsWrite->write((char*)(&(tIv[i].BsRat2)), sizeof(float)); 					
			fsWrite->write((char*)(&(tIv[i].BqI2)), sizeof(float)); // 15 

//					fsWrite->write((char*)(&(tIv[i].sprdDiff2)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].Boff1)), sizeof(float));   
			fsWrite->write((char*)(&(tIv[i].exchange)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].medVolat)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].relativeHiLo)), sizeof(float));  //20

			fsWrite->write((char*)(&(tIv[i].Boff2)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].BOffmedVol01)), sizeof(float)); 
		//	fsWrite->write((char*)(&(tIv[i].sprdDiff10)), sizeof(float));  
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
		//	fsWrite->write((char*)(&(tIv[i].sprdDiff60)), sizeof(float));  
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
		//	fsWrite->write((char*)(&(tIv[i].sprdDiff300)), sizeof(float));  //25
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 


		//	fsWrite->write((char*)(&(tIv[i].sprdTar100)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
		//	fsWrite->write((char*)(&(tIv[i].sprdTar500)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
		//	fsWrite->write((char*)(&(tIv[i].sprdTar2)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].fillImb)), sizeof(float));  //29 
			fsWrite->write((char*)(&(tIv[i].BmedSprdqI1)), sizeof(float)); // 30 

			fsWrite->write((char*)(&(tIv[i].BmedSprdqI2)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].BmedSprdqI4)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].spxPspx)), sizeof(float));   // 33 
			fsWrite->write((char*)(&(tIv[i].spfPspx)), sizeof(float));  //34 
		//	fsWrite->write((char*)(&(tIv[i].logDolVolu)), sizeof(float)); //35 
			fsWrite->write((char*)(&(tmp)), sizeof(float)); 

		//	fsWrite->write((char*)(&(tIv[i].logDolPrice)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float));
			fsWrite->write((char*)(&(tIv[i].mret5)), sizeof(float));
			fsWrite->write((char*)(&(tIv[i].mret15)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].mret30)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].mret120)), sizeof(float)); //40

			fsWrite->write((char*)(&(tIv[i].mret600)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].hiloQAI)), sizeof(float));    // EXPER
//					fsWrite->write((char*)(&(tmp)), sizeof(float));
			fsWrite->write((char*)(&(tIv[i].hiloLag1Open)), sizeof(float));    // EXPER
//					fsWrite->write((char*)(&(tmp)), sizeof(float));
			fsWrite->write((char*)(&(tIv[i].hiloLag1Rat)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].hiloLag1)), sizeof(float));  //45 

			fsWrite->write((char*)(&(tIv[i].hilo900)), sizeof(float));     // EXPER
	//		fsWrite->write((char*)(&(tmp)), sizeof(float));
			fsWrite->write((char*)(&(tIv[i].bollinger300)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].bollinger900)), sizeof(float)); //48
	//		fsWrite->write((char*)(&(tIv[i].dmret5)), sizeof(float)); 
// write midPrice in this slot 
			fsWrite->write((char*)(&(tIv[i].midP)), sizeof(float));    // 49 = dmret5
//					fsWrite->write((char*)(&(tmp)), sizeof(float));
//		fsWrite->write((char*)(&(tIv[i].dmret15)), sizeof(float)); // 50
//  write msecs in this slot
//					fsWrite->write((char*)(&(tmp)), sizeof(float));
			 tmp = float(tIv[i].msecs);
			 fsWrite->write((char*)(&(tmp)), sizeof(float));  // 50 = dmret15
			 tmp = 0;

			fsWrite->write((char*)(&(tIv[i].lcPlc)), sizeof(float));    // 51
			fsWrite->write((char*)(&(tIv[i].spfPlc)), sizeof(float));   // 52
			fsWrite->write((char*)(&(tIv[i].rusfPspx)), sizeof(float)); // 53
			fsWrite->write((char*)(&(tIv[i].rusfPlc)), sizeof(float));  // 54
			tmp=0;
			fsWrite->write((char*)(&(tmp)), sizeof(float)); // 55
			fsWrite->write((char*)(&(tmp)), sizeof(float)); //56
			fsWrite->write((char*)(&(tmp)), sizeof(float)); //57
		
	//		fsWrite->write((char*)(&(tIv[i].target1UH)), sizeof(float));
			fsWrite->write((char*)(&(tIv[i].target60sec)), sizeof(float));
			fsWrite->write((char*)(&(tIv[i].TOBqI2)), sizeof(float)); 
			fsWrite->write((char*)(&(tIv[i].TOBqI3)), sizeof(float));  // 60
			fsWrite->write((char*)(&(tIv[i].TOBoff2)), sizeof(float));
		
		//	fsWrite->write((char*)(&(tIv[i].sprdCents)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float));
		//	fsWrite->write((char*)(&(tIv[i].bidSize)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float));
		//	fsWrite->write((char*)(&(tIv[i].askSize)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float));

//					fsWrite->write((char*)(&(tIv[i].mretp5)), sizeof(float));  // 65
//					fsWrite->write((char*)(&(tIv[i].mret1)), sizeof(float)); // 66
			tmp = float(tIv[i].bidPersists);
			fsWrite->write((char*)(&(tmp)),sizeof(float));  // 65
			tmp = float(tIv[i].askPersists);
			fsWrite->write((char*)(&(tmp)), sizeof(float)); // 66
			tmp = 0; 
			fsWrite->write((char*)(&(tIv[i].target1sec)), sizeof(float)); 
		//	fsWrite->write((char*)(&(tIv[i].sprdTar1)), sizeof(float)); 
			fsWrite->write((char*)(&(tmp)), sizeof(float));
		//	fsWrite->write((char*)(&(tIv[i].zero)), sizeof(float)); // 69
			fsWrite->write((char*)(&(tmp)), sizeof(float));
			fsWrite->write((char*)(&(tIv[i].tsincelastevent)), sizeof(float));
		}
	}

	totEvPts += totWritten;
	totTransitory += transitory;

	cout << sig.ticker << "\t" << totWritten << endl;

	fsWrite[0].seekp(0,ios_base::beg);
	fsWrite[0].write((char*)&(totEvPts), sizeof(int)); 
	fsWrite[0].seekp(0,ios_base::end); 

	return;
}


void CALL_CONVENTION rewEventSigBinary(const MATRIXSHORT & data, ofstream *fsWrite, ofstream * fsWriteTxt,
									vector<vector<string> > & predFile , vector<vector<string> > & symFile  )
{
	int totEvPts = data.cols;
	fsWrite[0].seekp(0,ios_base::beg);
	fsWrite[0].write((char*)&(totEvPts), sizeof(int)); 
	fsWrite[0].seekp(0,ios_base::end); 

	for(int i = 0; i < totEvPts; i++) 
	{
		//fsWriteTxt[0] << predFile[i+1][0] << "\t" 
		//	<< predFile[i+1][1] << "\t"
		//	<< predFile[i+1][2] << "\t"  
		//	<< predFile[i+1][3] << endl; 

		for(int z=0; z< data.rows; z++)
			fsWrite->write((char*)(&(data.elemF[z][i])), sizeof(float)); 
	}
	
	if(symFile.size()-1 != totEvPts)
		return;
	for(int i = 0; i < symFile.size()-1 ; i++) 
	{
		for(int z=0; z < symFile[0].size() - 1; z++)
			fsWriteTxt[0]  << symFile[i+1][z] << "\t";
		fsWriteTxt[0]  << symFile[i+1][symFile[0].size() - 1] << endl;
	}
	return;
}

void CALL_CONVENTION rewEventSigBinaryAPBP(const MATRIXSHORT & data, ofstream *fsWrite, ofstream * fsWriteTxt, string apbp )
{
	int totEvPts = data.cols;
	fsWrite[0].seekp(0,ios_base::beg);
	fsWrite[0].write((char*)&(totEvPts), sizeof(int)); 
	fsWrite[0].seekp(0,ios_base::end); 

	int correctIdx = 66; // ap
	if(apbp == "ELPB")
		correctIdx = 65;

	int nP=0;
	for(int i = 0; i < totEvPts; i++) 
	{
	//	cout << i << "\t" << data.elemF[correctIdx][i] << endl;
		if(data.elemF[correctIdx][i] > .99)
		{
			++nP;
			for(int z=0; z< data.rows; z++)
				fsWrite->write((char*)(&(data.elemF[z][i])), sizeof(float)); 
		}
	}

	fsWrite[0].seekp(0,ios_base::beg);
	fsWrite[0].write((char*)&(nP), sizeof(int)); 
	fsWrite[0].seekp(0,ios_base::end); 

	return;
}






