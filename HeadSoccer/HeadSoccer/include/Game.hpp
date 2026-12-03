#ifndef __game_hpp
#define __game_hpp

#include "common.hpp"
#include "Protocol.hpp"

class Game {
public:
	// 서버 접속에 실패하면 false
	static bool init( HWND hWnd, POINT rsl, const wchar_t* serverIp );
	static void start( );
	static void release( );
	// 타이틀 ARCADE: 서버에 입장을 알리고 로딩 화면으로
	static void enterLobby( );
	// 로딩, 캐릭터 선택 BACK: 입장을 취소하고 타이틀로
	static void leaveLobby( );
	static void sendSelection( bool confirmed );
	static void toggleReady( );
	// 결과 화면 RETRY: 접속을 유지한 채 타이틀로
	static void returnToTitle( );
	static void restoreSelection( );
	static bool canBack( );

	static HWND getHwnd( ) {
		return hWnd_;
	}

	static POINT getRsl( ) {
		return rsl_;
	}

private:
	// 서버 프레임 하나만큼 게임 갱신
	static void step( );

	// 자기 플레이어 키(A, D, W, S)만 모아서 바뀌었을 때 C2S_Input 전송
	static void sendInput( );

	// C2S_Enter 전송
	static bool sendEnter( bool entered );

	// 받은 패킷 하나 처리
	static void handlePacket( const std::vector<char>& packet );
	static void startMatch( const Protocol::S2C_GameStart& start );
	static void finishMatch( const Protocol::S2C_GameEnd& end );
	static void applySelection( const Protocol::S2C_CharacterSelected& selected );

	// S2C_GameState의 두 플레이어 상태를 InGame 씬의 Player에 적용
	static void applyPlayerStates( const Protocol::S2C_GameState& state );

	// S2C_Goal의 점수를 GoalManager에 적용하고 골 화면 시작
	static void applyGoal( const Protocol::S2C_Goal& goal );

	// 경기 중 Esc: 지금과 반대 상태로 C2S_Pause 전송 (실제 정지는 S2C_Pause를 받은 뒤)
	static void requestPause( );

	// S2C_Pause 적용: 일시정지 상태와 PAUSED 문구 갱신
	static void applyPause( const Protocol::S2C_Pause& pause );

	// 경기 화면의 일시정지 문구: 재개 카운트다운(1 ~ 3)이면 숫자, 아니면 PAUSED (건 플레이어)
	static void updatePauseLabel( std::uint8_t countdown );

	static HWND hWnd_;
	static HDC hDC_;
	static POINT rsl_;

	static HDC memDC_;
	static HBITMAP memBmp_;

	static std::uint8_t sentKeys_;	// 마지막으로 보낸 C2S_Input::keys
	static bool paused_;			// 서버가 알려 준 일시정지 상태
	static std::uint8_t pausedBy_;	// 일시정지를 건 플레이어 (PAUSED 문구용)
	static std::array<Protocol::S2C_CharacterSelected, Protocol::maxPlayers> characterSelections_;
};

#endif	// __game_hpp
