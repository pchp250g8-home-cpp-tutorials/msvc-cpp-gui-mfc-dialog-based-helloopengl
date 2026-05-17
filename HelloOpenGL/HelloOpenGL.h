
// HelloOpenGL.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols

// CHelloOpenGLApp:
// See HelloOpenGL.cpp for the implementation of this class
//

class CHelloOpenGLApp : public CWinApp
{
public:
	CHelloOpenGLApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
	virtual BOOL OnIdle(LONG lCount);
};

extern CHelloOpenGLApp theApp;
