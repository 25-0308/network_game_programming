#ifndef __loading_scene_hpp
#define __loading_scene_hpp

#include "Scene.hpp"

// 상대가 입장할 때까지 기다리는 화면
class LoadingScene : public Scene {
public:
	LoadingScene( ) {}
	LoadingScene( std::string_view sceneName )
		: Scene( sceneName ) {}

	virtual ~LoadingScene( ) { }

	void entry( ) override;
	void exit( ) override;
};

#endif	// __loading_scene_hpp
