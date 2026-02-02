// FEV_accessDlg.cpp : implementation file
//

#include "stdafx.h"
#include "FEV_access.h"
#include "FEV_accessDlg.h"
#include <windows.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFEV_accessDlg dialog

CFEV_accessDlg::CFEV_accessDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFEV_accessDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFEV_accessDlg)
	m_checkNoFetch = FALSE;
	m_EditStatus = _T("");
	m_receivedFrames = _T("");
	m_nComport_BMS = 8;
	m_strCurrent_Bus = _T("");
	m_strMaxVoltage = _T("");
	m_dblMinVoltage = 0.0f;
	m_dblMaxVoltage = 0.0f;
	m_dblBusCurrent = 0.0f;
	m_nTemp = 0;
	m_nBusVoltage = 0;
	m_dblIdFl = 0.0f;
	m_dblIdFr = 0.0f;
	m_dblIdRl = 0.0f;
	m_dblIdRr = 0.0f;
	m_nSpeedFl = 0;
	m_nSpeedRl = 0;
	m_nSpeedRr = 0;
	m_dblAx = 0.0;
	m_dblAy = 0.0;
	m_dblAz = 0.0;
	m_dblBx = 0.0;
	m_dblBy = 0.0;
	m_dblBz = 0.0;
	m_dblWx = 0.0;
	m_dblWy = 0.0;
	m_dblWz = 0.0;
	m_strPRNDtoshow = _T("");
	m_strTorqueInputtoshow = _T("");
	m_strBDUtoshow = _T("");
	m_strBMSwatchdog = _T("");
	m_nSpeedFr = 0;
	m_dblTireRadius = 0.275;//m
	m_strSpeedtoshow = _T("");
	m_strPD = _T("");
	m_DYC_Betadotgamma = _T("");
	m_DYC_K = _T("");
	m_DYC_Mz = _T("");
	m_DYC_RefK = _T("");
	m_nCounterBMS=0;
	m_DYC_Tin_RL = _T("");
	m_DYC_Tin_RR = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	
	m_bOpen = false;

}

void CFEV_accessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFEV_accessDlg)
	DDX_Control(pDX, IDC_CHECK_RTR, m_ctrlCheckRTR);
	DDX_Control(pDX, IDC_CHECK_EXTENDED, m_ctrlExtended);
	DDX_Control(pDX, IDC_BUTTON_SteerOPEN, m_ctrBtnOpen);
	DDX_Control(pDX, IDC_STATIC_Show, m_ctrlLoadedImage);
	DDX_Check(pDX, IDC_CHECK_NOFETCH, m_checkNoFetch);
	DDX_Text(pDX, IDC_EDIT_Show, m_EditStatus);
	DDX_Text(pDX, IDC_STATIC_RECEIVE_COUNT, m_receivedFrames);
	DDX_Text(pDX, IDC_EDIT_COMPORTNUM_BMS, m_nComport_BMS);
	DDX_Text(pDX, IDC_STATIC_MAXV, m_strMaxVoltage);
	DDX_Text(pDX, IDC_EDIT_MINVOLTAGE, m_dblMinVoltage);
	DDX_Text(pDX, IDC_EDIT_MAX_VOLTAGE, m_dblMaxVoltage);
	DDX_Text(pDX, IDC_EDIT_CURRENT, m_dblBusCurrent);
	DDX_Text(pDX, IDC_EDIT_TEMP, m_nTemp);
	DDX_Text(pDX, IDC_EDIT_VOLTAGE, m_nBusVoltage);
	DDX_Text(pDX, IDC_EDIT_ID_FL, m_dblIdFl);
	DDX_Text(pDX, IDC_EDIT_ID_FR, m_dblIdFr);
	DDX_Text(pDX, IDC_EDIT_ID_RL, m_dblIdRl);
	DDX_Text(pDX, IDC_EDIT_ID_RR, m_dblIdRr);
	DDX_Text(pDX, IDC_EDIT_SPEED_FL, m_nSpeedFl);
	DDX_Text(pDX, IDC_EDIT_SPEED_RL, m_nSpeedRl);
	DDX_Text(pDX, IDC_EDIT_SPEED_RR, m_nSpeedRr);
	DDX_Text(pDX, IDC_EDIT_IMU_AX, m_dblAx);
	DDX_Text(pDX, IDC_EDIT_IMU_AY, m_dblAy);
	DDX_Text(pDX, IDC_EDIT_IMU_AZ, m_dblAz);
	DDX_Text(pDX, IDC_EDIT_IMU_BX, m_dblBx);
	DDX_Text(pDX, IDC_EDIT_IMU_BY, m_dblBy);
	DDX_Text(pDX, IDC_EDIT_IMU_BZ, m_dblBz);
	DDX_Text(pDX, IDC_EDIT_IMU_WX, m_dblWx);
	DDX_Text(pDX, IDC_EDIT_IMU_WY, m_dblWy);
	DDX_Text(pDX, IDC_EDIT_IMU_WZ, m_dblWz);
	DDX_Text(pDX, IDC_STATIC_PRND, m_strPRNDtoshow);
	DDX_Text(pDX, IDC_STATIC_TorqueInput, m_strTorqueInputtoshow);
	DDX_Text(pDX, IDC_STATIC_BDUstatus, m_strBDUtoshow);
	DDX_Text(pDX, IDC_STATIC_WATCHDOG, m_strBMSwatchdog);
	DDX_Text(pDX, IDC_EDIT_SPEED_FR, m_nSpeedFr);
	DDX_Text(pDX, IDC_EDIT_Tire, m_dblTireRadius);
	DDX_Text(pDX, IDC_EDIT_Speedkph, m_strSpeedtoshow);
	DDX_Text(pDX, IDC_STATIC_PD, m_strPD);
	DDX_Text(pDX, IDC_STATIC_DYC_Betadot_gamma, m_DYC_Betadotgamma);
	DDX_Text(pDX, IDC_STATIC_DYC_K, m_DYC_K);
	DDX_Text(pDX, IDC_STATIC_DYC_Mz, m_DYC_Mz);
	DDX_Text(pDX, IDC_STATIC_DYC_RefK, m_DYC_RefK);
	DDX_Text(pDX, IDC_STATIC_DYC_Tin_RL, m_DYC_Tin_RL);
	DDX_Text(pDX, IDC_STATIC_DYC_Tin_RR, m_DYC_Tin_RR);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CFEV_accessDlg, CDialog)
	//{{AFX_MSG_MAP(CFEV_accessDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_WM_RBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_BUTTON_SteerOPEN, OnBUTTONSteerOPEN)
	ON_BN_CLICKED(IDC_BUTTON_BMSOPEN, OnButtonBmsopen)
	ON_BN_CLICKED(IDC_BUTTON, OnButtonTireRadius)
	ON_BN_CLICKED(IDC_BUTTON1, OnButtonTest)
	ON_BN_CLICKED(IDC_BUTTON_DYCON, OnButtonDycon)
	ON_BN_CLICKED(IDC_BUTTON_DYCOFF, OnButtonDycoff)
	ON_BN_CLICKED(IDC_BUTTON_RO, OnButtonRo)
	ON_BN_CLICKED(IDC_BUTTON_DisturbanceL, OnBUTTONDisturbanceL)
	ON_BN_CLICKED(IDC_BUTTON_DisturbanceR, OnBUTTONDisturbanceR)
	//}}AFX_MSG_MAP
	
	ON_MESSAGE(WM_COMM_NOTIFY, OnCommNotify)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFEV_accessDlg message handlers

BOOL CFEV_accessDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
	// TODO: Add extra initialization here
	m_nCounterMove=				0;
	m_bEviMovePre=				FALSE;
	m_bEviMove=					FALSE;
	m_nComPortNumber_ADK =		6;
	m_nComportNumber_2560 =		4;
	m_nComportNumber_IMU=		7;
	m_nPedalDisplacement=		0;	
	m_nReceiveCounter_ADK=		0;
	m_nReceiveCounter_2560=		0;
	m_nCounterData=				0;
	m_bParkingMode=				'z';
	m_bParkingModePre=			'z';
	m_nCounter=					0;
	m_nCounter_pre=				0;
	//m_nDataCounter=				0;
	m_bSaveTriger=				FALSE;
	m_nFileCount=				0;
	m_dblTorqueInput=			0;
	m_dblTorqueInput_RR=			0;
	m_dblTorqueInput_RL=			0;
	m_dblOffset=0;
//	m_bStatusVCU=0x10;
//	m_bStatusVCU=m_bStatusVCU|0x08;	
	m_dblAlpha=					(float)0.95;
	m_bStatusLockingPin=		0x00;
	m_bMultySW=					0x00;
	m_bStatusFold=				0x00;
	bStatusDriveMode=			0;
	m_nRx_Index_2560=			0;
	m_nRx_Index_IMU=			0;
	m_nRx_Index_BMS=			0;
	m_nPacketsize_2560=			4;
	m_bLPLon=					0;
	m_bLPRon=					0;
	m_bLPLoff=					0;
	m_bLPRoff=					0;
	m_dblCurrentFL=				0;
	m_dblCurrentFR=				0;
	m_dblCurrentRR=				0;
	m_dblCurrentRL=				0;
	m_nCounterGUI=				0;
	m_nRx_Index_ADK=			0;
	m_nPacketsize_ADK=			3;
	m_bTrigger=					0;
	m_bStatusCAN=				0;
	m_bMoving_EPB=				0;
	m_bMoving_LockinPin=		0;
	PRND=						'P';
	PRNDpre=					'K';
	m_bLimitEPB=				0;
	m_bLimitLPR=				0;
	m_bLimitLPL=				0;
	m_nCounterEPB=				0;
	m_bReqLPrelease=			0;
	m_dblSpeed_RPM=				0;
	m_bTriggerDataSaving=		0;
	m_bStatusBDUpre=			0;
	m_bStatusBDU=				0;
	m_bStatusFrontLightpre=		0;
	m_bStatusFrontLight=		0;
	m_bStatusLeftTurn=			0;
	m_bStatusRightTurn=			0;
	m_bStatusLeftTurnpre=		0;
	m_bStatusRightTurnpre=		0;
	m_nVbus=					0;
	m_dblSpeed_kph=				0;
	m_dblSpeed_FL=				0;
	m_dblSpeed_FR=				0;
	m_dblSpeed_RL=				0;
	m_dblSpeed_RR=				0;
	m_bCarOn=					0;
	m_bStatusCAN=				0;
	m_pDriverFL=				NULL;
	m_pDriverFR=				NULL;
	m_pDriverRL=				NULL;
	m_pDriverRR=				NULL;
	m_sTempSaveBuffer=			new char[SAVEBUFFERSIZE];
	m_nPacketsize_IMU=			25;
	m_nPacketsize_BMS=			37;
	m_DriverID=  _T("");
	m_Baudrate.Format("500");
	m_SteeringAngle=0;
	m_Cf=30000;
	m_Cr=32000;
	m_lf=1; 
	m_lr=1.1;
	m_lp=0.75;
	m_Inertia=550; 
	m_mass=710; 
/*%% initiailize u = 1, t = [0, t_max]*/
	m_beta=0;
	m_gamma=0;
	m_vx=0;
	m_vc=15;
//////////////////////////////////////// 런지쿠타 파라미터
	A1=-2*(m_Cf+m_Cr)/(m_mass*m_vc);
	A2=(-1-2*(m_lf*m_Cf-m_lr*m_Cr)/(m_mass*m_vc*m_vc));
	A3=(2*m_Cf)/(m_mass*m_vc);
	B1= -2*(m_lf*m_Cf-m_lr*m_Cr)/m_Inertia;
	B2= -2*(m_lf*m_lf*m_Cf+m_lr*m_lr*m_Cr)/(m_Inertia*m_vc);
	B3= (2*m_lf*m_Cf)/(m_Inertia);
///////////////////////////////////////////////////////////////
	m_betadot_gamma=0;
	m_k=0;
	k_refer=0;
	 m_bTDTR=0;
	 m_bTDTL=0;
	k_err = 0;
	k_lpf = 0;
	flag_DYC_control=0;
	kp_k=2000;
	ki_k=0;
	k_sum_lmt=60;
	Interrupt_Tsmp=1/30; //30Hz
	k_sum_val=0;
	Mz=0;
	memset(m_sTempSaveBuffer, '\0', SAVEBUFFERSIZE);
	/*
//	OnBUTTONAuto();
	PrepareGUI();
//	OnConnect();
	OnBUTTONSteerOPEN();
//	OnButtonBmsopen();
	OnConnect2560();
	OnConnectIMU();
	*/
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CFEV_accessDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CFEV_accessDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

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
		CDialog::OnPaint();
	}
	OnScreen();
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CFEV_accessDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

LRESULT CFEV_accessDlg::OnCommNotify(WPARAM wParam, LPARAM lParam)
{
	int nPort = lParam;
	if(nPort==m_nComPortNumber_ADK){							//Arduino ADK? ??? ?????
/*
		int  i, nRx_size,nDelete;
		BYTE bReceiveADK[1000]; // ??? ??? ??
		nRx_size = Comport.getReceivedByteSize();
		Comport.receiveBytes(bReceiveADK,nRx_size); 

		//BYTE bReceiveADK;
		//mport.receiveByte(bReceiveADK); 
				m_nReceiveCounter_ADK=0;								//Watchdog for ADK		
		Comport.sendByte('s');
*/
		/*
		for( i = 0 ; i < nRx_size ; i++)
			m_nReceivedBytes_ADK[m_nRx_Index_ADK++] = bReceiveADK[i];
		while( m_nRx_Index_ADK >= m_nPacketsize_ADK)
		{
			if( (m_nReceivedBytes_ADK[0])==0xff)
			{
				m_bMultySW=bReceiveADK[1];
				if(PRND=='P')
				if(m_bParkingMode!=m_bParkingModePre)
				{
					SetParkingMode(m_bParkingMode);
					m_bParkingModePre=m_bParkingMode;
				}
				m_nReceiveCounter_ADK=0; //Reset the watchdog counter for monitoring the connection  between ADK and VCU.		
				Comport.sendByte('s');
				for( i = m_nPacketsize_ADK ; i < m_nRx_Index_ADK ; i++ )
					m_nReceivedBytes_ADK[i - m_nPacketsize_ADK] = m_nReceivedBytes_ADK[i];
				m_nRx_Index_ADK -= m_nPacketsize_ADK;
			}else
			{
				for( nDelete = 1 ; !(m_nReceivedBytes_ADK[nDelete] == 0xff) && nDelete < m_nRx_Index_ADK ; nDelete++ );
				if( nDelete == m_nRx_Index_ADK )
				{
					if( m_nReceivedBytes_ADK[nDelete-1] == 0xff )
						nDelete--;
				}
				else
					nDelete--;

				for( i = m_nPacketsize_ADK ; i < m_nRx_Index_ADK ; i++ )

					m_nReceivedBytes_ADK[i - m_nPacketsize_ADK] = m_nReceivedBytes_ADK[i];
				m_nRx_Index_ADK -= m_nPacketsize_ADK;
			}
		}
		*/
	}else if(nPort==m_nComportNumber_2560){//Arduino 2560? ??? ?????
		int  i, nRx_size,nDelete;
		BYTE bReceive[1000]; // ??? ??? ??
		nRx_size = Comport_2560.getReceivedByteSize();
		Comport_2560.receiveBytes(bReceive,nRx_size); 
		for( i = 0 ; i < nRx_size ; i++)
			m_nReceivedBytes_2560[m_nRx_Index_2560++] = bReceive[i];
		
		while( m_nRx_Index_2560 >= m_nPacketsize_2560)
		{
					if(m_nReceivedBytes_2560[0]==0xff) //vehicle status ??? ??
					{
							m_bStatus2560=m_nReceivedBytes_2560[1]&0xff;
							m_nPedalDisplacement=(m_nReceivedBytes_2560[2]&0xff); //pedal displacement
							m_bMultySW=(m_nReceivedBytes_2560[3])&0x0f;
							m_bParkingMode=((m_nReceivedBytes_2560[3])>>4)&0x0f;
							
							m_nReceiveCounter_2560=0;
// 							if(m_nCounter==10000){
// 								m_nCounter=0;
// 							}
							for( i = m_nPacketsize_2560 ; i < m_nRx_Index_2560 ; i++ )
								m_nReceivedBytes_2560[i - m_nPacketsize_2560] = m_nReceivedBytes_2560[i];
							m_nRx_Index_2560 -= m_nPacketsize_2560;
					}else
					{
								for( nDelete = 1 ; !(m_nReceivedBytes_2560[nDelete] == 0xff) && nDelete < m_nRx_Index_2560 ; nDelete++ );
								// ?? ?? ????
								if( nDelete == m_nRx_Index_2560 )
								{
									// ??? 0xff?? ???? ? ??
									if( m_nReceivedBytes_2560[nDelete-1] == 0xff )
										nDelete--;
								}
								// ????
								else
									nDelete--;
								//???? ??? ?? ??
								//? ?? ??? ?? ??? ?? ???
								for( i = nDelete ; i < m_nRx_Index_2560 ; i++ )
									m_nReceivedBytes_2560[i - nDelete] = m_nReceivedBytes_2560[i];
								m_nRx_Index_2560 -= nDelete;
			}
		}
	}else if(nPort==m_nComportNumber_IMU){
		int  i, nRx_size,nDelete;
		BYTE bReceive[1000]; // ??? ??? ??
		nRx_size = Comport_IMU.getReceivedByteSize();
		Comport_IMU.receiveBytes( bReceive , nRx_size );

		// 버퍼에 수신 된 값 Append
		for( i = 0 ; i < nRx_size ; i++)
			m_nReceivedBytes_IMU[m_nRx_Index_IMU++] = bReceive[i];
	       // m_nReceivedBytes는 2nd 버퍼이다. 1st 버퍼에 수신된 bytes 를 2nd 버퍼에 저장한다. 이때 1st 버퍼에 수신되는 byte size는 m_nPacketsize보다 작을 수 있어서 2nd 버퍼에 계속 저장을 해둔다. 
		
		
		//만약 m_nReceivedByte에서 저장하고 있는 bytes 의 개수가 m_nPacketsize 보다 크다면 이를 처리해야 한다. 
		while( m_nRx_Index_IMU >= m_nPacketsize_IMU)//현재 m_nRx_Index 는 nRx_size와 같은 값이고 nRx_size는 2nd 버퍼에 수신된 byte의 개수이다. 즉, 발신측에서 보낸 데이터의 개수인 m_nPacketsize 보다 많은 데이터가 있다는 말이므로 패킷을 처리하면 된다. 
		{
			// 처음 값을 확인하면
			if(m_nReceivedBytes_IMU[0] == STX&&m_nReceivedBytes_IMU[24] == ETX&&m_nReceivedBytes_IMU[23] == 0x2c)
			{
				//확실한 패킷이다 싶으면 처리하고 
				procReceivedPacket();
				m_nCounter++;
				//버퍼에서 사용한 부분 삭제
				for( i = m_nPacketsize_IMU ; i < m_nRx_Index_IMU ; i++ )   //현재 m_nRx_Index는 nRx_size이다. 
					m_nReceivedBytes_IMU[i - m_nPacketsize_IMU] = m_nReceivedBytes_IMU[i]; 
				m_nRx_Index_IMU -= m_nPacketsize_IMU; //사용한 패킷사이즈만큼 줄여준다.
			}
			//이놈은 깨진 놈으로 확증 77
			else
			{ 
				//다음번 STX가 나오는 셋을 찾고 
				for( nDelete = 2 ; !(m_nReceivedBytes_IMU[nDelete-1] == STX)  && (nDelete < m_nRx_Index_IMU) ; nDelete++ );

				// 만약 찾지 못했다면
				if( nDelete == m_nRx_Index_IMU )
				{
					// 끝값이 ETX였는지지 확인
					if( m_nReceivedBytes_IMU[nDelete-1] == ETX )
						nDelete--;
				}
				// 찾았다면
				else
					nDelete--;

				//버퍼에서 사용한 부분 삭제
				//이 셋이 나올때 까지 부분은 모두 버려
				for( i = nDelete ; i < m_nRx_Index_IMU ; i++ )
					m_nReceivedBytes_IMU[i - nDelete] = m_nReceivedBytes_IMU[i];
				m_nRx_Index_IMU -= nDelete;
			}
		}
	
	}else if(nPort==m_nComport_BMS){
		int  i, nRx_size,nDelete;
		BYTE bReceive[1000]; // ??? ??? ??
		nRx_size = BMS.getReceivedByteSize();
		BMS.receiveBytes( bReceive , nRx_size );
	
		// 버퍼에 수신 된 값 Append
		for( i = 0 ; i < nRx_size ; i++)
			m_nReceivedBytes_BMS[m_nRx_Index_BMS++] = bReceive[i];
	       // m_nReceivedBytes는 2nd 버퍼이다. 1st 버퍼에 수신된 bytes 를 2nd 버퍼에 저장한다. 이때 1st 버퍼에 수신되는 byte size는 m_nPacketsize보다 작을 수 있어서 2nd 버퍼에 계속 저장을 해둔다. 
		
		
		//만약 m_nReceivedByte에서 저장하고 있는 bytes 의 개수가 m_nPacketsize 보다 크다면 이를 처리해야 한다. 
		while( m_nRx_Index_BMS >= m_nPacketsize_BMS)//현재 m_nRx_Index 는 nRx_size와 같은 값이고 nRx_size는 2nd 버퍼에 수신된 byte의 개수이다. 즉, 발신측에서 보낸 데이터의 개수인 m_nPacketsize 보다 많은 데이터가 있다는 말이므로 패킷을 처리하면 된다. 
		{
			// 처음 값을 확인하면   
			if(m_nReceivedBytes_BMS[0] == 0x01 && m_nReceivedBytes_BMS[1] == 0x04&& m_nReceivedBytes_BMS[2] == 0x20)
			{
				//확실한 패킷이다 싶으면 처리하고 
				procReceivedPacketBMS();
				//버퍼에서 사용한 부분 삭제
				for( i = m_nPacketsize_BMS ; i < m_nRx_Index_BMS ; i++ )   //현재 m_nRx_Index는 nRx_size이다. 
					m_nReceivedBytes_BMS[i - m_nPacketsize_BMS] = m_nReceivedBytes_BMS[i]; 
				m_nRx_Index_BMS -= m_nPacketsize_BMS; //사용한 패킷사이즈만큼 줄여준다.
			}
			//이놈은 깨진 놈으로 확증 77
			else
			{ 
				//다음번 STX가 나오는 셋을 찾고 
				for( nDelete = 2 ; !(m_nReceivedBytes_BMS[nDelete-1] == 0x01)  && (nDelete < m_nRx_Index_BMS) ; nDelete++ );

				// 만약 찾지 못했다면
				if( nDelete == m_nRx_Index_BMS )
				{
					// 끝값이 ETX였는지지 확인
					if( m_nReceivedBytes_BMS[nDelete-3] ==0x01)
						nDelete--;
				}
				// 찾았다면
				else
					nDelete--;
				//버퍼에서 사용한 부분 삭제
				//이 셋이 나올때 까지 부분은 모두 버려
				for( i = nDelete ; i < m_nRx_Index_BMS ; i++ )
					m_nReceivedBytes_BMS[i - nDelete] = m_nReceivedBytes_BMS[i];
				m_nRx_Index_BMS -= nDelete;
			}
		}		

	}
	return 1;
}

void CFEV_accessDlg::OnConnect() 
{
	// TODO: Add your control notification handler code here
	dcb.BaudRate = CBR_9600;	
	dcb.ByteSize=8;
	dcb.Parity=NOPARITY;
	dcb.StopBits=ONESTOPBIT;
	dcb.fNull=FALSE;
	dcb.fBinary=TRUE;
	//UpdateData(TRUE);
	if( TRUE != Comport.openPort( m_nComPortNumber_ADK, &dcb, this ))
	{
		//CString str2show="ADK does not respond!";
		//CClientDC dc(this);
		//m_Image.DrawString(dc.GetSafeHdc(), 10,15, str2show, col_White, "굴림",15, 400,0,0,1);
		//ShowImage(&m_Image);
	}else{
		//CString str2show="ADK does not respond!";
		//CClientDC dc(this);
		//m_Image.DrawString(dc.GetSafeHdc(), 10,15, str2show, col_Black, "굴림",15, 400,0,0,1);
		//ShowImage(&m_Image);
		Comport.sendByte('s');
	}
}

void CFEV_accessDlg::OnConnect2560() 
{
	// TODO: Add your control notification handler code here
	//dateData(TRUE); //m_port.openPort( 1, &dcb, this ); here
	dcb.BaudRate = CBR_9600;
	dcb.ByteSize=8;
	dcb.Parity=NOPARITY;
	dcb.StopBits=ONESTOPBIT;
	dcb.fNull=FALSE;
	dcb.fBinary=TRUE;
	//CString str2show="2560 does not respond!";
	//CClientDC dc(this);
	if( TRUE != Comport_2560.openPort( m_nComportNumber_2560, &dcb, this )) 
	{
		//m_Image.DrawString(dc.GetSafeHdc(), 10,30, str2show, col_White, "굴림",15, 400,0,0,1);
		//ShowImage(&m_Image);
	}else{	
		//m_Image.DrawString(dc.GetSafeHdc(), 10,30, str2show, col_Black, "굴림",15, 400,0,0,1);
		//ShowImage(&m_Image);
		Comport_2560.sendByte('s');
	}
	SetTimer(1,10,NULL);
	SetTimer(2,500,NULL);
	
/*
	if( TRUE != Comport_2560.openPort(m_nComportNumber_2560, this, baudrate, bytesize, parity, stopbits) )
		MessageBox("??? ??? ? ? ????.");
	else;
*/	
}

//HANDLE CreateWaitableTimer(LPSECURITY_ATTRIBUTES lpTimerAttributes, 	BOOL bManualReset, LPCTSTR lpTimerName);


BOOL CFEV_accessDlg::DestroyWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
		
	// TODO: Add your message handler code here
	if(TRUE == CgtComPort::checkPort(m_nComportNumber_2560))
		Comport_2560.closePort();

	if(TRUE == CgtComPort::checkPort(m_nComPortNumber_ADK))
		Comport.closePort();	
		
	return CDialog::DestroyWindow();
}


///////////////////////////////////////////////////////////////////////////////////////
//																					 //
//	///////////////////////////////////////////////////////////////////////////////	 //
//	////////////////    /////    //////////     ///////////    //////    //////////	 //
//	////////////////  /  ///  /  ////////   ///   //////////  ////////  ///////////	 //
//	////////////////  //  /  //  ///////  //////////////////  ////////  ///////////	 //
//	////////////////  ///   ///  ///////  //////////////////  ////////  ///////////	 //
//	////////////////  ///  ////  ////////   ////   /////////  ////////  ///////////	 //
//	////////////////  /////////  //////////     /////////////          ////////////	 //
//	///////////////////////////////////////////////////////////////////////////////	 //
//																					 //
///////////////////////////////////////////////////////////////////////////////////////


void CFEV_accessDlg::OnMCUDisconnect() 
{
	// TODO: Add your control notification handler code here
	if(m_pDriverFL!=NULL)IDriver::DriverDisconnect(m_pDriverFL);
	m_pDriverFL=NULL;
	if(m_pDriverFR!=NULL)IDriver::DriverDisconnect(m_pDriverFR);
	m_pDriverFR=NULL;
	if(m_pDriverRL!=NULL)IDriver::DriverDisconnect(m_pDriverRL);
	m_pDriverRL=NULL;
	if(m_pDriverRR!=NULL)IDriver::DriverDisconnect(m_pDriverRR);
	m_pDriverRR=NULL;
	m_bStatusCAN=0;
	AfxMessageBox("MCU are Disconnected");
//	m_strEditList="Disconnected";
}

void CFEV_accessDlg::CheckVoltage() 
{
	CString strVbus,strShowAll;
	if(m_pDriverRL){
		m_pDriverRL->SendCommand("AN[3]",strVbus);		
		m_nVbus=atoi(strVbus);
	}
}
void CFEV_accessDlg::SetTorqueMode() // Set drive mode to Torque move
{
	CString strError;
	if(m_pDriverFL!=NULL){
		m_pDriverFL->SendCommand("UM=1",strError);
	}else;
	if(m_pDriverFR!=NULL){
		m_pDriverFR->SendCommand("UM=1",strError);
	}else;
	if(m_pDriverRL!=NULL){
		m_pDriverRL->SendCommand("UM=1",strError);
	}else;
	if(m_pDriverRR!=NULL){
		m_pDriverRR->SendCommand("UM=1",strError);
	}else;
}

void CFEV_accessDlg::SetAmpStatus(BOOL bEnable)
{
	CString strError;
	if(bEnable==0){
		if(m_pDriverFL!=NULL){
			m_pDriverFL->SendCommand("MO=0",strError);
		}else;
		if(m_pDriverFR!=NULL){
			m_pDriverFR->SendCommand("MO=0",strError);
		}else;
		if(m_pDriverRL!=NULL){
			m_pDriverRL->SendCommand("MO=0",strError);
		}else;
		if(m_pDriverRR!=NULL){
			m_pDriverRR->SendCommand("MO=0",strError);
		}else;
	}else{
		if(m_pDriverFL!=NULL){
			m_pDriverFL->SendCommand("MO=1",strError);
		}else;
		if(m_pDriverFR!=NULL){
			m_pDriverFR->SendCommand("MO=1",strError);
		}else;
		if(m_pDriverRL!=NULL){
			m_pDriverRL->SendCommand("MO=1",strError);
		}else;
		if(m_pDriverRR!=NULL){
			m_pDriverRR->SendCommand("MO=1",strError);
		}else;
	}
}

void CFEV_accessDlg::SetTorque()
{	
	CString strTorqueInputRR,strTorqueInputRL,strError,strFrontR,strFrontL;

	if(m_bTDTR==1)
	{	
		strFrontR.Format("TC=%f",(float)25/(float)TORQUECONSTANT);
		m_bTDTR=0;
		m_nCounter_Td=m_nCounter;
	}else if(m_bTDTR==0 && m_nCounter>m_nCounter_Td+100 ){
		strFrontR.Format("TC=0");	
		m_nCounter_Td=0;
	}
	
	if(m_bTDTL==1)
	{	
		strFrontL.Format("TC=%f",(float)25/(float)TORQUECONSTANT);
		m_bTDTL=0;
		m_nCounter_Td=m_nCounter;
	}else if(m_bTDTL==0 && m_nCounter>m_nCounter_Td+100 ){
		strFrontL.Format("TC=0");	
		m_nCounter_Td=0;
	}

	if(PRND=='D')
	{
	//	strTorqueInput.Format("TC=%f",m_dblTorqueInput/(float)TORQUECONSTANT/4);
		strTorqueInputRR.Format("TC=%f",m_dblTorqueInput_RR/(float)TORQUECONSTANT);
		strTorqueInputRL.Format("TC=%f",m_dblTorqueInput_RL/(float)TORQUECONSTANT);
	}
	else if(PRND=='R')
	{
		strTorqueInputRR.Format("TC=-%f",m_dblTorqueInput/(float)TORQUECONSTANT/2);
		strTorqueInputRL.Format("TC=-%f",m_dblTorqueInput/(float)TORQUECONSTANT/2);
	}
	if(m_pDriverFL!=NULL){
		m_pDriverFL->SendCommand(strFrontL,strError);
	}
	if(m_pDriverFR!=NULL){
		m_pDriverFR->SendCommand(strFrontR,strError);
	}
	if(m_pDriverRL!=NULL){
		m_pDriverRL->SendCommand(strTorqueInputRL,strError);
	}
	if(m_pDriverRR!=NULL){
		m_pDriverRR->SendCommand(strTorqueInputRR,strError);
	}
}

void CFEV_accessDlg::CheckCurrent()
{	
	CString strCommand,strReturn;
	strCommand.Format("IQ");
	if(m_pDriverFL!=NULL){
		m_pDriverFL->SendCommand(strCommand,strReturn);
		m_dblCurrentFL=atof(strReturn);
	}
	if(m_pDriverFR!=NULL){
		m_pDriverFR->SendCommand(strCommand,strReturn);
		m_dblCurrentFR=atof(strReturn);
	}
	if(m_pDriverRL!=NULL){
		m_pDriverRL->SendCommand(strCommand,strReturn);
		m_dblCurrentRL=atof(strReturn);
	}
	if(m_pDriverRR!=NULL){
		m_pDriverRR->SendCommand(strCommand,strReturn);
		m_dblCurrentRR=atof(strReturn);
	}
}

void CFEV_accessDlg::CheckSpeed() 
{
	CString strSpeed,strShowAll;
	if(m_pDriverFL!=NULL){
		m_pDriverFL->SendCommand("Vx",strSpeed);		
		m_dblSpeed_FL=atof(strSpeed);
	}
	if(m_pDriverFR!=NULL){
		m_pDriverFR->SendCommand("Vx",strSpeed);		
		m_dblSpeed_FR=atof(strSpeed);
	}
	if(m_pDriverRL!=NULL){
		m_pDriverRL->SendCommand("Vx",strSpeed);		
		m_dblSpeed_RL=atof(strSpeed);
	}
	if(m_pDriverRR!=NULL){
		m_pDriverRR->SendCommand("Vx",strSpeed);		
		m_dblSpeed_RR=atof(strSpeed);
//		m_dblSpeed_RR=atof()
	}
	m_dblSpeed_RPM=0.97*(m_dblSpeed_RR+m_dblSpeed_RL)/2/1024*60/2;  // convert "count per sec" to "RPM" 
	m_dblSpeed_kph=m_dblSpeed_RPM*0.10467*m_dblTireRadius*3.6;  //RPM to kph
	m_strSpeedtoshow.Format("%4dkph",(int)m_vx*3.6);
}

void CFEV_accessDlg::DrivingDataSaving(BOOL bSaveTrigger)
{
	CString strSaveData;
	if(bSaveTrigger)
	{
/*		
		m_nBusVoltage=(( (m_nReceivedBytes_BMS[3])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[4]) & 0x00ff ));
		m_dblBusCurrent=0.1*((double)(( (m_nReceivedBytes_BMS[7])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[8]) & 0x00ff ))) -500;
		m_dblMaxVoltage=0.001*((double)(( (m_nReceivedBytes_BMS[9])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[10]) & 0x00ff )));
		m_dblMinVoltage=0.001*((double)(( (m_nReceivedBytes_BMS[11])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[12]) & 0x00ff )));
		m_nTemp=( (m_nReceivedBytes_BMS[13])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[14]) & 0x00ff );
		m_nSteeringAngle
*/
		strSaveData.Format("%d\t%d\t%.1f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%d\t%.1f\t%d\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f\t%.8f \r\n",\
			m_nCounter,\
			m_nSteeringAngle,\
			m_dblTorqueInput,\
			m_dblCurrentFL,m_dblCurrentFR,m_dblCurrentRL,m_dblCurrentRR,\
			m_dblSpeed_FL,m_dblSpeed_FR,m_dblSpeed_RL,m_dblSpeed_RR,\
			m_dblAccel[0],m_dblAccel[1],m_dblAccel[2],m_dblGyro[0],m_dblGyro[1],m_dblGyro[2],\
			m_dblMag[0],m_dblMag[1],m_dblMag[2],\
			m_nBusVoltage,m_dblBusCurrent,m_nTemp,\
			m_betadot_gamma,\
			k_lpf,\
			k_refer,\
			Mz,\
			m_dblTorqueInput_RL,\
			m_dblTorqueInput_RR);

		m_strPRNDtoshow.Format("%c",PRND);
		m_strTorqueInputtoshow.Format("%.0f",m_dblTorqueInput);
		m_strBDUtoshow.Format("%d",m_bStatusBDU);
		m_dblIdFl=m_dblCurrentFL;
		m_dblIdFr=m_dblCurrentFR;
		m_dblIdRl=m_dblCurrentRL;
		m_dblIdRr=m_dblCurrentRR;
		m_nSpeedFl=(short)(m_dblSpeed_FL/1024*60);
		m_nSpeedFr=(short)(m_dblSpeed_FR/1024*60);
		m_nSpeedRl=(short)(m_dblSpeed_RL/1024*60);
		m_nSpeedRr=(short)(m_dblSpeed_RR/1024*60);

		UpdateData(FALSE);
//		m_EDITshow+=strSaveData;
//		if(m_EDITshow.GetLength()>500)m_EDITshow.Empty();
		strcat(m_sTempSaveBuffer, strSaveData);
		//m_nDataCounter++;
	}else{
		CTime Times=CTime::GetCurrentTime();
		m_strTimeData=Times.Format("./datas\\%Y%m%d-%H%M%S.txt");
		File.Open(m_strTimeData, CFile::modeCreate | CFile::modeWrite);
		File.Write( m_sTempSaveBuffer, strlen(m_sTempSaveBuffer));
		File.Close();
		delete []m_sTempSaveBuffer; 
		m_sTempSaveBuffer = new char[SAVEBUFFERSIZE];
		memset(m_sTempSaveBuffer, '\0', SAVEBUFFERSIZE);
		//m_nDataCounter=0;
		m_nCounterData=0;
	}
}

/*
void CFEV_accessDlg::OnButtonManualConnect() 
{
	m_pDriverFL=IDriver::DriverConnect();
	if(m_pDriverFL==NULL)AfxMessageBox("Connection failed : FL driver");
	m_pDriverFR=IDriver::DriverConnect();
	if(m_pDriverFR==NULL)AfxMessageBox("Connection failed : FR driver");
	m_pDriverRL=IDriver::DriverConnect();
	if(m_pDriverRL==NULL)AfxMessageBox("Connection failed : RL driver");
	m_pDriverRR=IDriver::DriverConnect();
	if(m_pDriverRR==NULL)AfxMessageBox("Connection failed : RR driver");
}
*/

float CFEV_accessDlg::APS(float dblPedalDisplacement)
{
/*
	float M=650; 
	float ro=1.225;
	float Cd=0.3;
	float A=2;
	float mu=0.015;
	float g=9.8;
	float R=0.275;
	float dt=0.01;
*/
	float dblTorqueInput;
	float ap,bp,cp;
	float a1[2],b1[2],c1[2],d1[2];
//	float a2[2],b2[2],c2[2],d2[2];
		
	a1[0]=-76.44;
	a1[1]=-25.48;
	b1[0]=35.672;
	b1[1]=0;
	c1[0]=-1680;
	c1[1]=-560;
	d1[0]=1681.7;
	d1[1]=1274.0;
/*
	a2[0]=-68.8;
	a2[1]=-22.93;
	b2[0]=28.0917;
	b2[1]=0;
	c2[0]=-1470;
	c2[1]=-490;
	d2[0]=1513.5;
	d2[1]=1066.3;
*/
	
			dblTorqueInput=2*dblPedalDisplacement;
			
	  dblTorqueInput=m_dblAlpha*m_dblTorqueInput+dblTorqueInput*(1-m_dblAlpha);
	
			/*
	ap=178;
	bp=0.101;
	cp=26.276;
	if(m_dblSpeed_kph<=22){					
		if(dblPedalDisplacement>60){
			dblTorqueInput=260;
		}else{
			dblTorqueInput=4.33*dblPedalDisplacement;
		}
	}else if(m_dblSpeed_kph>=22 && dblPedalDisplacement<=60){
		dblTorqueInput=-(d1[0]+a1[0]*m_dblSpeed_kph+b1[0]*dblPedalDisplacement)/c1[0]*ap;
	}else{
		dblTorqueInput=-(d1[1]+a1[1]*m_dblSpeed_kph+b1[1]*dblPedalDisplacement)/c1[1]*ap;
	}
	if(dblTorqueInput<0)dblTorqueInput=0;
	if(dblTorqueInput>260)dblTorqueInput=260;

//	if(m_dblSpeed_kph<0)m_dblSpeed_kph=0;
	if(m_dblSpeed_m1<=22){		
		if(dblPedalDisplacement>60){
			dblTorqueInput_m1=260;
		}else{
				dblTorqueInput_m1=dblPedalDisplacement/60*260;
		}
	}else if(m_dblSpeed_m1>=22 && dblPedalDisplacement<=60){
		dblTorqueInput_m1=-(d2[0]+a2[0]*m_dblSpeed_m1+b2[0]*dblPedalDisplacement)/c2[0]*ap;
		if(dblTorqueInput_m1<0)dblTorqueInput_m1=0;
	}else{
		dblTorqueInput_m1=-(d2[1]+a2[1]*m_dblSpeed_m1+b2[1]*dblPedalDisplacement)/c2[1]*ap;
	}
	dblTorqueInput_m1=dblTorqueInput_m1+(bp*pow(m_dblSpeed_m1/3.6,2)+cp);
	if(dblTorqueInput_m1<0)dblTorqueInput_m1=0;
	if(dblTorqueInput_m1>260)dblTorqueInput_m1=260;
	if(m_dblSpeed_m1<0)m_dblSpeed_m1=0;

	  dblTorqueInput=m_dblAlpha*m_dblTorqueInput+dblTorqueInput*(1-m_dblAlpha);
	  			*/

	  return dblTorqueInput;

}


void CFEV_accessDlg::OnTimer(UINT nIDEvent) 
{
	// TODO: Add your message handler code here and/or call default
	if(nIDEvent==1)
	{
		StartDrive();  //Driving Algorithm on 
		m_bStatusBDU=(m_bStatus2560>>1) & 0x01;
		if(m_bStatusBDU!=m_bStatusBDUpre)
		{
			if(m_bStatusBDU==1)
			{
				if(m_bStatusCAN!=1)
				OnBUTTONAuto();
				DisplayCarOnOff(1);
			}else{
				if(m_bStatusCAN==1)
				OnMCUDisconnect();
				DisplayCarOnOff(0);
			}		
		}
		m_bStatusBDUpre=m_bStatusBDU;
		m_nReceiveCounter_ADK++;
		m_nReceiveCounter_2560++;
/*
		if(m_nReceiveCounter_ADK>500)
		{
			CString str2show="ADK does not respond!";
			CClientDC dc(this);
			m_Image.DrawString(dc.GetSafeHdc(), 10,15, str2show, col_White, "굴림",15, 400,0,0,1);
			ShowImage(&m_Image);
		//	Comport.closePort();
		//	OnConnect();
			m_nReceiveCounter_ADK=0;
		}
		*/
		if(m_nReceiveCounter_2560>500)
		{
			//CString str2show="2560 does not respond!";
			//CClientDC dc(this);
			//m_Image.DrawString(dc.GetSafeHdc(), 10,30, str2show, col_White, "굴림",15, 400,0,0,1);
			//ShowImage(&m_Image);
			Comport_2560.closePort();
//			OnConnect2560();
//			m_nReceiveCounter_2560=0;
		}


/*
		DrivingDataSaving(1);
		if(m_nDataCounter==1000){  //10000 ??? ??
			DrivingDataSaving(0);


  //					m_nDataCounter=0;
		}
*/
	}else if(nIDEvent==2)  //Update GUI image
	{
			DisplayVelocity(m_strSpeedtoshow);    //
			DisplayTorque();
			ShowImage(&m_Image);
			UpdateData(FALSE);
		/*
		m_bStatusFrontLight=(m_bMultySW>>2) & 0x01;
		if(m_bStatusFrontLight!=m_bStatusFrontLightpre)
			SetFrontLight(m_bStatusFrontLight);
		m_bStatusFrontLightpre=m_bStatusFrontLight;

		if(PRND!=PRNDpre)
			DisplayPRND(PRND);
		PRNDpre=PRND;
		if(PRND!='P')
		{
			DisplayVelocity((int)m_dblSpeed_kph);    //
			DisplayTorque((int)m_dblTorqueInput/24);
		}
		
		m_bStatusRightTurn=(m_bMultySW>>0) & 0x01;
		m_bStatusLeftTurn=(m_bMultySW>>1) & 0x01;
		EM=(m_bMultySW>>3) & 0x01;
		if((m_bStatusLeftTurn==1)||(m_bStatusRightTurn==1)||(EM==1))
			DisplayTurnSignal((m_nCounterGUI)%2);
		else if((m_bStatusLeftTurn!=m_bStatusLeftTurnpre)||(m_bStatusRightTurn!=m_bStatusRightTurnpre)||(EM!=EMpre))
		{
			if((m_bStatusLeftTurn==0)||(m_bStatusRightTurn==0)||(EM==0))
				DisplayTurnSignal(0);
		}
		m_bStatusLeftTurnpre=m_bStatusLeftTurn;
		m_bStatusRightTurnpre=m_bStatusRightTurn;
		EMpre=EM;
		ShowImage(&m_Image);
//		UpdateData(FALSE);
		m_nCounterGUI++;
		*/
	}else if(nIDEvent==IDD_TIMER_READ)
	{
			CANMsg msg;
			unsigned char cnt = 0;
 			while ( m_bOpen && 
					( cnt < 10 ) &&
					!m_checkNoFetch && 
					( ERROR_CANUSB_OK == canusb_Read( m_drvHandle, &msg ) ) ) {
				m_cntReceivedFrames++;
				msgToStatusList( &msg, true );
				cnt++;
			}
	}else if(nIDEvent==IDD_TIMER_BMS){
		BYTE bReqMsgBMS[9]={0x01,0x04,0x00,0x01,0x00,0x10,0xa0,0x06};
//		BYTE bReqMsgBMS[8]={0x01,0x04,0x00,0x65,0x00,0x0c,0xe0,0x10};		
		BMS.sendBytes(bReqMsgBMS,8);
		m_strPRNDtoshow.Format("%c",PRND);
		m_strTorqueInputtoshow.Format("%.0f",m_dblTorqueInput);
		m_strBDUtoshow.Format("%d",m_bStatusBDU);
//		UpdateData(FALSE);
//		BMS.
//		BMS.sendByte(0x01);
//		BMS.sendByte(0x04);
//		BMS.sendByte(0x00);
//		BMS.sendByte(0x01);
//		BMS.sendByte(0x00);
//		BMS.sendByte(0x10);
//		BMS.sendByte(0xa0);
//		BMS.sendByte(0x06);
		
			//	BYTE aByte[10] = {	0x65, 0x66, 0x67, 0x68, 0x69, 
//						0x6a, 0x6b, 0x6c, 0x6d, 0x6e	};
//	m_portCOM1.sendBytes(aByte, 10);
	}
	CDialog::OnTimer(nIDEvent);
}

void CFEV_accessDlg::OnBUTTONAuto() 
{

	// TODO: Add your control notification handler code here
	
    CString fileName_FL,fileName_FR,fileName_RL,fileName_RR;
	fileName_FL = "./DriverNetworkInfoFL.net";
	fileName_FR = "./DriverNetworkInfoFR.net";
	fileName_RL = "./DriverNetworkInfoRL.net";
	fileName_RR = "./DriverNetworkInfoRR.net";
	CString sError;
	unsigned int nCount;
 
    //////////////////// Connect FL driver ///////////////////
	for(nCount=0; nCount<IDriver::GetSizeSComInfoCollection(fileName_FL); nCount++)
	{
		if(!IDriver::LoadSComInfoFromCollection(m_SCommInfoFL,fileName_FL,sError,nCount))
		{
			AfxMessageBox(sError);
			break;
		}
		m_pDriverFL=IDriver::DriverConnect(m_SCommInfoFL);
	}
	if(m_pDriverFL == NULL)
	{
		AfxMessageBox("Error: FL driver!");
	}
	sError.Empty(); 
	
    //////////////////// Connect FR driver ///////////////////
	for(nCount=0; nCount<IDriver::GetSizeSComInfoCollection(fileName_FR); nCount++)
	{
		if(!IDriver::LoadSComInfoFromCollection(m_SCommInfoFL,fileName_FR,sError,nCount))
		{
			AfxMessageBox(sError);
			break;
		}
		m_pDriverFR=IDriver::DriverConnect(m_SCommInfoFL);
	}
	if(m_pDriverFR == NULL)
	{
		AfxMessageBox("Error: FR driver!");
	}
	sError.Empty();
 	//////////////////// Connect RL driver ///////////////////
	for(nCount=0; nCount<IDriver::GetSizeSComInfoCollection(fileName_RL); nCount++)
	{
		if(!IDriver::LoadSComInfoFromCollection(m_SCommInfoFL,fileName_RL,sError,nCount))
		{
			AfxMessageBox(sError);
			break;
		}
		m_pDriverRL=IDriver::DriverConnect(m_SCommInfoFL);
	}
	if(m_pDriverRL == NULL)
	{
		AfxMessageBox("Error: RL driver");
	}
	sError.Empty();
	//////////////////// Connect RR driver ///////////////////
	for(nCount=0; nCount<IDriver::GetSizeSComInfoCollection(fileName_RR); nCount++)
	{
		if(!IDriver::LoadSComInfoFromCollection(m_SCommInfoFL,fileName_RR,sError,nCount))
		{
			AfxMessageBox(sError);
			break;
		}
		m_pDriverRR=IDriver::DriverConnect(m_SCommInfoFL);
	}
	if(m_pDriverRR == NULL)
	{
		AfxMessageBox("Error: RR driver!");
	}

	m_bStatusCAN=1;
	/*
	if(m_pDriverFL!=NULL&&m_pDriverFR!=NULL&&m_pDriverRL!=NULL&&m_pDriverRR!=NULL)
	{
		SetTimer(1,10,NULL);
	}
	*/
	SetTorqueMode();
}

void CFEV_accessDlg::StartDrive()
{
							if((m_bStatus2560&0x0C)==0x00){		//  P position
								PRND='P';
								//m_bStatusVCU=m_bStatusVCU|0x04;
								if(bStatusDriveMode==1) //if car is still moving, motor amp should be turned off.
								{
									m_dblTorqueInput=0; 
									SetTorque();		//Input Torque =0
									SetAmpStatus(0);    //Turn off Amp
									bStatusDriveMode=0;
								}
								if(m_bTriggerDataSaving==1)
								{
									DrivingDataSaving(0);	
									m_bTriggerDataSaving=0;
								}
								if(m_pDriverFL!=NULL && m_pDriverFR!=NULL)
								{
										if(m_bParkingMode!=m_bParkingModePre){ //if ADK requests car to move around
												SetParkingMode(m_bParkingMode);    //set driver's inverting mode to speed mode and move or stop
												m_bParkingModePre=m_bParkingMode;  //save mode
										}
										if(m_bEviMove==TRUE)
										{
											m_nCounterMove++;
										}
										if(m_nCounterMove>2000||m_bParkingMode==0x08)//1st watchdog
										{
											SetParkingMode(0x08); // stop
											m_nCounterMove=0;
										}
								}
							}else if((m_bStatus2560&0x0C)==0x04){  // R position
								PRND='R';	
								//m_bStatusVCU=m_bStatusVCU&0xFB; 

								if(bStatusDriveMode==0){			// Amp? ????? 
									SetTorqueMode();				// Set TORQUE MODE
									SetAmpStatus(1);				// Set Amp
									bStatusDriveMode=1;				// Amp? ??
								}else{								// Amp? ?????

									CheckSpeed();					// Get Current Speed
									m_dblSpeed_kph=abs(m_dblSpeed_kph);
									m_dblTorqueInput=APS((float)m_nPedalDisplacement);
									m_strPD.Format("%d",m_nPedalDisplacement);
//									m_dblTorqueInput=-4*(float)m_nPedalDisplacement;
									SetTorque();					// Set Torque to MCU  
								}	
								if(m_bTriggerDataSaving==1)
								{
									DrivingDataSaving(1);	
									m_bTriggerDataSaving=0;
								}
							}else if((m_bStatus2560&0x0C)==0x08){			// N position
								PRND='N';	
								//m_bStatusVCU=m_bStatusVCU&0xFB;
										if(bStatusDriveMode==1)
										{
											m_dblTorqueInput=0;
											SetTorque();
											SetAmpStatus(0);
											bStatusDriveMode=0;
										}
										if(m_bTriggerDataSaving==1)
										{
											DrivingDataSaving(0);	
											m_bTriggerDataSaving=0;
										}
							}else if((m_bStatus2560&0x0C)==0x0C){		// D position
								PRND='D';	
								//m_bStatusVCU=m_bStatusVCU&0xFB;

									if(bStatusDriveMode==0){			// Is AMP off?
										SetTorqueMode();				// Set TORQUE MODE
										SetAmpStatus(1);				// Set Amp
										bStatusDriveMode=1;
										m_nCounter=0;
									}else{								// Is AMP on?
										CheckSpeed();					// Get Current Speed
										CheckCurrent();					// Get Current Status
										m_dblTorqueInput=APS((float)m_nPedalDisplacement);		// Get Torque Input
										RearTorqueControl();
										SetTorque();					// Set Torque to MCU  
										DrivingDataSaving(1);
										if(m_nCounterData>10000)
										{
											DrivingDataSaving(0);
										}
										m_nCounterData++;
										m_bTriggerDataSaving=1;
									}		
							}
		//CheckVoltage();
}

BOOL CFEV_accessDlg::SetGUI()
{

	// ?? ?? ?? ??. 
	CString strPathName;
	strPathName ="./UI\\JPG\\BASEforENGINEERING.jpg";
	if( !m_Image.Load( strPathName , 0) ) 
		return FALSE;
	if( !m_ProcessedImage.Load( strPathName , 0) ) 
		return FALSE;
	if( !m_Image_Base.Load( strPathName , 0) ) 
		return FALSE;

	return TRUE;
}

void CFEV_accessDlg::ShowImage(CxImage *pImage)
{
	m_Bitmap = pImage->MakeBitmap(m_ctrlLoadedImage.GetDC()->m_hDC);
	m_ctrlLoadedImage.SetBitmap((HBITMAP)m_Bitmap);
	DeleteObject(m_Bitmap);
}

void CFEV_accessDlg::OnScreen()
{
	// TODO: Add your control notification handler code here
//	UpdateData(TRUE);
	if(SetGUI()){

		ShowImage(&m_Image);
	}else{
	AfxMessageBox("No");
	}
}


void CFEV_accessDlg::SetFrontLight(BOOL bTrigger)
{
	//UpdateData(TRUE);
	if(bTrigger==1){
		m_Image.MixFrom(m_Image_FrontLightOn,320,175);
	}else if(bTrigger==0){
		m_Image.MixFrom(m_Image_FrontLightOff,320,175);
	}
}


void CFEV_accessDlg::DisplayVelocity(CString strSpeed)
{
	CClientDC dc(this);
	m_Image.MixFrom(m_Image_Base,0,0);
	m_Image.DrawString(dc.GetSafeHdc(), 30,60, strSpeed, col_Black, "굴림",70);
}

void CFEV_accessDlg::DisplayTorque()
{

	CString str2show;
	int nTorque;
	nTorque=(int)((m_dblIdFl+m_dblIdFr+m_dblIdRl+m_dblIdRr)/4*TORQUECONSTANT);
	str2show.Format("%4dNm",nTorque);
	CClientDC dc(this);
//	m_Image.MixFrom(m_Image_Base,0,0);
	m_Image.DrawString(dc.GetSafeHdc(), 30,130, str2show, col_Black, "굴림",70);

	//m_Image.MixFrom(m_Image_Torque[nSignal],539,99);
}




void CFEV_accessDlg::DisplayDistance(int nDistance)
{
	CString str2show;
	CClientDC dc(this);
	str2show.Format("%2d",nDistance);	
	CString strPathName ="./UI\\JPG\\Off_Distance.jpg";
	m_ProcessedImage.Load( strPathName , 0);
	m_Image.MixFrom(m_ProcessedImage,343,410);
	m_Image.DrawString(dc.GetSafeHdc(), 343,195, str2show, col_White, "굴림",70);
//	UpdateData(FALSE);
}

void CFEV_accessDlg::DisplayPRND(char cPRND)
{
	if(cPRND=='P'){
	m_Image.MixFrom(m_Image_P,477,311);
	}else if(cPRND=='N'){
	m_Image.MixFrom(m_Image_N,477,311);
	}else if(cPRND=='D'){
	m_Image.MixFrom(m_Image_D,477,311);
	}else if(cPRND=='R'){
	m_Image.MixFrom(m_Image_R,477,311);
	}
}

void CFEV_accessDlg::DisplayTurnSignal(int nOnOff)
{
	CString strPathName;
	if((m_bMultySW>>0) & 0x01 ){
		m_Image.MixFrom(m_Image_TurnRight,553,509);
		m_Image.MixFrom(m_Image_OffTurn,211,509);
	}else if((m_bMultySW>>1) & 0x01){
		m_Image.MixFrom(m_Image_TurnLeft,211,509);
		m_Image.MixFrom(m_Image_OffTurn,553,509);
	}else if((m_bMultySW>>3) & 0x01){
		m_Image.MixFrom(m_Image_TurnRight,553,509);
		m_Image.MixFrom(m_Image_TurnLeft,211,509);	
	}else{
		m_Image.MixFrom(m_Image_OffTurn,553,509);
		m_Image.MixFrom(m_Image_OffTurn,211,509);
	}
	if(nOnOff){
		m_Image.MixFrom(m_Image_OffTurn,553,509);
		m_Image.MixFrom(m_Image_OffTurn,211,509);
	}
}


void CFEV_accessDlg::ShowSOC(unsigned int nSignal)
{
	CString strPathName;
	CString str2show;
	CClientDC dc(this);
	RGBQUAD col;
	col.rgbBlue = 250;
	col.rgbGreen = 250;
	col.rgbRed = 100;
	strPathName.Format("./UI\\JPG\\SOC (%d).jpg",nSignal);
	m_ProcessedImage.Load( strPathName , 0);
	m_Image.MixFrom(m_ProcessedImage,112,1);
	strPathName.Format("./UI\\JPG\\deleteSOC.jpg");
	m_ProcessedImage.Load( strPathName , 0);
	str2show.Format("%2d %% SOC",93);	
	m_Image.MixFrom(m_ProcessedImage,360,160);
	m_Image.DrawString(dc.GetSafeHdc(), 370,430, str2show, col, "Rosewood Std Regular",15, 400,0,0,1);
}

void CFEV_accessDlg::DisplayCarOnOff(bool bTrigger)
{
	//UpdateData(TRUE);
	CString strPathName;
	if(bTrigger==1){
		m_Image.MixFrom(m_Image_CarOn,351,122);
	}else if(bTrigger==0){
		m_Image.MixFrom(m_Image_CarOff,351,122);
		ShowImage(&m_Image);
		//UpdateData(FALSE);
	}
}

void CFEV_accessDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnRButtonDown(nFlags, point);
}

void CFEV_accessDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
//	DrivingDataSaving(0);	

//	OnConnect();
//	OnConnect2560();
	CDialog::OnLButtonDblClk(nFlags, point);
}

BOOL CFEV_accessDlg::PrepareGUI()
{
	col_White.rgbBlue = 250;
	col_White.rgbGreen = 250;
	col_White.rgbRed = 250;
	col_Black.rgbBlue =0;
	col_Black.rgbGreen = 0;
	col_Black.rgbRed = 0;
	CString strPathName;
	strPathName="./UI\\JPG\\Unit.jpg";
	m_Image_Unit.Load(strPathName,0);
	ShowImage(&m_Image_Unit);
//	m_Image_Base.Load(strPathName,0);
	/*
	CString strPathName;
	strPathName ="./UI\\JPG\\FrontLight.jpg";
	m_Image_FrontLightOn.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\Off.jpg";	
	m_Image_FrontLightOff.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\P.jpg";
	m_Image_P.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\N.jpg";
	m_Image_N.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\D.jpg";
	m_Image_D.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\R.jpg";
	m_Image_R.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\Off_Velo.jpg";
	m_Image_OffVelo.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\RightTurn.jpg";	
	m_Image_TurnRight.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\LeftTurn.jpg";
	m_Image_TurnLeft.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\OffTurn.jpg";
	m_Image_OffTurn.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\CarOn.jpg";
	m_Image_CarOn.Load( strPathName , 0);
	strPathName ="./UI\\JPG\\CarOff.jpg";
	m_Image_CarOff.Load( strPathName , 0);
	for(int i=0;i<14;i++)
	{
		strPathName.Format("./UI\\JPG\\Torque_%d.jpg",i);
		m_Image_Torque[i].Load( strPathName , 0);	
	}
*/
	return 1;
}

void CFEV_accessDlg::SetParkingMode(char cMode)
{
		CString strMessageFL,strMessageFR,strReturn;

		if(cMode==0x04)
		{
			strMessageFL="UM=2";  //10RPM
			strMessageFR="UM=2";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="JV=250";  //10RPM
			strMessageFR="JV=250";  //10RPM
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="MO=1";  //10RPM
			strMessageFR="MO=1";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=TRUE;
		}else if(cMode==0x05)
		{		
			strMessageFL="UM=2";  //10RPM
			strMessageFR="UM=2";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="JV=-250";  //10RPM
			strMessageFR="JV=-250";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="MO=1";  //10RPM
			strMessageFR="MO=1";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=TRUE;
		}else if(cMode==0x07)
		{		
			strMessageFL="UM=2";  //10RPM
			strMessageFR="UM=2";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="JV=-250";  //10RPM
			strMessageFR="JV=250";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="MO=1";  //10RPM
			strMessageFR="MO=1";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=TRUE;
		}else if(cMode==0x06)
		{		
			strMessageFL="UM=2";  //10RPM
			strMessageFR="UM=2";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="JV=250";  //10RPM
			strMessageFR="JV=-250";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="MO=1";  //10RPM
			strMessageFR="MO=1";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=TRUE;
		}else if(cMode==0x08)
		{		
			strMessageFL="JV=0";  //10RPM
			strMessageFR="JV=0";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=FALSE;
		}else if(cMode==0x01)//CW
		{		
			strMessageFL="JV=250";  //
			strMessageFR="JV=0";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=FALSE;
		}else if(cMode==0x02)
		{		
			strMessageFL="JV=0";  //
			strMessageFR="JV=250";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=FALSE;
		}else if(cMode==0x0f)
		{			
			strMessageFL="ST";  //10RPM
			strMessageFR="ST";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="MO=0";  //10RPM
			strMessageFR="MO=0";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);

			m_bEviMove=FALSE;
		}else;
}

void CFEV_accessDlg::UpdateSpeed(int nCounter)
{
		CString strMessageFL,strMessageFR,strReturn;
		int CPS=nCounter; //count per sec	
		if(CPS>=85)CPS=85;
		if(m_bParkingMode==0x07)
		{		
			strMessageFR.Format("JV=%d;",170-CPS);  //
			strMessageFL.Format("JV=%d;",-CPS);  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=TRUE;
		}else if(m_bParkingMode==0x06)
		{		
			strMessageFR.Format("JV=%d;",-CPS);  //
			strMessageFL.Format("JV=%d;",170-CPS);  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			strMessageFL="BG";  //10RPM
			strMessageFR="BG";  //
			m_pDriverFL->SendCommand(strMessageFL,strReturn);
			m_pDriverFR->SendCommand(strMessageFR,strReturn);
			m_bEviMove=TRUE;
		}else;
}

void CFEV_accessDlg::OnConnectIMU()
{
	// TODO: Add your control notification handler code here
	DWORD baudrate;
	BYTE bytesize = 8;
	BYTE parity = NOPARITY;
	BYTE stopbits = ONESTOPBIT;
	baudrate = CBR_115200;
	UpdateData(TRUE);
	if( TRUE != Comport_IMU.openPort(m_nComportNumber_IMU, this, baudrate, bytesize, parity, stopbits) )
		MessageBox("시리얼 포트를 열 수 없습니다.");
	else;
}

void CFEV_accessDlg::procReceivedPacket()
{
	CString strTemp,strSave, strShowAll;
	DWORD nSignal[10];
	int i;
	for(i = 0; i < 10 ; i++)
		nSignal[i] =( (m_nReceivedBytes_IMU[i*2+1])<<8 & 0xff00) | (  (m_nReceivedBytes_IMU[i*2+2]) & 0x00ff );

	for(i=0;i<3;i++)
	{
		m_dblAccel[i]=(double)nSignal[i];
		m_dblGyro[i]=(double)nSignal[i+3];
		m_dblMag[i]=(double)nSignal[i+6];		
	}
	int sign=0;
	if(m_bTriggerLP<100)
		{
			m_dblOffset+=m_dblAy/100;
			m_bTriggerLP++;
			sign=0;
		}else{
			sign=1;
		}
		m_dblAx=(m_dblAccel[0]/1000-5)*10;
		m_dblAy=(m_dblAccel[1]/1000-5)*10-sign*m_dblOffset;
		Kalman_ay();
		m_dblAz=(m_dblAccel[2]/1000-5)*10;
		m_dblWx=m_dblGyro[0]/320-100;
		m_dblWy=m_dblGyro[1]/320-100;
		m_dblWz=m_dblGyro[2]/320-100;
		m_dblBx=m_dblMag[0]/100-100;
		m_dblBy=m_dblMag[1]/100-100;
		m_dblBz=m_dblMag[2]/100-100;
		UpdateData(FALSE);
		
 	    float dxdt11,dxdt12,dxdt21,dxdt22,dxdt31,dxdt32,dxdt41,dxdt42,temp1,temp2;

		float m_h=0.01;
		Kalman_vx();
		
		dxdt11 = A1*m_beta+A2*m_gamma+A3*m_SteeringAngle;
        dxdt12 = B1*m_beta+B2*m_gamma+B3*m_SteeringAngle;
        /*% the second step of Runge-Kutta 4th method*/
        temp1 = m_beta + 0.5*m_h*dxdt11;
        temp2 = m_gamma + 0.5*m_h*dxdt12;

        dxdt21 = A1*temp1+A2*temp2+A3*m_SteeringAngle;
        dxdt22 = B1*temp1+B2*temp2+B3*m_SteeringAngle;
        /*% the third step of Runge-Kutta 4th method*/
        temp1 = m_beta + 0.5*m_h*dxdt21;
        temp2 = m_gamma + 0.5*m_h*dxdt22;
		
        dxdt31 = A1*temp1+A2*temp2+A3*m_SteeringAngle;
        dxdt32 = B1*temp1+B2*temp2+B3*m_SteeringAngle;
        /*% the fourth step of Runge-Kutta 4th method*/
        temp1 = m_beta + 0.5*m_h*dxdt31;
        temp2 = m_gamma + 0.5*m_h*dxdt32;

        dxdt41 = A1*temp1+A2*temp2+A3*m_SteeringAngle;
        dxdt42 = B1*temp1+B2*temp2+B3*m_SteeringAngle;
        /*% the result of Runge-Kutta 4th method*/
        m_beta = m_beta + m_h * (dxdt11 + 2.0 * dxdt21 + 2.0 * dxdt31 + dxdt41) / 6.0;
        m_gamma = m_gamma + m_h * (dxdt12 + 2.0 * dxdt22 + 2.0 * dxdt32 + dxdt42) / 6.0;
    
//	DrivingDataSaving(1);	

//	strShowAll.Format("%3.2f\t%3.2f\t%3.2f\t%3.2f\t%3.2f\t%3.2f\t%3.2f\t%3.2f\t%3.2f\t%3.2f\r\n",dblAccel[0],dblAccel[1],dblAccel[2]*1.13,dblGyro[0],dblGyro[1],dblGyro[2],dblMag[0],dblMag[1],dblMag[2],dblTemp);
//	m_strEdit.SetWindowText(strShowAll);

}

void CFEV_accessDlg::OnBUTTONSteerOPEN() 
{
	// TODO: Add your control notification handler code here

	unsigned char *p;
	unsigned char a,b,c,d;
	unsigned long flags = 0x00000000;
	CWaitCursor wait;
	UpdateData( true );
	flags = ( ( 0 ) ? CANUSB_FLAG_TIMESTAMP : 0 ) | 
			( ( 0 ) ? CANUSB_FLAG_QUEUE_REPLACE : 0 ) |
			( ( 0 ) ? CANUSB_FLAG_BLOCK : 0 ) |
			( ( 0 ) ? CANUSB_FLAG_SLOW : 0 ) |
			( ( 1 ) ? CANUSB_FLAG_NO_LOCAL_SEND : 0 );
	if ( m_bOpen ) {
		m_bOpen = false;
		if ( ERROR_CANUSB_OK != canusb_Flush( m_drvHandle, FLUSH_WAIT ) ) {
			// Failed to flush
			AfxMessageBox("Failed to flush output queue (timeout)." );
		}
		if ( ERROR_CANUSB_OK != canusb_Close( m_drvHandle ) ) {
			// Failed to close driver
			AfxMessageBox("Failed to close CANUSB interface." );
			return;
		}
		KillTimer( IDD_TIMER_READ );
		m_ctrBtnOpen.SetWindowText("Open");
//		m_ctrlConnectionState.SetIcon( m_hIconClosed );
	}
	else {
		m_cntSentFrames = 0;
		m_cntReceivedFrames = 0;
		p = (unsigned char *)&flags;
		a = *p;
		b = *(p+1);
		c = *(p+2);
		d = *(p+3);
	
		CANMsg Msg;
		SteergetDataValues( &Msg );

		if ( 0 >= ( m_drvHandle = canusb_Open( 
								(( strlen( m_DriverID ) ) ? (LPCTSTR)m_DriverID : NULL),
								(LPCTSTR)m_Baudrate,
								CANUSB_ACCEPTANCE_CODE_ALL,
								CANUSB_ACCEPTANCE_MASK_ALL,
								flags ) ) ) {
			// Failed to open driver
			AfxMessageBox("Failed to open CANUSB interface." );
			return;
		}
		m_ctrBtnOpen.SetWindowText("Close");
//		m_ctrlConnectionState.SetIcon( m_hIconOpen );

		SetTimer( IDD_TIMER_READ, 1, NULL );
		m_bOpen = true;
	}	
}

bool CFEV_accessDlg::SteergetDataValues( CANMsg *pMsg )
{
	bool rv = false;
	unsigned char nData = 0;

	// Initialize message structure
	pMsg->flags = 0;
	pMsg->id = 0;
	pMsg->len = 0;
	pMsg->timestamp = 0;

	for ( int i=0; i<8; i++ ) {
		pMsg->data[ i ] = 0;
	}

	// Must have somewhere to store data
	if ( NULL == pMsg ) return rv;

	UpdateData( true );

//	pMsg->id = getDataValue( m_MsgId );

	// Is the ID valid?
	if ( pMsg->id  > 0x1FFFFFFF ) return false;
	
	pMsg->data[ 7 ] = (unsigned char)getDataValue( m_Data7 );
	if ( m_Data7.GetLength() > 0 ) nData = 8;

	pMsg->data[ 6 ] = (unsigned char)getDataValue( m_Data6 );
	if ( ( 0 == nData ) && ( m_Data6.GetLength() > 0  ) ) nData = 7;
	
	pMsg->data[ 5 ] = (unsigned char)getDataValue( m_Data5 );
	if ( ( 0 == nData ) && ( m_Data5.GetLength() > 0  ) ) nData = 6;
	
	pMsg->data[ 4 ] = (unsigned char)getDataValue( m_Data4 );
	if ( ( 0 == nData ) && ( m_Data4.GetLength() > 0  ) ) nData = 5;
	
	pMsg->data[ 3 ] = (unsigned char)getDataValue( m_Data3 );
	if ( ( 0 == nData ) && ( m_Data3.GetLength() > 0  ) ) nData = 4;
	
	pMsg->data[ 2 ] = (unsigned char)getDataValue( m_Data2 );
	if ( ( 0 == nData ) && ( m_Data2.GetLength() > 0  ) ) nData = 3;
	
	pMsg->data[ 1 ] = (unsigned char)getDataValue( m_Data1 );
	if ( ( 0 == nData ) && ( m_Data1.GetLength() > 0  ) ) nData = 2;
	
	pMsg->data[ 0 ] = (unsigned char)getDataValue( m_Data0 );
	if ( ( 0 == nData ) && ( m_Data0.GetLength() > 0  ) ) nData = 1;
	
	pMsg->len = nData;

	// Extended message
	pMsg->flags = 0;

	if ( m_ctrlExtended.GetCheck() ) {
		pMsg->flags |= CANMSG_EXTENDED; 
	}

	// Remote Frame
	if ( m_ctrlCheckRTR.GetCheck() ) {
		pMsg->flags |= CANMSG_RTR; 	
	}
	
	// Write back data to dialog
	writeDataToDialog( pMsg );

	return rv;
}	

unsigned long CFEV_accessDlg::getDataValue( const char *szData )
{
	unsigned long val;
	char *nstop;

	if ( ( NULL != strchr( szData, 'x' ) ) ||
			( NULL != strchr( szData, 'X' ) ) ) {
		val = strtoul( szData, &nstop, 16 );
	}
	else {
		val = strtoul( szData, &nstop, 10 );
	}

	return val;	
}

void CFEV_accessDlg::writeDataToDialog( CANMsg *pMsg )
{
	
//	ultoa( pMsg->id, m_MsgId.GetBufferSetLength( 32 ), 16 );	
//	m_MsgId = "0x" + m_MsgId; 

	
	// Extended flag
	if ( pMsg->flags & CANMSG_EXTENDED ) {
		m_ctrlExtended.SetCheck( 1 ); 
	}
	else {
		m_ctrlExtended.SetCheck( 0 );
	}

	if ( pMsg->id  > 0x7ff ) {
		m_ctrlExtended.SetCheck( 1 ); 
	}

	// RTR flag
	if ( pMsg->flags & CANMSG_RTR ) {
		m_ctrlCheckRTR.SetCheck( 1 ); 
	}
	else {
		m_ctrlCheckRTR.SetCheck( 0 );
	}

	// Clear all data fields
	m_Data0 = "";
	m_Data1 = "";
	m_Data2 = "";
	m_Data3 = "";
	m_Data4 = "";
	m_Data5 = "";
	m_Data6 = "";
	m_Data7 = "";
	

	if ( pMsg->len > 0 ) {
		m_Data0 = "";
		ultoa( pMsg->data[ 0 ], m_Data0.GetBufferSetLength( 32 ), 16 );	
		m_Data0 = "0x" + m_Data0; 
	}

	if ( pMsg->len > 1 ) {
		m_Data1 = "";
		ultoa( pMsg->data[ 1 ], m_Data1.GetBufferSetLength( 32 ), 16 );	
		m_Data1 = "0x" + m_Data1;
	}

	if ( pMsg->len > 2 ) {
		m_Data2 = "";
		ultoa( pMsg->data[ 2 ], m_Data2.GetBufferSetLength( 32 ), 16 );	
		m_Data2 = "0x" + m_Data2;
	}

	if ( pMsg->len > 3 ) {
		m_Data3 = "";
		ultoa( pMsg->data[ 3 ], m_Data3.GetBufferSetLength( 32 ), 16 );	
		m_Data3 = "0x" + m_Data3;
	}

	if ( pMsg->len > 4 ) {
		m_Data4 = "";
		ultoa( pMsg->data[ 4 ], m_Data4.GetBufferSetLength( 32 ), 16 );	
		m_Data4 = "0x" + m_Data4;
	}

	if ( pMsg->len > 5 ) {
		m_Data5 = "";
		ultoa( pMsg->data[ 5 ], m_Data5.GetBufferSetLength( 32 ), 16 );	
		m_Data5 = "0x" + m_Data5;
	}

	if ( pMsg->len > 6 ) {
		m_Data6 = "";
		ultoa( pMsg->data[ 6 ], m_Data6.GetBufferSetLength( 32 ), 16 );	
		m_Data6 = "0x" + m_Data6;
	}

	if ( pMsg->len > 7 ) {
		m_Data7 = "";
		ultoa( pMsg->data[ 7 ], m_Data7.GetBufferSetLength( 32 ), 16 );	
		m_Data7 = "0x" + m_Data7;
	}
	UpdateData( false );	
}


void CFEV_accessDlg::msgToStatusList( CANMsg *pmsg, bool bDirOut )
{
	int i;
	char buf[ 256 ], wrkbuf[ 10 ];;
	char cExtended;
	char cRTR;
	char rawdata[2];
	
	DWORD nSignal;
	cExtended = 'S';
	if ( pmsg->flags & CANMSG_EXTENDED ) {
		cExtended = 'E';
	}
	cRTR = ' ';
	if ( pmsg->flags & CANMSG_RTR ) {
		cRTR = 'R';
	}
	if ( bDirOut ) {
		sprintf( buf, "<- %c%c id = %08X timestamp = %08X len = %d data =", cExtended, cRTR, pmsg->id, pmsg->timestamp, pmsg->len );
	}
	else {
		sprintf( buf, "-> %c%c id = %08X timestamp = %08X len = %d data =", cExtended, cRTR, pmsg->id, pmsg->timestamp, pmsg->len );
	}
	for ( i=0; i<pmsg->len; i++ ) {
		sprintf( wrkbuf, "%02x ", pmsg->data[ i ] );
		strcat( buf, wrkbuf );
	}
	
	nSignal= ((pmsg->data[1] << 8) & 0xffff) | (pmsg->data[0] & 0xffff );
	for(i=0;i<pmsg->len;i++)
	{
		//	sprintf( rawdata,"%x\t%x\t%x\t%02x\t%02x\t%02x\t%02x\r\n",pmsg->data[0],pmsg->data[1],pmsg->data[2],pmsg->data[3],pmsg->data[4],pmsg->data[5],pmsg->data[6],pmsg->data[7]);
		sprintf( rawdata,"%d\r\n",nSignal);
	}
	m_nSteeringAngle=nSignal;
	strcat( buf, "\r\n" );
	UpdateData( true );
	ltoa( m_cntReceivedFrames, m_receivedFrames.GetBuffer(80), 10 );
	//	m_EditStatus = buf + m_EditStatus;
	float strcount=atof(rawdata);
//	m_SteeringAngle=0.016*(atof(rawdata)-3000);
	if( strcount<=3015 && strcount>=2963)
    {   
		m_SteeringAngle=0;
    //% 2deg calibration    
    }else if( strcount<=3153 && strcount>3015)
    {    m_SteeringAngle=(nSignal-3015)*0.00145;
    //% 3deg calibration
    }else if( strcount<=3222 && strcount>3153)
    {    m_SteeringAngle=2+(strcount-3153)*0.0145;
    //% 5deg calibration
    }else if( strcount<=3344 && strcount>3222)
    {    m_SteeringAngle=3+(strcount-3222)*0.0164;
    //% 7deg calibration
    }else if( strcount<=3460 && strcount>3344)
    {    m_SteeringAngle=5+(strcount-3344)*0.0172;
    }else
        m_SteeringAngle=(strcount-3000)*0.016;

    m_SteeringAngle=m_SteeringAngle*PI/180;

	m_EditStatus.Format("%3.2f",m_SteeringAngle/PI*180);
	UpdateData( false );
}


void CFEV_accessDlg::OnButtonBmsopen() 
{
	// TODO: Add your control notification handler code here

	// TODO: Add your control notification handler code here
	//dateData(TRUE); //m_port.openPort( 1, &dcb, this ); here
	dcb.BaudRate = CBR_9600;
	dcb.ByteSize=8;
	dcb.Parity=NOPARITY;
	dcb.StopBits=ONESTOPBIT;
	dcb.fNull=FALSE;
	dcb.fBinary=TRUE;
//	CString str2show="2560 does not respond!";
//	CClientDC dc(this);
	UpdateData(TRUE); //불러옴
	if( TRUE != BMS.openPort( m_nComport_BMS, &dcb, this )) 
	{
		AfxMessageBox("Fail to open usb2rs485 interface");
		//m_Image.DrawString(dc.GetSafeHdc(), 10,30, str2show, col_White, "굴림",15, 400,0,0,1);
		//ShowImage(&m_Image);
	}else{	
		//m_Image.DrawString(dc.GetSafeHdc(), 10,30, str2show, col_Black, "굴림",15, 400,0,0,1);
		//ShowImage(&m_Image);
//		Comport_2560.sendByte('s');
	SetTimer(IDD_TIMER_BMS,1000,NULL);
	}
	
//	SetTimer(1,5,NULL);
}

void CFEV_accessDlg::procReceivedPacketBMS()
{
	
//		nSignal[i] =( (m_nReceivedBytes_IMU[i*2+3])<<8 & 0xff00) | (  (m_nReceivedBytes_IMU[i*2+4]) & 0x00ff );
		m_nBusVoltage=(( (m_nReceivedBytes_BMS[3])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[4]) & 0x00ff ));
		m_dblBusCurrent=0.1*((double)(( (m_nReceivedBytes_BMS[7])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[8]) & 0x00ff ))) -500;
		m_dblMaxVoltage=0.001*((double)(( (m_nReceivedBytes_BMS[9])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[10]) & 0x00ff )));
		m_dblMinVoltage=0.001*((double)(( (m_nReceivedBytes_BMS[11])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[12]) & 0x00ff )));
		m_nTemp=( (m_nReceivedBytes_BMS[13])<<8 & 0xff00) | (  (m_nReceivedBytes_BMS[14]) & 0x00ff );
		m_nCounterBMS++;
		m_strBMSwatchdog.Format("%d",m_nCounterBMS);
		//UpdateData(FALSE);
}

void CFEV_accessDlg::OnButtonTireRadius() 
{
	// TODO: Add your control notification handler code here
	
	UpdateData(TRUE);
	PrepareGUI();
	OnBUTTONSteerOPEN();
	OnButtonBmsopen();
	OnConnect2560();
	OnConnectIMU();
	
	SetTimer(2,500,NULL);
//	OnButtonBmsopen();

}

void CFEV_accessDlg::OnButtonTest() 
{
	// TODO: Add your control notification handler code here
	CString str2show;
	str2show="1000kph";
//	PrepareGUI();
	DisplayVelocity(str2show);    //
	DisplayTorque();
	ShowImage(&m_Image);

//	SetTimer(2,500,NULL);
}

void CFEV_accessDlg::RearTorqueControl()
{
// 	    float dxdt11,dxdt12,dxdt21,dxdt22,dxdt31,dxdt32,dxdt41,dxdt42,temp1,temp2;
 		float m_h;
 		m_h=(m_nCounter-m_nCounter_pre)/100;
		if(m_h<-10||m_h>10)
			m_h=1/30;		
		m_nCounter_pre=m_nCounter;


/*%% 4) solving k from the beta and gamma and sensed longitudinal speed.*/
//         % beta_dot+ gamma
//         % betadot_gamma(i)=A1*m_beta+(-2*(m_Cf*m_lf-m_Cr*m_lr)/(m_mass*m_vc*m_vc))*m_gamma+2*m_Cf*m_SteeringAngle/(m_mass*m_vc);
         m_betadot_gamma=A1*m_beta+(A2+1)*m_gamma+2*m_Cf*m_SteeringAngle/(m_mass*m_vc);
        /*% curvature parameter k*/
        // m_k=m_betadot_gamma/m_vx;
        /*%reference curavature parameter k_refer*/
         k_refer=m_betadot_gamma/m_vc;


// %% 2. active steering law
//         active_steer=0;
//         %Solve the active steering at the same interrupt of sensing the steering angle
//             active_m_SteeringAngle=S1*m_vx(i)*m_vx(i)*m_SteeringAngle/S2;


/*%% 3. PI controller (DYC for neutral steer) */
//         % k_cmd=k(i) <- from reference law 
//         %parameters initialize


        /*% Sensing the k by using the IMU sensor */
//             Aymeas=m_betadot_gamma*m_vx; %원래는 IMU센서에서 얻은 y축방향가속도를 vx(i)^2으로 나누어야 한다. 이것은 그냥 내가 이론적으로 설정한 값
//             k_sensored=Aymeas/(m_vx*m_vx);
//             k_lpf=k_sensored;
//             %c코드에선 lpf써주는것도 한번생각해봄직
			m_k=(m_dblAy/(m_vx*m_vx));
			if(m_k>5)
			{
				m_k=5;
			}else if(m_k<-5)
			{
				m_k=-5;
			}

			k_lpf = 0.5*k_lpf+0.5*m_k;// lowpass
            k_err = k_refer - k_lpf;
            k_sum_val=(k_err*ki_k)*m_h;
			
            if(k_sum_val > k_sum_lmt)			
                k_sum_val = k_sum_lmt;
            
            if(k_sum_val <= -k_sum_lmt)	
                k_sum_val= -k_sum_lmt;
            
            Mz = kp_k*k_err + k_sum_val;

        /*%PI controller algorithm*/
        if(flag_DYC_control&&m_vx>0.1)
		{
            m_dblTorqueInput_RR=(Mz/m_lp+m_dblTorqueInput)/2;        //%오른쪽바퀴에 가하는 토크량
            m_dblTorqueInput_RL=(-Mz/m_lp+m_dblTorqueInput)/2;       //%왼쪽바퀴에 가하는 토크량
        }else{
            m_dblTorqueInput_RR=(m_dblTorqueInput)/2;        //%오른쪽바퀴에 가하는 토크량
            m_dblTorqueInput_RL=(m_dblTorqueInput)/2;       //%왼쪽바퀴에 가하는 토크량		
		}
		m_DYC_Betadotgamma.Format("%.8f",m_betadot_gamma);
		m_DYC_K.Format("%.8f",k_lpf);
		m_DYC_Mz.Format("%.8f",Mz);
		m_DYC_RefK.Format("%.8f",k_refer);
		m_DYC_Tin_RL.Format("%.8f",m_dblTorqueInput_RL);
		m_DYC_Tin_RR.Format("%.8f",m_dblTorqueInput_RR);
		
		
}

void CFEV_accessDlg::OnButtonDycon() 
{
	// TODO: Add your control notification handler code here
	flag_DYC_control=1;
}

void CFEV_accessDlg::OnButtonDycoff() 
{
	// TODO: Add your control notification handler code here
	flag_DYC_control=0;
}

void CFEV_accessDlg::OnButtonRo() 
{
	// TODO: Add your control notification handler code here
	m_bTriggerLP=0;
	m_dblOffset=0;
}


void CFEV_accessDlg::Kalman_ay()
{
	if(FRay)
	{
		
		Aay=1;
		Hay=1;
		Qay=5;
		Ray=300;
		Xay=m_dblAy;
		Pay=1;
		
	}
	Xpay=Aay*Xay;
	Ppay=Aay*Pay*Aay+Qay;
	Kay=Ppay*Hay/(Hay*Ppay*Hay+Ray);
	m_dblAy=Xpay+Kay*(m_dblAy-Hay*Xpay);
	Pay=Ppay-Kay*Hay*Ppay;
}

void CFEV_accessDlg::Kalman_vx()
{
	if(FRvx)
	{
		Avx=1;
		Hvx=1;
		Qvx=5;
		Rvx=300;
		Xvx=m_dblSpeed_kph/3.6;
		Pvx=1;
	}
	Xpvx=Avx*Xvx;
	Ppvx=Avx*Pvx*Avx+Qvx;
	Kvx=Ppvx*Hvx/(Hvx*Ppvx*Hvx+Rvx);
	m_vx=Xpvx+Kvx*(m_dblSpeed_kph/3.6-Hvx*Xpvx);
	Pvx=Ppvx-Kvx*Hvx*Ppvx;
}


void CFEV_accessDlg::OnBUTTONDisturbanceL() 
{
	// TODO: Add your control notification handler code here
	if(m_bTDTL)
	{
		m_bTDTL=0;	
	}else{
		m_bTDTL=1;		
	}
}

void CFEV_accessDlg::OnBUTTONDisturbanceR() 
{
	// TODO: Add your control notification handler code here
	if(m_bTDTR)
	{
		m_bTDTR=0;	
	}else{
		m_bTDTR=1;		
	}
	
}
