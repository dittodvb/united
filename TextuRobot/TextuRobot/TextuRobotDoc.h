// TextuRobotDoc.h : CTextuRobotDoc クラスのインターフェイス
//


#pragma once


class CTextuRobotDoc : public CDocument
{
protected: // シリアル化からのみ作成します。
	CTextuRobotDoc();
	DECLARE_DYNCREATE(CTextuRobotDoc)

// 属性
public:

// 操作
public:

// オーバーライド
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// 実装
public:
	virtual ~CTextuRobotDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 生成された、メッセージ割り当て関数
protected:
	DECLARE_MESSAGE_MAP()
};


