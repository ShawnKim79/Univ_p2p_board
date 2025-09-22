// WSASocket.h: interface for the CWSASocket class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _WSASOCK_H_
#define _WSASOCK_H_

#include "winsock2.h"

/*!
	\class CWSASocket
	\brief 확장 Winsock API Wrapper Class
	\author Aluqard.
	\version 0.9
	\date 2002. 10
*/

class CWSASocket
{
public:
	/// CWSASocket 클레스의 \b Constructor
	/*!
	\sa ~CWSASocket() 
	*/
	CWSASocket();
	/// CWSASocket 클레스의 \b Destructor
	/*!
	\sa CWSASocket() 
	*/
	virtual ~CWSASocket();

public:
	/// 클라이언트 소켓의 접속 요청을 받아들임 \ref accept 
	/*!
	Accept 함수는 소켓 초기화 후 클라이언트로 부터의 Connection 요청을 받아들인다.\n Accept가 성공하면 결과값으로 연결이 성립된 Client 소켓의 descriptor를 넘긴다.
	\return 클라이언트와 통신할 소켓 descriptor
	\sa Accept()
	*/
	SOCKET Accept(); // 클라이언트 소켓의 접속 요청을 받아들임
	
	/// 소켓 초기화 \ref initialize 
	/*!
	\param portno 소켓 초기화 시 필요한 포트번호
	\return 초기화 성공 여부 (true/false)
	*/
	BOOL Initialize(int portno); // 소켓 초기화
	
	
	/// 서버로의 접속 요청을 수행함 \ref connect
	/*!
	Connect 함수는 서버로 접속 요청을 한다. 접속 요청 성공 시 \b true 값을, 실패 시 \b false 값을 넘긴다.
	\param szHost 연결할 서버의 \b IP 혹은 \b 도메인 주소
	\param Portno 연결할 서버의 \b 포트번호
	\return 접속 성공 여부 (true/false)
	\sa Accept()
	*/
	BOOL Connect(char *szHost, int Portno); // 서버로의 접속 요청을 수행함
	/// 접속을 끊고 Ws2_32.dll파일을 unload함 \ref close
	/*!
	\sa WSACleanup()
	*/
	void Close();
	/// Ws2_32.dll 파일을 load함 \ref initsock
	/*!
	\sa WSAStartup()
	\return Ws2_32.dll 파일 load 성공 여부 (true/false)
	*/
	BOOL InitSock();
	/// 클라이언트의 접속 요청 대기 \ref listen
	/*!
	\sa listen()
	*/
	BOOL Listen();
	/// Receive Buffer로 부터 데이터를 가져옴 \ref recv
	/*!
	\param sock 데이터를 읽어올 버퍼와 연결된 소켓 descriptor
	\param buf 읽은 데이터를 저장할 버퍼의 pointer
	\return 읽은 데이터의 byte 수
	\sa recv()
	*/
	int RecvMsg(SOCKET sock, char *buf);
	/// Send Buffer로 부터 데이터를 보냄 \ref send
	/*!
	\param sock 데이터를 내보낼 버퍼와 연결된 소켓 descriptor
	\param buf 내보낼 데이터가 저장된 버퍼의 pointer
	\param size 내보낼 테이터의 byte 수
	\sa send()
	*/
	BOOL SendMsg(SOCKET sock, char *buf, int size);

public:
	/// 통신용 소켓
	SOCKET m_Socket;
};

#endif

/*!
\page wsasocket WSASocket.cpp
\dontinclude WSASocket.cpp
\skip //01

\skipline CWSASocket::CWSASocket
\skipline CWSASocket::~CWSASocket

\subsection accept Accept()
\skipline CWSASocket::Accept
\until //02

\subsection initialize Initialize()
\line CWSASocket::Initialize
\until //03

\subsection listen Listen()
\line CWSASocket::Listen
\until //04

\subsection recv RecvMsg()
\line CWSASocket::RecvMsg
\until //05

\subsection send SendMsg()
\line CWSASocket::SendMsg
\until //06

\subsection connect Connect()
\line CWSASocket::Connect
\until //07

\subsection initsock InitSock()
\line CWSASocket::InitSock
\until //08

\subsection close Close()
\line CWSASocket::Close
\until //09
*/
