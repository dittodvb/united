// TextuRobotDoc.cpp : CTextuRobotDoc クラスの実装
//

#include "stdafx.h"
#include "TextuRobot.h"

#include "TextuRobotDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTextuRobotDoc

IMPLEMENT_DYNCREATE(CTextuRobotDoc, CDocument)

BEGIN_MESSAGE_MAP(CTextuRobotDoc, CDocument)
END_MESSAGE_MAP()


// CTextuRobotDoc コンストラクション/デストラクション

CTextuRobotDoc::CTextuRobotDoc()
{
	// TODO: この位置に 1 度だけ呼ばれる構築用のコードを追加してください。

}

CTextuRobotDoc::~CTextuRobotDoc()
{
}

BOOL CTextuRobotDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: この位置に再初期化処理を追加してください。
	// (SDI ドキュメントはこのドキュメントを再利用します。)

	return TRUE;
}




// CTextuRobotDoc シリアル化

void CTextuRobotDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 格納するコードをここに追加してください。
	}
	else
	{
		// TODO: 読み込むコードをここに追加してください。
	}
}


// CTextuRobotDoc 診断

#ifdef _DEBUG
void CTextuRobotDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTextuRobotDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CTextuRobotDoc コマンド
