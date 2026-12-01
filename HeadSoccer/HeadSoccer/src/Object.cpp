#include "../include/Object.hpp"

Object::Object( )
	: name_( ), pos_( ),
	alive_{ true },
	animator_{ nullptr } {}

Object::Object( const std::string& name, const PointFloat& pos )
	: name_( name ), pos_( pos ),
	alive_{ true },
	animator_{ nullptr } {}

Object::Object( const Object& other )
	: name_( other.name_ ), pos_( other.pos_ ),
	alive_{ true },
	animator_{ nullptr }
{
	if ( other.animator_ ) {
		createAnimator( );
		// *animator_ = *other.animator_;	복사 할당 연산자도 구현해야 할 듯? Animator, Animation 둘 다
	}
}

Object::Object( Object&& other ) noexcept
	: name_( std::move( other.name_ ) ),
	pos_( std::move( other.pos_ ) ),
	alive_{ std::exchange( other.alive_, false ) },
	animator_{ std::exchange( other.animator_, nullptr ) } {}
