#ifndef __protocol_hpp
#define __protocol_hpp

#include <cstdint>

// 서버와 클라이언트가 같이 쓰는 패킷 정의
// 양쪽 모두 Windows(리틀 엔디언)라 구조체를 그대로 보냄 (1바이트 정렬)

namespace Protocol {

	constexpr std::uint16_t serverPort = 9000;
	constexpr int maxPlayers = 2;
	constexpr std::uint16_t maxPacketSize = 64;	// 받을 수 있는 패킷 최대 크기 (서버, 클라 공통)

	enum class PacketType : std::uint8_t {
		// 클라 -> 서버
		C2S_SelectCharacter = 1,
		C2S_Input,
		C2S_Pause,

		// 서버 -> 클라
		S2C_Login = 101,
		S2C_ChangeScene,
		S2C_CharacterSelected,
		S2C_GameStart,
		S2C_GameState,
		S2C_Ball,
		S2C_Goal,
		S2C_GameEnd,
		S2C_EnemyLeft,
		S2C_Frame,
		S2C_Collision,
		S2C_Pause,			// 맨 뒤에 붙여 기존 번호 유지
	};

	// S2C_ChangeScene::scene (클라 SceneType과 순서 같음)
	enum class Scene : std::uint8_t {
		Title,
		SelectCharacter,
		InGame,
		Result,
	};

	// 이름순 (ImageStorage의 map 순서와 같음)
	enum class Character : std::uint8_t {
		America,
		Argentina,
		France,
		Korea,
	};

	// C2S_Input::keys 비트
	// 클라이언트는 자기 키만 보냄 (A 왼쪽, D 오른쪽, W 점프, S 발차기)
	// 대시는 따로 비트를 두지 않고 서버가 Left, Right 비트가 꺼지는 순간을 보고 판정
	enum InputKey : std::uint8_t {
		KeyLeft = 1 << 0,
		KeyRight = 1 << 1,
		KeyJump = 1 << 2,
		KeyKick = 1 << 3,
	};

	// 정의된 비트 전체, 받은 keys에서 이 밖의 비트는 무시
	constexpr std::uint8_t inputKeyMask = KeyLeft | KeyRight | KeyJump | KeyKick;

	enum class PlayerAnim : std::uint8_t {
		Idle,
		RunFront,
		RunBack,
		Kick,
	};

	// S2C_Collision::type
	enum class CollisionType : std::uint8_t {
		PlayerPlayer,
		BallPlayer,
		PlayerGoalPost,
		BallGoalPost,
	};

	// S2C_Collision::goalPost
	enum class GoalPost : std::uint8_t {
		None,
		Left,
		Right,
	};

#pragma pack( push, 1 )

	struct PacketHeader {
		std::uint16_t size;		// 헤더 포함 전체 크기
		PacketType type;
	};

	// ---------------- 클라 -> 서버 ----------------

	// 캐릭터 선택 중 및 확정
	struct C2S_SelectCharacter {
		PacketHeader header{ sizeof( C2S_SelectCharacter ), PacketType::C2S_SelectCharacter };
		Character character;
		std::uint8_t confirmed;	// 0: 선택 중, 1: 확정
	};

	// 누르고 있는 키, 바뀔 때만 보냄
	struct C2S_Input {
		PacketHeader header{ sizeof( C2S_Input ), PacketType::C2S_Input };
		std::uint8_t keys;		// InputKey 비트
	};

	// 일시정지, 재개 요청 (경기 중에만 받음)
	// 원하는 상태를 담아서 두 명이 동시에 눌러도 한 번만 바뀜
	struct C2S_Pause {
		PacketHeader header{ sizeof( C2S_Pause ), PacketType::C2S_Pause };
		std::uint8_t paused;	// 1: 일시정지 요청, 0: 재개 요청
	};

	// ---------------- 서버 -> 클라 ----------------

	// 접속한 플레이어 번호
	struct S2C_Login {
		PacketHeader header{ sizeof( S2C_Login ), PacketType::S2C_Login };
		std::uint8_t playerNum;	// 1(왼쪽) 또는 2(오른쪽)
	};

	// 서버가 정한 화면으로 전환
	struct S2C_ChangeScene {
		PacketHeader header{ sizeof( S2C_ChangeScene ), PacketType::S2C_ChangeScene };
		Scene scene;
	};

	// 상대 캐릭터 선택 확인용
	struct S2C_CharacterSelected {
		PacketHeader header{ sizeof( S2C_CharacterSelected ), PacketType::S2C_CharacterSelected };
		std::uint8_t playerNum;
		Character character;
		std::uint8_t confirmed;
	};

	// 경기장과 두 캐릭터를 알리고 경기 시작
	struct S2C_GameStart {
		PacketHeader header{ sizeof( S2C_GameStart ), PacketType::S2C_GameStart };
		std::uint8_t stage;		// 1 ~ 4, 서버가 랜덤으로 정함
		Character p1Character;
		Character p2Character;
	};

	struct PlayerState {
		float x;
		float y;
		std::uint8_t hp;		// 0 ~ 100
		PlayerAnim anim;
		std::uint8_t stunned;	// 1이면 기절
	};

	// 두 플레이어 상태, 점수 (남은 시간은 S2C_Frame)
	struct S2C_GameState {
		PacketHeader header{ sizeof( S2C_GameState ), PacketType::S2C_GameState };
		PlayerState players[ maxPlayers ];	// [0] = 1P, [1] = 2P
		std::uint8_t scores[ maxPlayers ];
	};

	// 공 위치와 속도 (속력, 방향)
	struct S2C_Ball {
		PacketHeader header{ sizeof( S2C_Ball ), PacketType::S2C_Ball };
		float x;
		float y;
		float vx;
		float vy;
	};

	// 골 발생 후 종합 점수
	struct S2C_Goal {
		PacketHeader header{ sizeof( S2C_Goal ), PacketType::S2C_Goal };
		std::uint8_t scores[ maxPlayers ];
	};

	// 게임 종료 후 최종 점수
	struct S2C_GameEnd {
		PacketHeader header{ sizeof( S2C_GameEnd ), PacketType::S2C_GameEnd };
		std::uint8_t scores[ maxPlayers ];
	};

	// 게임 중 상대 접속 종료
	struct S2C_EnemyLeft {
		PacketHeader header{ sizeof( S2C_EnemyLeft ), PacketType::S2C_EnemyLeft };
	};

	// 서버 프레임 정보, 매 틱 전송 (클라는 받은 dt로 한 프레임 갱신)
	struct S2C_Frame {
		PacketHeader header{ sizeof( S2C_Frame ), PacketType::S2C_Frame };
		std::uint32_t frame;	// 서버 프레임 번호
		float dt;				// 이번 프레임 델타 타임 (초)
		std::uint16_t fps;		// 서버 초당 프레임 수
		std::uint16_t remainTime;	// 경기 남은 시간 (초)
		std::uint8_t finished;	// 1이면 경기 시간 종료
		std::uint8_t countdown;	// 시작 대기, 일시정지 재개 대기 3, 2, 1 / 0이면 표시하지 않음
	};

	// 충돌이 시작될 때 한 번만 보냄 (닿아 있는 동안 매 틱 보내지 않음)
	// 충돌 후 위치와 속도는 같은 틱의 S2C_GameState, S2C_Ball로 받음
	struct S2C_Collision {
		PacketHeader header{ sizeof( S2C_Collision ), PacketType::S2C_Collision };
		CollisionType type;
		std::uint8_t playerNum;	// 부딪힌 플레이어 1, 2 (PlayerPlayer, BallGoalPost는 0)
		GoalPost goalPost;		// 부딪힌 골대 (골대가 없는 충돌은 None)
		float x;				// 충돌 지점 (이펙트, 사운드 위치용)
		float y;
	};

	// 일시정지 상태가 바뀌었을 때만 보냄
	struct S2C_Pause {
		PacketHeader header{ sizeof( S2C_Pause ), PacketType::S2C_Pause };
		std::uint8_t paused;	// 1이면 일시정지
		std::uint8_t playerNum;	// 요청한 플레이어
	};

#pragma pack( pop )

	static_assert( sizeof( PacketHeader ) == 3 );
	static_assert( sizeof( C2S_SelectCharacter ) == 5 );
	static_assert( sizeof( C2S_Input ) == 4 );
	static_assert( sizeof( C2S_Pause ) == 4 );
	static_assert( sizeof( S2C_Login ) == 4 );
	static_assert( sizeof( S2C_ChangeScene ) == 4 );
	static_assert( sizeof( S2C_CharacterSelected ) == 6 );
	static_assert( sizeof( S2C_GameStart ) == 6 );
	static_assert( sizeof( PlayerState ) == 11 );
	static_assert( sizeof( S2C_GameState ) == 27 );
	static_assert( sizeof( S2C_Ball ) == 19 );
	static_assert( sizeof( S2C_Goal ) == 5 );
	static_assert( sizeof( S2C_GameEnd ) == 5 );
	static_assert( sizeof( S2C_EnemyLeft ) == 3 );
	static_assert( sizeof( S2C_Frame ) == 17 );
	static_assert( sizeof( S2C_Collision ) == 14 );
	static_assert( sizeof( S2C_Pause ) == 5 );

	// 가장 큰 패킷도 maxPacketSize 안에 들어가야 함
	static_assert( sizeof( S2C_GameState ) <= maxPacketSize );

}	// namespace Protocol

#endif	// __protocol_hpp
