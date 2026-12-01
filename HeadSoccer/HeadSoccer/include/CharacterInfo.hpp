#ifndef __character_info_hpp
#define __character_info_hpp

#include "Protocol.hpp"

#include <array>
#include <string>

// 캐릭터 이미지 이름 앞부분과 국기 파일 (Protocol::Character 순서 = 이름순)
constexpr std::array<const char*, 4> characterNames{ "america", "argentina", "france", "korea" };
constexpr std::array<const char*, 4> characterFlags{ "a_flag.png", "ag_flag.png", "f_flag.png", "k_flag.png" };

// 경기 시작 때 서버가 정한 캐릭터 (S2C_GameStart)
class CharacterInfo
{
public:
	void set( Protocol::Character character ) { index_ = static_cast<std::size_t>( character ); }

	// 이미지 이름 앞부분 (예: korea -> korea_player_left.png)
	std::string name( ) const { return characterNames[ index_ ]; }

	// 경기 화면 위쪽 큰 국기 (예: k_flag.png -> k_flag_large.png)
	std::string largeFlag( ) const {
		auto flag = std::string( characterFlags[ index_ ] );
		return flag.substr( 0, flag.find( '.' ) ) + "_large.png";
	}

private:
	std::size_t index_ = 0;
};

#endif	// __character_info_hpp
