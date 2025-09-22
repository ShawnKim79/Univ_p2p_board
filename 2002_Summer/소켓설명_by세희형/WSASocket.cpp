// WSASocket.cpp: implementation of the CWSASocket class.
//
//////////////////////////////////////////////////////////////////////

#include "WSASocket.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

//01

CWSASocket::CWSASocket(){}

CWSASocket::~CWSASocket(){}

SOCKET CWSASocket::Accept()
{
	SOCKET ListenSocket;

	struct sockaddr_in sa;
	int Length;
	
	ZeroMemory(&sa, sizeof(sa));
	Length = sizeof(sa);				
	
	ListenSocket = accept(m_Socket, (struct sockaddr *)&sa, &Length);				
						
	if(ListenSocket == INVALID_SOCKET)
	{
		::MessageBox(NULL, "새로운 소켓 할당에 실패했습니다.", "", MB_OK);
		return 0;
	}

	return ListenSocket;
}//02

BOOL CWSASocket::Initialize(int portno)
{
	m_Socket = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);

	if(m_Socket == INVALID_SOCKET)
	{
		::MessageBox(NULL, "Listen Socket 생성 실패!!", NULL, MB_OK);
		return FALSE;
	}

	SOCKADDR_IN * pSock_sin = new SOCKADDR_IN;
	
	pSock_sin->sin_family = AF_INET;		// 바인딩 정보 추출, 생성
	pSock_sin->sin_addr.S_un.S_addr = INADDR_ANY;
	pSock_sin->sin_port = htons(portno);

	// ListenSocket과 현재 머신의 IP, 서비스 PORT등과 바인딩.	
	if(bind(m_Socket,(struct sockaddr FAR *) pSock_sin, sizeof(struct sockaddr)) == SOCKET_ERROR)
	{
		::MessageBox(NULL, "소켓 바인딩 에러", NULL, MB_OK);
		return FALSE;
	}

	delete pSock_sin;  // 메모리 해제

	return TRUE;
}//03



BOOL CWSASocket::Listen()
{
	if(listen(m_Socket, 5) != 0)
	{
		::MessageBox(NULL, "소켓 리슨 에러", "", MB_OK);
		return FALSE;
	}

	return TRUE;
}//04

//////////////////////////////////////////////////////////////////
//
// 읽기 버퍼로부터 데이터를 읽어들인다.

int CWSASocket::RecvMsg(SOCKET sock, char *buf)
{
	UINT i = 0;
	DWORD dwTotalByte;
	int nRecvByte;
	ioctlsocket(sock, FIONREAD, &dwTotalByte);

	while(!(i == dwTotalByte))
	{
		nRecvByte = recv(sock, &buf[i], dwTotalByte-i, 0);
		i += nRecvByte;
	}

	return dwTotalByte;
}//05



//////////////////////////////////////////////////////////////////
//
// 쓰기 버퍼로 데이터를 쓴다.


BOOL CWSASocket::SendMsg(SOCKET sock, char *buf, int size)
{
	int result = send(sock, buf, size, 0);

	if(result == SOCKET_ERROR)
	{
		::MessageBox(NULL, "서버 : SendMsg() 함수 실패", "", MB_OK);
		return FALSE;
	}

	return TRUE;
}//06

BOOL CWSASocket::Connect(char *szHost, int Portno)
{
	SOCKET sock;
	hostent* host;
	sockaddr_in sa;

	if((host = gethostbyname(szHost)) == NULL)
	{
		::MessageBox(NULL, "gethostbyname() 함수 실패", "", MB_OK);
		return FALSE;
	}

	sa.sin_family = AF_INET;
	sa.sin_port = htons(Portno);
	sa.sin_addr =  *((struct in_addr *)host->h_addr_list[0]);

	sock = socket(AF_INET, SOCK_STREAM, 0);

	int result = connect(sock, (struct sockaddr *)&sa, 16);
	
	if(result == SOCKET_ERROR)
	{
		if(WSAGetLastError() == WSAEWOULDBLOCK){}
		else return FALSE;
	}

	return TRUE;
}//07

BOOL CWSASocket::InitSock()
{
	WSADATA wsaData;
	WORD wVersionRequested = MAKEWORD(2, 2);

	int error = WSAStartup(wVersionRequested, &wsaData);
	if(error != 0)
	{
		::MessageBox(NULL, "DLL 초기화 실패", "DLL 실패", MB_OK);
		return FALSE;
	}

	if ( LOBYTE( wsaData.wVersion ) != 2 || HIBYTE( wsaData.wVersion ) != 2 ) 
	{
		::MessageBox(NULL, "Winsock DLL 2.2 설정 실패", "설정 실패", MB_OK);
		WSACleanup();

		return FALSE;
	}

	return TRUE;
}//08

void CWSASocket::Close()
{
	closesocket(m_Socket);
	WSACleanup();
}//09
