/*************************************************************************
 * File :aga10win.h
 * Description :function prototypes and defines for aga10win.cpp
 * Version :1.72002.11.17
 * Author :W.B. Peterson
 * Revisions :
 * Copyright (c) 2002 American Gas Association
 **************************************************************************/
#ifndef _AGA10WIN_H
#define _AGA10WIN_H
	#include <windows.h>
	#include <commdlg.h>
	/* control IDs for windows interface  */
	#define IDC_LSTATUS 20
	#define IDC_XIC1 21
	#define IDC_XIN2 22
	#define IDC_XICO2 23
	#define IDC_XIC2 24
	#define IDC_XIC3 25
	#define IDC_XIH2O 26
	#define IDC_XIH2S 27
	#define IDC_XIH2 28
	#define IDC_XICO 29
	#define IDC_XIO2 30
	#define IDC_XIIC4 31
	#define IDC_XINC4 32
	#define IDC_XIIC5 33
	#define IDC_XINC5 34
	#define IDC_XINC6 35
	#define IDC_XINC7 36
	#define IDC_XINC8 37
	#define IDC_XINC9 38
	#define IDC_XINC10 39
	#define IDC_XIHE 40
	#define IDC_XIAR 41
	#define IDC_PB 42
	#define IDC_TB 43
	#define IDC_PF 44
	#define IDC_TF 45
	#define IDC_MRX 46
	#define IDC_ZB 47
	#define IDC_ZF 48
	#define IDC_FPV 49
	#define IDC_DB 50
	#define IDC_DF 51
	#define IDC_RHOB 52
	#define IDC_RHOF 53
	#define IDC_RD_IDEAL 54
	#define IDC_RD_REAL 55
	#define IDC_HO 56
	#define IDC_H 57
	#define IDC_S 58
	#define IDC_CPI 59
	#define IDC_CP 60
	#define IDC_CV 61
	#define IDC_K 62
	#define IDC_KAPPA 63
	#define IDC_SOS 64
	#define IDC_CSTAR 65
	#define IDC_PB_U 66
	#define IDC_TB_U 67
	#define IDC_PF_U 68
	#define IDC_TF_U 69
	#define IDC_SOS_U 70
	#define IDC_RHOB_U 71
	#define IDC_RHOF_U 72
	#define IDC_ENTHALPY_U 73
	#define IDC_ENTROPY_U 74
	#define IDC_TOTAL 75
	#define IDC_CLEAR 76
	#define IDC_NORMALIZE 77
	#define KILOPASCAL 78
	#define MEGAPASCAL 79
	#define PSI 80
	#define KELVIN 81
	#define CELSIUS 82
	#define RANKINE 83
	#define FAHRENHEIT 84
	#define KGPERCUBICMETRE 85
	#define LBMPERCUBICFOOT 86
	#define METREPERSECOND 87
	#define FOOTPERSECOND 88
	#define KJPERKG 89
	#define BTUPERLBM 90
	#define KJPERKGK 91
	#define BTUPERLBMF 92
	#define CM_FILEOPEN 93
	#define CM_FILESAVE 94
	#define CM_FILESAVEAS 95
	#define CM_HELPABOUT 96
	#define IDR_MENU1 97
	#define IDC_STATIC (-1)
	/* buffer sizes */
	#define FIELD40 40
	#define FIELD30 30
	/* function prototypes */
	LRESULT CALLBACK WndProc (HWND, UINT, WPARAM, LPARAM) ;
	void PressureDlgHelp(HWND) ;
	void TemperatureDlgHelp(HWND) ;
	void DensityDlgHelp(HWND) ;
	void SOSDlgHelp(HWND) ;
	void EnthalpyDlgHelp(HWND) ;
	void EntropyDlgHelp(HWND) ;
	void FileInitialize (HWND) ;
	BOOL FileOpenDlg (HWND, PSTR, PSTR) ;
	BOOL FileSaveDlg (HWND, PSTR, PSTR) ;
#endif