// GaussJ.cpp: CGaussJ クラスのインプリメンテーション
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "GaussJ.h"
#include <math.h>

// ガウスヨルダン手法による連立1次方程式の解を求める
// [使い方]
//  1. コンストラクタで行列数、データ数を指定する
//  2. SetMem()でメモリを確保する
//  3. GaussJ()で計算させる

// --------------------------------------------------------------------------
// コンストラクタ
// row : 行の数（列の数より大きい必要がある）
// col : 列の数（両辺すべて含む） a_m0, a_m1, ..., a_m(n-1), b_m  -> (n+1)個
// num_tdata :  インプットデータとして用意した教師データ数
// --------------------------------------------------------------------------
CGaussJ::CGaussJ(int row, int col, int num_tdata)
{
	ROW = row;
	COL = col;
	NUM_TDATA = num_tdata;
	flg_use_mem=false;
}

// デストラクタ
CGaussJ::~CGaussJ()
{
	if(flg_use_mem)
	{
		delete [] a;
		delete [] result;
	}
}

// --------------------------------------------------------------------------
// メモリの確保
// 
// row : 行の数（列の数より大きい必要がある）
// col : 列の数（両辺すべて含む） a_m0, a_m1, ..., a_m(n-1), b_m  -> (n+1)個
// num_tdata : インプットデータとして用意した教師データ数
// --------------------------------------------------------------------------
void CGaussJ::SetMem()
{
	if(flg_use_mem)
		delete [] a;
	else
		flg_use_mem = true;

	a = new double[NUM_TDATA*COL];
	result = new double[COL-1];
}


// --------------------------------------------------------------------------
// 教師データの読み込み
// 
// num_tdata : インプットデータとして用意した教師データ数
// [返り値] 0:正常 / 1:異常
// --------------------------------------------------------------------------
bool CGaussJ::ReadTeachdata(CString filename)
{
	int tmp,i,j;
	FILE* fp;

	fp = fopen(filename,"r");

	if(fp!=NULL)
	{
		fscanf(fp,"%d",&tmp);		// 教師データ数の読み込み
		for(i=0;i<NUM_TDATA;i++)
			for(j=0;j<COL;j++)
				fscanf(fp,"%lf",(a+i*COL+j));	// <- double なので %lf
		fclose(fp);
	}
	else
		return(1);

	return(0);
}

// --------------------------------------------------------------------------
// 教師データの読み込み
// 
// num_tdata : インプットデータとして用意した教師データ数
// [返り値] 0:正常 / 1:異常
// --------------------------------------------------------------------------
bool CGaussJ::SetData(double* data)
{
	int i,j;

	for(i=0;i<NUM_TDATA;i++)
		for(j=0;j<COL;j++)
			*(a+i*COL+j)=*(data+i*COL+j);

	return(0);
}


bool CGaussJ::GaussJ(double* coe)
{
	int i,j,cnt;
	bool flag_gj=0;
	double max;
	double* tmp;

	tmp = new double[COL];

	for(cnt=0;cnt<(COL-1);cnt++)
	{
		max=*(a+cnt*COL+cnt);
		for(i=cnt+1;i<NUM_TDATA;i++)		// search for max-value
		{
			if(max<fabs(*(a+i*COL+cnt)))			// find max-value
			{
				max=*(a+i*COL+cnt);
				for(j=0;j<COL;j++)	// replace rows!!
				{
					*(tmp+j)=*(a+cnt*COL+j);
					*(a+cnt*COL+j)=*(a+i*COL+j);
					*(a+i*COL+j)=*(tmp+j);
				}
			}
		}

		if(max==0)
		{
			flag_gj=1;
			break;
		}
		*(tmp+0)=*(a+cnt*COL+cnt);
		for(i=cnt;i<COL;i++)
			*(a+cnt*COL+i)=*(a+cnt*COL+i)/(*(tmp+0));
		for(i=0;i<NUM_TDATA;i++)
			if(i!=cnt)
			{
				*(tmp+0)=*(a+i*COL+cnt);
				for(j=cnt;j<COL;j++)
					*(a+i*COL+j)=*(a+i*COL+j)-*(tmp+0)*(*(a+cnt*COL+j));
			}
	}

	if(flag_gj==0)
		for(i=0;i<COL-1;i++)
			*(coe+i)=*(a+i*COL+COL-1);

	delete [] tmp;

	return(flag_gj);
}

bool CGaussJ::WriteResult(CString filename)
{
	int i;
	FILE* fp;

	fp=fopen(filename,"w");

	if(fp!=NULL)
	{
		fprintf(fp,"%d\n",COL-1);
		for(i=0;i<(COL-1);i++)
			fprintf(fp,"%lf\t",*(result+i));
		fclose(fp);
	}
	else
		return(1);

	return(0);
}

void CGaussJ::GetResult(double *output)
{
	int i;

	if(flg_use_mem)
	{
		for(i=0;i<(COL-1);i++)
			*(output+i) = *(result+i);	// <- double なので %lf
	}
}
