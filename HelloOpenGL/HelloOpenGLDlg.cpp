
// HelloOpenGLDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "HelloOpenGL.h"
#include "HelloOpenGLDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CHelloOpenGLDlg dialog

HDC hOpenGLDC;

CHelloOpenGLDlg::CHelloOpenGLDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_HELLOOPENGL_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	nRedColor = 0;
}

void CHelloOpenGLDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CHelloOpenGLDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_CLOSE()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()


// CHelloOpenGLDlg message handlers

BOOL CHelloOpenGLDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	if(!InitializeOpenGL())
	{
		MessageBox(_T("Failed initialize OpenGL"), _T("Error"));
		return FALSE;
	}
	// TODO: Add extra initialization here

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CHelloOpenGLDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		//CDialogEx::OnPaint();
		RenderScene();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CHelloOpenGLDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CHelloOpenGLDlg::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	DestroyOpenGL();
	CDialogEx::OnClose();
}

BOOL CHelloOpenGLDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	return FALSE;
	//return CDialogEx::OnEraseBkgnd(pDC);
}


void CHelloOpenGLDlg::RenderScene()
{
	// TODO: Add your implementation code here.
	float fltRedColor = static_cast<float>(nRedColor) / 255.0f;
	glClearColor(fltRedColor, 0, 0, 0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glClearDepth(1.0f);
	SwapBuffers(hOpenGLDC);
	nRedColor++;
}

BOOL CHelloOpenGLDlg::InitializeOpenGL()
{
	// TODO: Add your implementation code here.
	HGLRC hrc;
	hOpenGLDC = GetDC()->GetSafeHdc();
	PIXELFORMATDESCRIPTOR pfd =
	{
		sizeof(PIXELFORMATDESCRIPTOR), // size of this pfd
		1, // version number
		PFD_DRAW_TO_WINDOW | // support window
		PFD_SUPPORT_OPENGL | // support OpenGL
		PFD_DOUBLEBUFFER, // double buffered
		PFD_TYPE_RGBA, // RGBA type
		24, // 24-bit color depth
		0, 0, 0, 0, 0, 0, // color bits ignored
		0, // no alpha buffer
		0, // shift bit ignored
		0, // no accumulation buffer
		0, 0, 0, 0, // accum bits ignored
		32, // 32-bit z-buffer
		0, // no stencil buffer
		0, // no auxiliary buffer
		PFD_MAIN_PLANE, // main layer
		0, // reserved
		0, 0, 0 // layer masks ignored
	};
	int pixelformat = ChoosePixelFormat(hOpenGLDC, &pfd);
	if (pixelformat == 0)
	{
		return FALSE;
	}
	if (SetPixelFormat(hOpenGLDC, pixelformat, &pfd) == FALSE)
	{
		return FALSE;
	}
	hrc = wglCreateContext(hOpenGLDC);
	if (hrc == NULL) return FALSE;
	return wglMakeCurrent(hOpenGLDC, hrc);
}

void CHelloOpenGLDlg::DestroyOpenGL()
{
	// TODO: Add your implementation code here.
	HGLRC hrc;
	hrc = wglGetCurrentContext();
	wglMakeCurrent(NULL, NULL);
	if (hrc != NULL)
		wglDeleteContext(hrc);
	DeleteDC(hOpenGLDC);
}

