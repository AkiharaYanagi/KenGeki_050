//=================================================================================================
//
// DispBreak ヘッダファイル
//
//=================================================================================================
#pragma once

//-------------------------------------------------------------------------------------------------
// ヘッダファイルのインクルード
//-------------------------------------------------------------------------------------------------
#include "Game.h"
#include "../BtlParam.h"


//-------------------------------------------------------------------------------------------------
// 宣言
//-------------------------------------------------------------------------------------------------
namespace GAME
{

	class DispBreak : public TASK_VEC
	{
		PLAYER_ID	m_playerID {_PLAYER_NUM };		//プレイヤ表示側

		int32_t		m_value { 10000 };	//ブレイクゲージ値
		P_GrpStr	m_strValue;			//数値

		//P_PrmCircle	m_ccl;				//円形表示

		P_PrmRect	m_rectBg;			//矩形背景表示
		P_PrmRect	m_rect;				//矩形表示
		P_Grp		m_Break;			//Break表示

	public:
		DispBreak ();
		DispBreak ( const DispBreak & rhs ) = delete;
		~DispBreak ();

		//プレイヤ別(1p,2p)のゲージ類の表示部のみ初期化
		void LoadPlayer ( PLAYER_ID playerID );

		//更新
		void Update ( const BtlParam & btlPrm );

		//表示切替
		void On ();
		void Off ();

		//戦闘終了
		void EndBattle ();

	private:

		void CLR ( bool hit, int32_t value );
		void CLR_Red ();
		void CLR_Blue ();
		void CLR_White ();
		void CLR_Gray ();


		static const float BG_POS_X_1P;
		static const float BG_POS_X_2P;
		static const float BG_POS_Y;

		static const float HND_POS_X_1P;
		static const float HND_POS_X_2P;
		static const float HND_POS_Y;
		static const float HND_ROT_X;
		static const float HND_ROT_Y;

		static const float Z_GAUGE_ACCEL;

		static const int32_t RECT_W;
		static const int32_t RECT_H;
	};


	using P_DispBreak = std::shared_ptr < DispBreak >;


}	//namespace GAME

