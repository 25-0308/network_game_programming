#ifndef __game_logic_hpp
#define __game_logic_hpp

#include "common.hpp"
#include "JobQueue.hpp"
#include "Match.hpp"

// 게임 진행 단계
enum class Phase : std::uint8_t {
	Waiting,	// 두 명 모두 입장(C2S_Enter)하기를 대기
	Select,		// 둘 다 입장, 캐릭터 선택과 준비
	Countdown,	// 둘 다 준비, startCountdown초 뒤 경기 시작
	Playing,	// 경기 중
	Paused,		// 경기 중 일시정지 (Match::tick, 남은 시간 멈춤)
};

// 게임 전체 흐름 (게임 로직 스레드에서만 실행)
// 매 틱 플레이어 작업큐 1P, 2P를 번갈아 전체 작업큐로 가져와 순서대로 실행 -> 단계 진행 -> 클라에 전송
// 대기 -> 선택 -> 카운트다운 -> 경기 (<-> 일시정지) -> (시간 종료) 대기, 도중에 나가도 대기로
// 패킷 처리, 전송, 소켓 닫기는 여기서만 함
class GameLogic {
public:
	// 타이머 시작, 첫 틱 예약
	static void init( );

	// job.playerNum의 플레이어 작업큐에 추가 (메인, 플레이어 스레드에서 호출)
	// Packet은 큐에 maxQueuedJobs개 이상 쌓여 있으면 넣지 않고 false, Join과 Leave는 항상 넣음
	static bool pushJob( const Job& job );

	// 다음 틱까지 남은 시간 (초), 0 이하면 틱을 돌릴 차례
	static double timeUntilNextTick( );

	// 한 틱 진행
	static void tick( );

private:
	// 플레이어 작업큐를 번갈아 전체 작업큐로 가져온 뒤 순서대로 모두 실행
	static void processJobs( );
	static void processJob( const Job& job );

	static void onPlayerJoin( std::uint8_t playerNum );
	static void onPlayerLeave( std::uint8_t playerNum );
	static void onPacket( std::uint8_t playerNum, const char* data, int size );

	// 게임에서 퇴장 처리: 경기 중단, 대기로, 상대에게 S2C_EnemyLeft
	// PlayerLeave나 전송 실패 때 호출, 이미 뺀 플레이어면 아무것도 안 함
	static void dropPlayer( std::uint8_t playerNum );

	// PlayerJoin을 처리했고 아직 PlayerLeave가 오지 않은 플레이어 수
	static int joinedCount( );

	// 입장, 입장 취소: 둘 다 입장하면 캐릭터 선택으로, 선택 중 취소하면 다시 대기로
	static void onEnter( std::uint8_t playerNum, const Protocol::C2S_Enter& enter );

	// 캐릭터 변경, 준비, 준비 취소
	static void onSelectCharacter( std::uint8_t playerNum, const Protocol::C2S_SelectCharacter& select );

	// 둘 다 준비했으면 카운트다운 시작
	static void tryStartCountdown( );

	// 경기 중 일시정지는 바로, 재개는 누가 요청하든 resumeCountdown초 뒤 (이미 그 상태면 무시)
	static void onPause( std::uint8_t playerNum, const Protocol::C2S_Pause& pause );

	// 한 플레이어의 캐릭터와 준비 상태를 두 명 모두에게 알림
	static void sendSelection( std::uint8_t playerNum );

	// 접속한 플레이어 모두의 선택 상태를 알림
	static void sendSelections( );

	// 두 명 모두에게 화면 전환 (S2C_ChangeScene)
	static void sendScene( Protocol::Scene scene );

	// 랜덤 스테이지와 두 캐릭터로 경기 시작
	static void startMatch( );

	// 시간 갱신, 단계별 진행 (카운트다운, 경기 한 틱)
	static void update( );

	// 이번 틱 결과를 클라에 전송
	static void render( );

	// 플레이어별 작업큐 (락 있음), [0] = 1P, [1] = 2P
	static std::array<JobQueue, Protocol::maxPlayers> playerQueues_;

	// 전체 작업큐, 게임 로직 스레드만 쓰므로 락 없음
	static std::queue<Job> jobs_;

	static double nextTick_;

	static Phase phase_;
	static float countdownT_;	// 경기 시작까지 남은 시간

	static Match match_;
	static std::uint8_t stage_;	// 1 ~ stageCount
	static bool started_;		// 이번 틱에 경기 시작 (render에서 S2C_GameStart 전송)
	static bool ended_;			// 이번 틱에 시간이 끝남 (render에서 S2C_GameEnd 전송)
	static bool goalScored_;	// 이번 틱에 골 (render에서 S2C_Goal 전송)
	static bool pauseChanged_;	// 이번 틱에 일시정지 상태가 바뀜 (render에서 S2C_Pause 전송)
	static std::uint8_t pausedBy_;	// 마지막으로 일시정지, 재개를 요청한 플레이어
	static float resumeT_;			// 일시정지가 풀리기까지 남은 시간, 0이면 재개 요청 없음

	// Join 처리 여부 (게임 로직 스레드 기준의 접속 인원, SessionManager와 따로 관리)
	static std::array<bool, Protocol::maxPlayers> joined_;

	// 플레이어별 입장 여부 (ARCADE를 누르고 로딩 화면에 들어옴)
	static std::array<bool, Protocol::maxPlayers> entered_;

	// 플레이어별 선택 중인 캐릭터와 준비 상태
	static std::array<Protocol::Character, Protocol::maxPlayers> characters_;
	static std::array<bool, Protocol::maxPlayers> ready_;
	static std::array<std::uint8_t, Protocol::maxPlayers> scores_;
};

#endif	// __game_logic_hpp
