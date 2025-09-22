// Message.h: interface for the CMessage class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _MESSAGE_H_
#define _MESSAGE_H_

#include "winsock2.h"

/***************************************
0x0000 for broadcasting Mssages

0x0001 ~ 0x00ff : Server Messages
0x0100 ~ 0xff00 : Client Messages
*****************************************/

#define MAX_LENGTH 	    10000   // 메세지의 최대 길이
#define PACKETSIZE		10000   // 패킷 싸이즈
#define NAMELENGTH		20      // 이름 길이
// #define IDLENGTH		20      // ID 길이
#define PASSWDLENGTH	20      // Password 길이

#define HEADERSIZE      sizeof(PACKETHEADER)

//////////////////////////////////////////////////////////////////////
// types of ChatServer Message   (Server가 보내는 메세지)

// 접속시
#define SM_CONNECTED  0x0001	// 최초 클라이언트 접속시 접속 허가
#define SM_AUTHENOK   0x0002	// 클라이언트에 대한 의 인증 성공
#define SM_INVALCONN  0x0003    // 클라이언트 인증실패 (사실상의 연결 실패)
// 클라이언트 인증은........없어도 된다. 일단은. 

// 채팅
#define SM_NORMSG     0X0010 	// 채팅 메세지
#define SM_ACKJOIN    0x0011	// 채팅방 참가
#define SM_ACKLEAVE   0X0012	// 채팅방 퇴장

// 그래픽
#define SM_LINE       0x0020    // 일직선
#define SM_FREELINE   0x0021    // 프리 라인
#define SM_RACTANGLE  0x0022    // 네모
#define SM_CIRCLE     0x0023    // 원

// 파일전송
#define SM_TEXTTRANS  0x0030    // 텍스트 파일 전송

////////////////////////////////////////////////////////////////////////////////
// types of ChatClient Message   (클라이언트가 보내는 메세지)

// 접속시
#define CM_REQAUTH        0x0100	// 인증 요청

#define CM_REQWAITROOM    0x0200	// 대기실 정보 요청
#define CM_REQROOMS       0x0300	// 개설된 방 정보 요청

// 새로운 방 개설
#define CM_REQMKROOM      0x0400	// 새로운 방 개설
#define CM_NORMSG         0x1000	// 채팅 메세지
#define CM_WHISPER        0X1100	// 귓속말
#define CM_REQJOIN        0X1200	// 방 입장 요청
#define CM_REQLEAVE       0X1300	// 방 퇴장 요청
#define CM_SMALLPAPER     0X1400	// 쪽지

// 그래픽
#define CM_LINE           0x2000    // 일직선
#define CM_FREELINE       0x2100    // 프리 라인
#define CM_RACTANGLE      0x2200    // 네모
#define CM_CIRCLE         0x2300    // 원

// 파일전송
#define CM_TEXTTRANS      0x3000    // 텍스트 파일 전송

#pragma pack(push)
#pragma pack(1)

typedef struct
{
	char Message_type;              // 메세지 타입
	int  Message_Length;			// 메세지 길이
} PACKETHEADER, *LPPACKETHEADER;

typedef union
{
	PACKETHEADER PHEADER;
	BYTE PACKET[MAX_LENGTH]; // 실제 메세지 내용이 저장되는 배열.
} MESSAGE;
// MESSAGE형(공용체) 정의
// MESSAGE형 내부에서 헤더와 실제 PACKET배열의 시작 주소는 동일하다...(union)
// 메세지는 패킷 헤더와 실제 패킷(길이 10000바이트짜리 배열)

#pragma pack(pop)

class CMessage  
{
public:
	/// 소켓의 반환
	/*!
	GetSocket() 함수는 Return 값으로 현재 소켓을 준다
	\return SOCKET
	*/
	SOCKET GetSocket();                      
	
	/// 메세지 객체와 소켓을 연결
	/*!
	\param SOCKET sock 소켓 초기화 시 필요한 포트번호
	*/
	void SetSocket(SOCKET sock);             //	메세지 객체와 소켓을 연결.

//////////////////////////
//	Sender(보내는 쪽 처리)

	///  패킷 내 데이터 삽입 함수
	/*!
	\param 삽입될 데이터의 포인터와 데이터의 길이
	*/
	void Put_Data(void *data, int length);
	
	/// 헤더 셋업, 미리 \ref #define 해둔 1byte 값.
	/*!
	\param \ref #define 참조
	*/
	void Set_Header(char type);
	
	/// 메세지 닫기
	/*!
	메세지의 길이를 정함으로써 받은쪽이 메세지 패킷을 어느정도 읽을지 결정한다.
	*/
	void CloseMsg();

///////////////////////
//  Binder(받는쪽 처리)

  /// 전체 패킷길이(Header+Data) 추출
  /*!
  받는쪽에서 패킷의 길이를 알고자 할때 쓴다.
  \n 
  \return int형 정수.
  */
	int Get_DataSize();						// 데이터 길이 추출
	
	/// 패킷에서 메세지의 길이만 추출
  /*!
  받는쪽에서 패킷내부의 메세지 파트 길이를 알고자 할때 쓴다.
  \n 
  \return int형 정수.
  */
	int Get_msgLength();					// 메세지 길이 추출
	
	/// 패킷 내부의 메세지 데이터부분 포인터 추출(배열)
  /*!
  받는쪽에서 전체 패킷에서 실제 메세지 내용에 접근하고자 할때 그 부분의 포인터를 얻어 온다.
  \n 
  \return 1바이트 포인터.
  */
	char *Get_DataPtr();					// 메세지 데이터 부분 포인터 추출 (리턴값이 포인터이다)

  /// 패킷 형식 조사
  /*!
  받는쪽에서 패킷의 형식을 구분하고자 할때 쓴다.
  \n 패킷의 내용은 채팅 메세지, 그림판에 그려진 그림, 문서 창에 열려진 문서 세가지로 나뉜다.
  \n 
  \return int형 정수.
  */
	BYTE GetMsgType();



/////////////////////////////////////////////////////////////////////////////////
// 생성자와 소멸자

	/// CWSASocket 클레스의 \b Constructor
	/*!
	\sa ~CWSASocket() 
	*/
	CMessage();
	
	virtual ~CMessage();

private:
  /// 메세지의 소켓(이 소켓을 실제 넷에 연결된 프로그램의 소켓에 연결해 준다.)
	SOCKET m_Socket;				  // 메세지의 소켓.
	
	/// 생성한 메세지
	MESSAGE m_Msg;                    // 생성한 메세지
	
	/// 작업중 저장(계산)되는 메세지의 길이.
	int m_nMsgLength;				  // 작업중 저장(계산)되는 메세지의 길이.

};


#endif

/*!
\page message message.cpp
\dontinclude message.cpp
\skip //01

\skipline CMessage::CMessage
\skipline CMessage::~CMessage

\subsection setsocket SetSocket()
\line CMessage::SetSocket
\until //02

\subsection put_data Put_Data()
\line CMessage::Put_Data
\until //03

\subsection set_header Set_Header()
\line CMessage::Set_Header
\until //04

\subsection closemsg CloseMsg()
\line CMessage::CloseMsg
\until //05

\subsection get_datasize Get_DataSize()
\line CMessage::Get_DataSize
\until //06

\subsection get_msglength Get_msgLength()
\line CMessage::Get_msgLength
\until //07

\subsection get_dataptr Get_DataPtr()
\line *CMessage::Get_DataPtr
\until //08

\subsection getmsgtype GetMsgType()
\line CMessage::GetMsgType
\until //09

\subsection getsocket GetSocket()
\line CMessage::GetSocket
\until //10

*/
