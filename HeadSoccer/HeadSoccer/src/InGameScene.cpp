#include "../include/InGameScene.hpp"
#include "../include/Camera.hpp"
#include "../include/Background.hpp"
#include "../include/Button.hpp"
#include "../include/CharacterInfo.hpp"
#include "../include/Stopwatch.hpp"
#include "../include/Player.hpp"
#include "../include/Ball.hpp"
#include "../include/GoalManager.hpp"
#include "../include/HealthBar.hpp"
#include "../include/TextLabel.hpp"
#include "GameConstants.hpp"

// 경기장 번호 (S2C_GameStart로 서버가 정함)
StageNumber stageNum = StageNumber::None;
extern CharacterInfo player1;
extern CharacterInfo player2;

int p1GoalScore = 0;
int p2GoalScore = 0;

void InGameScene::entry( ) {
	// 경기장 배경은 stage1.png ~ stage4.png
	assert( stageNum >= StageNumber::Stage1 && stageNum <= StageNumber::Stage4 );
	auto stageFile = "stage" + std::to_string( etoi( stageNum ) ) + ".png";
	auto stageBg = new Background( stageFile, stageFile, true );
	stageBg->setName( "stage_bg" );
	stageBg->setPos( PointFloat( 640.f, 360.f ) );
	addObject( ObjectType::Background, stageBg );

	auto timeUi = new Background( "time_ui", "time2.png", true );
	timeUi->setName( "time_ui" );
	timeUi->setPos( PointFloat( 640.f, 60.f ) );
	addObject( ObjectType::TimeUI, timeUi );

	auto stopwatch = new Stopwatch( PointFloat( 640.f, 80.f ) );
	stopwatch->setName( "stopwatch" );
	addObject( ObjectType::TimeUI, stopwatch );

	auto p1 = new Player( player1.name( ), "left", 1 );
	p1->setName("player1");
	p1->setPos( PointFloat( GameConst::p1StartX, GameConst::p1StartY ) );
	addObject(ObjectType::Player, p1);

	auto p2 = new Player( player2.name( ), "right", 2 );
	p2->setName("player2");
	p2->setPos( PointFloat( GameConst::p2StartX, GameConst::p2StartY ) );
	addObject(ObjectType::Player, p2);

	auto p1HealthBar = new HealthBar( p1, false );
	p1HealthBar->setName( "player1_health_bar" );
	addObject( ObjectType::Overlay, p1HealthBar );

	auto p2HealthBar = new HealthBar( p2, true );
	p2HealthBar->setName( "player2_health_bar" );
	addObject( ObjectType::Overlay, p2HealthBar );

	auto ball = new Ball("ball");
	ball->setName("ball");
	ball->setPos( PointFloat( GameConst::ballStartX, GameConst::ballStartY ) );
	addObject(ObjectType::Ball, ball);

	// 이미지는 키로 캐시되므로 파일 이름을 키로 사용 (고정 키면 첫 경기 국기가 남음)
	auto player1Flag = new Background( player1.largeFlag( ), player1.largeFlag( ), true );
	player1Flag->setName( "player1_flag" );
	player1Flag->setPos( PointFloat( 460.f, 60.f ) );
	addObject( ObjectType::InGameUI, player1Flag );

	auto player2Flag = new Background( player2.largeFlag( ), player2.largeFlag( ), true );
	player2Flag->setName( "player2_flag" );
	player2Flag->setPos( PointFloat( 820.f, 60.f ) );
	addObject( ObjectType::InGameUI, player2Flag );

	p1GoalScore = 0;
	p2GoalScore = 0;

	// draws both scores and the goal screen, so it goes in the last group to render on top
	auto goalManager = new GoalManager( );
	addObject( ObjectType::Overlay, goalManager );

	// 일시정지 문구, S2C_Pause를 받으면 Game::applyPause가 채움 (골 화면보다 위에 그림)
	auto pauseLabel = new TextLabel( L"", 96, RGB( 255, 255, 255 ) );
	pauseLabel->setName( "pause_label" );
	pauseLabel->setPos( PointFloat( 640.f, 330.f ) );
	addObject( ObjectType::Overlay, pauseLabel );

	auto leftGoalPost = new Background( "goalpost_left", "goalpost_left.png", true );
	leftGoalPost->setName( "goalpost_left" );
	leftGoalPost->setPos( PointFloat( -20.f, 550.f ) );
	addObject( ObjectType::GoalPost, leftGoalPost );

	auto rightGoalPost = new Background( "goalpost_right", "goalpost_right.png", true );
	rightGoalPost->setName( "goalpost_right" );
	rightGoalPost->setPos( PointFloat( 1300.f, 550.f ) );
	addObject( ObjectType::GoalPost, rightGoalPost );
	
	Camera::setPos( { 0.f, 0.f } );
	// 충돌 판정은 모두 서버가 함 (결과는 S2C_GameState, S2C_Ball로 받음)
}

void InGameScene::exit( ) {
	Scene::destroyObjGroups( );
}
