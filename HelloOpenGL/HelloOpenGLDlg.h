
// HelloOpenGLDlg.h : header file
//

#pragma once


// CHelloOpenGLDlg dialog
class CHelloOpenGLDlg : public CDialogEx
{
// Construction
public:
	CHelloOpenGLDlg(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_HELLOOPENGL_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
private:
	BOOL InitializeOpenGL();
	void DestroyOpenGL();
	void RenderScene();
	byte nRedColor;
public:
	afx_msg void OnClose();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};
