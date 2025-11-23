// TextuRobotView.h : CTextuRobotView クラスのインターフェイス
//

#include "afxwin.h"
#include "Caio.h"

// 一体型基板用
// GMR: 2端子
// IND: 1端子
const int NUM_GMR = 2;
const int NUM_IND = 1;

// ロードセル1端子, 1V=10N
const int AICH = 15; // ch0, 8-13 (3-axis force), 14 (fiber)

// フォースセンサ
const int FCH = 6;

#pragma once


class CTextuRobotView : public CFormView
{
protected: // シリアル化からのみ作成します。
	CTextuRobotView();
	DECLARE_DYNCREATE(CTextuRobotView)

public:
	enum{ IDD = IDD_TEXTUROBOT_FORM };

// 属性
public:
	CTextuRobotDoc* GetDocument() const;

// 操作
public:

// オーバーライド
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV サポート
	virtual void OnInitialUpdate(); // 構築後に初めて呼び出されます。

// 実装
public:
	virtual ~CTextuRobotView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成された、メッセージ割り当て関数
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonInit();
	afx_msg void OnBnClickedButtonExit();
	afx_msg void OnBnClickedButtonSrv();
	afx_msg void OnBnClickedButtonReset();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButtonTimer();
	CStatic m_Info;
private:
	float VtoF(float* vol);
    int CalcForceTorque(double* forcetorque, float* voltage);

	void TLMode(bool b_on);
	bool MoveOnce(long dist, int dirc, double vel);
	void DispComment(char *func, char *msg);
	CString wStr;
	CString wDev;
	bool bInit;
	int f_no;
	// SMC
	long dwRet;
	short Id;
	char ErrorString[256];
	bool bSrv;
	bool bTL;
	bool bDrc;
	bool bTimer;
	bool bCalib;
	short InData; // 汎用入力用
	CString ss_graph;

	// AD
	int Ret;
	short	AiChannels;
//	float AiData1[AD_CH+FCH];
	short Id1;
	#define	DATA_MAX	16000
	float	AiData[DATA_MAX];
	long	AiTotalSamplingTimes; // 総サンプリング数
	long TotalTimes;
	float*	AiDataAll; // サンプリングしたすべてのデータ

	float force_init; // GMRから計算した力の初期値
	float load_init; // ロードセルの初期値、N単位で保存
	double coe[NUM_GMR*2+1];
    double fsm[FCH*FCH];
	double fctq[FCH];
	double fctq_init[FCH];

	int ADStart();
	float m_edit_sampling_clock;
	long m_edit_sampling_times;
	int m_edit_press_velocity;
	float m_edit_press_length;
	// Com
	bool bCom;
	int comRet;
	int thread_id, comCnt;
	CWinThread* m_ThreadCom;
	CWinThread* m_ThreadComMoni;
	CWinThread* m_ThreadComCalib;
	bool bMoni;
	unsigned char* c_ts; // 食感センサ保存用
	unsigned char fs[8000]; // 食感センサ保存用

	// Sigma
	bool bSigma;

protected:
	virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	afx_msg void OnBnClickedButtonMeasurement();
	afx_msg void OnBnClickedButtonCalib();
	afx_msg void OnBnClickedButtonUp();
	afx_msg void OnBnClickedButtonDown();
	bool CheckBusy(void);
	afx_msg void OnBnClickedButtonTpa();
	afx_msg void OnBnClickedButtonTouch();
	static UINT ThreadCom(LPVOID p);
	afx_msg void OnBnClickedButtonThread();
	afx_msg void OnBnClickedButtonMonitor();
	static UINT ThreadComMonitor(LPVOID p);
	static UINT ThreadComCalib(LPVOID p);
	int OneMeasurement(float* vol);
	int ResetSensor();

private:
	int Calibration(void);
	float m_edit_press_period;
	int m_edit_press_times;
	int cnt_times;
	FILE* fperiod;
	float top_position;
	float bottom_position;
	long pls;
	short num_rep;
	bool bRep;
	bool bRet;

public:
	afx_msg void OnBnClickedButtonResetsensor();
	float m_edit_press_rate;
	afx_msg void OnBnClickedButtonBottom();
	afx_msg void OnBnClickedButtonTop();
	BOOL m_check_press_rate;
	float m_edit_return_length;
	afx_msg void OnBnClickedButtonMeasurement10();
private:
	int PlotData(void);
	int SendRecv(int cnum, char* sendstr, char* recvstr, int recvlen);
	int MoveSigma(void);
public:
	afx_msg void OnBnClickedButtonSigma();
};

#ifndef _DEBUG  // TextuRobotView.cpp のデバッグ バージョン
inline CTextuRobotDoc* CTextuRobotView::GetDocument() const
   { return reinterpret_cast<CTextuRobotDoc*>(m_pDocument); }
#endif

