// FEV_accessDlg.h : header file
//
#include "gtComPort.h"
#if !defined(AFX_FEV_ACCESSDLG_H__42363DE0_B614_45B9_8992_B3992581480C__INCLUDED_)
#define AFX_FEV_ACCESSDLG_H__42363DE0_B614_45B9_8992_B3992581480C__INCLUDED_

#include <math.h>
#include "gtComPort.h"
#include "IDriver.h"	// Added by ClassView
#include "./canlib/lawicel_can.h"

typedef struct TXSTRUCT {
	bool bRun;
	char szSpeed[ 64 ];
	unsigned long flags;
	char szDevice[ 64 ];
	char log[ 32000 ];
} txstruct;


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#ifndef __AFXWIN_H__		
	#error include 'stdafx.h' before including this file for PCH
#endif
#include "resource.h"		// main symbols
#define TORQUECONSTANT 2.73
#define TIMEFOREPB 40 //Time duration for control EPB Motor
#define TIMEFORLP 38 //Time duration for control EPB Motor
#define SAVEBUFFERSIZE 5000000 // saving buffer 
#define RADIUS 0.27
#define TREAD 1.5

#define STX 0x02
#define ETX 0x03

//#define SAVEBUFFERSIZE 5000000 //5mb

/////////////////////////////////////////////////////////////////////////////
// CFEV_accessDlg dialog
class CFEV_accessDlg : public CDialog
{
// Construction
public:
	int m_nCounter_Td;
	bool m_bTDTR;
	bool m_bTDTL;
	void Kalman_ay();
	void Kalman_vx();
	float m_dblOffset;
	float Mz;
	long m_nCounter_pre;
	float m_dblTorqueInput_RL;
	float m_dblTorqueInput_RR;
	void RearTorqueControl();
	UINT m_nCounterBMS;
	DWORD m_nSteeringAngle;
	void procReceivedPacketBMS();
	void procReceivedPacket();
	float m_dblAccel[3];
	float m_dblGyro[3];
	float m_dblMag[3];
	int m_nCounterData;
	void OnConnectIMU();
	void UpdateSpeed(int nCounter);
	int m_nCounterMove;
	bool m_bEviMovePre;
	bool m_bEviMove;
	void SetParkingMode(char cMode);
	byte m_bParkingModePre;
	byte m_bParkingMode;
	bool m_bTriggerDataSaving;
	BOOL PrepareGUI();
	void DisplayCarOnOff(bool bTrigger);
	bool EMpre;
	bool EM;
	bool m_bStatusFrontLightpre;
	bool m_bStatusFrontLight;
	bool m_bStatusLeftTurn;
	bool m_bStatusRightTurn;
	bool m_bStatusLeftTurnpre;
	bool m_bStatusRightTurnpre;
	void StartDrive();
	UINT m_nCounterGUI;
	bool m_bStatusBDU;
	bool m_bStatusBDUpre;
	void ShowSOC(unsigned int nSignal);
	void DisplayTorque();
	void DisplayDistance(int nDistance);
	void DisplayTurnSignal(int nOnOff);
	void DisplayPRND(char cPRND);
	void DisplayVelocity(CString strSpeed);
	void OnBUTTONAuto();
	void OnConnect();
	void OnConnect2560();
	int m_nCounter;
	CBitmap m_bmpShow;
	void SetFrontLight(BOOL bTrigger);
	void OnScreen();
	void ShowImage(CxImage *pImage);
	HBITMAP m_Bitmap;
	CxImage m_Image;
	CxImage m_Image_Unit;
	CxImage	m_ProcessedImage;
	CxImage	m_Image_CarOn;
	CxImage	m_Image_CarOff;
	CxImage	m_Image_TurnLeft;
	CxImage	m_Image_TurnRight;
	CxImage	m_Image_Emergency;
	CxImage	m_Image_OffTurn;
	CxImage m_Image_P;
	CxImage m_Image_R;
	CxImage m_Image_N;
	CxImage m_Image_D;
	CxImage	m_Image_FrontLightOn;
	CxImage	m_Image_FrontLightOff;
	CxImage m_Image_Base;
	CxImage	m_Image_OffVelo;
	CxImage	m_Image_Torque[13];
//	CxImage	m_ProcessedImage;
	RGBQUAD col_White;
	RGBQUAD col_Black;
	BOOL SetGUI();
	float m_dblAlpha;
	CString m_strTimeData;
	unsigned int m_nDataCounter;
	void OnDataSave();
	BOOL m_bTriggerLP;
	BOOL m_bLPLon;
	BOOL m_bLPRon;
	BOOL m_bLPLoff;
	BOOL m_bLPRoff;
	BYTE m_bStatusLockingPin;
	BOOL m_bReqLPrelease;
	void ReleaseLP();
	void StopLP();
	void StartEPBRelease();
	void StopEPB();
	void StartEPBLock();
	BOOL m_bMoving_LockinPin;
	BOOL m_bMoving_EPB;
	BOOL m_bLimitEPB;
	BOOL m_bLimitLPR;
	BOOL m_bLimitLPL;
	unsigned int m_nCounterEPB;
	void SetEPB(BOOL bEnable);
	BOOL m_bBrakeOn;
	BOOL bStatusDriveMode;
	void DoDataProcess();
	BOOL m_bTrigger;
	void CalcSOC();
	int m_nSOC;

	void DrivingDataSaving(BOOL bSaveTrigger);
	void SetTorqueMode();
	void CheckCurrent();
	void CheckSpeed();
	void CheckVoltage();
	void SetTorque();
	float APS(float dblPedalDisplacement);
	void SetAmpStatus(BOOL bEnable);
	void OnMCUDisconnect() ;
	BOOL m_bBrakeStatus;
	BOOL m_bStatusCAN;
	BOOL m_bCarOn;


	unsigned int m_nVbus;
	float m_dblSpeed_kph;
	float m_dblSpeed_RPM;
	float m_dblSpeed_FL;
	float m_dblSpeed_FR;
	float m_dblSpeed_RL;
	float m_dblSpeed_RR;
	float m_dblCurrentFL;
	float m_dblCurrentFR;
	float m_dblCurrentRL;
	float m_dblCurrentRR;
	float m_dblTorqueInput;  //from aps
	unsigned int m_nDisplacement;
    float m_betadot_gamma;
    float m_k;
    float k_refer;
    float k_err;
    float k_lpf;
    float flag_DYC_control;
    float kp_k;
    float ki_k;
    float k_sum_lmt;
    float Interrupt_Tsmp; //30Hz
    float k_sum_val;

	SCommunicationInfo m_SCommInfoFL;
	SCommunicationInfo m_SCommInfoFR;
	SCommunicationInfo m_SCommInfoRL;
	SCommunicationInfo m_SCommInfoRR;
	CFile ffile;
	IDriver *m_pDriverFL;
	IDriver *m_pDriverFR;
	IDriver *m_pDriverRL;
	IDriver *m_pDriverRR;


	int m_nFileCount;

	char *m_sTempSaveBuffer;
	
	unsigned char PRND;
	unsigned char PRNDpre;


	BYTE m_bMultySW;
	BOOL m_bLockingSW_pressed;
	unsigned int m_nCounter_LockingPin;
	DCB dcb;
	void movemove(DWORD nDisplacement);
	int				m_nPacketsize_2560;
	int				m_nRx_Index_2560;
	unsigned char	m_nReceivedBytes_2560[10000];
	unsigned int	m_nReceiveCounter_2560;
	int				m_nPacketsize_ADK;
	int				m_nRx_Index_ADK;
	unsigned char	m_nReceivedBytes_ADK[10000];

	int				m_nComportNumber_IMU;
	unsigned char	m_nReceivedBytes_IMU[10000];
	int				m_nPacketsize_IMU;
	int				m_nRx_Index_IMU;

	unsigned char	m_nReceivedBytes_BMS[10000];
	int				m_nPacketsize_BMS;
	int				m_nRx_Index_BMS;

	CString			m_strReceive_Lock;
	unsigned int	m_nReceiveCounter_ADK;
	BYTE			m_bReceiveByte_ADK[3];
	BYTE			m_bStatusFold;
	BYTE			m_bStatus2560;
	void OnLockingPin(BOOL bEnable);
	BYTE			m_bStatusVCU;
	CFile			File;
	BOOL			m_bSaveTriger;
	float			m_dblTorqueOut_FL;
	float			m_dblTorqueOut_FR;
	float			m_dblTorqueOut_RL;
	float			m_dblTorqueOut_RR;
	float			m_dblV_bus;
	float			m_dblVelocity_FL;
	float			m_dblVelocity_FR;
	float			m_dblVelocity_RL;
	float			m_dblVelocity_RR;
	float			m_Cf;
	float			m_Cr;
	float			m_lf;
	float			m_lr;
	float			m_lp;
	float			m_Inertia;
	float			m_mass;
	float			m_beta;
	float			m_gamma;
	float			m_vx;

	float			m_vc;
	float			A1;
	float			A2;
	float			A3;
	float			B1;
	float			B2;
	float			B3;

	float			Aay;
	float			Hay;
	float			Qay;
	float			Ray;
	float			Xay;
	float			Pay;
	float			Ppay;
	float			Xpay;
	float			Kay;
	bool			FRay;

	float			Avx;
	float			Hvx;
	float			Qvx;
	float			Rvx;
	float			Xvx;
	float			Pvx;
	float			Ppvx;
	float			Xpvx;
	float			Kvx;
	bool			FRvx;

	float			m_SteeringAngle;
	CString			m_strGetData;
	



	CgtComPort		Comport;
	CgtComPort		Comport_2560;
	CgtComPort		Comport_IMU;
	CgtComPort		BMS;
//	CgtComPort Comport_LockingPin;

// Steer
	
	bool SteergetDataValues( CANMsg *pMsg );

	void writeDataToDialog( CANMsg *pMsg );

	unsigned long getDataValue( const char *szData );

	void msgToStatusList( CANMsg *pMsg, bool bDirOut=true );

	CString	m_DriverID;

	CString	m_Baudrate;
	CString m_Data0;
	CString m_Data1;
	CString m_Data2;
	CString m_Data3;
	CString m_Data4;
	CString m_Data5;
	CString m_Data6;
	CString m_Data7;

	CFEV_accessDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CFEV_accessDlg)
	enum { IDD = IDD_FEV_ACCESS_DIALOG };
	CButton	m_ctrlCheckRTR;
	CButton	m_ctrlExtended;
	CButton	m_ctrBtnOpen;
	CStatic	m_ctrlLoadedImage;
	int		m_nComPortNumber_ADK;
	CString	m_EDITshow;
	int		m_nComportNumber_2560;
	int		m_nComPortNumber_LockingPin;
	CString	m_strLPL;
	CString	m_strLPR;
	int		m_nPedalDisplacement;
	CString	m_strPRND;
	CString	m_strCarOn;
	CString	m_strBDU;
	CString	m_strEPB;
	CString	m_strUnfoldreq;
	CString	m_strFoldreq;
	CString	m_strUnfolding;
	CString	m_strFolding;
	CString	m_strFolded;
	CString	m_strLandingGearMoving;
	CString	m_strLandingGearPos;
	CString	m_strTurnL;
	CString	m_strTurnR;
	CString	m_strHeadLight;
	CString	m_strESW;
	CString	m_strDoors;
	CString	m_strBrake;
	CString	m_strLPRoff;
	CString	m_strLPLoff;
	BOOL	m_checkNoFetch;
	CString	m_EditStatus;
	CString	m_receivedFrames;
	int		m_nComport_BMS;
	CString	m_strCurrent_Bus;
	CString	m_strMaxVoltage;
	float	m_dblMinVoltage;
	float	m_dblMaxVoltage;
	float	m_dblBusCurrent;
	UINT	m_nTemp;
	UINT	m_nBusVoltage;
	float	m_dblIdFl;
	float	m_dblIdFr;
	float	m_dblIdRl;
	float	m_dblIdRr;
	short	m_nSpeedFl;
	short	m_nSpeedRl;
	short	m_nSpeedRr;
	double	m_dblAx;
	double	m_dblAy;
	double	m_dblAz;
	double	m_dblBx;
	double	m_dblBy;
	double	m_dblBz;
	double	m_dblWx;
	double	m_dblWy;
	double	m_dblWz;
	CString	m_strPRNDtoshow;
	CString	m_strTorqueInputtoshow;
	CString	m_strBDUtoshow;
	CString	m_strBMSwatchdog;
	short	m_nSpeedFr;
	double	m_dblTireRadius;
	CString	m_strSpeedtoshow;
	CString	m_strPD;
	CString	m_DYC_Betadotgamma;
	CString	m_DYC_K;
	CString	m_DYC_Mz;
	CString	m_DYC_RefK;
	CString	m_DYC_Tin_RL;
	CString	m_DYC_Tin_RR;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFEV_accessDlg)
	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Statistics
	long m_cntSentFrames;
	long m_cntReceivedFrames;

	// Flag for open channel
	bool m_bOpen;

	// Handle for driver
	CANHANDLE m_drvHandle;
	HANDLE CreateWaitableTimer(LPSECURITY_ATTRIBUTES lpTimerAttributes,BOOL bManualReset, LPCTSTR lpTimerName);
	BOOL SetWaitableTimer(HANDLE hTimer, const LARGE_INTEGER *pDueTime, LONG lPeriod, PTIMERAPCROUTINE pfnCompletionRoutine, 	LPVOID lpArgToCompletionRoutine, BOOL fResume); 
	BOOL CancelWaitableTimer(HANDLE hTimer); 
	// Driver object
	//ChannelObj m_channelObj;


	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CFEV_accessDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnBUTTONSteerOPEN();
	afx_msg void OnButtonBmsopen();
	afx_msg void OnButtonTireRadius();
	afx_msg void OnButtonTest();
	afx_msg void OnButtonDycon();
	afx_msg void OnButtonDycoff();
	afx_msg void OnButtonRo();
	afx_msg void OnBUTTONDisturbanceL();
	afx_msg void OnBUTTONDisturbanceR();
	//}}AFX_MSG

	afx_msg LRESULT OnCommNotify(WPARAM, LPARAM);

	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FEV_ACCESSDLG_H__42363DE0_B614_45B9_8992_B3992581480C__INCLUDED_)
