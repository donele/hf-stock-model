void sigFInOut::wSigBinary(const SigC *sig,const int Nids,const string model,const string market,const string dir)   
{
	char fname[BUFFSIZE];
 	sprintf(fname,"%ssig%d%s%s.bin",dir.c_str(),sig[0].date,market.c_str(),model.c_str());
	filename = fname;	
	
	int sampleTime; 
	if(model=="om")
		sampleTime=OM_BIN_SAMPLE_FREQ;
	else if(model=="ompb")
		sampleTime=2*OM_BIN_SAMPLE_FREQ;
	else
		sampleTime=TM_BIN_SAMPLE_FREQ;
	
	vector<double> sprdRange;
	sprdRange.resize(2);
	sprdRange[1]=OM_TREE_MAX_FIT_SPRD;  // 200

	int nVPts=0;   // number of rows that we write; 
	for(int i=0;i<Nids;i++)
		for(int j=0;j<sig[0].gpts;j++)
		{
			bool sprdOK = fabs(sig[i].sI[j].sprd) >= sprdRange[0] && fabs(sig[i].sI[j].sprd) < sprdRange[1];
			if(sig[i].sI[j].valid && ((j*GRID_INTERVAL)%sampleTime) == 0 && sprdOK)
				nVPts++;			
		}
	//open file for binary writing
	fstream fsWrite(filename.c_str(),ios::out|ios::binary);
	fsWrite.write((char*)&(nVPts), sizeof(int)); 

	// write line by line
	int ncols=0;
	if(model == "tm" && nVPts )   
	{
		ncols = 90; // include book signals 
	//	ncols = 140; // include book signals 

		fsWrite.write((char*)&(ncols), sizeof(int));

		static const char* labels;
		labels = "time,logVolu,logPrice,logMedSprd," // 3 
				"mret300,mret300L,mret600L,mret1200L,"  // 7
				"m2400L,m4800L,mretONLag0,mretIntraLag1,"  // 11 
				"vm600,vm3600,"  //13 
				"qIWt,qIMax,hilo,TOBqI2,TOBqI3,TOBoff1,TOBoff2,sprd," // 21
				"tar,bmpred,"   // 23 
				"mI600,mI3600,"   // 25 
				"mIIntra,tar10,"   // 27 
				"tar60,mIIntraS,"   // 29 
				"BqRat1,BqRat2,BsRat1,BsRat2," // 33 
		 		"exchange,northRST,northTRD,northBP,"  // 37
				"hiloQAI,medVolat,prevDayVolu,mretOpen,"  //41
				"qIMax2,mretONLag1,mretIntraLag2,vmIntra," //45 
				"ompred,isSecTypeF," // 47
				"intraTar,arOscil,sprdOpen," // 50
				"BqI2,BqI3,Boff1,Boff2,BOffmedVol.01," // 55 
				"fillImb,mret60,BOffmedVol.0025,BOffmedVol.005,arUp,"  //60
				"BOffmedVol.02,BOffmedVol.04,BOffmedVol.08,BOffmedVol.16,BOffmedVol.32," // 65
				"BmedSprdqI.25,BmedSprdqI.5,BmedSprdqI1,BmedSprdqI2,BmedSprdqI4,"  //70
				"BmedSprdqI8,BmedSprdqI16," //72
				"omlinpred,totaltar,arDown,logDolVolu,logDolPrice,"//,minTick";  //77
				"hiloLag1Open,hiloLag2Open,hiloLag1Rat,hiloLag2Rat,hiloQAI2,"//,minTick";  //82
				"hiloLag1,hiloLag2,hilo900,bollinger300,bollinger900,"// 87
				"dmret300,dmret600";// 89
		//		"dmret300,dmret600,"// 89
		//		"e0,e1,e2,e3,e4,e5,e6,e7,e8,e9" // 99
		//		"e10,e11,e12,e13,e14,e15,e16,e17,e18,e19," // 109
		//		"e20,e21,e22,e23,e24,e25,e26,e27,e28,e29," // 119
		//		"e30,e31,e32,e33,e34,e35,e36,e37,e38,e39," // 129
		//		"e40,e41,e42,e43,e44,e45,e46,e47,e48,e49"; // 139

		long long int labels_len = strlen(labels) + 1; // 8 bytes on 32 and 64 bit OS for MSDN only; does not include terminating zero so add 1 

		fsWrite.write((char*)&(labels_len), sizeof(labels_len));
		fsWrite.write(labels,labels_len);

		for(int i=0; i<Nids;i++)
			for(int j=0; j < sig[0].gpts; j++)
			{
				bool sprdOK = fabs(sig[i].sI[j].sprd) >= sprdRange[0] && fabs(sig[i].sI[j].sprd) < sprdRange[1];
				if( sig[i].sI[j].valid && ((j*GRID_INTERVAL)%sampleTime) == 0 && sprdOK)
				{
					fsWrite.write((char*)(&(sig[i].sI[j].time)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logVolu)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logPrice)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logMedSprd)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].sI[j].sig1[14])), sizeof(float)); //mret300
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[3])), sizeof(float)); //mret300L
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[5])), sizeof(float)); //mret600L
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[6])), sizeof(float)); //mret1200L
					fsWrite.write((char*)(&(sig[i].sI[j].mret2400L)), sizeof(float)); //mret2400L
					fsWrite.write((char*)(&(sig[i].sI[j].mret4800L)), sizeof(float)); //mret4800L
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[7])), sizeof(float)); //mretON
					fsWrite.write((char*)(&(sig[i].mretIntraLag1)), sizeof(float)); //prev day intra day

					fsWrite.write((char*)(&(sig[i].sI[j].voluMom600)), sizeof(float)); //volumom600
					fsWrite.write((char*)(&(sig[i].sI[j].voluMom3600)), sizeof(float)); //volumom3600

					fsWrite.write((char*)(&(sig[i].sI[j].sig10[0])), sizeof(float)); //wtQI
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[1])), sizeof(float)); //maxQI
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[4])), sizeof(float)); //hilo
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[8])), sizeof(float)); //qI2
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[9])), sizeof(float)); //qI3
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[10])), sizeof(float)); //of1
					fsWrite.write((char*)(&(sig[i].sI[j].sig10[11])), sizeof(float)); //of2
					fsWrite.write((char*)(&(sig[i].sI[j].sprd)), sizeof(float)); //sprd moved 
					// 40 min
					float psdbmpred=0;//sig[i].sI[j].pr10+.5*sig[i].sI[j].pr60;
					float psdtar=sig[i].sI[j].target10+.5*sig[i].sI[j].target60; 
					fsWrite.write((char*)(&(psdtar)), sizeof(float)); // tar
					fsWrite.write((char*)(&(psdbmpred)), sizeof(float)); // bmpred

					// 10 min
					fsWrite.write((char*)(&(sig[i].sI[j].mI600)), sizeof(float)); // tar
					fsWrite.write((char*)(&(sig[i].sI[j].mI3600)), sizeof(float)); // bmpred

					// 60 min
					//fsWrite.write((char*)(&(psdbmpred)), sizeof(float)); // bmpred

					//psdtar=sig[i].sI[j].target60; 
 					fsWrite.write((char*)(&(sig[i].sI[j].mIIntra)), sizeof(float)); // tar
					fsWrite.write((char*)(&(sig[i].sI[j].target10)), sizeof(float)); // tar
					psdbmpred=.5*sig[i].sI[j].target60;
					fsWrite.write((char*)(&(psdbmpred)), sizeof(float)); // bmpred
					psdbmpred=0;//sig[i].sI[j].pr60;
 					fsWrite.write((char*)(&(psdbmpred)), sizeof(float)); // tar

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[0])), sizeof(float)); //qutRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[1])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[2])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[3])), sizeof(float)); //sprdRat

					// new inputs 
					fsWrite.write((char*)(&(sig[i].exchange)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].northRST)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].northTRD)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].northBP)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].hiloQAI)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].avdlyvolat)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].prevDayVolume)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].mretOpen)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].quimMax2)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].mretONLag1)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].mretIntraLag2)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].intraVoluMom)), sizeof(float)); //sprdRat

					float ompred=sig[i].sI[j].pr1 + sig[i].sI[j].pr1err + sig[i].sI[j].pr1tree;
					fsWrite.write((char*)(&(ompred)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].isSecTypeF)), sizeof(float)); //47
					fsWrite.write((char*)(&(sig[i].sI[j].targetClose)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].aOsc)), sizeof(float)); //arOsc
//					fsWrite.write((char*)(&(sig[i].sI[j].targetNextClose)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sprdOpen)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[4])), sizeof(float)); //qutRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[5])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[6])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[7])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[8])), sizeof(float)); //sprdRat

					fsWrite.write((char*)(&(sig[i].sI[j].sig1[1])), sizeof(float)); // fillImb
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[2])), sizeof(float)); // mret60
					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[26])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[27])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].aUp)), sizeof(float)); //60

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[14])), sizeof(float)); //qutRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[15])), sizeof(float)); // qutRat					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[16])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[17])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[18])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[19])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[20])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[21])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[22])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[23])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[24])), sizeof(float)); //qutRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[25])), sizeof(float)); // qutRat					
		
					float bmpred=sig[i].sI[j].pr1+sig[i].sI[j].pr1err;
					float restar=sig[i].sI[j].target1-bmpred + psdtar; 
					fsWrite.write((char*)(&(bmpred)), sizeof(float)); // bmpred
					fsWrite.write((char*)(&(restar)), sizeof(float)); // restar

					fsWrite.write((char*)(&(sig[i].sI[j].aDown)), sizeof(float)); //75
					fsWrite.write((char*)(&(sig[i].logDolVolu)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logDolPrice)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].hiloLag1Open)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloLag2Open)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloLag1Rat)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloLag2Rat)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloQAI2)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].sI[j].hiloLag1)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].hiloLag2)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].hilo900)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].bollinger300)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].bollinger900)), sizeof(float)); 
					float dret=0;
					dret= -sig[i].sI[j].mret300 + sig[i].sI[j].etfret300;
					fsWrite.write((char*)(&(dret)), sizeof(float));					
					dret= -sig[i].sI[j].mret600 + sig[i].sI[j].etfret600;
					fsWrite.write((char*)(&(dret)), sizeof(float));			
				//	for(int w=0;w<maxABEINSigs;w++)
				//		fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[w])), sizeof(float)); //sprdRat

//					fsWrite.write((char*)(&(sig[i].minTick)), sizeof(float)); 
//for(int w=0;w<60;w++)
//	fsWrite.write((char*)(&(sig[i].sI[j].sigCross[w])), sizeof(float)); //sprdRat

				}
			}
	}

	else if( model == "om" && nVPts)
	{
//		ncols = 73; 
		ncols = 58;
		fsWrite.write((char*)&(ncols), sizeof(int)); 
		static const char* labels;

		labels = "time,sprd,logVolu,logPrice," // 3
			"qI,mret60,TOBoff1,mret300,mret300L," //8
			"restar,bmpred,"  //10
			"arUp,arDown,BsRat1,BsRat2,BqI2,arOscil,Boff1,"  //17
			"exchange,medVolat,hilo,"//20
			"Boff2,BOffmedVol.01,BOffmedVol.02,BOffmedVol.04,BOffmedVol.08,"  // 25
			"BOffmedVol.16,BOffmedVol.32,BmedSprdqI.25,BmedSprdqI.5,BmedSprdqI1,"  // 30
			"BmedSprdqI2,BmedSprdqI4,BmedSprdqI8,BmedSprdqI16,logDolVolu,logDolPrice," //minTick";  // 36
			"mret5,mret15,mret30,mret120,mret600," // 41
			"hiloQAI,hiloLag1Open,hiloLag1Rat,"//,minTick";  //44
			"hiloLag1,hilo900,bollinger300,bollinger900," // 48
			"dmret5,dmret15,dmret30,dmret60,dmret120,dmret300,dmret600," // 55 <- these are for ETFs only
			"BOffmedVol.0025,BOffmedVol.005";// 57
	//		"BOffmedVol.0025,BOffmedVol.005," // 57
	//		"BOffmedVol.0025I,BOffmedVol.005I,BOffmedVol.01I," // 60
	//		"BOffmedVol.0025A,BOffmedVol.005A,BOffmedVol.01A," // 63
	//		"BOffmedVol.0025N,BOffmedVol.005N,BOffmedVol.01N," // 66
	//		"BOffmedVol.0025B,BOffmedVol.005B,BOffmedVol.01B," // 69
	//		"BOffmedVol.0025E,BOffmedVol.005E,BOffmedVol.01E"; // 72
	
			
	//		"fillImb,spxPspx,spfPspx,"// 58
	//		"lcPlc,spfPlc,rusfPspx,rusfPlc,tar";// 63

		long long int labels_len = strlen(labels)+1; 

		fsWrite.write((char*)&(labels_len), sizeof(labels_len));
		fsWrite.write(labels,labels_len);

		for(int i=0; i < Nids; i++)
			for(int j=0; j < sig[0].gpts; j++)
			{
				bool sprdOK = fabs(sig[i].sI[j].sprd) >= sprdRange[0] && fabs(sig[i].sI[j].sprd) < sprdRange[1];
				if( sig[i].sI[j].valid && ((j*GRID_INTERVAL)%sampleTime) == 0 && sprdOK)
				{
					fsWrite.write((char*)(&(sig[i].sI[j].time)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sprd)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logVolu)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logPrice)), sizeof(float)); //3

					fsWrite.write((char*)(&(sig[i].sI[j].sig1[0])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[2])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[10])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[14])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sig1[15])), sizeof(float)); //8

				//	fsWrite.write((char*)(sig[i].sI[j].sig1), OM_NUM_BASIC_SIG * sizeof(float)); 
					float bmpred=sig[i].sI[j].pr1+sig[i].sI[j].pr1err;
					float restar=sig[i].sI[j].target1-bmpred; 
					fsWrite.write((char*)(&(restar)), sizeof(float)); // restar
					fsWrite.write((char*)(&(bmpred)), sizeof(float)); // bmpred //10

					fsWrite.write((char*)(&(sig[i].sI[j].aUp)), sizeof(float)); 	
					fsWrite.write((char*)(&(sig[i].sI[j].aDown)), sizeof(float)); 	//12
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBook[0])), sizeof(float)); 	
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBook[1])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[2])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[3])), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[4])), sizeof(float)); 					
					fsWrite.write((char*)(&(sig[i].sI[j].aOsc)), sizeof(float)); // 16
//					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[5])), sizeof(float)); //
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[6])), sizeof(float)); 						

					fsWrite.write((char*)(&(sig[i].exchange)), sizeof(float)); // exchange
					fsWrite.write((char*)(&(sig[i].avdlyvolat)), sizeof(float)); // volat
					fsWrite.write((char*)(&(sig[i].sI[j].relativeHiLo)), sizeof(float)); //hilo

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[7])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[8])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[14])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[15])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[16])), sizeof(float)); //sprdRat

					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[17])), sizeof(float)); //sprdRat			
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[18])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[19])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[20])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[21])), sizeof(float)); //sprdRat			
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[22])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[23])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[24])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[25])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].logDolVolu)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].logDolPrice)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].sI[j].mret5)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].mret15)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].mret30)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].mret120)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].mret600)), sizeof(float)); 

					fsWrite.write((char*)(&(sig[i].hiloQAI)), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].hiloLag1Open)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].hiloLag1Rat)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].hiloLag1)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].hilo900)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].bollinger300)), sizeof(float)); 
					fsWrite.write((char*)(&(sig[i].sI[j].bollinger900)), sizeof(float)); 

					float dret= -sig[i].sI[j].mret5 + sig[i].sI[j].etfret5;
					fsWrite.write((char*)(&(dret)), sizeof(float)); 
					dret= -sig[i].sI[j].mret15 + sig[i].sI[j].etfret15;
					fsWrite.write((char*)(&(dret)), sizeof(float));					
					dret= -sig[i].sI[j].mret30 + sig[i].sI[j].etfret30;
					fsWrite.write((char*)(&(dret)), sizeof(float));					
					dret= -sig[i].sI[j].mret60 + sig[i].sI[j].etfret60;
					fsWrite.write((char*)(&(dret)), sizeof(float));					
					dret= -sig[i].sI[j].mret120 + sig[i].sI[j].etfret120;
					fsWrite.write((char*)(&(dret)), sizeof(float));					
					dret= -sig[i].sI[j].mret300 + sig[i].sI[j].etfret300;
					fsWrite.write((char*)(&(dret)), sizeof(float));					
					dret= -sig[i].sI[j].mret600 + sig[i].sI[j].etfret600;
					fsWrite.write((char*)(&(dret)), sizeof(float));					
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[26])), sizeof(float)); //sprdRat
					fsWrite.write((char*)(&(sig[i].sI[j].sigBook[27])), sizeof(float)); //sprdRat

					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[0])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[1])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[2])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[10])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[11])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[12])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[20])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[21])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[22])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[30])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[31])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[32])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[40])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[41])), sizeof(float)); //sprdRat
					//fsWrite.write((char*)(&(sig[i].sI[j].sigBookABEIN[42])), sizeof(float)); //sprdRat

					//fsWrite.write((char*)(&(sig[i].sI[j].sig1[1])), sizeof(float)); // fillImb
					//fsWrite.write((char*)(&(sig[i].sI[j].sig1[4])), sizeof(float)); // fillImb
					//fsWrite.write((char*)(&(sig[i].sI[j].sig1[5])), sizeof(float)); // fillImb
					//fsWrite.write((char*)(&(sig[i].sI[j].sig1[6])), sizeof(float)); // fillImb
					//fsWrite.write((char*)(&(sig[i].sI[j].sig1[7])), sizeof(float)); // fillImb
					//fsWrite.write((char*)(&(sig[i].sI[j].sig1[12])), sizeof(float)); // fillImb
					//fsWrite.write((char*)(&(sig[i].sI[j].sig1[13])), sizeof(float)); // fillImb
					//fsWrite.write((char*)(&(sig[i].sI[j].target1)), sizeof(float)); // fillImb
		//			fsWrite.write((char*)(&(sig[i].minTick)), sizeof(float)); 
				}
			}
	}

	fsWrite.close();
	return;
}

int sigFInOut::gSigBinaryFileSize(const int date,const string model,const string market,const string dir,
			int* nrows,int* ncols)
{
	char fname[BUFFSIZE];
	sprintf(fname,"%ssig%d%s%s.bin",dir.c_str(), date,  market.c_str(), model.c_str());
	filename = fname;	
	int ok=0; 
	//open file for binary reading
	fstream fsRead(filename.c_str(),ios::in|ios::binary);
	if( fsRead.is_open() ) //check whether file was opened for reading
	{
		if( !fsRead.eof() )
		{
			fsRead.read((char*)nrows, sizeof(int)); // read number of rows in file 
 			if(fsRead.rdstate()==0)
				++ok;
			fsRead.read((char*)ncols, sizeof(int)); // read number of cols in file 
			if(fsRead.rdstate()==0)
				++ok;
		}
		fsRead.close();
	}
	if(ok<2) {*nrows=0; *ncols=0; ok=0; }
	else ok = 1;
	return(ok);
}

int sigFInOut::rSigBinary(float* sigs, vector<string>& labels, const int nrows,const int ncols,const int date, const string model, const string market, const string dir)
{
	// nsigs depends on whether we are using om or tm 
	char fname[BUFFSIZE];
	sprintf(fname,"%ssig%d%s%s.bin",dir.c_str(), date, market.c_str(),model.c_str());
	filename = fname;	

	int fnrows=0, fncols=0; 
	int ok=0;
	//open file for binary reading
	fstream fsRead(filename.c_str(),ios::in|ios::binary);

	if( fsRead.is_open() ) //check whether file was opened for reading
	{
		if( !fsRead.eof() )
		{
			fsRead.read((char*)&(fnrows), sizeof(int)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
		if( !fsRead.eof() )
		{
			fsRead.read((char*)&(fncols), sizeof(int)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
		if(ok == 2 && fnrows == nrows && fncols == ncols)// && (model == "tm" || model == "ex")) // there are as many rows and cols in the file as we thought
		{
			long long int len = 0;	// long long int -> 64 bit int on 32 and 64 bit windows
			fsRead.read((char*)&len,sizeof(len)); // move file pointer by exactly string length

			vector<char> str;
			str.resize(len);
			fsRead.read(&str[0],len); // move file pointer by exactly string length
			vector<char>::iterator st = str.begin();
			// parse column names 
			labels.clear();

			for ( int i = 0; i < ncols; ++i )
			{
				vector<char>::iterator en = find(st,str.end(),',');
				labels.push_back(string(st,en));

				if ( str.end() != en )
					st = en + 1;
			}
		}		
		if(ok == 2 && fnrows == nrows && fncols == ncols) // there are as many rows and cols in the file as we thought
		{		
			fsRead.read((char*)(sigs), ncols*nrows*sizeof(float)); 
			if(fsRead.rdstate()==0)
				++ok;
		}
	}
	fsRead.close();
	if(ok==3) ok=1;
	else ok=0;
	return(ok);
}


void dataHandler::getDataTranspose(MATRIXSHORT &data, int nsigs, int npts, vector<int> &dates, vector<int> &ws)
{
	sigFInOut sigWr;

	data.rows=nsigs+1; // Notice: we want columns to be observations, not rows
	data.elemF = fmatcalloc(data.rows, npts);
 	data.cols = npts;
	data.rpartSorts = NULL;  // memory allocated in sorting routine 
	data.rpartWhich = lvcalloc(npts);
	data.target = NULL;   // if this is not NULL, then it is used in the tree fit
	data.elem   = NULL;    // if this is NULL, use the elemF
	data.rowlabel = (char **) calloc(data.rows, sizeof(char *));
	for(int i=0;i<data.rows;i++)
		data.rowlabel[i]=(char*)calloc(20,sizeof(char)); 

	int countRows=0;
	float *tstv;
	tstv = fvcalloc(maxFileRows*(fileCols));	// corresponding to the largest data set
	for(int n=0;n<(int)dates.size();n++) 
	{
		int fok=0,tfrows=0,tfcols=0;
		fok = sigWr.gSigBinaryFileSize(dates[n],binModel,market,binDir,&tfrows,&tfcols);
		if(fok == 0 || tfrows==0 || tfcols != fileCols)
			continue; 
		// switch rows and columns for reading  
		sigWr.rSigBinary(tstv,colLabels,tfrows,fileCols,dates[n],binModel,market,binDir);
		if(n==0)
		{
			for(int j=0;j<data.rows;j++)
				strncpy(data.rowlabel[j],colLabels[ws[j]].c_str(),19);
		}
		for(int u=0;u<data.rows;u++)
			for(int v=0;v<tfrows;v++)
			{
				data.elemF[u][v+countRows] = tstv[v*fileCols + ws[u]];
// for error cor tb model	
//if(u==data.rows-1) // the target
//	data.elemF[u][v+countRows] -= tstv[v*fileCols + 22]; // subtract the BM pred 
			}

		countRows+=tfrows; 
	}
	free(tstv); 
	return;
}


class dataHandler
{
	public:

	int research; // research or production flag
	int dHmodel; // should be set to Sflags[11] 
	int duplicateData; // duplicate the fit data setting the book inputs to zero in half

	string market;
	int fileCols;
	string wModel;
	string binModel,binDir;
	vector<string> colLabels;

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
		duplicateData=0;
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
	void getDataTranspose(MATRIXSHORT &data, bool allocMem, int nsigs, int npts, vector<int> &dates, vector<int> &ws, int &countRows);
//	void getDataTransposeOpt(MATRIXSHORT &data,int nsigs,int npts,vector<int> &dates, vector<int> &whichIdx); // for options data
	void getDataTransposeOpt2(MATRIXSHORT &data, int nsigs, int &npts, vector<int> &dates, vector<int> &whichIdx);
	void getDataTransposeOpt3(MATRIXSHORT &data, int nsigs, int &npts, vector<int> &dates, vector<int> &whichIdx);

	void getDataOpt(MATRIXSHORT &data, int nsigs,int npts,vector<int> &dates);            // rows are observations; the usual case except for trees 
	int getDataAscii(MATRIXSHORT &data, int nsigs, string filename);// read from an ascii file 
	int getDataTransposeAscii(MATRIXSHORT &data, int nsigs, string filename);// read from an ascii file 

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

	void dataHandler::getOLSParams(string olsdir);
//	void getOLSParams(string olsdir, const int firstdate, const int lastdate, const int ndaysfit, 
//							   const int nuniverse, const int ngroups, const int inplimit);
	~dataHandler()
	{
		return;
	}

	private:
		int fileColCount;
};
