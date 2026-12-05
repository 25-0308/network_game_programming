#include "include/common.hpp"
#include "HeadSoccer.h"

#include "include/Game.hpp"
#include "include/SceneHandler.hpp"
#include "include/EventHandler.hpp"

#include <fstream>

#pragma comment(linker,"/entry:wWinMainCRTStartup /subsystem:console")

#define MAX_LOADSTRING 100

HINSTANCE hInst;
WCHAR szTitle[ MAX_LOADSTRING ];
WCHAR szWindowClass[ MAX_LOADSTRING ];
HWND gHwnd;

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass( HINSTANCE hInstance );
BOOL                InitInstance( HINSTANCE, int );
LRESULT CALLBACK    WndProc( HWND, UINT, WPARAM, LPARAM );

// 메인 루프 대신 Game::start를 부르는 타이머
constexpr UINT_PTR frameTimerId = 1;
INT_PTR CALLBACK    About( HWND, UINT, WPARAM, LPARAM );

// 리소스와 server_ip.txt는 실행 경로 기준으로 찾으므로, 실행 경로에 assets가 없으면 assets가 있는 폴더로 옮김
// exe 폴더부터 위로 올라가며 assets 또는 HeadSoccer/assets를 찾음 (빌드 폴더 x64/Debug의 exe를 바로 실행한 경우)
static bool moveToAssetFolder( ) {
	// 빌드하면 exe 옆에 assets/sounds만 복사되므로 폴더가 아니라 이미지 파일로 확인
	auto hasAssets = [ ]( const fs::path& dir ) {
		auto error = std::error_code( );
		return fs::is_regular_file( dir / L"assets" / L"ball.png", error );
	};
	if ( hasAssets( L"." ) ) {
		return true;
	}

	wchar_t exePath[ MAX_PATH ]{ };
	GetModuleFileNameW( nullptr, exePath, MAX_PATH );
	for ( auto dir = fs::path( exePath ).parent_path( ); !dir.empty( ); dir = dir.parent_path( ) ) {
		for ( const auto& candidate : { dir, dir / L"HeadSoccer" } ) {
			if ( hasAssets( candidate ) ) {
				auto error = std::error_code( );
				fs::current_path( candidate, error );
				return !error;
			}
		}
		if ( dir == dir.parent_path( ) ) {
			break;	// 드라이브 맨 위
		}
	}
	return false;
}

// 서버 IP를 정함: 실행 인자가 있으면 그것, 없으면 server_ip.txt, 그것도 없으면 같은 PC의 서버
// server_ip.txt는 빈 줄과 # 줄을 건너뛰고 첫 줄을 IP로 씀
static std::wstring findServerIp( LPWSTR cmdLine ) {
	constexpr const wchar_t* spaces = L" \t\r\n";
	auto arg = std::wstring( cmdLine ? cmdLine : L"" );
	auto first = arg.find_first_not_of( spaces );
	if ( first != std::wstring::npos ) {
		return arg.substr( first, arg.find_last_not_of( spaces ) - first + 1 );
	}

	// assets처럼 실행 경로(프로젝트 폴더)에서 먼저 찾고, 없으면 exe 폴더에서 찾음
	auto in = std::ifstream( L"server_ip.txt" );
	if ( !in ) {
		wchar_t exePath[ MAX_PATH ]{ };
		GetModuleFileNameW( nullptr, exePath, MAX_PATH );
		in = std::ifstream( fs::path( exePath ).parent_path( ) / L"server_ip.txt" );
	}
	auto line = std::string( );
	while ( std::getline( in, line ) ) {
		// 메모장이 UTF-8로 저장하면 맨 앞에 BOM이 붙음
		if ( line.rfind( "\xEF\xBB\xBF", 0 ) == 0 ) {
			line.erase( 0, 3 );
		}
		auto begin = line.find_first_not_of( " \t\r" );
		if ( begin == std::string::npos || line[ begin ] == '#' ) {
			continue;
		}
		auto ip = line.substr( begin, line.find_last_not_of( " \t\r" ) - begin + 1 );
		return std::wstring( ip.begin( ), ip.end( ) );	// IP는 영문, 숫자만 있으므로 그대로 넓힘
	}
	return L"127.0.0.1";
}

int APIENTRY wWinMain( _In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow )
{
	UNREFERENCED_PARAMETER( hPrevInstance );

	// TODO: 여기에 코드를 입력합니다.

	LoadStringW( hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING );
	LoadStringW( hInstance, IDC_HEADSOCCER, szWindowClass, MAX_LOADSTRING );
	MyRegisterClass( hInstance );

	if ( !InitInstance( hInstance, nCmdShow ) )
	{
		return FALSE;
	}

	if ( !moveToAssetFolder( ) ) {
		MessageBoxW( gHwnd, L"assets 폴더를 찾을 수 없습니다.\nHeadSoccer.exe와 assets 폴더를 같은 폴더에 두세요.",
			L"Head Soccer", MB_OK | MB_ICONERROR );
		return FALSE;
	}

	auto serverIp = findServerIp( lpCmdLine );

	if ( !Game::init( gHwnd, { 1280, 720 }, serverIp.c_str( ) ) ) {
		return FALSE;
	}

	// 메인 루프가 멈춘 동안(창 이동, 크기 조절)에도 수신과 화면 갱신이 이어지도록 타이머로도 호출
	SetTimer( gHwnd, frameTimerId, USER_TIMER_MINIMUM, nullptr );

	HACCEL hAccelTable = LoadAccelerators( hInstance, MAKEINTRESOURCE( IDC_HEADSOCCER ) );

	MSG msg;

	while ( true ) {
		if ( PeekMessage( &msg, nullptr, 0, 0, PM_REMOVE ) ) {
			if ( msg.message == WM_QUIT ) {
				break;
			}

			if ( !TranslateAccelerator( msg.hwnd, hAccelTable, &msg ) )
			{
				TranslateMessage( &msg );
				DispatchMessage( &msg );
			}
		}
		else {
			Game::start( );
		}
	}

	Game::release( );

	return (int)msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass( HINSTANCE hInstance )
{
	WNDCLASSEXW wcex;

	wcex.cbSize = sizeof( WNDCLASSEX );

	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon( hInstance, MAKEINTRESOURCE( IDI_HEADSOCCER ) );
	wcex.hCursor = LoadCursor( nullptr, IDC_ARROW );
	wcex.hbrBackground = (HBRUSH)( COLOR_WINDOW + 1 );
	wcex.lpszMenuName = nullptr;	//MAKEINTRESOURCEW( IDC_HEADSOCCER );
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon( wcex.hInstance, MAKEINTRESOURCE( IDI_SMALL ) );

	return RegisterClassExW( &wcex );
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance( HINSTANCE hInstance, int nCmdShow )
{
	hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

	gHwnd = CreateWindowW( szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr );

	if ( !gHwnd )
	{
		return FALSE;
	}

	ShowWindow( gHwnd, nCmdShow );
	UpdateWindow( gHwnd );

	return TRUE;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//
LRESULT CALLBACK WndProc( HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam )
{
	switch ( message )
	{
	case WM_COMMAND:
	{
		int wmId = LOWORD( wParam );
		// 메뉴 선택을 구문 분석합니다:
		switch ( wmId )
		{
		case IDM_ABOUT:
			DialogBox( hInst, MAKEINTRESOURCE( IDD_ABOUTBOX ), hWnd, About );
			break;
		case IDM_EXIT:
			DestroyWindow( hWnd );
			break;
		default:
			return DefWindowProc( hWnd, message, wParam, lParam );
		}
	}
	break;
	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint( hWnd, &ps );
		// TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
		EndPaint( hWnd, &ps );
	}
	break;

	// 창을 잡고 움직이는 동안에는 메인 루프가 멈추므로 타이머로 수신과 화면 갱신을 이어 감
	case WM_TIMER:
		if ( wParam == frameTimerId ) {
			Game::start( );
		}
		break;

	case WM_DESTROY:
		PostQuitMessage( 0 );
		break;
	default:
		return DefWindowProc( hWnd, message, wParam, lParam );
	}
	return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	UNREFERENCED_PARAMETER( lParam );
	switch ( message )
	{
	case WM_INITDIALOG:
		return (INT_PTR)TRUE;

	case WM_COMMAND:
		if ( LOWORD( wParam ) == IDOK || LOWORD( wParam ) == IDCANCEL )
		{
			EndDialog( hDlg, LOWORD( wParam ) );
			return (INT_PTR)TRUE;
		}
		break;
	}
	return (INT_PTR)FALSE;
}
