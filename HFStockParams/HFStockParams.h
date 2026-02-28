#ifndef _HFSTOCKPARAMS_H
#define _HFSTOCKPARAMS_H

//#include "tickData.h"
#include "hfOptionForecast.h"
#include "io.h"
#include "HFTrees.h"
//#include "hfOptionForecast.h"

#include <list>
#include <vector>

//MM: (disable warning for double-float conversion)
#pragma warning(disable:4244)
using namespace std;

#define ERR(expr) if(expr) JMErr(name,#expr)
#define CALLOC(type,size) \
	(type *) MyCalloc(size,sizeof(type),name)

#define BASIS_PTS             10000
#define ACF_MAX_FILT_LEN      300  
#define ACF_MAX_HORI_LEN      1000//400
#define ACF_MAX_HORI_OFFSET   100 // spx filtered horizon
#define ACF_FIT_LEN           120  // length we fit on: need to take care that this is somewhat less tham the above two lengths
#define USE_BIV_FILTS         0
#define FIT_ACFS              0   // set this to 0 on 20030205 because we were getting strange filters with the fit
#define EMP_TRUNC             2 // first emp_trunc points in fiiting cov = emp cov; after this zero
#define MINTAQS_IDX           22600
#define MINTAQS_IDX_JP        21601 // changed on 20071211 for Japan
#define SKIP_ACF_SECS         300  // when calculating the acf of the spx, skip first SKIP_ACF_SECS 
#define MAX_IDX_1SEC_RET      5   
#define MAX_FUT_1SEC_RET      25 // bps truncated after this 
#define N_BOOK_LEVELS         3  // if this number is changed, so must NUM_SIGS

#define MIN_QTS               20 // 50 changed this on 20100318
#define MIN_TRDS              5 // 25
#define ADD_TO_DIAG           100   
#define SKIP_FIRST_SECS       120
#define MAX_QTMAX_LAG         200    
#define MAX_QTMAX_LAG2        1200   // added on 8/10/2007
#define MAX_QTWT_LAG          100000 // was 300; changed on 9/14/04
#define SKIP_QT			      500 // ignore quotes > 500bps .
#define MIN_PRICE		      .01
#define MIN_PER_CALC_WTS      .4   // need at least 40% of points to calc wts 

#define NUM_FILTERS           7 
#define SHORT_FILT_LEN        100
#define LONG_FILT_LEN         300
#define TM_ACF_HORI           300
#define TM_ACF_HORI_OFFSET    60
#define FIT_FILT_DAYS         20 
const int TSX_nFilters =      2;
const int EU_nFilters =       1;   // number of filters for european exchanges 

#define EV_BIN_QUANT          .01  // ie top 1%; bottom 1%
#define NUM_TIME_SLICES        13  //  13 in prod 
#define NUM_EXPER_GROUPS       16  // number of groups in inUniverse group
#define DO_TIMING			   1 

#define INTRA_SIG_MULT		  .5  
#define WT_QT_IMB_CLIP		  .01 
#define MIN_TOB_NBBO_DIF      .005 
#define FM_USE_FM             1
#define MULTI_LIN_SPRD_CLIP   50  // changed 9/1/05 : we need to measure sprd in bps because of the 100 that we add to the diagonal

#define OM_ACF_HORI           60
#define OM_ACF_HORI_OFFSET    0
#define OM_STALE_QUT          100000   // set qutImb to zero if tsinceq > STALE_QUT  essentially set to inf now 
#define OM_STALE_TRD          60  // set trdImb to zero if tsincet > STALE_TRD
#define OM_PRIORQUTIME        0 // in filImb signal, search for the quote PRIORQUTIME to the last trade. set from 5 to zero on 9/15/04
#define OM_MAX_RET            500
#define OM_MAX_CLIP           200 
//USED TO BE 1 IN PRODUCTION 
#define OM_TARGET_OFFSET     0 // 1    

#define OM_HILO_TOL           .0001 
#define OM_FILL_IMB_CLIP      5

#define TM_TARGET_CLIP        600  
#define TM_TARGET_60_CLIP     1000 
#define TM_ONRET_SIG_CLIP     800
#define TM_RET300_SIG_CLIP    400 
#define TM_RET600_SIG_CLIP    600 
#define TM_RET1200_SIG_CLIP   800
#define TM_TARGET_OFFSET      61      // is this right when OM_TARGET_OFFSET = 0?
#define TM_TARGET_390         23400   //  3600 if we are using 1 + 10 + 60 
#define TM_TARGET_60          3600    
#define TM_NUM_BASIC_SIG      12   // 12 in prod 
#define TM_ERR_SAMPLE_FREQ    120
#define TM_VOLU_MOM_LB_1      600
#define TM_VOLU_MOM_LB_2      3600
#define TM_VOLU_MOM_CLIP      2

#define MAX_MED_SPRD          .02F		// median sprds > .02 (200 bps) are set to 200; day is considered NOT OK
#define MIN_MED_SPRD          .00008F  // median sprds > .02 (200 bps) are set to 200; day is considered NOT OK
#define TYP_MED_SPRD          .0015F

#define TREE_MIN_PTS_NODE      5000
#define TREE_MAX_LEVELS        1000
#define TREE_MAX_NODES         1000000
#define TREE_MIN_DEV           0  

#define OM_TREE_MODEL		   "om" 
#define OM_TREE_FIT_DAYS       70
const int us1TNumSigs = 12;
#define OM_BIN_SAMPLE_FREQ     30 
const std::string us1TCoef("e:\\hfs\\statDir\\om\\us\\");  // 40 min ptb 

#define OM_TREE_OUT_DIR			"e:\\hfs\\oos\\omtree\\"
const std::string hfStockBinSigDir	=   ":\\hfs\\binSigs\\";
const std::string hfStockTxtSigDir  =   ":\\hfs\\TxtSigs\\";
const std::string hfStockResBinSigDir(":\\hfs\\resBinSigs\\");
const std::string hfStockEventBinSigDir(":\\hfs\\eventBinSigsNew\\");
const std::string hfStockEventTxtSigDir  =   ":\\hfs\\eventTxtSigs\\";

// NEW LOCATION OF TREE BOOST STATS
const std::string tbStatDir(":\\hfs\\statDir\\");   
const std::string tbResStatDir(":\\hfs\\resStatDir\\");   
const std::string tbEventStatDir(":\\hfs\\eventStatDir\\");   

// TSX om tree 
const int minNidsUS   = 600;
const int minNidsCA = 200;
const int minNidsEU  = 500; // all in
const int minNidsEU_EX = 10; // exchange specific 
const int minNidsJP  = 700; 
const int minNidsHK  = 200; 
const int minNidsAU  = 200; 
const int minNidsKR  = 400; 
const int minNidsZA  = 30; 
const int minNidsBR  = 40; 

// TB
#define TREEBOOST_MAX_NODES			500
#define TREEBOOST_SHRINK			.1F
#define TM_BIN_SAMPLE_FREQ			300
#define TM_TREEBOOST_MODEL			"tm"
const std::string tmTBCoefDir("e:\\hfs\\treeBoostStats\\tm-bm\\");  //location of bm 10 min treeBoost coefs 

const int tseOpenMSecs=32400000;
const int hkOpenMSecs= 36000000;
const int auOpenMSecs= 36600000;
const int zaOpenMSecs= 32400000;
const int brOpenMSecs= 36000000;

const std::string us40PTBCoef("e:\\hfs\\statDir\\tm\\us\\");  // 40 min ptb 
const int us40PTBNumSigs  = 36;
const int us40PTBNumTrees = 65;
const int us40PTBNumFitDays = 140;

const double maxRet = 100000; // max return for non-linear models; just to avoid numerical problems 

#define MIN_PRED_SPRD           20		
#define MAX_PRED_SPRD           100		
#define TM_MAX_FIT_SPRD         20       
#define TM_ERR_MAX_FIT_SPRD     200   
#define OM_TREE_MAX_FIT_SPRD    200 

#define TM_MAX_TIGHT_SPRD       20
#define TM_MAX_WIDE_SPRD        100

#define DO_OM_EV			    1      
#define DO_TM_EV                1
#define DO_SM_EV                1

const int MI_doCalcs = 1;
const int MI_startDate = 20070825; // 20051201; 
const int MI_makePreds = 0;   // 0 in production  
const int mIWriteInputFiles = 0;
const int mIHedgepTB   = 1;

const int writeToDebug    = 0;
const int writeStcharUniv = 1; // 1 is the production setting 

const std::string mICovDir("e:\\hfs\\MI\\covs\\");  // location of MIcovs  
const std::string mICovDirHedged("e:\\hfs\\MI\\covsH\\");  // location of MIcovs  

const int maxBookSigs = 32; // in addition to TOB 
const int maxABEINSigs = 50;
const int maxNewsSigs = 10;

#define GRID_INTERVAL	        30
#define USE_MIRROR_DATA			0    // 0 in prod

#define OM_FIT_DAYS             30 	
#define FAC_FIT_DAYS            30 
#define TM_FIT_DAYS             70  

#define WRITE_SAMPLE_TIME_OM    120
#define WRITE_SAMPLE_TIME_TM    300 

#define DEBUG_DIR				"e:\\hfs\\oos\\20070105\\" // notice: to N for production build 

const int N_SIG_CROSS=2;

const double minSprdOff = .0001; // was .01
const double minHiLoD = 5; // bps 

// be very careful with this
const int test_new_lin_model = 0; // 0 in production
const int OM_NUM_BASIC_SIG = 16;      
const int OM_NUM_SIG = 64;   
const int OM_NUM_ERR_SIG = 16; 

// const int useConsolBookBBOJ = 1; // 1 in production
const int useCommodJ = 0; // 0 in production
//const int calcNewsSigs = 0; 
// use NF Global Hedge 
const int NFHedgeGTar = 0; // NF hedge the global targets 
const int useNFGData  = 0; // make the NF data object for signals and so forth
const int nNFGSigs = 12; 
const int nNFGSect = 6;
const int nNFGRegion = 5;
const int mIBinsPerSampleTime = 1; // 1 in prod; 6 for 5 sec impacts 
const int calcMinTickSize = 0; // 0 in prod 
const double _minTickDefault = .00046; 
const	int doFX = 0;
const int setLunchPrices=1; // for JP, HK, SG
// const int doSprdPreds = 0;
const int useKFUTS = 0; //= 0 in prod 
const int DOPSS = 0; // 0 in prod do pure ss 1 min model 
const int DOJEDONGTEST = 0;
//const int setAuctionPrices = 1; // Frankfurt 12:00 -> 12:07


 /* sig[0] = wtQutImb 
    sig[1] = maxQutImb 
    sig[2] = mret300H
    sig[3] = mret300HL
    sig[4] = hilo
    sig[5] = mret600
    sig[6] = mret1200
    sig[7] = ON
    sig[8] = qtImb2
    sig[9] = qutImb3
    sig[10] = offset1
    sig[11] = offset2  

    sig1[0] = qutImb
    sig1[1] = fillImb
    sig1[2] = mret60
    sig1[3] = hilo 
    sig1[4] = spxPspx    (Read as spx predicts spx etc.) 
    sig1[5] = spfPspx
    sig1[6] = lcPlc
    sig1[7] = spfPlc
    sig1[8] = qutImb1
    sig1[9] = qutImb2
    sig1[10] = offset1       TOB signals 
    sig1[11] = offset2
    sig1[12] =  rusfPspx     Russell
    sig1[13] =  rusfPlc
    sig1[14] = mret300
    sig1[15] = mret300lag */  // OM 

struct StockInfo
{
	double medVolatility;
	double medVolume;
	double prevClose;
	double medMedSprd;
};

typedef std::map<std::string,StockInfo> StockInfoMap;

typedef std::set<std::string> StringSet;
typedef std::map<int,StringSet> IntStringSetMap;

typedef struct
{
	string filename;
	string textfilename;
}outDirs;

typedef struct
{
	vector<int> sflags;  // legacy ---> should get rid of 
	string market;
	string exchange; 

	string modelType; // treeboost, nnet, lin etc 
	string model;

	string statDir;
	string outDir;
	string sigDir;

	int numSig;

	// nnet
	int nNodes;
	int iterMax;
	int nNormDts;

	// trees 
	int nTrees;
	double treeWt;
	int maxNodes; // =TREEBOOST_MAX_NODES;
	int minPtsNode; // =TREE_MIN_PTS_NODE;

	int nFitDays;
	int firstOOSDate; 
	int lastOOSDateFit; 
	int lastOOSDateTest; 

	int doOptOOS; 
	int zmin; 
	int zmax; 
	int isErrorCor; 
	int isSingleTree; 
	int addBMtoTarget; 
	int step; //  = 5
} modelSpecs; 

typedef struct
{
	int model;
	string market;
	string market2; // = market except in cases where it is ambiguous (like J)
	string exchange;
	vector<string> exchanges; // includes ECNS
	vector<string> country; 
	string timeZone;
	Exchange *ex; 
	TickerHistory *th;
} ExchangeInfo;

typedef struct
	{
	int   size;    // refers to the length of rhs
	int   date;
	int   npts; 

	double *rhs;   
	double *rhs2;  
	
	double *cov; 
	double meanTar[2];
	double *meanSig;

} dynCoVar; 

typedef struct
	{
	int   gPts;
	} gridInfo; 

struct FitParams
	{	
	double* xValues;
	double* yValues;
	int nPts;
	};

typedef struct 
	{
	int gPts;    // number of grid points
	int n1sec;

	float *spxPspx; 
	float *spfPspx;   
	float *rusfPspx; 
	float *lcPlc;  
 	float *lcPlc5;

	float *spfPlc;     
	float *rusfPlc;

	// Toronto
	float *tsxPtsx;
	float *sxfPtsx; 
	
	// pan-europe 
	float *euxPeux;
//// new 20100920
//	float *e5fPeux;
//	float *eafPeax;
//	float *ebfPebx;
//	float *epfPepx;
//	float *effPefx;
//	float *elfPelx;
//	float *edfPedx;
//	float *emfPemx;
//	float *ezfPezx;

	// Japan 
	float *tsexPtsex;

	// HK 
	float *hkxPhkx;

	// AU
	float *auxPaux;

	// KR
//	float *ksxPksx;
//	float *qsxPqsx; 
	float *kqsxPkqsx;
	float *kqsfPkqsx;  // korean future

	// MJ
	float *jnbPjnb;

	// G
	float *sgxPsgx;

	// W
	float *twxPtwx;

	// BR
	float *brxPbrx;

	// commodities
	float *oil;
	float *gold;
	float *longrate;

	} gSig; // signals that are not stock specific and need only be calculated once

typedef struct
	{
	double meancov;  // mean i : only look at the diagonals
 	double cov[ACF_MAX_FILT_LEN + ACF_MAX_HORI_LEN + ACF_MAX_HORI_OFFSET];   // ts covariance 
	double covfit[ACF_MAX_FILT_LEN + ACF_MAX_HORI_LEN + ACF_MAX_HORI_OFFSET]; 
	double cor[ACF_MAX_FILT_LEN + ACF_MAX_HORI_LEN + ACF_MAX_HORI_OFFSET];
	double corfit[ACF_MAX_FILT_LEN + ACF_MAX_HORI_LEN + ACF_MAX_HORI_OFFSET]; // fit 
	
	double p[3];
	string func;
	} tsCov;

typedef struct
	{
	int  ok;
	double x;
	} hfData;	

typedef struct
	{
//	int model; // 0, 1 = US;  4 = Toronto
//	int country; // 0 = US;  1 = CA; 2 = EU
	string market;
	int n1sec;  // number of seconds in trading day + 1
	int numTs;   // number of unique ts; for uni a ~ a, numTs = 1; a ~ b, numTs = 2
	int nfilts; // 1 for uni, 2 for bi etc
	string tsNames[4]; // names for the numTs unqiue ts; by default the first name is the target  
//	string model[4];  // a ~ b + c + d 
//	int targetTSUnique;  // 1 if a ~ b + c + ...; 0 if a ~ a + b + ... 
	double filt0[ACF_MAX_FILT_LEN];
	double filt1[ACF_MAX_FILT_LEN];
	double filt2[ACF_MAX_FILT_LEN];  // only works up to trivariate
	int filtlen;
	int hori;
	int horioffset;
	int fit;
	string fitfunc;
	int fitlength;
	} tsmodel;   // if numTs = nfilts then  a ~ a + b + c + d; if numTs > nfilts a ~ b + c + d 

typedef struct    // stock specific wts
{
	char uid[15];
	char ticker[15];
	float volume, volatility, close, adj, medSprd;
	float exchange, nFFundRST, nFFundTRD, nFFundBP;
	char exchangeChar[8];
	char secType[8];
	short inUniverse;
	double omweight[OM_NUM_ERR_SIG];
//	double Fweight[FAC_NUM_SIG];  	
 } stWeights;

typedef struct
{
 	int date;   // on which weights are to be used
	int nsyms; 
	string market;
	int gpts;

	double weight1[NUM_TIME_SLICES][OM_NUM_SIG];
	stWeights *stweight;

	vector<stWeights> stweight2; 

	int valid1Err;     // tells whether weights are ok  
	int valid1; 
	int validF; 
	int valid10; 
	int valid60; 
	int valid10Err;
	int valid60Err;

	int valid1PSS;

	int useSig1[OM_NUM_SIG];
	int useSig1Err[OM_NUM_ERR_SIG];   // change names to error etc 

} weights;

typedef struct    
{
public: 
	string uid;
	string ticker;
	int time;
	int valid;
	float pr1,pr1err,pr1tree,pr40;
	float tar1,tar40;
	float trdMI, tarMI, prMI;
 } predTar;

class PredictorC
{
	public:
		int gptOK; 

		float om[OM_NUM_SIG];
		float omErr[OM_NUM_ERR_SIG];	

		float tar1;
		float tar1Err;
		float tarF; 
		float tar5; 
		float tar10;
		float tar10Err;
		float tarIntra;   // really = tar10->70
		float tar60Intra; // really = tar70->close
		float tarIntraErr;
		float tarClose;
		float tarNextClose;

		float tar1L;
		float tar1ErrL;
		float tar10L;
		float tarIntraL;

};

typedef struct
{
	float time; // time in seconds from open 
	float timeFrac;

	float mqut; 
	float absSprd; 
 
	float sprd; 
	float bid;
	float ask;
	float bsize;   // 20070606  changed int to float for europe
	float asize;    
	int maxbsize;	// max in the interval t - MAX_QTMAX_LAG to t
	int maxasize;   
	int maxbsize2;	// max in the interval t - MAX_QTMAX_LAG2 to t
	int maxasize2; 

	float mret60;float mret300;float mret600;float mret1200;  
	// new 1 min signals
	float mretp5; 
	float mret1;
	float mret5;  
	float mret15;  
	float mret30;  
	float mret120;    

	float etfret5,etfret15,etfret30,etfret60,etfret120,etfret300,etfret600;

	float mret2400, mret4800;
	float mret2400L, mret4800L;
	float voluMom600, voluMom3600;
	float mretOpen; // mretOpenL; // "open" to T - 1200

	// new 20070808
	float quimMax2; 
	float intraVoluMom;
	float relativeHiLo; 

	// new on 20080227
	float mI600, mI3600, mIIntra;
	float mI5, mI15, mI30, mI60, mI120, mI300; 
	float ltrade;

	float hiloLag1;
	float hiloLag2;
	float hilo900;
	float bollinger300;
	float bollinger900;
	float bollinger1800;
	float bollinger3600;

	float qIlag5, qIlag15, qIlag30, qIlag60, qImeanLag; 

	int tsinceq;    // now in milliseconds 
	int tsincet;
	int tlastq;
	int tlastt;

//	float sigF; 
	float sig1[OM_NUM_BASIC_SIG]; 
	float sig10[TM_NUM_BASIC_SIG];
	float sigBook[maxBookSigs];

//  minTick check 
	float isEQMinTick, isGTMinTick, isLTMinTick; 

	short validq;		        
	short validt;
	short valid; // summary of various valid flags; = 1 if validq+validt + dayOK + tobdayOK + inUniv = 5
	short tobOK;

	float target1sec;
	float target1;
	float target1UH;

	float target1L;   // Longer 1 min

	float target5;
	float target5UH;

	float target10;
	float target10UH;
	float target10L;
	float target10LUH;

	float target60;
	float target60UH;
	float target60L;
	float target60LUH;

	float targetF;
	float target60Intra; // from 60 min to close 
	float targetClose;
	float targetNextClose;
	float target10Err;

	// sprd stuff
	float sprdDiff100ms, sprdDiff500ms,sprdDiff1, sprdDiff2,
		sprdDiff10,sprdDiff60,sprdDiff300;

	// for sprd targets 
	float sprdCents, sprdCentsLag20, sprdCentsLag28, sprdCentsLag29,sprdCentsLag29p5, sprdCentsLag29p9;
	float sprdTar100, sprdTar500, sprdTar1, sprdTar2, sprdTar10, sprdTar60, sprdTar300; 

	float pr1;
	float pr1err;
	float pr1tree; 

	float pr1PSS; // pr1 pure stock specific
	float pr1L;
	float pr1errL;
	float pr1PSSL;

//	float pr60err;
//	float prF;

} StateInfo; 

class SigC
{
	public:
		int gpts;
		int n1sec; // n1sec = number of seconds in trading day + 1
		StateInfo* sI;	
		int date;
		string ticker;
		string primExTicker;
		string uid; 
		string exchangeChar;
		int smodel; 
		int usePrimExTicker; 

		short dayok; 
		short inUniv;
		int   inUnivStChar;  // is it in the universe in the stchar table? 

		float adjprevclose; 
		float avgdlyvolume;     
		float avdlyvolat;    // 7
		float medSprd;
		float logVolu;
		float logPrice; 
		float logMedSprd;
		float mretIntraLag1; 
		double medNquotes;
		double medNtrades;

		float prevDayVolume;   
		float prevDayVolat;

		float fxRate;
		float logDolVolu;
		float logDolPrice;
		float minTick;
		float minPriceIncr;

		// new 20070808
		float exchange; // NY or NASD  2
		float northRST;  // 3
		float northTRD;  // 4
		float northBP;   // 5
		float hiloQAI;   // 6
		float firstMidQt;
		int firstQtGpt;  // grid point just after first quote
		float mretIntraLag2;
		float mretONLag1;

		float firstMidSprd; 

		//MC tech analysis symbols 20090331
	
		float hiloLag1Open;
		float hiloLag2Open;
		float hiloLag1Rat;
		float hiloLag2Rat;
		float hiloQAI2;

		float hiLag1;
		float loLag1;
		float hiLag2;
		float loLag2;

		float closeNextCloseRet;

		float sprdOpen;
		float isSecTypeF;
		string secType; 

		int sresearch;

		// new 20080905
		int nOKPts; // compare nbbo data with book data
		int nOKTOBPts;
		int nOKBkPts; 

		PredictorC	p; 

		// new 
		SigC(){
			gpts=0;
			n1sec=0;
		};
		~SigC(){ delete [] sI; }
		void allocSI(int gPts, int n1Sec);
		void initSig();
		void initSI();

		void getETFRets(Exchange ex, ReturnData *etfTrades, int nEtfTrades);
		void getQutSI(Exchange ex, QuoteBinInfo *quotes, int nQuotes);
		void getTrdSI(Exchange ex, TradeBinInfo *trades, int nTrades);
		void getTargets(Exchange ex, QuoteBinInfo *quotes, int nQuotes);
		void getSI(Exchange ex, QuoteBinInfo *quotes, int nQuotes, TradeBinInfo *trades, 
					int nTrades);
		void getTOBSigs(Exchange& ex,const ExCoding& exCoding,TickTobAcc& tta); 
		void getSignals(gSig* gsig, int model);
	
		void getNewsQutSI(Exchange &ex, QuoteBinInfo *quotes, int nQuotes);
		void getMOCQutSI(Exchange &ex, QuoteBinInfo *quotes, int nQuotes);

		// EU, ASIA
		void getBookSigs(OrderBkAcc<OrderData>& obk, string market);
		void getBookSigs(map<string,OrderBkAcc<OrderData> > &obaMap, int model, vector<string> &mkts);

		void getBookSigsUS(vector<OrderBkAcc<OrderData>> &obav, string market); 

		// CA
		void getBookSigs(vector<OrderBkAcc<OrderData>> &obav, string market); 

		void initPredictors(int k);
		void getPredictors(int k);

		void getPredictions(int k, int i, int timeIdx, weights* wts); // k is the gpt; i is the stock

		void getPredictionsL(int k, int i, int timeIdx, weights* wts); // k is the gpt; i is the stock

		void getErrorTargets(int k);
		void writeBinSigs(); // write signals and targets to some binary files 
		void writeTestFiles(); // write generic test files 

};



//class Preds
//{
//	public:
//		vector<vector<string> > wts;
//		vector<vector<string> > sprdwts;
//
//		int getParamsOKDate(int date, string market);
//		void getPreds(SigC *sigc, int nids, string market);
//
//};

class HedgeC
{
	public:
		NorthfieldHedge nfh;
		NorthfieldGlobal nfhg;
		map<string,int> idxMap;
		vector<int> lookup;
		int nTrueSyms;

		void Set(int hdate, int nsyms, SigC *sig,int inUnivOnly);
		void Set(int nsyms,SigC *sig, int inUnivOnly);
		void Set(int hdate, int nsyms, int nBins, vector<predTar> &pT);
		void Set(int hdate, int nsyms, SigC *sig, int inUnivOnly, map<string,string> &exCMap);

		void hedgePredictors(SigC *sig, int model);   
		void hedgeVolumeMom(SigC *sig);
		void hedgepTB(int nBins,vector<predTar> &pT);

		void getNFSignals(int nsyms,SigC *sig);
//		void getNFGSignals(int nsyms,SigC *sig, map<string,string> &exCMap);
};

typedef struct
	{
	// om and om error
	float p1p1;     
	float p1T1;      
	float T1T1;     

	float p1Fp1F;
	float p1FT1;

	// factor model
	float fpfp;   
	float fpFT;  
	float FTFT;
	
	// 10 min and 10min err 
	float p10p10;   
	float p10RT10;   
	float RT10RT10;   

	float p10Fp10F;
	float p10FRT10;

	// 10 min and 10 min err and FACTOR against TM
	float pf10FT10; 
	float pf10Fpf10F;
	float T10T10; 

	// 60 minute and 60 min err
	float p60p60;
	float p60RT60;
	float RT60RT60;

	float p60Fp60F;
	float p60FRT60;

	} qCov;

typedef struct
{
	float mP[2];  // mean pred  in lower and upper groups 
	float mT[2];  // mean target in lower and upper groups 
} evBin;

typedef struct
{
	evBin m1;
	evBin m1F;
	evBin mf;
	evBin m10;
	evBin m10F;
	evBin mIntra;
	evBin mIntraF;
} qEv;

class QmeasureC  
{
	public: 
		int Date;
		int dtIdx;
		int nPts1;  // 1 min model
		int nPts10; // 10 min model 
		int binSize1;
		int binSize10;
		qCov qcov;
		qEv  qev;
		float minSprd,maxSprd;  // cacluate EV and OOS in these two groups

		void initQm(int date, int dtidx);
		void getQmCov(SigC *sig, int Nids);
		void getQmEv(SigC* sig, int Nids);
		void doEV( SigC* sig, int Nids, int binSize, int nCleanPreds, string what, float* predBin, float* tarBin);
}; 

std::string output_drive( long );


extern "C" {

// allocate memory
FUNC_DECLSPEC double** CALL_CONVENTION dmatcalloc(int nrow, int ncol);
FUNC_DECLSPEC void CALL_CONVENTION dmatfree(double** mat, int nrow);

FUNC_DECLSPEC hfData*** CALL_CONVENTION callochfDataTensor(int nsyms, int ndays, int gPts);
FUNC_DECLSPEC void CALL_CONVENTION freehfDataTensor(hfData*** dat, int nsyms, int ndays, int gPts);
FUNC_DECLSPEC int** CALL_CONVENTION imatcalloc(int nrow, int ncol);
FUNC_DECLSPEC void CALL_CONVENTION imatfree(int** mat, int nrow);
FUNC_DECLSPEC float** CALL_CONVENTION fmatcalloc(int nrow, int ncol);
FUNC_DECLSPEC void CALL_CONVENTION fmatfree(float** mat, int nrow);
FUNC_DECLSPEC float* CALL_CONVENTION fvcalloc(int nrow);
double* CALL_CONVENTION dvcalloc(int nrow);

FUNC_DECLSPEC short** CALL_CONVENTION shortmatcalloc(int nrow, int ncol);
FUNC_DECLSPEC void CALL_CONVENTION shortmatfree(short** mat, int nrow);
FUNC_DECLSPEC long** CALL_CONVENTION longmatcalloc(int nrow, int ncol);
FUNC_DECLSPEC void CALL_CONVENTION longmatfree(long** mat, int nrow);
FUNC_DECLSPEC long* CALL_CONVENTION lvcalloc(int nrow);

FUNC_DECLSPEC dynCoVar*  CALL_CONVENTION dynCoVarcallocV(int nrow, int ncol);
FUNC_DECLSPEC dynCoVar** CALL_CONVENTION dynCoVarcallocM(int ndts, int nrow, int ncol);
FUNC_DECLSPEC void  CALL_CONVENTION dynCoVarfreeV(dynCoVar* cov, int nrow);
FUNC_DECLSPEC void CALL_CONVENTION dynCoVarfreeM(dynCoVar** cov, int ndts, int nrow);
FUNC_DECLSPEC gSig* CALL_CONVENTION gSigcalloc(int nrow,int ncol,string market,int n1sec);
FUNC_DECLSPEC void  CALL_CONVENTION gSigfree(gSig* sig,int nrow); 

void *MyCalloc(long num, long size, char *callingprog);

// error handling 
void JMErr(char* mes1,char* mes2);

// FUNC_DECLSPEC needed if you intend to export a function from a DLL 
// CALL_CONVENTION  needed if you don't want the name to get all mangled 

// get data
FUNC_DECLSPEC void CALL_CONVENTION getIdxReturns(int *dts, int ndts,  hfData** ret, string what,int n1sec);
FUNC_DECLSPEC void CALL_CONVENTION getOMPriceGrid(long*   dts);
FUNC_DECLSPEC void CALL_CONVENTION makeSQLcmd(ExchangeInfo ei, int sqlflag, char* sqlCmd, int sdate, int edate);

//FUNC_DECLSPEC void CALL_CONVENTION LoadTRMatrix(int idate,const std::string& dir,std::vector<std::string>* uidVect,double*** riskMatrix);
FUNC_DECLSPEC void CALL_CONVENTION LoadTRMatrix(int idate,const std::string& dir,std::vector<std::string>* uidVect,double*** riskMatrix);


// check data quality
FUNC_DECLSPEC void CALL_CONVENTION checkData(int sdate, int edate, int* dateSet, int *nDates);

// write files
FUNC_DECLSPEC void CALL_CONVENTION writeQts(fstream& fsqts,int idate, QuoteBinInfo *quotes, int nQuotes, int msecsOpen);
//														coVar *cov, int day, int date);
FUNC_DECLSPEC void CALL_CONVENTION writeTSCovs(fstream& fscovs, tsCov** cov, int tsLen, tsmodel mod);
void writegSigs(gSig* gsig, string where);

void writeSigC(SigC* sig, int nsyms, int date, int isNY, string filename, int what);
void writeCovs(dynCoVar * cov, int time, string uid);

void writeStWts(weights* wts);
void writeTestWts(weights* wts);
void writeWts(weights* wts, int exper);
void writeWtsToDBNew(Exchange ex, int udate, long* Sflags, int nids, SigC* sig, weights *wts);
void writeWtsToDBNewTMP(Exchange ex, int udate, long* Sflags, int nids, SigC* sig, weights *wts, weights *wts2);

void writeQ(QmeasureC* q, int ndts, int isNY); 
void writeRBFPredictors(SigC* sig, int nsyms, int date, int isNY, string filename, int what);
FUNC_DECLSPEC void CALL_CONVENTION writeIdxReturns(string ticker, int date);

// some math utilities
FUNC_DECLSPEC void CALL_CONVENTION indexxFloat(long *indx, long n, float *arrin);
FUNC_DECLSPEC void CALL_CONVENTION NrcwrapIndexxFloat(long n, float *arrin, long *indx, long flag);
FUNC_DECLSPEC int  CALL_CONVENTION choldc(double** matrix, int np, double* dp);
FUNC_DECLSPEC void CALL_CONVENTION cholsl( double** matrix, int np, double* dp, double* b, double* x);
FUNC_DECLSPEC  double Maximum(double *x, long n);
FUNC_DECLSPEC float CALL_CONVENTION ran0(long *idum);

typedef float RealFuncF(float,const void*);
//format of one dimensional real valued functions R->R
typedef float RealFuncMultiF(const float*,const void*);
// R^n -> R
typedef void VectorFuncMultiF(const float*,const void*,float*);
// R^n -> R^n

FUNC_DECLSPEC void CALL_CONVENTION lnsrch(int n, float xold[], float fold, float g[], float p[], float x[],
	float *f, float stpmax, int *check, RealFuncMultiF *func,const void *params);
FUNC_DECLSPEC void CALL_CONVENTION dfpmin(float p[], int n, float gtol, int *iter, float *fret,
	RealFuncMultiF *func, VectorFuncMultiF *dfunc, const void *params);

// fitting functions
FUNC_DECLSPEC void   fitAcf(tsCov* cov, double precision);
FUNC_DECLSPEC double ExpFitError(const double* x,const void* params);
FUNC_DECLSPEC double PowExpFitError(const double* x,const void* params);
FUNC_DECLSPEC double GaussTailFitError(const double* x,const void* params);
FUNC_DECLSPEC double PowGuassTailFitError(const double* x,const void* params);
FUNC_DECLSPEC double PowerLawFitError(const double* x,const void* params);
FUNC_DECLSPEC double gaussTail(double x, double* p);
FUNC_DECLSPEC double powGaussTail(double x, double* p);

// get tsfilters
void OMgetFilters(int* dts, int ndts, tsmodel* tso);
void fitAcfandCalcWeights(double* acf, double* p, double* weights, string func, string what);
void OMgetFilterWeights(int* dts, int ndts, tsmodel* mod);
void calcTsCovs(int* dts, int ndts, tsCov **cov, tsmodel mod);
void getFilterWeights(int* dts, int ndts, tsmodel* mod);
void calcMultiVarFilter(tsCov** cov, tsmodel* mod);
void calcBiVarFilter(tsCov** cov, double** acv, double* rhs, tsmodel* mod);
void calcUniVarFilter(tsCov** cov, double** acv, double* rhs, tsmodel* mod);
//void initFilters(tsmodel* tso, int country, int n1sec);
void initFilters(tsmodel* tso, string market, int n1sec);

void writeFilters(int udt, tsmodel* tso, int writeFlag); // writeFlag = 1 prod; 2 = debug 
FUNC_DECLSPEC void CALL_CONVENTION  calcFiltersAndGsigs(int udt,int readFilters,int writetodb, gSig *gsig, int fillgSig, ExchangeInfo ei, int n1sec);

// get signals
void getGlobalSigs(int* dts, gSig* gsig, tsmodel* tso);
void getOMTreePreds(const SigC* const sig,const int nids);
void getCrossCorSigs(SigC* sig,const int nids,int idate);

//get covs 
void  initCov(dynCoVar *cov,  int ncovs);
void  addupCov(int s, dynCoVar *covd, dynCoVar *cov, int n);

void GetEventDataFunc(void* args);


FUNC_DECLSPEC void CALL_CONVENTION calcBookDepthSigsMO(int nBidLevels,const OrderData** bidSide, 
     int nAskLevels,const OrderData** askSide, 
     double midPrice, double spreadOff, double dailyVolume,
     unsigned nSigs,const double* volumeFrac, double *signals);

FUNC_DECLSPEC void CALL_CONVENTION calcBookDepthSigsQI(int nBidLevels,const OrderData** bidSide,
     int nAskLevels,const  OrderData** askSide,
	 double midPrice,double medSprd,
     unsigned nSigs,const double* bins,double *signals,double *vsignals,double dailyVolume);

//FUNC_DECLSPEC void CALL_CONVENTION calcEventSignals(vector<pair<char,string> > & bookDescriptionVect, 
//	Exchange & ex, const SigC & sig, bool longISIN);

FUNC_DECLSPEC void CALL_CONVENTION calcEventStates(vector<OrderBkAcc<OrderData>* > & bookAccessVect, 
	Exchange & ex, const SigC & sig, bool longISIN,outDirs & eventOut, fstream *fsWrite, fstream * fsWriteTxt, 
	int & totEvPts);

FUNC_DECLSPEC void CALL_CONVENTION writeFileHeaders(ofstream *fsWrite, ofstream * fsWriteTxt);

// get signal weights
FUNC_DECLSPEC void CALL_CONVENTION fillRHSandCor(double *acf, double* p, double** acfm, double* rhs, string func, string what);
FUNC_DECLSPEC void CALL_CONVENTION reinitWeights(weights* wts);
FUNC_DECLSPEC void CALL_CONVENTION initWeights(weights* wts, long* useOm, long* useTm, long* useSm);

//FUNC_DECLSPEC void CALL_CONVENTION calcWeights(weights *wts, int dtIdx, dynCoVar *omCov, dynCoVar *omErrCov, int model);
FUNC_DECLSPEC void CALL_CONVENTION calcWeights(weights *wts, int dtIdx, dynCoVar *omCov, dynCoVar *omUnivCov, int model,dynCoVar *omCovPSS);

FUNC_DECLSPEC void CALL_CONVENTION  getWts(dynCoVar* cov, int nsigs, int *useSig, int *valid, double *rhs);
FUNC_DECLSPEC void CALL_CONVENTION readWeights(weights *wts);
FUNC_DECLSPEC void CALL_CONVENTION getWtsFromCov(double** scov, int nrows, double *rhs);

FUNC_DECLSPEC void CALL_CONVENTION AnalyzeTickSize(TickSeries<QuoteInfo>& series,double* tickSize,double* minPriceIncr,double* price);


// splus calls
FUNC_DECLSPEC void CALL_CONVENTION SgetIdxReturns(char** what, long *date, double* ret);

FUNC_DECLSPEC void  CALL_CONVENTION SgetTickCount(long *dts, 
				   long *ndts, 
				   char** sym, 
				   long* nsyms,
				   long* ndate,
				   long* nvaliddate, 
				   long* nquote, 
				   long* ntrade);

FUNC_DECLSPEC void CALL_CONVENTION SgetTickData(long *dts, 
				   long* ndts, 
				   char** sym, 
				   long* nsyms,
				   long* tdate,
				   double* ttime, 
				   double *tradeprice,
				   double *tradevolume,
				   long* qdate,
				   double* qtime,
				   double* bidsize,
				   double* bid,
				   double* ask,
				   double* asksize);

// misc 
FUNC_DECLSPEC void CALL_CONVENTION Shedge(double* Ssig, char** Sticker, long* Sdate, long* Snsyms);
FUNC_DECLSPEC void CALL_CONVENTION getValidDates(int useDay, int ndts, int* dts, string market);

FUNC_DECLSPEC void CALL_CONVENTION getValidDatesSdEd(int useDay, int sdate, int *ndts, int* dts, int flag, string market);
//FUNC_DECLSPEC  void CALL_CONVENTION SgetValidDates(long* SuseDay, long* Ssdate, long* Sndts, long* Sdts, long* Sflag);

FUNC_DECLSPEC void	CALL_CONVENTION  Shf(
				 long*  udate,  // use date
				 long*  ndts,   //
				 long*   useOm,   // specifies which of the 1 min signals are to be used
				 long*   useTm,   // specifies which of the 10 min signals are to be used
				  long*  useSm,    // specifies which of the 60 min signals are to be used
				 long*  Sflags);


FUNC_DECLSPEC void CALL_CONVENTION getFactorRets(long*  udate,  // use date
				 long*  ndts,   //
				 long*  Sflags);


// tree wrappers 
FUNC_DECLSPEC void CALL_CONVENTION SFitTree(
				 long*   udate,   // use date 
				 long*   ndts,    // fit dates 
				 long*   lastTestDate, 
				 long*   Sflags);

FUNC_DECLSPEC void CALL_CONVENTION SFitTreeBoost(
				 long*   udate,   // use date 
				 long*   ndts,    // fit dates 
				 long*   lastTestDate, 
				 long*   Sflags);

FUNC_DECLSPEC void CALL_CONVENTION SFitRandomForest(
				 long*   udate,   // use date 
				 long*   ndts,    // fit dates 
				 long*   lastTestDate, 
				 long*   Sflags);

FUNC_DECLSPEC void CALL_CONVENTION Smretfilt(
				 long*   udate,  
				 long*   ndts,     
				 long*   Sflags);

FUNC_DECLSPEC void CALL_CONVENTION Shfnet(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags);  
 // new version of above
FUNC_DECLSPEC void CALL_CONVENTION SFitNet(modelSpecs& ms);  

FUNC_DECLSPEC void CALL_CONVENTION fitNNet( string statdir, // where summary stats will go
					int nInputs,   // how many signals (not including constant offset) 
					int nNodes,    // how many hidden nodes
					float regB,    // regularization term; set it to zero to start
					float regW,    // regularization term; set it to whatever regB is
					int rSeed,     // random seed to initialize wts 
					string dataFitFile,  // e.g. "e:\\hfs\\optimalRamp\\dataFit.txt"    format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
					string dataTestFile // e.g. "e:\\hfs\\optimalRamp\\dataTest.txt"   format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
				 );
FUNC_DECLSPEC void CALL_CONVENTION nNetPred(string statdir, // where output will go
					int nInputs,   // how many signals (not including constant offset) 
					int nNodes,    // how many hidden nodes
					string  nnetFitFile, // e.g. "e:\\hfs\\optimalRamp\\NetWts0-0.txt"    format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
					int fitRow,  // row to read wts from in file; corresponds to number of iterations in fit
					string dataTestFile // e.g. "e:\\hfs\\optimalRamp\\dataTest.txt"   format is sig1, sig2,...,target (sig, tar normalized to zero mean, stdev = 1)
				 );
FUNC_DECLSPEC void CALL_CONVENTION ShfnetOOS(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags); 
FUNC_DECLSPEC void CALL_CONVENTION SATreeBoost(
				 long*   udate,   // use date 
				 long*   ndts,    // fit dates 
				 long*   lastTestDate, 
				 long*   Sflags);

FUNC_DECLSPEC void CALL_CONVENTION SANet(modelSpecs& ms);

FUNC_DECLSPEC void CALL_CONVENTION ShfnetBoost(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags);   
FUNC_DECLSPEC void CALL_CONVENTION SCalcTreeBoostPreds(
				 long*   udate,   // use date 
				 long*   ndts,    // fit dates 
				 long*   lastTestDate, 
				 long*   Sflags); 
 FUNC_DECLSPEC void CALL_CONVENTION ShfOpts(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags);   
FUNC_DECLSPEC void CALL_CONVENTION Shftrades(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags);
FUNC_DECLSPEC void CALL_CONVENTION Shflin(
				 long*   udate,  // use date
				 long*   ndts,
				 long*   lastTestDate,
				 long*   Sflags);

FUNC_DECLSPEC void CALL_CONVENTION smodel(
				 int  oosStartDate,  // use date
				 int  oosEndDate,
				 vector<long>  &Sflags);

FUNC_DECLSPEC void CALL_CONVENTION SBinData(
				 long*   udate,   // use date 
				 long*   ndts,    // fit dates 
				 long*   lastTestDate, 
				 long*   Sflags); 

// option data stuff 
FUNC_DECLSPEC void CALL_CONVENTION getOptionData(void);
FUNC_DECLSPEC void CALL_CONVENTION SgetOptTickCount(long *dts, long *ndts, 
				   char** sym, char** exchange, long* nsyms,long* ndate,long* nvaliddate, long* nquote, long* ntrade);

FUNC_DECLSPEC void CALL_CONVENTION SgetOptTickData(long *dts, 
				   long* ndts, 
				   char** sym, 
				   long* nsyms,
				   long* tdate,
				   double* ttime, 
				   double *tradeprice,
				   double *tradevolume,
				   long* qdate,
				   double* qtime,
				   double* bidsize,
				   double* bid,
				   double* ask,
				   double* asksize,
				   char** exchange);
}

struct GetDataFuncArgs
{
	map<string,int>::const_iterator itStart;
	map<string,int>::const_iterator itEnd; 
	const map<string,int>* todaysUidMap;
	const StockInfoMap * stockinfoMap;
	const vector<vector<string> >* stchar;
    const vector<vector<string> >* stCharHLAdjTm0;
	const map<string,int>* stCharHLAdjTm0Map;
    const vector<vector<string> >* stCharHLAdjTm1;
	const map<string,int>* stCharHLAdjTm1Map;
    const vector<vector<string> >* stCharHLAdjTm2;
	const map<string,int>* stCharHLAdjTm2Map;

    const vector<vector<string> >* stCharHLAdjTp1;
	const map<string,int>* stCharHLAdjTp1Map;
    const vector<vector<string> >* tDSources;
	const vector<vector<string> >* fxRate;

	const map<string,int>* tickDataOKmap;
	const vector<vector<string> >* tickDataOK;

	const ExCoding* exCoding;
//	const map<string,string>* exCMap;

	int idt;   // idts[n]
	int gPts;
//	int tobdOK;   
    int model;
	string market;
	string market2;
	int research;
	ExchangeInfo* exinfo;
	SigC *sig;
	bool finished;
	int threadNumber;
	int doEventCalcs;
	string outDrive;

	// new for event driven
	int n1sec;
	bool longISIN;
	string hfstockdb;
	int USHighVolumeCutoff; 
	// EXPER
	const IntStringSetMap *NyseNameMap;
};

class coVar
{
	public:
		int	nFitDays;
		int nGroups;  // n time slices or n ids 
		int nSigs;
		int nCovs;    // nSigs*(nSigs+1)/2 
		int nDCovsCalcOrRead; 
		string model; 
	//	int market; 
		dynCoVar** covD;
 		dynCoVar*  cov;

		// constructor 
		coVar(int nfit, int ngroup, int nsig, string mod, int mark)
		{
			nFitDays = nfit;
			nGroups = ngroup;
			nSigs = nsig;
			model = mod;
	//		market = mark; 
			nCovs = (nsig*(nsig+1))/2;
			nDCovsCalcOrRead = 0;
			covD = dynCoVarcallocM(nFitDays, nGroups, nSigs);  
			cov  = dynCoVarcallocV(nGroups, nSigs);
			return; 
		}
		void reInitCovD(int d);  // cov and covD are both initialized when memory is first allocated 
		void addupCov(int s, int d); 	// d indicates a day
		void setDate(int d, int date);	
		void getCov(int d, int g, float* sig, float tar, float tar2);  //  d is a day g is group (id or time slice)
		void writeCovD(int d, int g);
		void writeCov(int g);

//		void writeCovDBinary(int d); // d is like omc - it indexs a covD
//		int readCovDBinary( int d);
//		int covDBinaryFilesExist(int d);

		// destructor 
		~coVar()
		{
			dynCoVarfreeV(cov,  nGroups);
			dynCoVarfreeM(covD, nFitDays, nGroups);
		}
};

class sigFInOut
{
	// input output for signals 
	public:
		string filename; 
		string textfilename; 

		// constructor 
		sigFInOut(){return;}
		
		// a more sophisticated version of the above in which we write both nrows and ncols and the col names 
		void wSigBinary(const SigC *sig, const int Nids,const string model, const string market, const string dir);   // what refers to OM = 1 or TM = 10  

		void wSigBinaryTMP(const SigC *sig, const int Nids,const string model, const string market, const string dir);   // what refers to OM = 1 or TM = 10  

		int rSigBinary(float* sigs,vector<string>& labels, const int nrows,const int ncols,const int date, const string model, const string market, const string dir);
		int rSigBinary(float* sigs, vector<string>& labels, const int nrows,const int ncols,const string filename);

		int gSigBinaryFileSize(const int date,const string model,const string market, const string dir,int* nrows,int* ncols);
		int gSigBinaryFileSize(const string filename, int* nrows,int* ncols);

		// write text files 
		void writeSigTxt(const SigC *sig, const int Nids,  const string model, const string market, int sampleFreq);   // what refers to OM = 1 or TM = 10  
		void writeSigTxtTB(const SigC *sig, const int Nids,  const string model, const string market, int sampleFreq,const string dir);   // what refers to OM = 1 or TM = 10  

		int readSigTxt(float* sigs, int nrows, int date, string model, string market);
		// write a matrix (overloaded)
		void writeMatTxt(float** mat, const int nrow,  int ncol, int date, const string model,const string market);
		void writeMatTxt(double** mat, const int nrow, int ncol, int date, const string model,const string market);
		void writeMatTxt(float** mat, const int nrow, int ncolStart, int ncolEnd, int date, const string model, const string market);

		// write double martix of preds and targets
		void writePreds(double** mat, const int nrow, int ncol, int date, const string model,const string market);
		void writePredsTrans(MATRIXSHORT *mat,int date,const string model,const string market);

		void readPredsTrans(MATRIXSHORT &mat,int date,const string model,const string market);
		void readPredsTrans(MATRIXSHORT &mat,int date,const string dir,const string model,const string market);
		void writePreds2(double** cor,vector<double> &ev,vector<double> &of,int date,const string model,const string market,const string title);

		// destructor 
		~sigFInOut()
		{
			return;
		}
};

class writeFile
{
	public:
		fstream fsWrite;
		QuoteTime qtstart;
		QuoteTime qtnow; 

		// constructor 
		writeFile(string tfilename):fsWrite(tfilename.c_str(),ios::out)
		{
			fsWrite.precision(6);
			qtstart=CurrentTime();
			return;
		}

		void writeLog(string log);
		void writeLog(string log, float diagnos);
		void writeLog(string log, int diagnos);
		void writeFile::writeLog(string log, long* sflags, int n);
		void startLog(string log);

		void writeQmeasureColNames();  // write column names  
		void writeQmeasure(QmeasureC* q);
//		writeNetWts(&nNet);

		// destructor 
		~writeFile(){return;}
};

class dataObject;
class dataHandler
{
	public:

	int isEvent;
	int research; // research or production flag
	int dHmodel; // should be set to Sflags[11] 

	string market;
	string market2;
	int fileCols;
	string wModel;
	string binModel,binDir;
	vector<string> colLabels;

	vector<string> fileContentIdx; 

	vector<int> s;
	vector<int> saux; // for additional columns in the test data set
	int nAuxCols;

	int uDate; 
	int nFitDays;
	vector<int> fitDates;
	int totFitPts;

	int nTestDays;
	vector<int> testDates;
	int lastTestDate;
	int totTestPts;

	int maxFileRows;

	int nNormDays;
	vector<int> normDates;
	int totNormPts;

	// for HF options 
	HfoForecParams<hfoLinFrc<BilinInput41Trd> > olsParams;
	int nUniverse;
	int lastDate;
	int nDaysFit; 
	double inpLimit;
	TickerHistory th;
	int nGroups;

	dataHandler()
	{
		maxFileRows=fileCols=totFitPts=totTestPts=0;
		nFitDays=nTestDays=0;
		uDate=lastTestDate=0;
		fileColCount=0;
		nAuxCols=0;
		wModel=="";
		nUniverse=0;
		research=0;
		dHmodel=0;
		isEvent=0;
		return;
	};

	// initialization
	void getDataDirs(string binmodel,string bindir,string wmodel,int imarket);
	void initMatrixShort(MATRIXSHORT &data);

	// get dates
	void getFitDates(int udate, int nfitdays);
	void getNormDates(int nnormdays);
	void getTestDates(int lasttestdate);
	void getFitDatesOpt(int udate, int nfitdays);
	void getTestDatesOpt(int lasttestdate);
	void getNormDatesOpt(int nnormdays);

	// get sizes
	int getNRowsData(vector<int> &dates);
//	int getNRowsDataOpt(vector<int> &dates); // for options data 

	// select relevant rows
	void selectDataRows(int nsigs, vector<long> &Sflags);
	void selectDataRowsAux(int nsigs,vector<long> &Sflags);
//	void selectDataRowsAux(int nsigs);

	// sort data
	void sortDataRows(MATRIXSHORT &data, long nThreads);
	
	// free data
	void freeData(MATRIXSHORT &data); 

	// read in data
	void getData(MATRIXSHORT &data, int nsigs,int npts,vector<int> &dates);            // rows are observations; the usual case except for trees 
	void getDataTranspose(MATRIXSHORT &data,int nsigs,int npts,vector<int> &dates,vector<int> &ws);
	void getDataTransposeTwoDay(MATRIXSHORT &data, 
										 int nsigs, 
										 int npts, 
										 vector<int> &dates, 
										 vector<int> &ws);

	void getDataTransposeCond(MATRIXSHORT &data,int nsigs,int npts,vector<int> &dates,vector<int> &ws,
			int conditionRow, float conditionValue);

	void getDataTranspose(MATRIXSHORT &data, bool allocMem, int nsigs, int npts, vector<int> &dates, vector<int> &ws, int &countRows);
//	void getDataTransposeOpt(MATRIXSHORT &data,int nsigs,int npts,vector<int> &dates, vector<int> &whichIdx); // for options data
	void getDataTransposeOpt2(MATRIXSHORT &data, int nsigs, int &npts, vector<int> &dates, vector<int> &whichIdx);
	void getDataTransposeOpt3(MATRIXSHORT &data, int nsigs, int &npts, vector<int> &dates, vector<int> &whichIdx);

	void getDataOpt(MATRIXSHORT &data, int nsigs,int npts,vector<int> &dates);            // rows are observations; the usual case except for trees 
	int getDataAscii(MATRIXSHORT &data, int nsigs, string filename);// read from an ascii file 
	int getDataTransposeAscii(MATRIXSHORT &data, int nsigs, string filename);// read from an ascii file 
	
	// subset the data; selects a subset of data with column = colname and value = colvalue
//	getDataSubsetTranspose(MATRIXSHORT &data, MATRIXSHORT &dataSub, string subCol, int subColValue);
	void getDataSubsetTranspose(MATRIXSHORT &dataFit, MATRIXSHORT &dataIdx, MATRIXSHORT &dataSub, int dataIdxValue);

	// read a boostrap sample 
	void getDataBootStrap(MATRIXSHORT &data, long seed);	

	// transform the target for catagorical variables 
	void makeCatTarget(MATRIXSHORT &data, int taridx, int sprdidx, int midpriceidx, double thresh);
	void makeBinaryCatTarget(MATRIXSHORT &data, int taridx, int sprdidx, int midpriceidx, double thresh, int buySell);

	// select a subset by sprd 
	void selectBySprd(const MATRIXSHORT &rdata,bool isTranspose,const int sprdRow, const int minSprd, const int maxSprd,MATRIXSHORT &data);
	void selectBySprdNQ(const MATRIXSHORT &rdata,bool isTranspose,const int sprdRow, 
		const int minSprd, const int maxSprd,MATRIXSHORT &data, int nqrow, float nynasd);

	// bin data
	void bin(const MATRIXSHORT &rdata,bool isTranspose, int col,vector<double> &bins,vector<dataObject> &data);

	// write MATRIXSHORT to txt file
	void writeMatrixShort(const MATRIXSHORT &data, string file);
	
	// options 
//	void getOLSParams(string olsdir, int nuniverse,int ndaysfit,int firstdate,
//		int lastdate, double inplimit, TickerHistory &thist);

	void dataHandler::getOLSParams(string olsdir,vector<long> &Sflags);
//	void getOLSParams(string olsdir, const int firstdate, const int lastdate, const int ndaysfit, 
//							   const int nuniverse, const int ngroups, const int inplimit);
	~dataHandler()
	{
		return;
	}

	private:
		int fileColCount;
};

typedef struct
{
	double ev[2];
	double of[2];
	int ntrds[2]; // buys and sells
} statinfo;

class dataObject
{
	public:

	dataHandler dH;
	MATRIXSHORT mat;
	MATRIXSHORT* pmat;

	int isTranspose;

	double **cor;
	double **cov;
	int nrowsCor;
	int nrowsCov;

	vector<double> ev;
	vector<double> of;
	vector<double> malpred; // mean absolute large pred
	vector<double> mev;     // unnormalized modified ev: target - cst when pred > cst
	vector<double> mbias;   // goes with 
	vector<int> ntrds;

	vector<statinfo> si;
	vector<double> mean;

	dataObject()
	{
		mat.cols=0;
		mat.elem=NULL;
		mat.elemF=NULL;
		mat.rowlabel=NULL;
		mat.rows=0;
		mat.rpartSorts=NULL;
		mat.rpartWhich=NULL;
		mat.target=NULL;
		cor=NULL;
		cov=NULL;
		isTranspose=0;
		nrowsCov=0;
		return;
	};   
	// when we are using this to do stats, format of mat is tar, bmpred, pred1,...
	// if there is just one pred other than the bm, nvars = 3
	dataObject(int ncols) 
	{
		mat.cols=ncols;
		mat.elem=NULL;
		mat.elemF=NULL;
		mat.rowlabel=NULL;
		mat.rows=0;
		mat.rpartSorts=NULL;
		mat.rpartWhich=NULL;
		mat.target=NULL;
		cor=dmatcalloc(ncols,ncols);
		nrowsCor=ncols;
		cov=NULL;
		nrowsCov=0;

		ev.resize(ncols);
		of.resize(ncols);
		malpred.resize(ncols);

		mev.resize(ncols);
		mbias.resize(ncols);
		ntrds.resize(ncols);
		si.resize(ncols);	

		return;
	};

	dataObject(MATRIXSHORT* ms, int isTrans) 
	{
		// mat is not used
		mat.cols=0;
		mat.elem=NULL;
		mat.elemF=NULL;
		mat.rowlabel=NULL;
		mat.rows=0;
		mat.rpartSorts=NULL;
		mat.rpartWhich=NULL;
		mat.target=NULL;

		pmat=ms;
		isTranspose=isTrans;
		pmat->rows;
		cor=dmatcalloc(pmat->rows,pmat->rows);
		nrowsCor=pmat->rows;
		cov=dmatcalloc(pmat->rows,pmat->rows);
		nrowsCov=pmat->rows;
		mean.resize(pmat->rows);

		ev.resize(pmat->rows);
		of.resize(pmat->rows);
		malpred.resize(pmat->rows);

		mev.resize(pmat->rows);
		mbias.resize(pmat->rows);
		ntrds.resize(pmat->rows);
		si.resize(pmat->rows);

		return;
	};

	void init(int ncols)
	{
		mat.cols=ncols;
		mat.elem=NULL;
		mat.elemF=NULL;
		mat.rowlabel=NULL;
		mat.rows=0;
		mat.rpartSorts=NULL;
		mat.rpartWhich=NULL;
		mat.target=NULL;
		cor=dmatcalloc(ncols,ncols);
		nrowsCor=ncols;
		cov=dmatcalloc(ncols,ncols);
		nrowsCov=ncols;

		ev.resize(ncols);
		of.resize(ncols);
		malpred.resize(ncols);
		mev.resize(ncols);
		mbias.resize(ncols);
		ntrds.resize(ncols);
		si.resize(ncols);

		return;	
	}

	~dataObject()
	{
		if(mat.cols>0)
			dH.freeData(mat);
		if(cor!=NULL)
		 dmatfree(cor,nrowsCor);
		if(cov!=NULL)
		 dmatfree(cov,nrowsCov);
		return;
	}
};

class TreeBoost
{
	public:
		string statsDir,outDir;	
		int nSigs;
		int nTrees;
		float shrinkage;
		int maxNodes; // max terminal nodes
		int minPtsNode;
		int maxLevels;
		int modelNum;  // 0 = bm 40; 1 = bm1; 5 = 40min uh; 6 = 40 min ptb etc

		int nThreads;
		int catTar; 

		TREEBOOST trees;
//		LIMMOD lin;

		dataHandler  dI;
		MATRIXSHORT dataFit;
		MATRIXSHORT dataTest;
		MATRIXSHORT dataAux; // contains target, bm pred, rbf pred, tree pred

		float treeErr;
		float linErr;

		TreeBoost(string statsdir,string outdir,int nsigs,int ntrees,float shrink,int maxnodes,
				int minptsnode, int maxlevels, int model, int nthreads, int cattar)
		{
			statsDir=statsdir;
			outDir=outdir;	
			modelNum = model;
			nSigs=nsigs;
			nTrees = ntrees;
			shrinkage = shrink;
			trees.elem=NULL;
			trees.len=0;
			trees.wts=NULL;

			maxNodes=maxnodes;
			minPtsNode=minptsnode;
			maxLevels=maxlevels;
			
			nThreads=nthreads;
			catTar=cattar;

			treeErr=0.;
			linErr=0.;
			return;
		}
		
//		void getData(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,int imarket);
		void getData(int udate,int lasttestdate,int nfitdays,string binmodel,string bindir,vector<long> &Sflags);
		void deleteData();
		void getSignalDataByDate(int udate,string binmodel,string bindir,vector<long> &Sflags);
		void deleteSignalDataByDate();

		void calcResiduals(int i);
		void fitTree(long monitor,int i);
		void fitLin(int i);

		void getPerformance(MATRIX *z, long start, long end, long iter);

		void getModelDates(vector<int>   &modelDts);  // udates on which model was fit 
		int getModelDate(vector<int> &modelDts, int udate); // closest FitDate

		void writeFile();
		void readFile();
		void writeDB(vector<long> &Sflags);
		void readDB(vector<long> &Sflags);

		void getPreds();
		void getPreds(int ntrees);  // if we don't want to use all the trees 
		void getPreds(MATRIXSHORT &data, int ntrees, int row); // if we want to use another data set
		float getPreds(int ntrees, vector<double> &vec); // use vec as the inputs rather than a MATRIXSHORT obj
		float makePreds(int observ,vector<double>& vec);
		float makePreds(int observ,vector<double>& vec,int ntrees);
		float makePreds(MATRIXSHORT &data,int observ,vector<double>& vec,int ntrees);
		float makePredsCat(int observ,vector<double>& vec,int ntrees);
		void calcStats();

		void makeTrees();
		void deleteTrees();

		void writeSigsAndPreds(int date);

		// destructor 
		~TreeBoost(){return;}
};


class statsObject
{
public:

	void calcMean(float** dmat,int nrow,int ncol,double* mean);
	void calcSecMom(float** dmat,int nrow,int ncol,double** cor);
	void calcCov(float** dmat,int nrow,int ncol,double** cor);
	void calcCor(float** dmat,int nrow,int ncol,double** cor);

	void calcMean(float** dmat,int nrow,vector<int> &cols,double* mean);
	void calcSecMom(float** dmat,int nrow,vector<int> &cols,double** cor);
	void calcCov(float** dmat,int nrow,vector<int> &cols,double** cor);
	void calcCor(float** dmat,int nrow,vector<int> &cols,double** cor);

	void calcMeanTrans(dataObject& dataobj);
	void calcSecMomTrans(dataObject& dataobj);
	void calcCovTrans(dataObject& dataobj);
	void calcCorTrans(dataObject& dataobj);

	void eV(float* pred, float* tar,int nrow,double* ev, double* of, double* malpred);
	void mEV(float* pred, float* tar, float* cost, int cattar,
		int nrow, double* ev, double* of, int* ntrds);
	void mEV(float* pred, float* tar, float* cost, int cattar,
		int nrow, statinfo *si);

//	void summary(dataObject &data);
	void summary(dataObject &data, double costdollars, int cattar); // assumes matrix is data by row
	void summary2(dataObject &data, double costdollars, int cattar);
};

//class binTrdData
//{
//	public:
//
//	int trdDate; // has two uses trdDate (when calculatings covs) and udate (when calculatings wts)
//	int nBins; 
//	int nLags;
//	string market;
//	
//	char fname[BUFFSIZE];
//	string covDir;
//
//	MATRIXSHORT trdVolumBins;
//	MATRIXSHORT target;
//	MATRIXSHORT pred;
//
//	vector<string> tickers;
//	map<string,int> tickerIdxMap;
//	dataHandler dH;
//
//	vector<double> sigSigCov;  // acv[j] = sig[i]*sig[i-j]
//	vector<double> sigTarCov;  // 
//
//	vector<double> filter;
//	vector<predTar> pT; // all of the targets and predictions ; should be off in production 
//
//	binTrdData(int trddate, int tmarket)
//	{
//		trdDate=trddate;
//		dH.initMatrixShort(trdVolumBins);
//		dH.initMatrixShort(target);
//		dH.initMatrixShort(pred);
//		market="O";
//		if(tmarket==1)
//			market="N";
//		else if(tmarket==101||tmarket==3)
//			market="U";
//		covDir = mICovDir; 
//		if(mIHedgepTB)
//			covDir = mICovDirHedged;
//		sprintf(fname,"%scov%d%s.txt",covDir.c_str(), trdDate, market.c_str());
//	};
//
//	void getTradedTickers();
//	void alloctrdVolumBins();
//
//	void getTradeData(vector<vector<string> > &trades);
//	void binTrdVolume(vector<vector<string> > &trades); // bin in 2 minute chunks by name
//
//	void writeBinTrdVolume();
//	void getTarget(const SigC* const sig,const int nids); // get the target; 40 min tree boost not hedged; 
//
//	void calcCovs();
//	void writeCovs(); 
//	int covsExist();
//	
//	void doMICalcs(const SigC* const sig,const int nids);
//	void calcFilter();
//	void getPreds();
//	void writePreds();
//
//	void writeFilter();
//	void readFilter(int date); // read a filter with specified date from the db
//	
//	~binTrdData()
//	{
//		dH.freeData(trdVolumBins);
//		dH.freeData(target);
//		dH.freeData(pred);
//	}
//
//private:
//	enum {MITimeSteps=2,MI_NLags=40,MI_FitDays=20}; // 40 2 minute bins, 20 days to fit (changed on 8/10)
//
//};


class calcMISigs
{
	public:

	int iDate; 
	int nBins; 
	int model;
	char fname[BUFFSIZE];

	MATRIXSHORT trdVolumBins;
	MATRIXSHORT ordVolumBins;

	string dbTable; 
	string dbTableO; 
	ODBCConnection odbc;

	vector<string> tickers;
	map<string,int> tickerIdxMap;
	vector<string> tickersO;
	map<string,int> tickerIdxMapO;
	dataHandler dH;
	Exchange ex;
	string exList;

	calcMISigs(int idate, int tmodel, int gpts, const string exchangeList)
	{
		iDate=idate;
		nBins = gpts;
		model=tmodel;
		exList = exchangeList;
		if(model==101 || model==115 || model==116 || model==120)
			ex.Set("US");
		else if(model==105)
			ex.Set("CA");
		else if(model == 107)
			ex.Set("FR");
		else if(model==109)
			ex.Set("DE");
		else if(model==110)
			ex.Set("JP");
		else if(model==112)
			ex.Set("HK");
		else if(model==113)
			ex.Set("AU");
		else if(model==114)
			ex.Set("KR");
		else if(model==117)
			ex.Set("ZA");
		else if(model==118)
			ex.Set("SG");
		else if(model==119)
			ex.Set("TW");
		else if(model==121)
			ex.Set("BR");

		dH.initMatrixShort(trdVolumBins);
		dH.initMatrixShort(ordVolumBins);

		if(tmodel==101 || tmodel==115|| tmodel==116 || tmodel==120)
			odbc.Set("hfstock","mercator1","DBacc101");
		else if(tmodel==105)
			odbc.Set("hfStockTSX","mercator1","DBacc101");
		else if(tmodel == 107 || tmodel == 109)
			odbc.Set("hfStockEU","mercator1","DBacc101");
		else if(tmodel==110 || tmodel==112 || tmodel==113 || tmodel==114
			|| tmodel==118 || tmodel==119)
			odbc.Set("hfStockasia","mercator1","DBacc101");
		else if(tmodel==117)
			odbc.Set("hfStockma","mercator1","DBacc101");
		else if(tmodel==121)
			odbc.Set("hfStocksa","mercator1","DBacc101");

		odbc.Open();
		sprintf(fname,"cov%d%d.txt",iDate, model);
	};


	void getDBTable(); 
	void getTradedTickers();
	void alloctrdVolumBins();
	void getTradeData(vector<vector<string> > &trades, vector<vector<string> > &orders);
	void binTrdVolume(vector<vector<string> > &trades, vector<vector<string> > &orders); // bin in 2 minute chunks by name
//
//	void writeBinTrdVolume();

	void getMISigs(const SigC* const sig,const int nids);
	void doMICalcs(const SigC* const sig,const int nids);

	~calcMISigs()
	{
		dH.freeData(trdVolumBins);
		dH.freeData(ordVolumBins);
	}

};


class makeSQLCommand
{
	public:

//		char sqlCmd[65356];
		char sqlCmd[LARGEBUFFSIZE];
		void getUniverse(ExchangeInfo ei,int sdate, int edate);
		void getUniverse(ExchangeInfo ei,int edate);
		void getStCharHLAdj(ExchangeInfo ei, int idate);
		void getStCharHLAdj(ExchangeInfo ei, vector<int> & idate);
		void get200thLargestMedVolu(ExchangeInfo ei, int idate);
};


class modelObj
{
public:
	string statDir;
	string outDir;
	string sigDir;
	string olsdir; 

	int numSig;
	int nTrees;
	double treeWt;
	int maxNodes; // =TREEBOOST_MAX_NODES;
	int minPtsNode; // =TREE_MIN_PTS_NODE;

	int nFitDays;
	string model;
	int nthreads;
	int cattar;

	int oosStartDate;
	int oosEndDate;

	int modelNumber;
	int marketNumber;

	int doOptOOS;
	int zmin;
	int zmax;
	int isErrorCor;
	int isSingleTree;
	int addBMtoTarget;
	int treeStep; // go through in steps of 5
	int writeDataAux;

	double dollarcost;
	int doNYNASD;
	int	doisF;
	int exchangerow;

	vector<int> sigmap; // column number 
	int readTreeDB;
	string txtDir; 

	void initialize(int oosStartDt, int oosEndDt, vector<long> &Sflags);
	void fit(vector<long> &Sflags);
	void analyze(vector<long> &Sflags);
	void predict(vector<long> &Sflags);
	void bin(vector<long> &Sflags);

//	void predictLin(vector<long> &Sflags); // read in wts 
	void predictLinCalcs(vector<long> &Sflags, int tdate, TreeBoost & treeBoost, vector<float> &predLin); // read in wts 
	void predictLin(vector<long> &Sflags); // same as predLin except it calls predLin2

	void modifyBinFile(vector<long> &Sflags);
	void modifyBinFileBuySell(vector<long> &Sflags);
};


typedef struct
{
	int     msecs;  //
	float	time;  //
	float 	sprd; //
	float 	logVolu; //
	float 	logPrice;    // 
	float 	qI; //
	float 	mret60;  // clipped 
	float 	TOBoff1; //
	float 	mretp5;  
	float 	mret5; 
	float 	exchange; //
	float 	medVolat;   //
	float 	hilo; 
	float 	mret30; 
	float 	BsRat1; //
	float	BsRat2;  // 
	float	BqI2;  //
	float	Boff1;  //
	float	Boff2; //
	float	BOffmedVol01; //
	float	mret15; 
	float	BmedSprdqI1; //
	float	BmedSprdqI2; //
	float	BmedSprdqI4; //
	float	mret120;  
	float	mret1; 
	float   hiloQAI;  
	float   hiloLag1Open;  //
	float   hilo900;  //
	float	hiloLag1Rat; //
	float	hiloLag1; 
	float	bollinger300; 
	float	bollinger900;
	float   mret300;  //clipped 
	float   mret300L; //clipped 
	float   mret600; 
	float   tsinceq; 
	float   relativeHiLo; 

	float   spreadD; // spread in dollars 
	float	midP; 

	float   tsincelastevent; // 0 for events

//	int     wasATrd;

	int sampleType; // use REGULAR_SAMPLE, NBBO_EVENT, TRADE_EVENT
	int hasBeenPriorTrd;  // to replace was a trd

	int     askPersists;
	int     bidPersists;
	float   bid;
	float   ask;

	float   mret5check;
	float   mret15check;
	float   mret30check;
	float   mret60check; 
	float   mret120check; 
	float   target1sec;
	float   target60sec;

    float	fillImb; 
    float	spxPspx;    
    float	spfPspx;
    float	lcPlc;
    float	spfPlc;
    float	rusfPspx;   //  Russell
    float	rusfPlc;
    float	TOBqI2;
    float	TOBqI3;
    float	TOBoff2;

}treeInputs; 

typedef struct
{
	float sec;
	float mid;
	int validq; 
} qInfo; 

typedef struct
{
	float msec;
	float time; 
	float tradep;
	int validt; 
} tInfo; 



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
		int desiredSamples;

		double quoteSampleProbability;
		double tradeSampleProbability;
		double booktradeSampleProbability;

		int sampleType; // 0 reg; 1 trd; 2 qt
		int hasBeenPriorTrd;

		float meanTrdPriceD, meanTrdPrice300, meanTrdPrice900;
		SigC *sig;
		treeInputs tI;

		KSRand rng;

		TradeInfo lastBookTrade, lastTrade;
		tInfo trdInfo;
		std::list<tInfo> trdHistory;
		std::list<tInfo>::iterator w300, w900;

		std::vector<vector<double> > sigs;
		QuoteInfo firstQuote;
		std::vector<treeInputs> tIv;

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
};



void CALL_CONVENTION tIWrite(vector<treeInputs> &tIv);
void CALL_CONVENTION tIInit(treeInputs &tI);
void CALL_CONVENTION wEventSigBinarySym(const SigC & sig,vector<treeInputs> &tIv, const string model,const string market,outDirs & eventOut);   
void CALL_CONVENTION wEventSigBinary( SignalCalculator &, const SigC & sig, ofstream *fsWrite, ofstream * fsWriteTxt, int & totEvPts, long &, int types_to_write);   
void CALL_CONVENTION rewEventSigBinary(const MATRIXSHORT & data, ofstream *fsWrite, ofstream * fsWriteTxt, 
							vector<vector<string> > & predFile, vector<vector<string> > & symFile 	);
void CALL_CONVENTION rewEventSigBinaryAPBP(const MATRIXSHORT & data, ofstream *fsWrite, ofstream * fsWriteTxt,string apbp);



//class FUNC_DECLSPEC SignalCalculator : public TickConsumer<TradeInfo,QuoteInfo,OrderData>
//{	public:
//		int openMsecs;
//		int closeMsecs; 
//		double maxValidSpread;
//		double fillImb;
//		float high, low; 
//		int nTrdsD, nTrds300;
//		float sumTrdsPriceD, sumTrdsPrice300; 
//
//		SigC *sig; 
//		treeInputs tI; 
//
//		tInfo trdInfo;
//		list<tInfo> trdHistory;
////		list<tInfo>::iterator w300; // = qhistory.begin()
//
//		vector<vector<double> > sigs;
//		QuoteInfo firstQuote; 
//		vector<treeInputs> tIv;
//
//		SignalCalculator(int openMsecs_, int closeMsecs_, double maxValidSpread_, SigC *sig_);
//		void NewSig(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider,bool isEvt);
//		void getBookSigs(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider,bool isEvt,
//			QuoteInfo & nbbo);
//
//		//these four functions always need to be defined, even if they do nothing
//		virtual ~SignalCalculator(void);
//		virtual void NbboCB(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider);
//		virtual void TradeCB(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider);
//		virtual void RegularCB(int msecs,TickProvider<TradeInfo,QuoteInfo,OrderData>* provider);
//};


// EXPER
#define SECONDS         1000
#define MINUTES         (60*SECONDS)
#define HOURS           (60*MINUTES)

#define REGULAR_SAMPLE   (1<<1)
#define NBBO_EVENT       (1<<2)
#define TRADE_EVENT      (1<<3)
#define BOOK_TRADE_EVENT (1<<4)
#define TIME_EVENT       (1<<5)


// EXPER
template <typename T>
int sgn (T val)
{
    return (T(0) < val) - (val < T(0));
}

// EXPER
template <typename T>
double mid (const T & q)
{
	return 0.5 * ( double(q.ask) + double(q.bid) );
}

// EXPER
template <typename T>
double sprd_bps (const T & q)
{
	return BASIS_PTS * (double(q.ask) - double(q.bid)) / mid( q );
}

// EXPER
template <typename T>
T round (const T & v, int p)
{
	double F = pow(10., p);
	return floorf( v * F + 0.5 ) / F;
}


FUNC_DECLSPEC vector<string> CALL_CONVENTION GetFiles(const string& pattern);
FUNC_DECLSPEC bool CALL_CONVENTION IsAtLocation(const std::string& str,char c,unsigned loc);

#endif