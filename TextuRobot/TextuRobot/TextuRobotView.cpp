
// TextuRobotView.cpp : CTextuRobotView クラスの実装
//

#include "stdafx.h"
#include "TextuRobot.h"

#include "TextuRobotDoc.h"
#include "TextuRobotView.h"

#include "CSmc.h"
#include "CSmcdef.h"
#include "caio.h"

#include "GaussJ.h"
#include "math.h"

#include "RS232cLib/erslib.h"

#include "time.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define GNUPLOT_PATH "C:/util/gnuplot/bin/gnuplot.exe" // gnuplot.exeのある場所

//const float VtoVC = 88.49; // for velocity DA
const float VtoVC = 354; // for velocity DC

//const float LtoPLS = 1/0.0125; // 0.0125 mm/pulse DA
const float LtoPLS = 1/0.0125*4; // 0.0125/4=0.003125 mm/pulse DC

//const float VtoN = 10.0; // 1V = 10 N small
const float VtoN = -20.0; // 圧縮引張
//const float VtoN = 200.0; // 1V = 200 N large
const float HtoV = 4.095/4095; // Hex -> Volt
const float threshold_calib = 1.0; // 100N
//const float threshold_calib = 6; // 2kN

const float threshold_z = 1; // 接触検知の際の変化量 N

const bool b_tensile = 1; // 引張の校正の有無 0:圧縮のみ, 1:圧縮引張

const bool b_sound = 1; // 小野測器のレコーダへトリガの送信の有無 0:送信なし, 1:送信あり

// Sigma用
const int CHARLEN = 128;
const int ComNum = 3;

// 地磁気によるズレ除去
const bool B_EMG = 1; // 1:除去, 0:除去しない

// CTextuRobotView

IMPLEMENT_DYNCREATE(CTextuRobotView, CFormView)

BEGIN_MESSAGE_MAP(CTextuRobotView, CFormView)
	ON_BN_CLICKED(IDC_BUTTON_INIT, &CTextuRobotView::OnBnClickedButtonInit)
	ON_BN_CLICKED(IDC_BUTTON_Exit, &CTextuRobotView::OnBnClickedButtonExit)
	ON_BN_CLICKED(IDC_BUTTON_SRV, &CTextuRobotView::OnBnClickedButtonSrv)
	ON_BN_CLICKED(IDC_BUTTON_RESET, &CTextuRobotView::OnBnClickedButtonReset)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_TIMER, &CTextuRobotView::OnBnClickedButtonTimer)
	ON_BN_CLICKED(IDC_BUTTON_MEASUREMENT, &CTextuRobotView::OnBnClickedButtonMeasurement)
	ON_BN_CLICKED(IDC_BUTTON_CALIB, &CTextuRobotView::OnBnClickedButtonCalib)
	ON_BN_CLICKED(IDC_BUTTON_UP, &CTextuRobotView::OnBnClickedButtonUp)
	ON_BN_CLICKED(IDC_BUTTON_DOWN, &CTextuRobotView::OnBnClickedButtonDown)
	ON_BN_CLICKED(IDC_BUTTON_TPA, &CTextuRobotView::OnBnClickedButtonTpa)
	ON_BN_CLICKED(IDC_BUTTON_TOUCH, &CTextuRobotView::OnBnClickedButtonTouch)
	ON_BN_CLICKED(IDC_BUTTON_THREAD, &CTextuRobotView::OnBnClickedButtonThread)
	ON_BN_CLICKED(IDC_BUTTON_MONITOR, &CTextuRobotView::OnBnClickedButtonMonitor)
	ON_BN_CLICKED(IDC_BUTTON_RESETSENSOR, &CTextuRobotView::OnBnClickedButtonResetsensor)
	ON_BN_CLICKED(IDC_BUTTON_BOTTOM, &CTextuRobotView::OnBnClickedButtonBottom)
	ON_BN_CLICKED(IDC_BUTTON_TOP, &CTextuRobotView::OnBnClickedButtonTop)
	ON_BN_CLICKED(IDC_BUTTON_MEASUREMENT_10, &CTextuRobotView::OnBnClickedButtonMeasurement10)
	ON_BN_CLICKED(IDC_BUTTON_SIGMA, &CTextuRobotView::OnBnClickedButtonSigma)
END_MESSAGE_MAP()

// CTextuRobotView コンストラクション/デストラクション

CTextuRobotView::CTextuRobotView()
	: CFormView(CTextuRobotView::IDD)
	, m_edit_sampling_clock(100)
	, m_edit_sampling_times(3)
	, m_edit_press_velocity(10)
	, m_edit_press_length(3.5)
	, m_edit_press_period(1)
	, m_edit_press_times(100)
	, m_edit_press_rate(50)
	, m_check_press_rate(FALSE)
	, m_edit_return_length(3)
{
	// TODO: 構築コードをここに追加します。
	wDev="SMC000";
	Id=-1;
	bSrv=0;
	bTL=0;
	bDrc=0;
	bTimer=0;
	bCalib=0;
	bCom=0;
	bMoni=0;
	num_rep=0;
	bRep=0;
	top_position = 0;
	bottom_position = 0;
	bSigma = 0;
	
	bInit=false;

	FILE* fp;
	fp = fopen("setting.ini", "r");
	fscanf(fp, "%f\t%d\t%d\t%f\t%f\t%f\t%d", &m_edit_sampling_clock, 
		&m_edit_sampling_times, &m_edit_press_velocity, 
		&m_edit_press_length, &m_edit_return_length, 
		&m_edit_press_rate, &m_check_press_rate);
	fclose(fp);

}

CTextuRobotView::~CTextuRobotView()
{
}

void CTextuRobotView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_INFO, m_Info);
	DDX_Text(pDX, IDC_EDIT_SAMPLING_CLOCK, m_edit_sampling_clock);
	DDV_MinMaxFloat(pDX, m_edit_sampling_clock, 1, 6710886);
	DDX_Text(pDX, IDC_EDIT_SAMPLING_TIMES, m_edit_sampling_times);
	DDV_MinMaxLong(pDX, m_edit_sampling_times, 1, 60);
	DDX_Text(pDX, IDC_EDIT_PRESS_VELOCITY, m_edit_press_velocity);
	DDV_MinMaxInt(pDX, m_edit_press_velocity, 1, 100);
	DDX_Text(pDX, IDC_EDIT_PRESS_LENGTH, m_edit_press_length);
	DDV_MinMaxFloat(pDX, m_edit_press_length, 0, 50);
	DDX_Text(pDX, IDC_EDIT_PRESS_PERIOD, m_edit_press_period);
	DDX_Text(pDX, IDC_EDIT_PRESS_TIMES, m_edit_press_times);
	DDX_Text(pDX, IDC_EDIT_PRESS_RATE, m_edit_press_rate);
	DDX_Check(pDX, IDC_CHECK_PRESS_RATE, m_check_press_rate);
	DDX_Text(pDX, IDC_EDIT_RETURN_LENGTH, m_edit_return_length);
}

BOOL CTextuRobotView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: この位置で CREATESTRUCT cs を修正して Window クラスまたはスタイルを
	//  修正してください。

	return CFormView::PreCreateWindow(cs);
}

void CTextuRobotView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();

}


// CTextuRobotView 診断

#ifdef _DEBUG
void CTextuRobotView::AssertValid() const
{
	CFormView::AssertValid();
}

void CTextuRobotView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CTextuRobotDoc* CTextuRobotView::GetDocument() const // デバッグ以外のバージョンはインラインです。
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTextuRobotDoc)));
	return (CTextuRobotDoc*)m_pDocument;
}
#endif //_DEBUG


// CTextuRobotView メッセージ ハンドラ

void CTextuRobotView::OnBnClickedButtonInit()
{
	if(bInit)
		return;

	// ============== Motion Controller ===============
	char cDev[]="SMC000";

	if( Id != -1 ){
		SmcWExit( Id );
	}
    dwRet = SmcWInit(cDev, &Id);

	if( dwRet ){
		SmcWGetErrorString(dwRet, ErrorString);
		DispComment( "SmcWInit", ErrorString );
		Id=-1;
		return;
	}
	else
	{
	    m_Info.SetWindowTextA("Controller Opened.");

		dwRet = SmcWSetInitParam( Id , 1);
		dwRet += SmcWSetCtrlTypeOut( Id , 1, 0, 0, 0 );

		if( dwRet ){
			m_Info.SetWindowTextA("Controller Opened. But, setting error occurred. Click exit button.");
			return;
		}
		else
		{
			dwRet =  SmcWSetPulseType( Id , 1, 1 , 0 );
			if( dwRet ){
				m_Info.SetWindowTextA("Initial setting error! Click exit button.");
				return;
			}
		}
	}

	// ============== Sigma Controller===============
//	char buf_send[CHARLEN] = "\0";
//	char buf_recv[CHARLEN] = "\0";
//
//	Ret = ERS_Open(ComNum, 4096, 4096);
//
//	Ret += ERS_Config(ComNum, ERS_9600);	// ボーレート 9600bps
//	Ret += ERS_Config(ComNum, ERS_8);		// データビット 8
//	Ret += ERS_Config(ComNum, ERS_NO);		// パリティなし
//	Ret += ERS_Config(ComNum, ERS_1);		// ストップビット 1
//
//	if(Ret!=0)
//	{
//		m_Info.SetWindowText("Sigma Controller Error.");
//		return;
//	}

//	bSigma = 1;
//		ss.Format("接続完了　ret = %d",Ret);

	// 自動ステージ状態確認
//	strcpy(buf_send, "Q:\r\n\0");
//	Ret = SendRecv(ComNum, buf_send, buf_recv, CHARLEN);
//	Sleep(100);
//	strcpy(buf_send, "S:140\r\n\0"); // 分割数設定
//	Ret = SendRecv(ComNum, buf_send, buf_recv, CHARLEN);
//	Sleep(100);
//	strcpy(buf_send, "D:1S1000F40000R500\r\n\0"); // 速度設定
//	Ret = SendRecv(ComNum, buf_send, buf_recv, CHARLEN);
//	Sleep(500);
//	MoveSigma();
//		strncat(buf, buf_send, (int)strlen(buf_send));
//		strncat(buf, buf_recv, (int)strlen(buf_recv));

//		ss.Format("%s", buf);

//	ss.Format("接続・初期化完了, COM%d", ComNum);


	// ============== Food texture sensor ===============
//	comRet = ERS_Open(ComNum, CHARLEN, CHARLEN);

//	if(Ret==0)
//	{
//		comRet += ERS_Config(ComNum, ERS_256000);	// ボーレート 9600bps
//		comRet += ERS_Config(ComNum, ERS_8);		// データビット 8
//		comRet += ERS_Config(ComNum, ERS_NO);		// パリティなし
//		comRet += ERS_Config(ComNum, ERS_1);		// ストップビット 1

//		comRet += ERS_RecvTimeOut(ComNum, 100);    // 100 ms のタイムアウト設定

//		comRet += ERS_ClearSend(ComNum);
//		comRet += ERS_ClearRecv(ComNum);
//	}


	// ============== Calibration data for food texture sensor ===============
	int i;
    FILE* ffp;
	if((ffp = fopen("calib.txt", "r"))!=NULL)
	{
		for(i=0; i<(NUM_GMR*2+1); i++)
			fscanf(ffp, "%lf", coe+i);
		fclose(ffp);
		bCalib=1;
	}

	// ============== AD converter for load cell ===============
	Ret = AioInit("AIO000", &Id1);
	if(Ret!=0)
	{
		wStr.Format("Error Init, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	// 
	AiChannels = AICH;
	Ret = AioSetAiChannels ( Id1 , (long)AiChannels );
	if(Ret!=0)
	{
		wStr.Format("Error SetChannel1, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	// ロードセルが5V以上ならP10, 5V以下ならP5
//	Ret = AioSetAiRangeAll ( Id1 , P5 );
//	Ret = AioSetAiRangeAll ( Id1 , P10 );
	Ret = AioSetAiRangeAll ( Id1 , PM5 ); // 押し方向がマイナス 20N=2kgf:-1V 
	if(Ret!=0)
	{
		wStr.Format("Error SetRange, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	Ret = AioSetAiInputMethod ( Id1 , 1 ); // 差動
	if(Ret!=0)
	{
		wStr.Format("Error SetInputMethod, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	// メモリ, 0:FIFO
	Ret = AioSetAiMemoryType(Id1, 0);
	if(Ret!=0)
	{
		wStr.Format("Error SetAiMemoryType, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	// クロック, 0:内部クロック使用
	Ret = AioSetAiClockType ( Id1 , 0 );
	if(Ret!=0)
	{
		wStr.Format("Error SetAiClockType, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	// 開始条件, 0:ソフト 
	Ret = AioSetAiStartTrigger ( Id1 , 0 );
	if(Ret!=0)
	{
		wStr.Format("Error SetAiStartTrigger, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	// 停止条件, 0:終了回数
	Ret = AioSetAiStopTrigger ( Id1 , 0 );
	if(Ret!=0)
	{
		wStr.Format("Error SetAiStopTrigger, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	//メモリのリセット
	Ret = AioResetAiMemory(Id1);
	if(Ret!=0)
	{
		wStr.Format("Error ResetAiMemory, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	//出力レンジの設定
//	Ret = AioSetAoRangeAll(Id1, P5);
//    if(Ret != 0){
//		wStr.Format("Error SetAoRangeAll, Ret = %d", Ret);
//		m_Info.SetWindowText(wStr);
//		return;
//	}

	bInit = true;

    for(i=0; i<100; i++) // とりあえず100空回し
		Ret = AioMultiAiEx ( Id1 , AiChannels, &AiData[0] );
	if(Ret!=0)
	{
		wStr.Format("Error MultiAiEx, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	// 力の計算値の初期値の保存
// ここで1回計測
//	float vol[3];
//	OneMeasurement(&vol[0]);
//	force_init = VtoF(&vol[0]);

	// ロードセルの初期値の保存
	load_init = VtoN*AiData[0];
//	load_init = VtoN*AiData[AiChannels-1];

	// 保存用ファイルのチェック
	f_no=0;
	CFileFind cff;
	bool bcff = cff.FindFile("data_*.txt");
	while (bcff) {
		bcff = cff.FindNextFile();
		CString path = cff.GetFilePath();
		CString fname = cff.GetFileName();

		i = fname.Find("data_", 0);
		i = fname.GetLength();
		fname = fname.Left(i-4); // ".txt"の左側を抽出
		i = fname.GetLength();
		fname = fname.Mid(5,i-5); // "data_"の右側を抽出

		i = atoi(fname); // 文字列を数値へ
		if(f_no<i)
			f_no=i;
	}
	f_no++; // インクリして 1 or max+1

/*	if(comRet==0)
	{
		wStr.Format("MC, AD 設定完了, ファイル番号を %dからに設定, センサ接続完了", f_no);
		bCom = 1;
	}
	else
	{
		wStr.Format("MC, AD 設定完了, ファイル番号を %dからに設定, センサ接続不具合！", f_no);
		bCom = 0;
	}
*/
    ffp = fopen("MINI210.txt", "r");

	int j;

	for(i=0; i<FCH; i++)
		for(j=0; j<FCH; j++)
			fscanf(ffp, "%lf", fsm+i*FCH+j);
	fclose(ffp);

    CalcForceTorque(fctq_init, AiData+8);

	wStr.Format("%f, %f, %f, %f, %f, %f", fctq_init[0], fctq_init[1], fctq_init[2], fctq_init[3], fctq_init[4], fctq_init[5]);

	m_Info.SetWindowText(wStr);

	m_Info.SetWindowText("Initialization has finished.");
}

int CTextuRobotView::CalcForceTorque(double* forcetorque, float* voltage)
{
	// count値への変換
	for(int i=0; i<FCH; i++)
		*(voltage+i) = (2048.0*(*(voltage+i))/5.0);

	// オフセット値取得
	for(int i=0; i<FCH; i++)
		*(forcetorque+i) = 0.0;

	for(int i=0; i<FCH; i++)
		for(int j=0; j<FCH; j++)
			*(forcetorque+i) += fsm[i*FCH+j] * (*(voltage+j));

	// 力・トルクへの変換
	for(int i=0; i<(int)(FCH/2); i++)
	{
			*(forcetorque+i) *= 9.8*0.001; // N			   
			*(forcetorque+(int)(FCH/2)+i) *= 49*0.001; // N.cm
		}
	
	return 0;
}

void CTextuRobotView::OnBnClickedButtonExit()
{
	UpdateData(true);

	CString ss;

	if(bSrv)
		dwRet = SmcWSetDigitalOut( Id , 1, 0, 7 );

	bSrv=0;

	if(bInit)
	{
		// MC
		dwRet=SmcWExit(Id);

		// AD
		Ret = AioExit ( Id1 );
		bInit = false;

		// Sigma
		if(bSigma)
		{
			Ret = ERS_Close(ComNum);
		}


		// Com
//		if(bCom)
//		{
			if(m_ThreadCom)
			{
				HANDLE hThread = this->m_ThreadCom;
				::WaitForSingleObject(hThread, INFINITE);
			}

			if(m_ThreadComMoni)
			{
				HANDLE hThread = this->m_ThreadComMoni;
				::WaitForSingleObject(hThread, INFINITE);
			}
/*
			char buf_send[CHARLEN] = "\0";
			buf_send[0] = 68; // D
			comRet = ERS_Send(ComNum, buf_send, (int)strlen(buf_send));
	
			Sleep(10);

			comRet = ERS_ClearSend(ComNum);
			comRet = ERS_ClearRecv(ComNum);

			comRet = ERS_Close(ComNum);
			
			bCom = 0;
		}
		ss.Format(", Com:Ret=%d", comRet);
*/

		wStr.Format("終了処理完了，MC:Ret=%d, AD:Ret=%d",dwRet,Ret);
	}
	else
	{
		wStr.Format("終了処理完了．");
	}

	FILE* fp;
	fp = fopen("setting.ini", "w");
	fprintf(fp, "%f\t%d\t%d\t%f\t%f\t%f\t%d", m_edit_sampling_clock, 
		m_edit_sampling_times, m_edit_press_velocity, 
		m_edit_press_length, m_edit_return_length, 
		m_edit_press_rate, m_check_press_rate);
	fclose(fp);

//	wStr += ss;

	m_Info.SetWindowText(wStr);
}

// コメント表示
void CTextuRobotView::DispComment(char *func, char *msg) 
{
	wStr.Format( "%s: %s", func, msg );
	m_Info.SetWindowTextA(wStr);

	UpdateData(true);
}

// サーボのOn/Off
void CTextuRobotView::OnBnClickedButtonSrv()
{
	if(!bSrv)
		dwRet = SmcWSetDigitalOut( Id , 1, 1, 7 ); // Servo On
	else
		dwRet = SmcWSetDigitalOut( Id , 1, 0, 7 ); // Servo Off

	bSrv=!bSrv;
}

// 初期位置にリセット
void CTextuRobotView::OnBnClickedButtonReset()
{
	if(bSrv)
	{
		dwRet = SmcWSetDigitalOut( Id , 1, 5, 7 ); // Reset
		CheckBusy();
		dwRet = SmcWSetDigitalOut( Id , 1, 1, 7 ); // Reset完了でフラグを戻す
		m_Info.SetWindowTextA("Reset done");
	}
	else
	{
		m_Info.SetWindowTextA("Not servo on");
	}
}

void CTextuRobotView::OnTimer(UINT_PTR nIDEvent)
{
	UpdateData(true);
	float buf;
	float vol[3];

	// 速度を設定値に変換
	double vc=VtoVC*m_edit_press_velocity;

	switch( nIDEvent )
	{
	case 1: // 動作テスト用、上下運動
		if(!bDrc)
			OnBnClickedButtonDown();
		else
			OnBnClickedButtonUp();
		bDrc = !bDrc;
		break;
	case 2: // 動作テスト用、繰り返しテスト用
		if(!bDrc)
		{
			OneMeasurement(&vol[0]);

			// 初回
			if(cnt_times==0)
				force_init = VtoF(&vol[0]);

			// 地磁気によるズレをリセット
			if(B_EMG==1)
   				force_init = VtoF(&vol[0]);

			OnBnClickedButtonDown();
		}
		else
		{
			OneMeasurement(&vol[0]);
			buf = VtoF(&vol[0])-force_init;
			time_t now = time(NULL);
			struct tm *pnow = localtime(&now);
			char buff[128]="";

			m_Info.SetWindowTextA(wStr);

			OnBnClickedButtonReset();

			// 強制的に12㎜下げる
			// 速度を設定値に変換
			vc=VtoVC*10;
			// 圧縮距離をパルス数に変換
			pls=(long)LtoPLS*12;
			MoveOnce(pls, 1, vc);

			cnt_times++;
			if(cnt_times==m_edit_press_times)
			{
				OnBnClickedButtonReset();
				OnBnClickedButtonTimer();
			}
		}
		bDrc = !bDrc;
		break;
	case 4: // CheckBusy (押し動作中の状態）
		// 0 -> 32
		dwRet = SmcWGetDigitalIn(Id, 1, &InData);
		if(InData==32)
		{
			KillTimer(4);
			SetTimer(7, 10, NULL);
//			SetTimer(5, 10, NULL);
		}
		break;
	case 5: // CheckBusy
		// 32 -> 0
		dwRet = SmcWGetDigitalIn(Id, 1, &InData);
		if(InData==0)
		{
			KillTimer(5);
			MoveOnce(pls, -1, vc); // 引き動作開始
			SetTimer(6, 100, NULL);
		}
		break;
	case 6: // CheckBusy (引き動作中の状態）
		// 0 -> 32
		dwRet = SmcWGetDigitalIn(Id, 1, &InData);
		if(InData==32)
		{
			KillTimer(6);
			SetTimer(7, 100, NULL);
		}
		break;
	case 7: // CheckBusy
		// 32 -> 0
		dwRet = SmcWGetDigitalIn(Id, 1, &InData);
		if(InData==0)
		{
			KillTimer(7);
			num_rep--;
			if(num_rep !=0 )
			{
				MoveSigma();
				Sleep(500); // 回転ステージの動作時間用ディレイ
				if(!bRet)
					SetTimer(8, 500, NULL); // 往路
				else
					SetTimer(9, 500, NULL); // 復路
			}
			else
			{
				if(!bRet)
				{
					Sleep(1000); // 回転ステージの動作時間用ディレイ
					SetTimer(9, 1000, NULL);
					bRet = 1;
					num_rep = 10;
				}
				else
				{
					TLMode(0); // TLモードオフ
					// 小野測器レコーダにトリガ解除
					if(b_sound)
					Ret = AioSingleAoEx(Id1, 0, 0);
				}
			}
		}
		break;
	case 8: // 繰り返しの計測
		MoveOnce(pls, 1, vc);
		KillTimer(8);
		SetTimer(4, 10, NULL);
		break;
	case 9: // 繰り返しの計測・復路
		MoveOnce(pls, -1, vc);
		KillTimer(9);
		SetTimer(4, 10, NULL);
		break;
	}

	CFormView::OnTimer(nIDEvent);
}

// 動作速度、動作幅、動作周期と動作回数で指定しただけ繰り返し動作と計測
void CTextuRobotView::OnBnClickedButtonTimer()
{
	UpdateData(true);

	if( !bTimer )
	{
		SetTimer(2, (int)(m_edit_press_period*1000), NULL);
		bTimer = true;
		cnt_times = 0;
		bDrc = 0;
		fperiod = fopen("period.csv", "w");
	}
	else
	{
		KillTimer(2);
		bTimer = false;
		bDrc = 0;
		fclose(fperiod);

		wStr.Format("Period finished, n=%d", cnt_times);
		m_Info.SetWindowText(wStr);
	}

/*
	if(	!bTimer )
	{
		SetTimer(1, 1500, NULL);
		bTimer = 1;
	}
	else
	{
		KillTimer(1);
		bTimer = 0;
		bDrc = 0;
	}
*/
}

// ボタンの押下で圧縮とリターン動作
bool CTextuRobotView::MoveOnce(long dist, int dirc, double vel) // 距離、方向、速度
{
	// サーボのチェック
	if(!bSrv)
		return 1;

	// busyチェック
	dwRet = SmcWGetDigitalIn(Id, 1, &InData);
	if(InData==32)
		return 1;

	double TargetSpeed = vel;
	dwRet = SmcWSetTargetSpeed( Id, 1, TargetSpeed );

	short Coordinate;
	long StopPosition;
	Coordinate = 1;
	StopPosition = dirc*dist;

	short MotionType ;
	short StartDir ;
	MotionType = 1; // 1:PTP動作
	StartDir = 0;	// PTPでは無効

	dwRet = SmcWSetStopPosition( Id, 1, Coordinate, StopPosition ) ;
	dwRet = SmcWSetReady( Id, 1, MotionType, StartDir );
	dwRet = SmcWMotionStart( Id , 1);

	return 0;
}

int CTextuRobotView::ADStart()
{
	UpdateData(true);

	if(!bInit)
		return -1;

	AiTotalSamplingTimes = 0;

	// 内部クロックの変換速度, 1000:1000us
	Ret = AioSetAiSamplingClock ( Id1 , m_edit_sampling_clock );
	if(Ret!=0)
	{
		wStr.Format("Error AioSetAiSamplingClock, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return -1;
	}

	// 開始条件, 0:ソフト 
	Ret = AioSetAiStartTrigger ( Id1 , 0 );

	// 停止条件, 0:終了回数
	Ret = AioSetAiStopTrigger ( Id1 , 0 );

	// 終了回数, 1000:1000回, チャンネル数は考慮しない
//	TotalTimes = m_edit_sampling_times*(int)(1000000/m_edit_sampling_clock);
	TotalTimes = m_edit_sampling_times*(int)(1000000/m_edit_sampling_clock);
	Ret = AioSetAiStopTimes ( Id1 , TotalTimes );
	if(Ret!=0)
	{
		wStr.Format("Error AioSetAiStopTimes, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return -1;
	}
/*
	//イベント要因の設定：デバイス動作終了イベント
	Ret = AioSetAiEvent(Id1, m_hWnd, AIE_END | AIE_DATA_NUM);
	if(Ret!=0)
	{
		wStr.Format("Error AioSetAiEvent, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return -1;
	}

	//指定サンプリング回数格納イベントのサンプリング数の設定：1000回
	Ret = AioSetAiEventSamplingTimes(Id1, 16384); // 16*1024 で適当に設定
	if(Ret!=0)
	{
		wStr.Format("Error AioSetAiEventSamplingTimes, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return -1;
	}
*/

	//メモリのリセット
	Ret = AioResetAiMemory(Id1);
	if(Ret!=0)
	{
		wStr.Format("Error AioResetAiMemory, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return -1;
	}

	Sleep(500);

	// AD変換開始
	Ret = AioStartAi ( Id1 );

	return 0;
}

LRESULT CTextuRobotView::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch(message){
	//指定サンプリング回数格納イベント
/*
	case AIOM_AIE_DATA_NUM:

		//取得サンプリング数がデータ格納配列サイズを上回らないよう調整
		if(lParam * AiChannels > DATA_MAX){
			lParam = (long)(DATA_MAX / AiChannels);
		}
		Ret = AioGetAiSamplingDataEx(Id1, (long *)&lParam, &data1[(int)(AiTotalSamplingTimes*AiChannels)]);

		AiTotalSamplingTimes += (long)lParam;

		wStr.Format("計測中, データ数:%d", AiTotalSamplingTimes);
		m_Info.SetWindowText(wStr);
		break;

	case AIOM_AIE_END:
		lParam = TotalTimes-AiTotalSamplingTimes; // 最後は目標回数との差のみを取得

		Ret = AioGetAiSamplingDataEx(Id1, (long *)&lParam, &data1[(int)(AiTotalSamplingTimes*AiChannels)]);

		AiTotalSamplingTimes += (long)lParam;

		wStr.Format("計測完了, データ数:%d", AiTotalSamplingTimes);
		m_Info.SetWindowText(wStr);

		for(int i=0; i<TotalTimes; i++)
		{
			CalcForceTorque(fctq, data1+i*AICH+8);
			for(int j=0; j<FCH; j++)
			{
				*(force+i*FCH+j) = *(fctq+j);
			}
		}

		FILE* fpc;
		if(bCalib) // キャリブレーション後ならデータを保存
		{
			CString fn;
			fn.Format("data_%d.txt", f_no);
			f_no++;

			fpc = fopen(fn, "w");
			for(int i=0; i<TotalTimes; i++)
			{
				for(int j=0; j<FCH; j++)
					fprintf(fpc, "%f\t", *(force+i*FCH+j)-fctq_init[j]);
				fprintf(fpc, "\n");
			}
			fclose(fpc);
		}
		break;
*/

/*
		FILE* fpc;

		if(bCalib) // キャリブレーション後ならデータを保存
		{
			CString fn;
			fn.Format("data_%d.txt", f_no);
			f_no++;

			fpc = fopen(fn, "w");
			for(int i=0; i<(long)(m_edit_sampling_times*1000); i++)
			{
				for(int j=0; j<AD_CH; j++)
					fprintf(fpc, "%f\t", data1[i*(AD_CH+FCH)+j]); // AiChannels = AD_CH + FCH の前提

				// 力の計算値を保存
//				fprintf(fpc, "%f\n", VtoF(&data1[i*(AD_CH+FCH)+1]));
				fprintf(fpc, "%f\n", (VtoF(&data1[i*(AD_CH+FCH)+1]))-force_init);
			}
			fclose(fpc);
		}

		// キャリブレーション時のみ -----------------
		if(!bCalib)
		{
			fpc = fopen("calib_data.txt","w");
			for(int i=0; i<(long)(m_edit_sampling_times*1000); i++)
			{
				for(int j=0; j<AD_CH; j++)
					fprintf(fpc, "%f\t", data1[i*(AD_CH+FCH)+j]); // AiChannels = AD_CH + FCH の前提

				// ロードセルの出力値を保存
				fprintf(fpc, "%f\n", data1[i*(AD_CH+FCH)+AD_CH]*VtoN-load_init);
			}
			fclose(fpc);

			// 計算
			int i,j,k;
			float buf1,buf2;
			int num_gmr=2;
			int order = 2;

			int num_samp = (int)AiTotalSamplingTimes; // サンプリング数に変換

			const int num_term = num_gmr*order;
			CGaussJ gj(num_term+1, num_term+2, num_term+1); // 行数、列数、教師データ数

			double* d;
//			double buf, tmp;
			double* mat;

			d = new double [num_samp*(num_term+1)];
			mat = new double [(num_term+2)*(num_term+1)];

			// 構成式は 1/Vと1/V^2だと0付近のノイズが大きいが最大値以上の値には無反応
			// Vのみ 1/V のみだとフィッティングが甘い
			// VとV^2だと0付近のノイズが小さい、最大値以上で荒れる
			// VとV^2で、使用する最大値以上でキャリブレーションすることが良いとなった。
			for(i=0; i<num_samp; i++)
			{
				for(j=0; j<num_gmr; j++) // dの1行は IND, GMR1, GMR2, Force の並び
				{
					buf2 = (*(data1+ i*(AD_CH+FCH) + j+1)+gmr_add)*(*(data1+ i*(AD_CH+FCH) + j+1)+gmr_add);
					buf1 = (*(data1+ i*(AD_CH+FCH) + j+1)+gmr_add);
					*(d + i*(num_term+1) + j*num_gmr) = buf2;
					*(d + i*(num_term+1) + j*num_gmr +1) = buf1;
				}
				*(d + i*(num_term+1) + num_term) = (*(data1 + i*(AD_CH+FCH) + AD_CH))*VtoN - load_init;
			}

			// 行列セット
			for(i=0;i<(num_term+1);i++)
				for(j=0;j<(num_term+2);j++)
					*(mat+i*(num_term+2)+j)=0.0;
	
			// 一行目
			*(mat+0) = num_samp;		// (0,0)は与えられたデータセット数
			for(i=0;i<(num_term+1);i++)	// データセット分
				for(j=0;j<num_samp;j++)	// 同じ変数の和を取る
					*(mat+i+1) += *(d+j*(num_term+1)+i);

			// 二行目以降
			for(i=1;i<(num_term+1);i++)
			{
				for(j=0;j<num_samp;j++)
				{
					*(mat+i*(num_term+2)+0) += *(d+j*(num_term+1)+i-1);
				}
				for(k=0;k<(num_term+1);k++)
					for(j=0;j<num_samp;j++)
					{
						*(mat+i*(num_term+2)+k+1) += (*(d+j*(num_term+1)+i-1)) * (*(d+j*(num_term+1)+k));
					}
			}

			// ガウスヨルダン法
			double* tmp_coe;
			tmp_coe = new double [num_term+1];
			gj.SetMem();
			gj.SetData(mat);
			bool bGJ = gj.GaussJ(tmp_coe); // coeは、定数項、GMR1の2乗、GMR1、GMR2の2乗、GMR2 の並び

			if(!bGJ) // 算出成功ならcoeを更新
			{
				FILE* fpp;
				fpp=fopen("calib.txt","w");
				for(i=0; i<(num_term+1); i++)
				{
					*(coe+i) = *(tmp_coe+i);
					fprintf(fpp, "%f\t", *(coe+i));
				}
				fclose(fpp);
				wStr.Format("Calibration is completed.");
			}
			else
				wStr.Format("Calibration is not completed.");

			delete [] d;
			delete [] mat;
			delete [] tmp_coe;

			m_Info.SetWindowText(wStr);

			bCalib=1; // キャリブレーション完了
		}
		break;
*/
	}

	return CFormView::DefWindowProc(message, wParam, lParam);
}


void CTextuRobotView::OnBnClickedButtonMeasurement()
{
	UpdateData(true);
	float vol[3];

	// 初期化とサーボのチェック
	if(!bInit || !bSrv)
	{
		wStr.Format("初期化あるいはサーボが未設定．");
		m_Info.SetWindowText(wStr);
		return;
	}

	// 計測周期のチェック
	if(m_edit_sampling_clock!=1000 && m_edit_sampling_clock!=100)
	{
		wStr.Format("計測周期が正しく設定されていません．");
		m_Info.SetWindowText(wStr);
		return;
	}

	// 初期値の補正のため1回計測
/*	Ret = OneMeasurement(&vol[0]);
	if(Ret!=0)
	{
		wStr.Format("初期値の計測失敗, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}
	// 力の計測値の初期値の保存
	force_init = VtoF(&vol[0]);
*/
	// TLモード ON
//	TLMode(1);

	// 速度を設定値に変換
	double vc=VtoVC*m_edit_press_velocity;

	// 圧縮率を使う場合
	if(m_check_press_rate)
	{
		if(top_position>0 && bottom_position>0)
		{
			pls = (long)(m_edit_press_rate/100*(bottom_position-top_position)+top_position);
		}
		else
		{
			wStr.Format("サンプル上下の位置が保存されていません");
			m_Info.SetWindowText(wStr);
			return;
		}
	}
	else
	{
		// 圧縮距離をパルス数に変換
		pls=(long)LtoPLS*m_edit_press_length;
	}

	// 1回圧縮
	num_rep = 1;

	// 小野測器レコーダにトリガ送信
	if(b_sound)
		Ret = AioSingleAoEx(Id1, 0, 5.0);

	// 計測回数初期化
	AiTotalSamplingTimes = 0;

/*
	// 内部クロックの変換速度, 1000:1000us
	Ret = AioSetAiSamplingClock ( Id1 , m_edit_sampling_clock );
	if(Ret!=0)
	{
		wStr.Format("Error AioSetAiSamplingClock, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	// 開始条件, 0:ソフト 
	Ret = AioSetAiStartTrigger ( Id1 , 0 );
	// 停止条件, 0:終了回数
	Ret = AioSetAiStopTrigger ( Id1 , 0 );

	// 終了回数, 1000:1000回, チャンネル数は考慮しない
	TotalTimes = m_edit_sampling_times*(int)(1000000/m_edit_sampling_clock);
	Ret = AioSetAiStopTimes ( Id1 , TotalTimes );

	if(Ret!=0)
	{
		wStr.Format("Error AioSetAiStopTimes, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	//メモリのリセット
	Ret = AioResetAiMemory(Id1);
	if(Ret!=0)
	{
		wStr.Format("Error AioResetAiMemory, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return;
	}

	Sleep(500);
*/
	OnBnClickedButtonThread();

	// AD変換開始
//	Ret = AioStartAi ( Id1 );
	ADStart();

	MoveOnce(pls, 1, vc);

	// Timerで状態遷移
	SetTimer(4, 100, NULL);
}

void CTextuRobotView::OnBnClickedButtonUp()
{

	UpdateData(true);

	// 速度を設定値に変換
	double vc=VtoVC*m_edit_press_velocity;

	// 圧縮距離をパルス数に変換
	pls=(long)LtoPLS*m_edit_press_length;
//	pls=(long)LtoPLS*1;

	MoveOnce(pls, -1, vc);

}

void CTextuRobotView::OnBnClickedButtonDown()
{
	UpdateData(true);
	
	// 速度を設定値に変換
	double vc=VtoVC*m_edit_press_velocity;

	// 圧縮距離をパルス数に変換
	pls=(long)LtoPLS*m_edit_press_length;
//	pls=(long)LtoPLS*1;

	MoveOnce(pls, 1, vc);
}

void CTextuRobotView::OnBnClickedButtonCalib()
{
	UpdateData(true);

	// サーボのチェック
	if(!bSrv)
		return;

	// Initでキャリブレーションデータを読み込むので
	// ここでは0にする
	bCalib = 0;

	dwRet = Calibration();

	if(dwRet!=0)
	{
		wStr.Format("Calibration Error, Ret = %d", dwRet);
		m_Info.SetWindowText(wStr);
		return;
	}

	m_Info.SetWindowText("Calibration success.");
}

// Busyチェック InDataが 0 -> 32 -> 0で動作完了
bool CTextuRobotView::CheckBusy(void)
{
	// 0 -> 32
	while(1)
	{
		dwRet = SmcWGetDigitalIn(Id, 1, &InData);
		if(InData==32)
			break;
	}

	// 32 -> 0
	while(1)
	{
		dwRet = SmcWGetDigitalIn(Id, 1, &InData);
		if(InData==0)
			break;
	}

	return false;
}

void CTextuRobotView::OnBnClickedButtonTpa()
{
	UpdateData(true);
	float vol[3];

	// 初期化とサーボのチェック
	if(!bInit || !bSrv)
	{
		wStr.Format("初期化あるいはサーボが未設定．");
		m_Info.SetWindowText(wStr);
		return;
	}

	// 計測周期のチェック
	if(m_edit_sampling_clock!=1000 && m_edit_sampling_clock!=100)
	{
		wStr.Format("計測周期が正しく設定されていません．");
		m_Info.SetWindowText(wStr);
		return;
	}

	// TLモード ON
//	TLMode(1);

	// 初期値の補正のため1回計測
	OnBnClickedButtonCalib();

	// 速度を設定値に変換
	double vc=VtoVC*m_edit_press_velocity;

	// 圧縮率を使う場合
	if(m_check_press_rate)
	{
		if(top_position>0 && bottom_position>0)
		{
			pls = (long)(m_edit_press_rate/100*(bottom_position-top_position)+top_position);
		}
		else
		{
			wStr.Format("サンプル上下の位置が保存されていません");
			m_Info.SetWindowText(wStr);
			return;
		}
	}
	else
	{
		// 圧縮距離をパルス数に変換
		pls=(long)LtoPLS*m_edit_press_length;
	}

	// TPAモード，
	num_rep = 2;
//	bRep = 0;
	bRep = 1;

	// 小野測器レコーダにトリガ送信
	if(b_sound)
		Ret = AioSingleAoEx(Id1, 0, 5.0);

	OnBnClickedButtonThread();

	ADStart();

	MoveOnce(pls, 1, vc);
	SetTimer(4, 100, NULL);
}

float CTextuRobotView::VtoF(float* vol)
{
	float v1 = *(vol);
	float v2 = *(vol+1);

//	return (float)(*(coe) + (*(coe+1))/v1/v1 + (*(coe+2))/v1 + (*(coe+3))/v2/v2 + (*(coe+4))/v2);
	return (float)(*(coe) + (*(coe+1))*v1*v1 + (*(coe+2))*v1 + (*(coe+3))*v2*v2 + (*(coe+4))*v2);
//	return (float)(*(coe) + (*(coe+1))*v2*v2 + (*(coe+2))*v2);
}

void CTextuRobotView::OnBnClickedButtonTouch()
{
	UpdateData(true);

	// 接触検知 ----------------------------------------
	// 少しずつ動いて接触を検出

	float vol[3];

	// 初期値取得
	OneMeasurement(&vol[0]);

	float z_init = vol[2];

	// 徐々に下げて接触位置を検出
	while(1)
	{
		MoveOnce(10, 1, 100);
		OneMeasurement(&vol[0]);

		CheckBusy();
		if(abs(vol[2]-z_init) > threshold_z)  // 閾値変更の必要あり
			break;
	}

	// 戻り幅だけ戻す
	pls=(long)LtoPLS*m_edit_return_length;

	// 戻す
	MoveOnce(pls, -1, 1000);

	CheckBusy();
}

void CTextuRobotView::TLMode(bool b_on)
{
	short out=0;

	if(bSrv)
		out=1;

	if(b_on)
	{
		out += 2; // out=3: Servo On & TL On
		bTL = 1;
		wStr.Format("TL mode On");
	}
	else
	{
		bTL = 0;
		wStr.Format("TL mode Off");
	}

	dwRet = SmcWSetDigitalOut( Id , 1, out, 7 );
//	if(dwRet!=0)
//		wStr.Format("Error SmcWSetDigitalOut, Ret = %d", Ret);

//	m_Info.SetWindowText(wStr);
}

/*
スレッド内で計測した電圧データをptr先のデータへの受け渡しがうまくできなかったため
力とトルクへの変換も計測するごとに計算してファイル保存することとした。
*/
UINT CTextuRobotView::ThreadCom(LPVOID p)
{
    CTextuRobotView* ptr = (CTextuRobotView*)p;
	int fnum=6;
	int Ret;
	long AiSamplingTimes;
	float ddd[15*10000]; // 10 kHz想定で1秒分と適当に決めた
	double tmp_f[6];

	FILE* fpc;
	if(ptr->bCalib) // キャリブレーション後ならデータを保存
	{
		CString fn;
		fn.Format("data_%d.txt", ptr->f_no);
		ptr->f_no++;

		fpc = fopen(fn, "w");

		while(1)
		{
			AiSamplingTimes=10000;
			Ret = AioGetAiSamplingDataEx(ptr->Id1, (long *)&AiSamplingTimes, &ddd[0]);

			if(Ret!=21885) // バッファが空でなくデータがあった場合
			{
				for(int i=0; i<AiSamplingTimes; i++)
				{
					ptr->CalcForceTorque(&tmp_f[0], &ddd[i*(ptr->AiChannels)+8]);
					for(int j=0; j<fnum; j++)
					{
						fprintf(fpc, "%f\t", tmp_f[j]-ptr->fctq_init[j]);
					}
					fprintf(fpc, "%f\t%f\t%f\t%f", ddd[i*(ptr->AiChannels)+4], ddd[i*(ptr->AiChannels)+5], ddd[i*(ptr->AiChannels)+6], ddd[i*(ptr->AiChannels)+7]);
					fprintf(fpc,"\n");
				}
				ptr->AiTotalSamplingTimes += (long)AiSamplingTimes;

				ptr->wStr.Format("計測中, データ数:%d, %d", ptr->AiTotalSamplingTimes, Ret);
				ptr->m_Info.SetWindowText(ptr->wStr);
			}
			
			Ret = (ptr->TotalTimes)-(ptr->AiTotalSamplingTimes); // 目標回数チェック

			if(Ret==0)
			{
				fclose(fpc);
			
				ptr->wStr.Format("計測完了:%d", ptr->AiTotalSamplingTimes);
				ptr->m_Info.SetWindowText(ptr->wStr);

				break;
			}
		}
	}
/*
	char buf_send[CHARLEN] = "\0";
	unsigned char buf_recv[CHARLEN] = "\0";

	int ret;
    CTextuRobotView* ptr = (CTextuRobotView*)p;

	buf_send[0] = 66; // A:65, B:66
	buf_send[1] = 1;
	buf_send[2] = (ptr->m_edit_sampling_clock)/100; // 1:100us, 10:1ms
	buf_send[3] = 1;
	buf_send[4] = ptr->m_edit_sampling_times; // 1:1s

	int SampNum = (int)(80000*buf_send[4]/buf_send[2]); // 8byte,100usサンプリング換算

	CString ss;
	FILE* fp;
	ss.Format("data_%d.txt", ptr->f_no);
	fp = fopen(ss, "w");

	// gnuplot表示用にファイル名を保存
	ptr -> ss_graph = ss;

	// コマンド送信
	ret = ERS_Send(ComNum, buf_send, (int)strlen(buf_send));

	int cnt_fs=0;
	int i, j, k;
	int div=64;
	float vol[3];
	int n = (int)(SampNum/div);

	float force;

	ss.Format("．");

	CString sdot;
	sdot.Format("．");

	for(i=0; i<n; i++)
	{
		// データ受信
		ret = ERS_Recv(ComNum, buf_recv, (int)div);

		for(j=0; j<(int)(ret/8); j++)
		{
			vol[0] = (float)((buf_recv[j*8+0]*16)+(buf_recv[j*8+1]/16))*HtoV;
			vol[1] = (float)((buf_recv[j*8+4]*16)+(buf_recv[j*8+5]/16))*HtoV;
			vol[2] = (float)((buf_recv[j*8+2]*16)+(buf_recv[j*8+3]/16))*HtoV;

			// vol[1]のみ
//			force = (ptr->coe[0])+(ptr->coe[1])*vol[1]*vol[1]+(ptr->coe[2])*vol[1] - ptr->force_init;
			// 最初の2つに異常な値が入るため、8つデータを捨てている
			force = (ptr->coe[0])+(ptr->coe[1])*vol[0]*vol[0]+(ptr->coe[2])*vol[0]+(ptr->coe[3])*vol[1]*vol[1]+(ptr->coe[4])*vol[1] - ptr->force_init;
//			force = (ptr->coe[0])+(ptr->coe[1])/vol[0]/vol[0]+(ptr->coe[2])/vol[0]+(ptr->coe[3])/vol[1]/vol[1]+(ptr->coe[4])/vol[1] - ptr->force_init;
			if(i!=0 || j>=2)
				if(ptr->bRep) // 繰り返しなら電圧は残さない
					fprintf(fp, "%f\t%f\t%f\n", (float)((i*8+j-2)*(ptr->m_edit_sampling_clock)/1000000),force, vol[2]);
				else
					fprintf(fp, "%f\t%f\t%f\t%f\t%f\n", (float)((i*8+j-2)*(ptr->m_edit_sampling_clock)/1000000),force, vol[2],vol[0],vol[1]);
		}
		cnt_fs += ret;

		if(i%100==0)
		{
			ss = ss + sdot;
			ptr->m_Info.SetWindowText(ss);
		}
	}
	// 2つデータを捨てた分、最後に補てん
	if(ptr->bRep) // 繰り返しなら電圧は残さない
	{
		fprintf(fp, "%f\t%f\t%f\n", (float)(((i-1)*8+j-2)*(ptr->m_edit_sampling_clock)/1000000),force, vol[2]);
		fprintf(fp, "%f\t%f\t%f\n", (float)(((i-1)*8+j-1)*(ptr->m_edit_sampling_clock)/1000000),force, vol[2]);
		ptr->bRep = 0;
	}
	else
	{
		fprintf(fp, "%f\t%f\t%f\t%f\t%f\n", (float)(((i-1)*8+j-2)*(ptr->m_edit_sampling_clock)/1000000),force, vol[2],vol[0],vol[1]);
		fprintf(fp, "%f\t%f\t%f\t%f\t%f\n", (float)(((i-1)*8+j-1)*(ptr->m_edit_sampling_clock)/1000000),force, vol[2],vol[0],vol[1]);
	}
	fclose(fp);

	ss.Format("計測 %d 回完了．",(int)(cnt_fs/8));
	ptr->m_Info.SetWindowText(ss);

	ptr->f_no += 1;

	ptr->PlotData();
*/
	return 0;
}

void CTextuRobotView::OnBnClickedButtonThread()
{
	UpdateData(true);

	// 計測周期のチェック
	if(m_edit_sampling_clock==1000 || m_edit_sampling_clock==10000)
	{
		if(bInit)
		{
			// 初期値保存
			OnBnClickedButtonCalib();

			thread_id = 0;
			m_ThreadCom = AfxBeginThread(ThreadCom, (LPVOID)this);
			SetThreadPriority(m_ThreadCom, THREAD_PRIORITY_HIGHEST);
		}
		else
			m_Info.SetWindowText("初期化が正しくされていません．");
	}
	else
	{
		m_Info.SetWindowText("計測周期の設定ミス．");
	}

}

void CTextuRobotView::OnBnClickedButtonMonitor()
{
	Ret = AioMultiAiEx ( Id1 , AiChannels, &AiData[0] );

    CalcForceTorque(fctq, AiData+8);

	for(int i=0; i<FCH; i++)
	{
		fctq[i] -= fctq_init[i];
	}

	wStr.Format("%2.3f, %2.3f, %2.3f, %2.3f, %2.3f, %2.3f", fctq[0], fctq[1], fctq[2], fctq[3], fctq[4], fctq[5]);

	m_Info.SetWindowText(wStr);

/*
	if(bInit && bCom)
	{
		thread_id = 1;
		m_ThreadComMoni = AfxBeginThread(ThreadComMonitor, (LPVOID)this);
	}
	else
	{
		m_Info.SetWindowText("初期化が正しくされていません．");
	}
*/
}

// ゲイン調整用モニタのためのスレッド
// 30sだけスレッドを回すようにしている。
// OnTimerとの相性がよくないため。
UINT CTextuRobotView::ThreadComMonitor(LPVOID p)
{
	char buf_send[CHARLEN] = "\0";
	unsigned char buf_recv[CHARLEN] = "\0";
	int SampNum = (int)(8000); // 8 byte, 1 msサンプリング換算

	buf_send[0] = 66; // A:65, B:66
	buf_send[1] = 1;
	buf_send[2] = 10; // 1:100us, 10:1ms
	buf_send[3] = 1;
	buf_send[4] = 30; // 1:1s

	int ret;
    CTextuRobotView* ptr = (CTextuRobotView*)p;

	// コマンド送信
	ret = ERS_Send(ComNum, buf_send, (int)strlen(buf_send));

	int i, j, k;
	int div=64;
	float gmr1,gmr2,ind1;
	int num_mes = (int)(30*8*1000/64);
	CString ss;
	for(i=0; i<num_mes; i++)
	{
		ret = ERS_Recv(ComNum, buf_recv, (int)div);

		if(i%8==0)
		{
			// 最新のデータ
			j = (int)(ret/8)-1;
			gmr1 = (buf_recv[j*8+0]*16+buf_recv[j*8+1]/16)*HtoV;
			ind1 = (buf_recv[j*8+2]*16+buf_recv[j*8+3]/16)*HtoV;
			gmr2 = (buf_recv[j*8+4]*16+buf_recv[j*8+5]/16)*HtoV;

			ss.Format("%d s, GMR1: %1.2f V, GMR2: %1.2f V, IND: %1.2f V", (i+8)*8/1000, gmr1, gmr2, ind1);
			ptr->m_Info.SetWindowText(ss);
		}
	}

	return 0;
}

UINT CTextuRobotView::ThreadComCalib(LPVOID p)
{
	char buf_send[CHARLEN] = "\0";
	unsigned char buf_recv[CHARLEN] = "\0";
	int SampNum = (int)(8000); // 8byte,1msサンプリング換算

	buf_send[0] = 66; // A:65, B:66
	buf_send[1] = 1;
	buf_send[2] = 10; // 1:100us, 10:1ms
	buf_send[3] = 1;
	buf_send[4] = 1; // 1:1s

	int ret;
    CTextuRobotView* ptr = (CTextuRobotView*)p;

	// コマンド送信
	ret = ERS_Send(ComNum, buf_send, (int)strlen(buf_send));

	int i,j;
	int div=100;
	int cnt=0;
	CString ss;
	for(i=0; i<(1*div); i++)
	{
		ret = ERS_Recv(ComNum, buf_recv, (int)SampNum/div);

		for(j=0; j<(int)ret; j++)
			ptr->fs[cnt+j] = buf_recv[j];

		if(i%10==0)
		{
			ss.Format("%d times, %d",i+1, ret);
			ptr->m_Info.SetWindowText(ss);
		}
	}

	return 0;
}

// 一回計測して電圧値を引数に保存
// 引数はx,y,zの順
int CTextuRobotView::OneMeasurement(float* vol)
{
	double tmp[FCH];

	Ret = AioMultiAiEx ( Id1 , AiChannels, &AiData[0] );
    CalcForceTorque(tmp, AiData+8);

	if(Ret==0)
	{
		*(vol+0) = (float)tmp[0];
		*(vol+1) = (float)tmp[1];
		*(vol+2) = (float)tmp[2];
	}
	else
	{
		return 1;
	}

	return 0;

/*
	char buf_send[CHARLEN] = "\0";
	unsigned char buf_recv[CHARLEN] = "\0";
	const int NUM_BYTE = 8;

	buf_send[0] = 67; // A:65, B:66, C:67
	buf_send[1] = 0; // \00

	int ret;

	// コマンド送信
	ret = ERS_Send(ComNum, buf_send, (int)strlen(buf_send));
	Sleep(1);
	ret = ERS_Recv(ComNum, buf_recv, (int)NUM_BYTE);

	if(ret==8)
	{
		*(vol+0) = (float)((buf_recv[0]*16)+(buf_recv[1]/16))*HtoV;
		*(vol+1) = (float)((buf_recv[4]*16)+(buf_recv[5]/16))*HtoV;
		*(vol+2) = (float)((buf_recv[2]*16)+(buf_recv[3]/16))*HtoV;
	}
	else
	{
		return 1;
	}

	return 0;
*/
}

// 食感センサリセット
int CTextuRobotView::ResetSensor()
{
	char buf_send[CHARLEN] = "\0";
	unsigned char buf_recv[CHARLEN] = "\0";
	const int NUM_BYTE = 8;

	buf_send[0] = 64; // A:65, B:66, C:67
	buf_send[1] = 0; // \00

	int ret;

	// コマンド送信
	ret = ERS_Send(ComNum, buf_send, (int)strlen(buf_send));
	Sleep(1);
	ret = ERS_Recv(ComNum, buf_recv, (int)NUM_BYTE);

	if(ret==8)
	{
		wStr.Format("Reest finished");
		m_Info.SetWindowText(wStr);
	}
	else
	{
		wStr.Format("One more reest");
		m_Info.SetWindowText(wStr);
		return 1;
	}

	return 0;
}

// キャリブレーション
int CTextuRobotView::Calibration(void)
{
	Ret = AioMultiAiEx ( Id1 , AiChannels, &AiData[0] );

	if(Ret!=0)
	{
		wStr.Format("Error MultiAiEx, Ret = %d", Ret);
		m_Info.SetWindowText(wStr);
		return 1;
	}

    CalcForceTorque(fctq_init, AiData+8);

	bCalib=1; // キャリブレーション完了

/*
	// レンジをn分割してセンサとロードセルのデータセットを作る
	// アクチュエータを片道Num_Div+20回動作させる
	const int Num_Div=40;

	// 初期位置検出 ----------------------------------------
	// 少しずつ動いて接触位置をロードセルから検出

	// ロードセルの初期値取得
	Ret = AioMultiAiEx ( Id1, AiChannels, &AiData[0] );
	load_init = AiData[AiChannels-1]*VtoN;

	// 徐々に下げて接触位置を検出
//	while(1)
//	{
//		MoveOnce(10, 1, 1000);
//		Ret = AioMultiAiEx ( Id1, AiChannels, &AiData[0] );
//		CheckBusy();
//		if(abs(AiData[AiChannels-1]*VtoN-load_init)>threshold_calib) // ここの閾値はロードセルのレンジで変更
//			break;
//	}

	// 速度を設定値に変換
	double vc=VtoVC*m_edit_press_velocity;

	// 3 mm戻し
//	pls=(long)LtoPLS*3;

//	wStr.Format("pls = %d",pls);
//	m_Info.SetWindowText(wStr);

	// 戻す
//	MoveOnce(pls, -1, vc);
//	CheckBusy();
//	Sleep(1000);

	// キャリブレーション動作 ----------------------------------------
	// TLモード ON
	TLMode(1);

	// 圧縮距離をパルス数に変換
//	long pls_st = (long)LtoPLS*2.5; // 0.5 mmだけ隙間を開けて下げる
//	MoveOnce(pls_st, 1, vc);
//	CheckBusy();
//	Sleep(1000);

//	wStr.Format("pls = %d",pls);
//	m_Info.SetWindowText(wStr);

	// 圧縮刻み幅を決める
//	pls=(long)(LtoPLS*m_edit_press_length/Num_Div);
	pls=(long)(LtoPLS*2.3/Num_Div); // YEL:4.3mm ほか:2.3mm?

	int i,j,k;
	float load[Num_Div*4], gmr1[Num_Div*4], gmr2[Num_Div*4], buf, vol[3];

	int ret,cnt_fs;

	// データ取得(往路) ------------------------------------------
	for(i=0; i<Num_Div; i++)
	{
		MoveOnce(pls, 1, vc);
		CheckBusy();

		// ロードセルの計測
		Ret = AioMultiAiEx ( Id1, AiChannels, &AiData[0] );
		load[i] = AiData[AiChannels-1]*VtoN;

		// 食感センサ1回計測
		ret = OneMeasurement(&vol[0]);

		if(ret!=0)
		{
			// 8バイト以外の受信はエラー
			return 99;
		}
		else
		{
			gmr1[i] = vol[0];
			gmr2[i] = vol[1];
		}
	}

	// データ取得(復路) ------------------------------------------
	for(i=0; i<Num_Div; i++)
	{
		MoveOnce(pls, -1, vc);
		CheckBusy();

		// ロードセルの計測
		Ret = AioMultiAiEx ( Id1, AiChannels, &AiData[0] );
		load[i+Num_Div] = AiData[AiChannels-1]*VtoN;

		// 食感センサ1回計測
		ret = OneMeasurement(&vol[0]);

		if(ret!=0)
		{
			// 8バイト以外の受信はエラー
			return 99;
		}
		else
		{
			gmr1[i+Num_Div] = vol[0];
			gmr2[i+Num_Div] = vol[1];
		}
	}

	if(b_tensile)
	{
		// 引張刻み幅を決める（0.5mm固定）
		pls=(long)(LtoPLS*0.5/Num_Div);

		// データ取得(引張，上昇) ------------------------------------------
		for(i=0; i<Num_Div; i++)
		{
			MoveOnce(pls, -1, vc);
			CheckBusy();

			// ロードセルの計測
			Ret = AioMultiAiEx ( Id1, AiChannels, &AiData[0] );
			load[i+Num_Div*2] = AiData[AiChannels-1]*VtoN;

			// 食感センサ1回計測
			ret = OneMeasurement(&vol[0]);

			if(ret!=0)
			{
				// 8バイト以外の受信はエラー
				return 99;
			}
			else
			{
				gmr1[i+Num_Div*2] = vol[0];
				gmr2[i+Num_Div*2] = vol[1];
			}
		}

		// データ取得(引張，下降) ------------------------------------------
		for(i=0; i<Num_Div; i++)
		{
			MoveOnce(pls, 1, vc);
			CheckBusy();

			// ロードセルの計測
			Ret = AioMultiAiEx ( Id1, AiChannels, &AiData[0] );
			load[i+Num_Div*3] = AiData[AiChannels-1]*VtoN;

			// 食感センサ1回計測
			ret = OneMeasurement(&vol[0]);

			if(ret!=0)
			{
				// 8バイト以外の受信はエラー
				return 99;
			}
			else
			{
				gmr1[i+Num_Div*3] = vol[0];
				gmr2[i+Num_Div*3] = vol[1];
			}
		}
	}
	// 位置を戻す ------------------------------------------
//	MoveOnce(pls_st, -1, 1000);
//	CheckBusy();

	// TLモード OFF
	TLMode(0);

	// キャリブレーション計算 -----------------
	FILE* fpc;
	if(!bCalib)
	{
		// 計算
		int order = 2;

		int num_samp;
		if(b_tensile)
			num_samp = (int)Num_Div*4; // サンプリング数に変換
		else
			num_samp = (int)Num_Div*2; // サンプリング数に変換

		const int num_term = NUM_GMR*order;
		CGaussJ gj(num_term+1, num_term+2, num_term+1); // 行数、列数、教師データ数

		double* d;
		double* mat;

		d = new double [num_samp*(num_term+1)];
		mat = new double [(num_term+2)*(num_term+1)];

		// 構成式は 1/Vと1/V^2だと0付近のノイズが大きいが最大値以上の値には無反応
		// Vのみ 1/V のみだとフィッティングが甘い
		// VとV^2だと0付近のノイズが小さい、最大値以上で荒れる
		// VとV^2で、使用する最大値以上でキャリブレーションすることが良いとなった。
		for(i=0; i<num_samp; i++)
		{
//			*(d + i*(num_term+1) + 0) = 1/gmr1[i]/gmr1[i];
//			*(d + i*(num_term+1) + 1) = 1/gmr1[i];
//			*(d + i*(num_term+1) + 2) = 1/gmr2[i]/gmr2[i];
//			*(d + i*(num_term+1) + 3) = 1/gmr2[i];
			*(d + i*(num_term+1) + 0) = gmr1[i]*gmr1[i];
			*(d + i*(num_term+1) + 1) = gmr1[i];
			*(d + i*(num_term+1) + 2) = gmr2[i]*gmr2[i];
			*(d + i*(num_term+1) + 3) = gmr2[i];
			*(d + i*(num_term+1) + 4) = load[i]-load_init;
		}

		// 行列セット
		for(i=0;i<(num_term+1);i++)
			for(j=0;j<(num_term+2);j++)
				*(mat+i*(num_term+2)+j)=0.0;
	
		// 一行目
		*(mat+0) = num_samp;		// (0,0)は与えられたデータセット数
		for(i=0;i<(num_term+1);i++)	// データセット分
			for(j=0;j<num_samp;j++)	// 同じ変数の和を取る
				*(mat+i+1) += *(d+j*(num_term+1)+i);

		// 二行目以降
		for(i=1;i<(num_term+1);i++)
		{
			for(j=0;j<num_samp;j++)
			{
				*(mat+i*(num_term+2)+0) += *(d+j*(num_term+1)+i-1);
			}
			for(k=0;k<(num_term+1);k++)
				for(j=0;j<num_samp;j++)
				{
					*(mat+i*(num_term+2)+k+1) += (*(d+j*(num_term+1)+i-1)) * (*(d+j*(num_term+1)+k));
				}
		}

		// Ridge回帰の(X'X+alpha*I)w = X'y の alpha*Iを追加
		float alpha = 0.02;
		for(i=0;i<(num_term+1);i++)
			for(j=0;j<(num_term+2);j++)
				if(i==j)
					*(mat+i*(num_term+2)+j) += alpha;
          
		// ガウスヨルダン法
		double* tmp_coe;
		tmp_coe = new double [num_term+1];
		gj.SetMem();
		gj.SetData(mat);
		bool bGJ = gj.GaussJ(tmp_coe); // coeは、定数項、GMR1の2乗、GMR1、GMR2の2乗、GMR2 の並び

		if(!bGJ) // 算出成功ならcoeを更新
		{
			fpc=fopen("calib.txt","w");
			for(i=0; i<(num_term+1); i++)
			{
				*(coe+i) = *(tmp_coe+i);
				fprintf(fpc, "%f\t", *(coe+i));
			}
			fclose(fpc);
			wStr.Format("Calibration is completed.");
		}
		else
			wStr.Format("Calibration is not completed.");

		// ファイル出力
		float buf;
		fpc = fopen("calib_data.txt","w");

		// 推定結果の保存
		for(i=0; i<num_samp; i++)
		{
			buf=*(coe+0);
			for(j=1; j<num_term+1; j++)
				buf += (*(coe+j))*(*(d + i*(num_term+1) + j-1));

			fprintf(fpc, "%f\t%f\n", *(d + i*(num_term+1) + num_term), buf);
		}
		fprintf(fpc, "\n");
		// キャリブレーションデータの一応の保存
		for(i=0; i<num_samp; i++)
		{
			// GMRの出力
			fprintf(fpc, "%f\t%f\t", gmr1[i], gmr2[i]);
			// ロードセルの出力値を保存
			fprintf(fpc, "%f\n", load[i]-load_init);
		}


		fclose(fpc);

		delete [] d;
		delete [] mat;
		delete [] tmp_coe;

		m_Info.SetWindowText(wStr);

		bCalib=1; // キャリブレーション完了
	}
*/
	return 0;
}


void CTextuRobotView::OnBnClickedButtonResetsensor()
{
	ResetSensor();
}

void CTextuRobotView::OnBnClickedButtonBottom()
{
	UpdateData(true);

	// 底面の接触検知 ----------------------------------------
	// 少しずつ動いて接触を検出

	float vol[3];

	// 初期値取得
	OneMeasurement(&vol[0]);

	float z_init = vol[2];
	int cnt=0;

	// 徐々に下げて接触位置を検出
	while(1)
	{
		cnt++;
		MoveOnce(10, 1, 500);
		OneMeasurement(&vol[0]);

		CheckBusy();
		if(abs(vol[2]-z_init) > threshold_z)  // 閾値で評価
			break;
	}

	// 戻し
//	pls=(long)LtoPLS*m_edit_return_length;
	pls=(long)cnt*10;
	MoveOnce(pls, -1, 1000);

	CheckBusy();

	// 底面までの距離を保存
	bottom_position = pls;
}

void CTextuRobotView::OnBnClickedButtonTop()
{
	UpdateData(true);

	// 上面の接触検知 ----------------------------------------
	// 少しずつ動いて接触を検出

	float vol[3];

	// GMR1の初期値取得
	OneMeasurement(&vol[0]);

	float gmr1_init = vol[2];
	int cnt=0;
/*
	// 徐々に下げて接触位置を検出
	while(1)
	{
		cnt++;
		MoveOnce(10, 1, 500);
		OneMeasurement(&vol[0]);

		CheckBusy();
		if(abs(vol[0]-gmr1_init) > threshold_gmr) // 閾値で評価
			break;
	}
*/
	// 戻し
	pls=(long)LtoPLS*10;
	MoveOnce(pls, -1, 1000);

	CheckBusy();

	// 天面までの距離を保存
	top_position = pls;
}

void CTextuRobotView::OnBnClickedButtonMeasurement10()
{
	UpdateData(true);
	float vol[3];

	// 初期化とサーボのチェック
	if(!bInit || !bSrv)
	{
		wStr.Format("初期化あるいはサーボが未設定．");
		m_Info.SetWindowText(wStr);
		return;
	}

	// 計測周期のチェック
	if(m_edit_sampling_clock!=1000 && m_edit_sampling_clock!=10000)
	{
		wStr.Format("計測周期が正しく設定されていません．");
		m_Info.SetWindowText(wStr);
		return;
	}

	// TLモード ON
//	TLMode(1);

	// 初期値の補正のため1回計測
	OnBnClickedButtonCalib();

	// 速度を設定値に変換
	double vc=VtoVC*m_edit_press_velocity;

	// 圧縮率を使う場合
	if(m_check_press_rate)
	{
		if(top_position>0 && bottom_position>0)
		{
			pls = (long)(m_edit_press_rate/100*(bottom_position-top_position)+top_position);
		}
		else
		{
			wStr.Format("サンプル上下の位置が保存されていません");
			m_Info.SetWindowText(wStr);
			return;
		}
	}
	else
	{
		// 圧縮距離をパルス数に変換
		pls=(long)LtoPLS*m_edit_press_length;
	}

	// 小野測器レコーダにトリガ送信
	if(b_sound)
		Ret = AioSingleAoEx(Id1, 0, 5.0);

	// 回数と繰り返しの設定
	num_rep = 10;
	bRep = 1;
	bRet = 0; // 連続10回の往路0 復路1のフラグ

	OnBnClickedButtonThread();

	ADStart();

	MoveOnce(pls, 1, vc);
	SetTimer(4, 100, NULL);
}

int CTextuRobotView::PlotData(void)
{
	FILE* gp;
	// gnuplotの起動コマンド
	if ((gp = _popen(GNUPLOT_PATH, "w")) == NULL) {	// gnuplotをパイプで起動
		fprintf(stderr, "ファイルが見つかりません %s.", GNUPLOT_PATH);
		exit(EXIT_FAILURE);
	}

	fprintf(gp, "plot \"%s\" using 1:2 w l\n", ss_graph);
	fprintf(gp, "set y2tics\n");
//	fprintf(gp, "set y2range[-1:1]\n");
	fprintf(gp, "replot \"%s\" using 1:3 axis x1y2 w l\n", ss_graph);

	fflush(gp);
	system("pause");
	fprintf(gp, "exit\n");
	_pclose(gp);

	return 0;
}

int CTextuRobotView::SendRecv(int cnum, char* sendstr, char* recvstr, int recvlen)
{
	ERS_Send(cnum, sendstr, (int)strlen(sendstr));

	return(ERS_Recv(cnum, recvstr, recvlen));
}

int CTextuRobotView::MoveSigma(void)
{
	char buf_send[CHARLEN] = "\0";
	char buf_recv[CHARLEN] = "\0";

	strcpy(buf_send, "M:1+P50000\r\n\0");
	Ret = SendRecv(ComNum, buf_send, buf_recv, CHARLEN);
	Sleep(100);
	strcpy(buf_send, "G:\r\n\0");
	Ret = SendRecv(ComNum, buf_send, buf_recv, CHARLEN);
	return 0;
}

void CTextuRobotView::OnBnClickedButtonSigma()
{
	MoveSigma();
}
