#include "../include/Game.hpp"
#include "../include/LoadingScene.hpp"
#include "../include/Camera.hpp"
#include "../include/Background.hpp"
#include "../include/Button.hpp"
#include "../include/TextLabel.hpp"

void LoadingScene::entry( ) {
	auto centerX = Game::getRsl( ).x / 2.f;
	auto centerY = Game::getRsl( ).y / 2.f;

	auto bg = new Background( "loading_bg", "select_character_background.png", false );
	bg->setName( "loading_bg" );
	bg->setPos( PointFloat( centerX, centerY ) );
	addObject( ObjectType::Background, bg );

	auto title = new TextLabel( L"LOADING...", 100, RGB( 255, 225, 80 ) );
	title->setName( "loading_label" );
	title->setPos( PointFloat( centerX, centerY - 50.f ) );
	addObject( ObjectType::Overlay, title );

	auto message = new TextLabel( L"WAITING FOR OPPONENT", 32, RGB( 255, 255, 255 ) );
	message->setName( "loading_message" );
	message->setPos( PointFloat( centerX, centerY + 60.f ) );
	addObject( ObjectType::Overlay, message );

	auto backBtn = new Button( "loading_back_button", "back_button", true );
	backBtn->setName( "loading_back_button" );
	backBtn->setPos( PointFloat( 150.f, 665.f ) );
	addObject( ObjectType::Button, backBtn );

	Camera::setPos( { 0.f, 0.f } );
}

void LoadingScene::exit( ) {
	Scene::destroyObjGroups( );
}
