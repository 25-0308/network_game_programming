#include "../include/ResourceHandler.hpp"

Image* ResourceHandler::loadImage( const std::string& key, const std::string& filePath, bool premultipliedAlpha ) {
	auto img = findImage( key );
	if ( img ) {
		return img;
	}
	
	img = new Image( filePath, premultipliedAlpha );
	images_.insert( { key, img } );

	return img;
}

// 실행 경로 기준 assets 폴더에서 불러옴 (시작할 때 assets가 있는 폴더로 맞춰 둠)
Image* ResourceHandler::loadAsset( const std::string& key, const std::string& fileName, bool premultipliedAlpha ) {
	return loadImage( key, fs::canonical( "assets/" + fileName ).string( ), premultipliedAlpha );
}

Image* ResourceHandler::findImage( const std::string& key ) {
	auto img = images_.find( key );

	if ( img == images_.end( ) )
		return nullptr;

	assert( img->second != nullptr );

	return img->second;
}

std::map<std::string, Image*> ResourceHandler::images_;
