// GaussJ.h: CGaussJ クラスのインターフェイス
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GAUSSJ_H__04E0169F_2CA9_4C85_81E8_855FB834B29F__INCLUDED_)
#define AFX_GAUSSJ_H__04E0169F_2CA9_4C85_81E8_855FB834B29F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CGaussJ  
{
public:
	void GetResult(double* output);
	bool WriteResult(CString filename);
	bool ReadTeachdata(CString filename);
  	bool SetData(double* data);
	bool GaussJ(double* coe);
	void SetMem();
	CGaussJ(int row, int col, int num_tdata);
	virtual ~CGaussJ();

protected:
	int NUM_TDATA;
	int COL;
	int ROW;
	double* a;
	bool flg_use_mem;
	double* result;
};

#endif // !defined(AFX_GAUSSJ_H__04E0169F_2CA9_4C85_81E8_855FB834B29F__INCLUDED_)
