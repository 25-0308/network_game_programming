#include "../include/Background.hpp"
#include "../include/ResourceHandler.hpp"
#include "../include/Camera.hpp"

#include <iostream>

Background::Background( const std::string& key, const std::string& fileName, bool premultipliedAlpha ) {
	image_ = ResourceHandler::loadAsset( key, fileName, premultipliedAlpha );
}

void Background::render( HDC hdc ) {
	auto cameraPos = Camera::getPos( );
	auto relativePos = pos_ - cameraPos;

	image_->draw( hdc, relativePos );

	componentRender( hdc );
}
