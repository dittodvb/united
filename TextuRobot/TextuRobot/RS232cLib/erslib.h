// Easy RS-232C LIBrary
//   [ ERSLIB.H ]
//     by I.N.
// 2002/1/9-1/10 ver.1.0

#define ERSLIBMAXPORT 8

#define ERS_110			0x00000001
#define ERS_300			0x00000002
#define ERS_600			0x00000003
#define ERS_1200		0x00000004
#define ERS_2400		0x00000005
#define ERS_4800		0x00000006
#define ERS_9600		0x00000007
#define ERS_14400		0x00000008
#define ERS_19200		0x00000009
#define ERS_38400		0x0000000A
#define ERS_56000		0x0000000B
#define ERS_57600		0x0000000C
#define ERS_115200		0x0000000D
#define ERS_128000		0x0000000E
#define ERS_256000		0x0000000F

#define ERS_1			0x00000010
#define ERS_15			0x00000020
#define ERS_2			0x00000030

#define ERS_NO			0x00000100
#define ERS_ODD			0x00000200
#define ERS_EVEN		0x00000300
#define ERS_MARK		0x00000400
#define ERS_SPACE		0x00000500

#define ERS_4			0x00001000
#define ERS_5			0x00002000
#define ERS_6			0x00003000
#define ERS_7			0x00004000
#define ERS_8			0x00005000

#define ERS_DTR_Y		0x00010000
#define ERS_DTR_N		0x00020000
#define ERS_DTR_H		0x00030000

#define ERS_RTS_Y		0x00100000
#define ERS_RTS_N		0x00200000
#define ERS_RTS_H		0x00300000
#define ERS_RTS_T		0x00400000

HANDLE ers_hcom[ERSLIBMAXPORT];
int ers_initdone[ERSLIBMAXPORT]={0,0,0,0};

// パラメータ n チェック用補助関数
// n が範囲外であったりCOMnが未初期化の場合１が戻る．
int _ers_check(int n)
{
	if(n<1 || n>ERSLIBMAXPORT) return 1;
	if(!ers_initdone[n-1]) return 1;
	return 0;
}

// 通信パラメータの設定
int ERS_Config(int n, unsigned int data)
{
	DCB dcb;
	int d;
	int baud[16]={0,CBR_110,CBR_300,CBR_600,CBR_1200,CBR_2400,CBR_4800,CBR_9600,CBR_14400,CBR_19200,CBR_38400,CBR_56000,CBR_57600,CBR_115200,CBR_128000,CBR_256000};
	int stopbit[4]={0,ONESTOPBIT,ONE5STOPBITS,TWOSTOPBITS};
	int parity[6]={0,NOPARITY,ODDPARITY,EVENPARITY,MARKPARITY,SPACEPARITY};
	int bytesize[6]={0,4,5,6,7,8};
	int dtr[4]={0,DTR_CONTROL_DISABLE,DTR_CONTROL_ENABLE,DTR_CONTROL_HANDSHAKE};
	int rts[5]={0,RTS_CONTROL_DISABLE,RTS_CONTROL_ENABLE,RTS_CONTROL_HANDSHAKE,RTS_CONTROL_TOGGLE};

	if(_ers_check(n)) return 1;

	GetCommState(ers_hcom[n-1], &dcb);
	
	d= data & 0xF; if (d) dcb.BaudRate=baud[d];
	d=(data & 0x30)>>4;	if (d) dcb.StopBits=stopbit[d];
	d=(data & 0x700)>>8; if (d) dcb.Parity=parity[d];
	d=(data & 0x7000)>>12; if (d) dcb.ByteSize=bytesize[d];
	d=(data & 0x30000)>>16; if (d) dcb.fDtrControl=dtr[d];
	d=(data & 0x700000)>>20; if (d) dcb.fRtsControl=rts[d];

	if (!SetCommState(ers_hcom[n-1], &dcb)) return 2;
	return 0;
}

// 受信タイムアウト時間の設定(ms単位)
int ERS_RecvTimeOut(int n, int rto)
{
	COMMTIMEOUTS ct;
	int m;

	if(_ers_check(n)) return 1;
	GetCommTimeouts(ers_hcom[n-1],&ct);
	m=1;
	if(rto==0)m=0;
	ct.ReadTotalTimeoutMultiplier=m;
	ct.ReadTotalTimeoutConstant=rto;
	if(!SetCommTimeouts(ers_hcom[n-1],&ct)) return 2;
	return 0;
}

// 送信タイムアウト時間の設定(ms単位)
int ERS_SendTimeOut(int n, int sto)
{
	COMMTIMEOUTS ct;
	int m;
	
	if(_ers_check(n)) return 1;
	GetCommTimeouts(ers_hcom[n-1],&ct);
	m=1;
	if(sto==0)m=0;
	ct.WriteTotalTimeoutMultiplier=m;
	ct.WriteTotalTimeoutConstant=sto;
	if(!SetCommTimeouts(ers_hcom[n-1],&ct)) return 2;
	return 0;
}

// シリアル通信の開始
// n=1~4...COM1~COM4
int ERS_Open(int n, int recv_size, int send_size)
{
	char *comname[ERSLIBMAXPORT]={"COM1","COM2","COM3","COM4", "COM5", "COM6", "COM7", "COM8"};

	if(n<1 || n>ERSLIBMAXPORT) return 1;
	if(ers_initdone[n-1]) return 2;
	
	ers_hcom[n-1]=CreateFile(
		comname[n-1], GENERIC_READ|GENERIC_WRITE,
		0, NULL, OPEN_EXISTING, 0, NULL);
	// オープンに失敗したとき
	if(ers_hcom[n-1]==INVALID_HANDLE_VALUE)	return 3;
	SetupComm(ers_hcom[n-1],recv_size,send_size);

	ers_initdone[n-1]=1;

	// 通信のデフォルト設定
	ERS_Config(n,ERS_9600|ERS_1|ERS_NO|ERS_8);
	ERS_RecvTimeOut(n,1000);
	ERS_SendTimeOut(n,1000);
	return 0;
}

// シリアル通信の終了
// n=1~4...COM1~COM4
int ERS_Close(int n)
{
	if(_ers_check(n)) return 1;

	if(!CloseHandle(ers_hcom[n-1])) return 2;

	ers_initdone[n-1]=0;
	return 0;
}

// 受信バッファのデータ数(バイト)を調べる
int ERS_CheckRecv(int n)
{
	COMSTAT cs;
//	int err;
	unsigned long err;

	if(_ers_check(n)) return 0;
	ClearCommError(ers_hcom[n-1],&err,&cs);
	return cs.cbInQue;
}

// 送信バッファのデータ数(バイト)を調べる
int ERS_CheckSend(int n)
{
	COMSTAT cs;
//	int err;
	unsigned long err;

	if(_ers_check(n)) return 0;
	ClearCommError(ers_hcom[n-1],&err,&cs);
	return cs.cbOutQue;
}

//データ受信
int ERS_Recv(int n, void *buf, int size)
{
//	int m;
	unsigned long m;

	if(_ers_check(n)) return 0;
	ReadFile(ers_hcom[n-1],buf,size,&m,NULL);
	return m;
}

//データ送信
int ERS_Send(int n, void *buf, int size)
{
//	int m;
	unsigned long m;

	if(_ers_check(n)) return 0;
	WriteFile(ers_hcom[n-1],buf,size,&m,NULL);
	return m;
}

//受信バッファのクリア
int ERS_ClearRecv(int n)
{
	if(_ers_check(n)) return 1;
	PurgeComm(ers_hcom[n-1],PURGE_RXCLEAR);		
	return 0;
}

//送信バッファのクリア
int ERS_ClearSend(int n)
{
	if(_ers_check(n)) return 1;
	PurgeComm(ers_hcom[n-1],PURGE_TXCLEAR);		
	return 0;
}
