#include "../include/Button.hpp"
#include "../include/PointFloat.hpp"
#include "../include/ResourceHandler.hpp"
#include "../include/EventHandler.hpp"
#include "../include/InputHandler.hpp"
#include "../include/Camera.hpp"
#include "../include/SceneHandler.hpp"
#include "../include/ImageStorage.hpp"
#include "../include/Game.hpp"

Button::Button( const std::string& key, const std::string& fileName, bool premultipliedAlpha )
	: bMouseOn_{ false }, bLbtnDown_{ false }
{
	imageOff_ = ResourceHandler::loadAsset( key + "_off", fileName + "_off.png", premultipliedAlpha );
	imageOn_ = ResourceHandler::loadAsset( key + "_on", fileName + "_on.png", premultipliedAlpha );
}

void Button::update( ) {
	auto bLbtnTap = InputHandler::getKeyState( Key::MouseLbtn ) == KeyState::Tap;
	auto bLbtnAway = InputHandler::getKeyState( Key::MouseLbtn ) == KeyState::Away;
	
	if ( mouseOnCheck( ) ) {
		if ( bLbtnTap ) {
			bLbtnDown_ = true;
		}
		else if ( bLbtnAway ) {
			if ( bLbtnDown_ ) {
				mouseLbtnClicked( );
			}
			bLbtnDown_ = false;
		}
	}
	else {
		if ( bLbtnAway ) {
			bLbtnDown_ = false;
		}
	}

	componentUpdate( );
}

void Button::update( bool selected ) {
    // 서버 선택 표시만 반영하고, 마우스 입력은 프레임 update()에서 한 번 처리한다.
	resetImageState( );
	if ( selected ) {
		imageOff_ = imageOn_;
	}

	componentUpdate( );
}

void Button::render( HDC hdc ) {
	auto relativePos = pos_ - Camera::getPos( );

	if ( bMouseOn_ ) {
		imageOn_->draw( hdc, relativePos );
	}
	else {
		imageOff_->draw( hdc, relativePos );
	}

	componentRender( hdc );
}

bool Button::mouseOnCheck( ) {
	auto mousePos = InputHandler::getMousePos( );

	auto objPos = getPos( );
	auto objScale = PointFloat( 
		static_cast<float>( imageOff_->width( ) ),
		static_cast<float>( imageOff_->height( ) )
	);

	if ( mousePos.x >= objPos.x - objScale.x / 2.f && mousePos.x <= objPos.x + objScale.x / 2.f
		&& mousePos.y >= objPos.y - objScale.y / 2.f && mousePos.y <= objPos.y + objScale.y / 2.f ) {
		bMouseOn_ = true;
		return true;
	}
	else {
		bMouseOn_ = false;
		return false;
	}
}

void Button::mouseLbtnClicked( ) {
	auto name = getName( );

	if ( name == "arcade_btn" ) {
		EventHandler::addEvent(
			Event{
				.type = EventType::ChangeScene,
				.wParam = static_cast<DWORD_PTR>( SceneType::SelectCharacter )
			}
		);
	}
	else if ( name == "left_up_button" || name == "right_up_button"
		|| name == "left_down_button" || name == "right_down_button" ) {
		// 이름에서 어느 쪽(left, right) 목록을 몇 칸(up +1, down -1) 넘길지 읽음
		auto side = name.substr( 0, name.find( '_' ) );
		auto delta = name.find( "_up_" ) != std::string::npos ? 1 : -1;
		EventHandler::addEvent(
			Event{
				.type = EventType::UpdateIndex,
				.wParam = static_cast<DWORD_PTR>( delta ),
				.lParam = reinterpret_cast<DWORD_PTR>( SceneHandler::getCurrScene( )->getObjectByName( "image_storage_" + side ) )
			}
		);
	}
	else if ( name == "character_back_button" ) {
		if ( !Game::canBack( ) ) {
			return;
		}
		Game::sendSelection( false );
		EventHandler::addEvent(
			Event{
				.type = EventType::ChangeScene,
				.wParam = static_cast<DWORD_PTR>( SceneType::Title )
			}
		);
	}
	else if ( name == "result_exit_button" ) {
		PostQuitMessage( 0 );
	}
	else if ( name == "result_retry_button" ) {
		Game::returnToTitle( );
	}
	else if ( name == "character_next_button" ) {
		Game::toggleReady( );
	}
}

void Button::resetImageState( ) {
	imageOn_ = ResourceHandler::findImage( getName( ) + "_on" );
	imageOff_ = ResourceHandler::findImage( getName( ) + "_off" );
}
