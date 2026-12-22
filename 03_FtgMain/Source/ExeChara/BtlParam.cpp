//=================================================================================================
//
//	バトルパラメータ
//
//=================================================================================================

//-------------------------------------------------------------------------------------------------
// ヘッダファイルのインクルード
//-------------------------------------------------------------------------------------------------
#include "BtlParam.h"
#include "03_FtgMain/G_Ftg.h"
#include "Main/ExeChara.h"
#include "Frame.h"
#include "Action.h"


//-------------------------------------------------------------------------------------------------
// 定義
//-------------------------------------------------------------------------------------------------
namespace GAME
{
	//クラス内定数
	const int32_t BtlParam::RecoveryWhiteDamage_Time = 360;
	const int32_t BtlParam::RecoveryWhiteDamage = 4;
	const int32_t BtlParam::RecoveryRedDamage_Time = 10;


	BtlParam::BtlParam ()
	{
		LoadTimer ();
	}


	//コピーコンストラクタ
	BtlParam::BtlParam ( const BtlParam & rhs )
	{
		m_posChara = rhs.m_posChara;		//キャラ位置
		m_tempPt = rhs.m_tempPt;			//一時保存
		m_dirRight = rhs.m_dirRight;		//向き(右：正, 左：逆)
		m_inertial = rhs.m_inertial;		//慣性
		m_dashInertial = rhs.m_dashInertial;	//ダッシュ慣性
		m_vel = rhs.m_vel;			//速度
		m_acc = rhs.m_acc;			//加速度
		m_g = rhs.m_g;				//重力
		m_vg = rhs.m_vg;			//重力(計算用)

		m_life = rhs.m_life;		//ライフ
		m_balance = rhs.m_balance;	//バランス
		m_mana = rhs.m_mana;		//マナ
		m_accel = rhs.m_accel;		//アクセル

		m_break = rhs.m_break;		//ブレイク
		m_bBreak = rhs.m_bBreak;		//ブレイク状態フラグ
		m_bBreakHit = rhs.m_bBreakHit;	//ブレイク状態ヒットフラグ
		m_bBreakOn = rhs.m_bBreakOn;	//ブレイク開始フラグ
		m_breakPush = rhs.m_breakPush;	//ブレイク中ボタン回数

		m_balance_max = rhs.m_balance_max;	//バランス最大値
		m_white_damage = rhs.m_white_damage;	//白ダメージ
		m_red_damage = rhs.m_red_damage;	//赤ダメージ
		m_recovering_stamina = rhs.m_recovering_stamina;	//スタミナ回復制限

		m_power = rhs.m_power;			//実効攻撃値
		m_damaged = rhs.m_damaged;		//くらいフラグ
		m_hitEst = rhs.m_hitEst;		//攻撃成立フラグ
		m_guardEst = rhs.m_guardEst;	//ガード成立フラグ
		m_FirstEf = rhs.m_FirstEf;		//初回Efフラグ
		m_FirstSE = rhs.m_FirstSE;		//初回SEフラグ
		m_FirstSE_HS = rhs.m_FirstSE_HS;		//初回SEフラグ(ヒットストップ)
		m_FirstSE_Scp = rhs.m_FirstSE_Scp;		//初回SEスクリプトID
		m_FirstVC = rhs.m_FirstVC;		//初回VCフラグ
		m_ForcedChange = rhs.m_ForcedChange;	//強制変更
		m_clang = rhs.m_clang;			//打合発生フラグ
		m_transit = rhs.m_transit;		//スクリプト遷移したフレーム
		m_lurch;		//のけぞり(キャンセル不可)時間追加
		m_wait = rhs.m_wait;			//入力を一時停止
		m_stop = rhs.m_stop;			//入力、スクリプト処理を一時停止

		//タイマはコピーしない
		LoadTimer ();

		m_blackOut = rhs.m_blackOut;		//暗転
		m_scpStop = rhs.m_scpStop;			//スクリプトからの停止
		m_whiteOut = rhs.m_whiteOut;		//白転
		m_wall_break = rhs.m_wall_break;	//壁割り

		m_hitNum = rhs.m_hitNum;				//同一アクション内ヒット数
		m_chainHitNum = rhs.m_chainHitNum;		//連続ヒット数　(別アクション)
		m_chainDamage = rhs.m_chainDamage;		//連続ヒットダメージ
		mn_AirDash = rhs.mn_AirDash;			//空中ダッシュ回数

		m_acc_recoil = rhs.m_acc_recoil;		//反動(ノックバック)加速度
		m_vel_recoil = rhs.m_vel_recoil;		//反動(ノックバック)速度
		m_pos_x_recoil = rhs.m_pos_x_recoil;	//反動(ノックバック)位置

		m_nActTransit = rhs.m_nActTransit;		//アクション移行回数
		m_taikou = rhs.m_taikou;				//剣撃対抗
		m_acc_Taikou = rhs.m_acc_Taikou;		//剣撃対抗加速度

		m_reviseThrow = rhs.m_reviseThrow;		//投げ後の連続技中補正
		m_reviseOverDrive = rhs.m_reviseOverDrive;		//超必後の連続技中補正
		m_confirmed_revise = rhs.m_confirmed_revise;		//最終確定補正値

		m_patternLimit = rhs.m_patternLimit;		//永久パターン制限システム
	}

	BtlParam::~BtlParam ()
	{
	}


	void BtlParam::ParamInit ( P_Param p )
	{
		m_pParam = p;
	}

	void BtlParam::SetpChara ( P_Chara p )
	{
		m_pChara = p;
	}

	void BtlParam::SetwpExeChara ( WP_ExeChara pExeChara, WP_ExeChara pOther )
	{
		m_pExeChara = pExeChara;
		m_pOther = pOther;
	}


	void BtlParam::LoadTimer ()
	{
		//タイマの初期化
		m_tmrHitstop	= MakeTimer ( HITSTOP_TIME );	//ヒットストップ
		m_tmrDown		= MakeTimer ( DOWN_TIME );		//ダウンタイマ
		m_tmrEnd		= MakeTimer ( END_TIME );		//終了状態タイマ
		m_tmrScpStop	= MakeTimer ();	//ストップタイマ
		m_tmrHitPitch	= MakeTimer ();	//ヒット間隔タイマ
		m_tmrLurch		= MakeTimer ();	//のけぞりタイマ
		m_tmrVib		= MakeTimer ();	//個別振動
		m_tmrOfstCncl	= MakeTimer ();	//相殺キャンセルタイマ
		m_tmrWhiteDamage= MakeTimer ();	//白ダメージ
		m_tmrTaikou		= MakeTimer ();	//剣撃対抗受付タイマ

		//アクション終了時にクリアしない(リセット時はクリア)(手動でMove())
		m_tmrTaikouOn	= std::make_shared < Timer > ();	//剣撃対抗成立後タイマ
		m_tmrTaikouNG	= std::make_shared < Timer > ();	//剣撃対抗受付不可タイマ
		m_tmrTrainingGuard = std::make_shared < Timer > ();	//トレモ：連続ヒット切れガード成立
		m_tmrThrowInv = std::make_shared < Timer > ();	//やられ後投げ無敵タイマ
	}

	P_Timer BtlParam::MakeTimer ( UINT targetTime )
	{
		P_Timer ptmr = std::make_shared < Timer > ( targetTime );
		m_timers.push_back ( ptmr );
		return ptmr;
	}

	void BtlParam::PosInit ()
	{
		//初期位置
		if ( PLAYER_ID_1 == m_playerID )
		{
			m_posChara = VEC2 ( PLAYER_1_BASE_X, PLAYER_1_BASE_Y );
			m_dirRight = true;
		}
		else if ( PLAYER_ID_2 == m_playerID )
		{
			m_posChara = VEC2 ( PLAYER_2_BASE_X, PLAYER_2_BASE_Y );
			m_dirRight = false;
		}
	}

	void BtlParam::Init ()
	{
		//ゲームパラメータ
		m_life = LIFE_START;
		m_balance = BALANCE_START;
		m_balance_max = BALANCE_START;
		m_mana = MANA_START;
		m_accel = ACCEL_START;
		m_white_damage = 0;
		m_red_damage = 0;
		m_recovering_stamina = T;

		m_break = BREAK_START;
		m_bBreak = F;
		m_bBreakHit = F;
		m_bBreakOn = F;
		m_breakPush = 0;
		m_bBreakDisp = F;

		m_power = 0;

		m_hitEst = false;
		m_guardEst = false;
		m_FirstEf = false;
		m_FirstSE = false;
		m_FirstSE_HS = false;
		m_FirstSE_Scp = SE_SCP_NONE;		//初回SEスクリプトID
		m_FirstVC = false;

		m_inertial = VEC2 ( 0, 0 );
		m_dashInertial = VEC2 ( 0, 0 );
		m_vel = VEC2 ( 0, 0 );
		m_acc = VEC2 ( 0, 0 );

		m_hitDrop = 0;

		EndAction ();

		PosInit ();

		m_wait = false;
		m_stop = false;

		AllTmr_Clear ();
		m_tmrTaikouOn->Clear();	//剣撃対抗成立後タイマ
		m_tmrTaikouNG->Clear();	//剣撃対抗受付不可タイマ
		m_tmrTrainingGuard->Clear();	//トレモ：連続ヒット切れガード成立
		m_tmrThrowInv->Clear();	//やられ後投げ無敵タイマ

		m_hitNum = 0;
		m_chainHitNum = 0;
		m_chainDamage = 0;
		mn_AirDash = 0;		//ver0.65 漏れていたのを追加

		//反動(ノックバック)
		m_acc_recoil = 0;
		m_vel_recoil = 0;
		m_pos_x_recoil = 0;

		m_acc_Taikou = 0;	//剣撃対抗加速度
		m_chain_Taikou = 0;	//剣撃対抗回数


		//@info Result用などシーン通して使うものはInitで初期化しない
		//m_nActTransit

		m_taikou = F;

		m_reviseThrow = 1.f;
		m_reviseOverDrive = 1.f;
		m_confirmed_revise = 1.f;

		m_reina_od_vx = 0;

		m_patternLimit = 0;	//永久パターン制限システム
	}

	void BtlParam::TimerMove ()
	{
		//手動ムーブ
		m_tmrTaikouOn->Move ();
		m_tmrTaikouNG->Move ();
		m_tmrTrainingGuard->Move ();
		m_tmrThrowInv->Move ();

		for ( P_Timer ptmr : m_timers )
		{
			ptmr->Move ();
		}

		//--------------------------------
		//毎フレーム、ヒットストップ時も計算するためここで処理
		//ある意味タイマ処理
		BreakGauge ();
	}

	//------------------------------------------------
	void BtlParam::TrainingReset ()
	{
		Init ();
		m_mana = MANA_MAX;
	}



	//------------------------------------------------
	//アクション終了時
	void BtlParam::EndAction ()
	{
		m_clang = false;
		m_hitEst = false;
		m_guardEst = false;
		m_FirstEf = false;
		m_FirstSE = false;
		m_FirstSE_HS = false;
		m_FirstSE_Scp = SE_SCP_NONE;		//初回SEスクリプトID
		m_FirstVC = false;
		m_ForcedChange = false;
		m_lurch = 0;
		AllTmr_Clear ();
		m_hitNum = 0;
		m_hitDrop = 0;
		m_vib = 0;
	}


	//フレーム処理開始時
	void BtlParam::FrameInit ()
	{
		m_taikou = F;
	}

	//フレーム処理開始時
	void BtlParam::FrameEnd ()
	{
		m_bBreakHit = F;
	}


	//連続ヒット関連リセット
	void BtlParam::ChainReset ()
	{
		//連続ヒット数のリセット
		m_chainHitNum = 0;

		//連続ヒットダメージのリセット
		m_chainDamage = 0;

		//補正
		m_reviseThrow = 1.f;
		m_reviseOverDrive = 1.f;
		m_confirmed_revise = 1.f;

		//剣撃対抗不可
		m_tmrTaikouNG->Reset ();

		//相手の剣撃対抗回数
		m_pOther.lock ()->GetrBtlPrm().SetChain_Taikou ( 0 );
	}


	//------------------------------------------------
	//位置計算
	// ■ 毎フレーム１回　（ヒットストップ時は計算しない）
	void BtlParam::CalcPos ( P_Frame pFrm )
	{
		//------------------------
		//スクリプト値
		VEC2 vel = pFrm->Get_FP_B().Vel.Get();
		VEC2 acc = pFrm->Get_FP_B().Acc.Get();

		//------------------------
		// 位置 (xのみ向きを乗算)
		m_tempPt = GetPos ();		//一時保存
		float dir = GetDirRight () ? 1.f : -1.f;		//向き

		//------------------------
		// 慣性
#if 0
		//攻撃(スクリプト遷移)時、現在の慣性を反映する
		//加速度(慣性)
		if ( m_transit )
		{
			m_inertial = m_pScript->GetAcc ();
			float dir = m_dirRight ? 1.f : -1.f;
			m_ptChara += dir * m_inertial;
		}

		// 慣性の減少
		if ( m_inertial.x > 0 )
		{
			m_inertial.x -= 0.3f;
			if ( m_inertial.x < 0 ) { m_inertial.x = 0; }
		}
		else
		{
			m_inertial.x += 0.3f;
			if ( m_inertial.x > 0 ) { m_inertial.x = 0; }
		}

		if ( m_inertial.y > 0 )
		{
			m_inertial.y -= 0.3f;
			if ( m_inertial.y < 0 ) { m_inertial.y = 0; }
		}
		else
		{
			m_inertial.y += 0.3f;
			if ( m_inertial.y > 0 ) { m_inertial.y = 0; }
		}
#endif // 0

		//ダッシュ慣性
		DecreaseInertial ( 0.5f, m_dashInertial );
		m_posChara += m_dashInertial * dir;

		//------------------------
		// 空中ヒット時落下補正
		acc.y += m_hitDrop;			//加速度に加える
		m_posChara.y += m_hitDrop;	//直接位置を補正する


		//------------------------
		// 被・剣撃対抗 時　水平補正
		P_Timer pTmrTK_On = m_pOther.lock ()->GetrBtlPrm().GetTmr_TaikouOn ();

		if ( pTmrTK_On->IsActive () )
		{
				//ダッシュ時特殊処理
				if ( m_vel.x > 0 )
				{
				}
			//自分（攻撃側）空中のみ
			if ( m_pExeChara.lock ()->IsJump () || m_pExeChara.lock ()->IsFloat () )
			{
					//正面方向を反転
					//m_vel.x *= -0.01f;
					m_vel.x = 0;

					//上下方向を無くす
					//m_vel.y = 0;
			}
		}

		//------------------------------
		//個別
		//------------------------------
		//レイナ
		P_ExeChara pSelf = m_pExeChara.lock ();
		if ( pSelf->GetCharaName() == CHARA_REINA )
		{
			if ( pSelf->IsNameAction ( U"ヴォルデーリャ成立1" ) )
			{
				UINT32 bIndex = pFrm->Index.Get ();
				if ( 3 < bIndex )
				{
					//距離別による移動量を設定
					vel.x = m_reina_od_vx;
				}
			}
		}


		//------------------------
		//計算種類で分岐
		CLC_ST clcSt = pFrm->Get_FP_B().CalcState.Get();
		switch ( clcSt )
		{
		case CLC_MAINTAIN: 	//持続
			m_acc = acc;

			m_vel.x += m_acc.x;		//加速度
			m_posChara.x += dir * m_vel.x;		//速度
			m_posChara.x += dir * m_inertial.x;		//慣性

			m_vel.y += m_acc.y;		//加速度
			m_posChara.y += m_vel.y;		//速度
			m_posChara.y += m_inertial.y;		//慣性

			break;

		case CLC_SUBSTITUDE:	//代入

			m_vel.x = vel.x;
			m_acc.x = acc.x;
			m_posChara.x += dir * m_vel.x;		//速度
			m_posChara.x += dir * m_inertial.x;		//慣性

			m_vg += m_g;
			m_vel.y = vel.y + m_vg;
			m_acc.y = acc.y;
			m_posChara.y += m_vel.y;		//速度
			m_posChara.y += m_inertial.y;		//慣性

			break;

		case CLC_ADD:	//加算

			m_vel.x += vel.x;
			m_acc.x += acc.x;
			m_posChara.x += dir * m_vel.x;		//速度
			m_posChara.x += dir * m_inertial.x;		//慣性

			m_vel.y += vel.y;
			m_acc.y += acc.y;
			m_posChara.y += m_vel.y;		//速度
			m_posChara.y += m_inertial.y;		//慣性

			break;

		default: break;
		}


		//---------------
		//相手からの反動(ノックバック)
		//◆ 自分・攻撃 -> 相手・くらい
		//自身が左位置のとき、自分が離れるのは左(負)方向
//		m_vel_recoil += dir * m_acc_recoil;
		m_vel_recoil += m_acc_recoil;		//向きはヒット時に相対位置で決める
		m_posChara.x += m_vel_recoil;
		m_vel_recoil *= 0.8f;	//Velは減衰
		if ( std::abs ( m_vel_recoil ) < 0.01f ) { m_vel_recoil = 0; } 

		m_acc_recoil = 0;		//accは初速のみ




		//剣撃対抗のみ(着地やアクション移行で終了しない)
		m_posChara.x += m_acc_Taikou;
		m_acc_Taikou *= 0.9f;	//Velは減衰
		if ( std::abs ( m_acc_Taikou ) < 0.01f ) { m_acc_Taikou = 0; }	

		if ( Is1P () )
		{
			DBGOUT_WND_F ( DBGOUT_2, U"m_chain_Taikou = {}"_fmt( m_chain_Taikou ) );
		}
#if 0
#endif // 0

		//---------------
		//画面端 (キャラ移動補正)
		float wall_L = (float)FIELD_EDGE + G_FTG()->GetWallLeft ();
		float wall_R = G_FTG()->GetWallRight () - (float)FIELD_EDGE;

		//壁より先には移動しない
		bool bWall_L = F;
		bool bWall_R = F;

		//左壁
		if ( m_posChara.x < wall_L )
		{
			m_posChara.x = wall_L;
			bWall_L = T;
		}
		//右壁
		if ( wall_R < m_posChara.x )
		{
			m_posChara.x = wall_R;
			bWall_R = T;
		}


		//1p2pの差が画面表示以上を超えたときは自分の位置を戻す
		float p1x = m_posChara.x;
		float p2x = m_pOther.lock ()->GetPos ().x;

		//差の絶対値
		float diff = std::abs ( p1x - p2x );

		if ( diff > GAME_WINDOW_WIDTH - FIELD_EDGE * 2 )
		{
			if ( PLAYER_ID_1 == m_playerID )
			{
				pSelf->BackPtX ();	//互いに位置を戻す
			}
			else if ( PLAYER_ID_2 == m_playerID )
			{
				pSelf->BackPtX ();
			}
		}


		//------------------------------------------------
		//演出・個別振動
		if ( ! m_tmrVib->IsActive () )
		{
			//スクリプトからの指定があるとき
			int32 vib = m_pFrame->Get_FP_S().Vibration_S.Get();
			if ( vib > 0 )
			{
				//開始
				m_tmrVib->Start ( vib );
				m_vib = 10.f;
			}
			else
			{
				//通常時
				m_vib = 0;
			}
		}
		else
		{
			//反転する
			m_vib *= -1;

			//終了時
			if ( m_tmrVib->IsLast () )
			{
				m_vib = 0;
			}
		}

		//-------------------------------------------------
		//ライフ関連

#if 0

		if ( GetPlayerID () == PLAYER_ID_2 )
		{
			//DBGOUT_WND_F ( DBGOUT_0, U"m_tmrWhiteDamage = {}"_fmt( m_tmrWhiteDamage->GetTime () ) );
		}

#endif // 0

		//白ダメージ回復
		if ( 0 < m_white_damage ) 
		{
			//タイマ
			if ( m_tmrWhiteDamage->IsActive () )
			{
				//稼働中は待機
			}
			else
			{
				//通常時、白ダメージ回復開始
				m_white_damage -= RecoveryWhiteDamage;
				m_life += RecoveryWhiteDamage;
			}
		}
		else if ( m_white_damage < 0 )
		{
			m_white_damage = 0; 
		}

		//赤ダメージ
		if (0 < m_red_damage)
		{
			m_red_damage -= RecoveryRedDamage_Time;
		}

		//----------------------------------------------------------
		// ゲージ関連
		
		//アクセルディジーズ	//ネガティブポイズン
		//アクセル値が低いとき、ライフの減少をもたらす
		if ( m_accel < 0 )
		{
			//ライフ残１０％補正
			if ( (float)LIFE_MAX * 0.1f < m_life )
			{
				m_life += m_accel / 100;
			}
		}

		//アクセル値が他ゲージに影響
		int32_t balance_recovery = 1 * m_accel / 100;


		//通常スタミナ値回復
		if ( m_recovering_stamina )
		{
			AddBalance ( balance_recovery );
		}

	}


	//◆フレーム毎１回処理
	//バトルパラメータにおける毎フレームの入力による動作
	void BtlParam::Move_Input ()
	{
#if 0

		if ( PLAYER_ID_1 == m_playerID )
		{
			//毎回のチェック
			UINT TrowInv = GetTmr_ThrowInv ()->GetTime ();
			DBGOUT_WND_F ( DBGOUT_3, U"投げ無敵:{}"_fmt ( TrowInv ) );

			UINT OfstCncl = GetTmr_OfstCncl ()->GetTime ();
			DBGOUT_WND_F ( DBGOUT_4, U"相殺キャンセル:{}"_fmt ( OfstCncl ) );
		}

#endif // 0
	}



	// 慣性の減少
	void BtlParam::DecreaseInertial ( float d, VEC2& inertial )
	{
		if ( inertial.x > 0 )
		{
			inertial.x -= d;
			if ( inertial.x < 0 ) { inertial.x = 0; }
		}
		else
		{
			inertial.x += d;
			if ( inertial.x > 0 ) { inertial.x = 0; }
		}

		if ( inertial.y > 0 )
		{
			inertial.y -= d;
			if ( inertial.y < 0 ) { inertial.y = 0; }
		}
		else
		{
			inertial.y += d;
			if ( inertial.y > 0 ) { inertial.y = 0; }
		}
	}

	//投げなど相手の位置をしていするとき、慣性をオフ
	void BtlParam::InertialOff ()
	{
		m_inertial = VEC2 ( 0, 0 );
		m_dashInertial = VEC2 ( 0, 0 ); 
		m_vel = VEC2 ( 0, 0 );
		m_acc = VEC2 ( 0, 0 );
		m_vg = 0;
	}

	void BtlParam::StopMove ()
	{
		m_vel = VEC2 ( 0, 0 );
		m_acc = VEC2 ( 0, 0 );
	}



	//着地
	void BtlParam::Landing ()
	{
		VEC2 pos = GetPos ();


		//位置が基準より下だったら
		if ( (float)PLAYER_BASE_Y < pos.y )
		{
			//着地条件のブランチを取得
			UINT indexAction = m_pExeChara.lock()->Check_TransitAction_Condition ( BRANCH_CONDITION::BRC_GRD );
			if ( NO_COMPLETE != indexAction )
			{
				Ground_Y ();	//位置関連

				EndAction ();	//パラメータ関連

				//自身を変更
				m_pExeChara.lock()->SetAction ( indexAction );	//遷移

				//特殊処理
				if ( m_pExeChara.lock()->IsNameAction ( U"着地" ) )
				{
					//投げ無敵
					m_tmrThrowInv->Start ( 10 );
				}
			}

			//位置が基準より下で立ち状態だったら
			if ( m_pSequence->Name.Is ( U"立ち" ) )
			{
				Ground_Y ();	//位置関連
			}
		}

		//位置が基準より上で立ち状態だったら
		if ( (float)PLAYER_BASE_Y > pos.y )
		{
			if ( m_pSequence->Name.Is  ( U"立ち" ) )
			{
				UINT32 indexAction = m_pChara->GetBehavior().GetSqcID ( U"落下" );
				m_pExeChara.lock()->SetAction ( indexAction );			//落下
			}
		}
	}


	//y位置リセット
	void BtlParam::Ground_Y ()
	{
		float x = m_posChara.x;
		float y = PLAYER_BASE_Y;
		SetPos ( VEC2 ( x, y ) );
		SetVel ( VEC2 ( 0, 0 ) );
		SetAcc ( VEC2 ( 0, 0 ) );
		SetVg ( 0 );
		SetG ( 0 );

		//空中ダッシュ回数リセット
		mn_AirDash = 0;
	}

	void BtlParam::BackMoveX ()
	{
		//向きによらず、相手から離れる方向
		VEC2 iPos = GetPos ();
		VEC2 ePos = m_pOther.lock ()->GetPos ();
		bool dirBack = true;

		//同値の場合は1P2Pで選別
		if ( iPos.x == ePos.x )
		{
			dirBack = ( m_playerID == PLAYER_ID_1 );
		}
		else
		{
			//互いの位置で補正方向を決定
			dirBack = ( iPos.x < ePos.x );
		}

		float x = iPos.x + 10 * ( dirBack ? -1.f : 1.f );
		float y = iPos.y;


		//画面端方向には移動しない
		//---------------
		//画面端 (キャラ移動補正)
		float wall_L = (float)FIELD_EDGE + G_FTG()->GetWallLeft ();
		float wall_R = G_FTG()->GetWallRight () - (float)FIELD_EDGE;
		//左壁
		if ( x < wall_L )
		{
			x = wall_L;
		}
		//右壁
		if ( wall_R < x )
		{
			x = wall_R;
		}
		//---------------


		SetPos ( VEC2 ( x, y ) );
	}

	//相手の方向を向く
	void BtlParam::LookOther ()
	{
		//振り向きチェック
		if ( ! IsLookOther () )
		{
			return; 
		}

		//強制振り向き
		LookOther_forced ();
	}
	
	//相手の方向を向く(強制)
	void BtlParam::LookOther_forced ()
	{
		//相手と位置xが同じ場合は向き持続
		VEC2 iPos = GetPos ();
		VEC2 ePos = m_pOther.lock ()->GetPos ();
		if ( iPos.x == ePos.x )
		{
			return;
		}

		//互いの位置で方向を決定
		SetDirRight ( iPos.x < ePos.x );
	}

	bool BtlParam::IsLookOther ()
	{
		//「振り向き」チェックする動作
		if ( m_pSequence->Name.Is ( U"立ち")		) { return T; }
		if ( m_pSequence->Name.Is ( U"前歩き")		) { return T; }
		if ( m_pSequence->Name.Is ( U"後歩き")		) { return T; }
//		if ( m_pSequence->Name.Is ( U"空中ダッシュ後落下")		) {	return T; }
		if ( m_pSequence->Name.Is ( U"着地")		) {	return T; }
		if ( m_pSequence->Name.Is ( U"勝利")		) {	return T; }
		if ( m_pSequence->Name.Is ( U"時間切れ敗北")		) {	return T; }
		if ( m_pSequence->Name.Is ( U"引分")		) {	return T; }
		if ( m_pSequence->Name.Is ( U"しゃがみ持続")	) { return T; }
#if 0						
		if ( m_pSequence>Name.Is ( U"ダメージ小")	) {	return T; }
		if ( m_pSequence>Name.Is ( U"空中やられ")	) {	return T; }
		if ( m_pSequence>Name.Is ( U"ダメージ大")	) {	return T; }
#endif // 0
		if ( m_pExeChara.lock()->IsDamaged () )
		{
			//持続になったフレームで振り向いてしまう
			//空中吹き飛び時　ループを防ぐ
			if ( m_pSequence->Name.Is ( U"手前に大きく吹き飛びダウン持続")	) {	return F; }
			else if ( m_pSequence->Name.Is ( U"吹き飛びダウン持続")	) {	return F; }
			else if ( m_pSequence->Name.Is ( U"吹き飛びダウン(追打なし)持続")	) {	return F; }
			else if ( m_pSequence->Name.Is ( U"大吹き飛びダウン持続")	) {	return F; }
			else if ( m_pSequence->Name.Is ( U"横吹き飛びダウン持続")	) {	return F; }
			else if ( m_pSequence->Name.Is ( U"横吹き飛びダウンすべり")	) {	return F; }
			else if ( m_pSequence->Name.Is ( U"真横吹き飛び(追打)_持続")	) {	return F; }
			else if ( m_pSequence->Name.Is ( U"垂直吹き飛びダウン持続")	) {	return F; }
			else if ( m_pSequence->Name.Is ( U"垂直吹き飛び(追打)_持続")	) {	return F; }
			
			//初回のみT
			if ( m_pFrame->Index.Is ( 0 ) )
			{
				return T;
			}
		} 

		if ( m_pSequence->Name.Is ( U"起き上がり")	) {	return T; }

		//特殊
		if ( m_pSequence->Name.Is ( U"桜花_超必殺技Aやられ")	) {	return T; }

		return F;
	}

	//------------------------------------------------------------------------
	//ゲージ類
	void BtlParam::AddLife ( int32_t n )
	{
		m_life += n;
		if ( m_life < 0 ) { m_life = 0; }
		if ( LIFE_MAX < m_life ) { m_life = LIFE_MAX; }
	}

	//加算後、最大最小値でチェック
	void BtlParam::AddBalance ( int32_t n )
	{
		m_balance += n;
		if ( m_balance < 0 ) { m_balance = 1; }
		if ( m_balance_max < m_balance ) { m_balance = m_balance_max; }
	}

	void BtlParam::AddMana ( int32_t n )
	{
		m_mana += n;
		if ( m_mana < 0 ) { m_mana = 1; }
		if ( MANA_MAX < m_mana ) { m_mana = MANA_MAX; }
	}

	void BtlParam::AddAccel ( int32_t n )
	{
		m_accel += n;
		if ( m_accel < ACCEL_MIN ) { m_accel = ACCEL_MIN; }
		if ( ACCEL_MAX < m_accel ) { m_accel = ACCEL_MAX; }
	}

	void BtlParam::DirZeroAccel ( int32_t n )
	{
		//方向
		if ( m_accel < 0 )
		{
			m_accel += n; 
			if ( 0 < m_accel ) { m_accel = 0; }
		}
		else
		{
			m_accel -= n; 
			if ( m_accel < 0 ) { m_accel = 0; }
		}
	}


	//-------------------------------------------------------------------
	// イベント

	//==========================================
	//◆ 相手・攻撃 → 自分・くらい
	// ダメージ確定後
	//くらい状態・ダメージ処理
	//==========================================
	void BtlParam::OnDamage ( int32_t damage )
	{
		//--------------------------------------------
		// ＜！＞　方向に注意
		//通常ダメージ：マイナスの値
		//回復		：プラスの値
		
		//--------------------------------------------
		//一旦白ダメージに蓄積
		
		//最大値より大きい時補正
		if ( m_life + damage < 0 )
		{
			m_white_damage += m_life;
			m_life = 0;
		}
		else
		{
			m_white_damage += - damage; 
			m_life += damage;
		}

		//回復のとき上限チェック
		if ( m_life + damage > LIFE_MAX )
		{
			m_life = LIFE_MAX;
			m_white_damage = 0;
		}
		
		//回復開始タイマ開始
		m_tmrWhiteDamage->Start ( RecoveryWhiteDamage_Time );
				

		//--------------------------------------------
		//赤ダメージに蓄積
		m_red_damage += - damage;
}


	void BtlParam::OnGuard ()
	{
		//ガードストップ
		UINT hitstop = HITSTOP_TIME;
		m_tmrHitstop->Start ( hitstop );		//ヒットストップの設定
	}


	//============================================================
	//相殺時 (自分：攻撃、相手：攻撃)
	void BtlParam::OnOffset_AA ()
	{
		OnOffset_Common ();

		//@info 自分の攻撃が相殺したときは、内部ヒット数が増加する
		++ m_hitNum;
	}

	//相殺時 (自分：攻撃、相手：相殺)
	void BtlParam::OnOffset_AO ()
	{
		OnOffset_Common ();

		//@info 自分の攻撃が相殺したときは、内部ヒット数が増加する
		++ m_hitNum;
	}

	//相殺時 (自分：相殺、相手：攻撃)
	void BtlParam::OnOffset_OA ()
	{
		OnOffset_Common ();

		//@info 自身が相殺判定で相手の攻撃を取ったとき、内部ヒット数は増加しない
		//		++ m_hitNum;
	}

	//相殺時共通
	void BtlParam::OnOffset_Common ()
	{
		m_clang = T;		//打合発生フラグ (終了はアクション終了時処理中)
		m_tmrHitstop->Start ( OFFSET_TIME );		//ヒットストップの設定
		HitPitchWaitStart ( OFFSET_TIME );

		//-------------------------------------------------
		//ノックバック処理		// 値は (float) = (int32_t)1/10
		float recoil_i = 0.1f * m_pFrame->Get_FP_B().Recoil_I.Get();
#if 0
		SetAccRecoil ( recoil_i );
#endif // 0

		//----------------------------------------------
		//最後に相手と逆向き修正
		float ox = m_pOther.lock()->GetPos ().x;
		float mx = GetPos ().x;

		//相手との位置で方向を決める(キャラ向きによらない)
		if ( mx != ox )
		{
			bool bPosLeft = mx < ox;	//自身が左位置のとき
			float dir = bPosLeft ? -1.f : 1.f;	//自分の向きによらず左方向

			//絶対値に符号(向き)を乗算
			float abs = std::abs ( recoil_i );
			float recoil_dir = dir * abs;

#if 0

			if ( GetPlayerID () == PLAYER_ID_1 )
			{
				//DBGOUT_WND_F ( DBGOUT_5, U"p1:recoil_i {} = {} * {}"_fmt ( recoil_dir, dir, abs ) );
			}
			if ( GetPlayerID () == PLAYER_ID_2 )
			{
				//DBGOUT_WND_F ( DBGOUT_6, U"p2:recoil_i {} = {} * {}"_fmt ( recoil_dir, dir, abs ) );
			}

#endif // 0

			//保存
			recoil_i = recoil_dir;
		}
		else
		{
			//同位置のときは向きは自分の向き
			float dir = m_dirRight ? -1.f : 1.f;

			//絶対値に符号(向き)を乗算
			float abs = std::abs ( recoil_i );
			float recoil_dir = dir * abs;

			//保存
			recoil_i = recoil_dir;
		}

		SetAccRecoil ( recoil_i );
	}
	//============================================================


	//==========================================
	//◆ 自分・攻撃 -> 相手・くらい
	//ヒット発生(攻撃成立側)
	//==========================================
	void BtlParam::OnHit ()
	{
		P_ExeChara pExeCh = m_pExeChara.lock();

		m_hitEst = T;		//攻撃成立フラグ

		//ヒットストップ
		UINT hitstop = HITSTOP_TIME;

		//技指定
		//桜花
		if ( pExeCh->GetCharaName () == CHARA_OUKA )
		{
			if ( m_pSequence->Name.Is ( U"鶍の嘴EX" ) )
			{
				hitstop += 10;
			}
		}
		//烈堂
		if ( pExeCh->GetCharaName () == CHARA_RETSUDOU )
		{
			if ( m_pSequence->Name.Is ( U"暁EX" ) )
			{
				if ( pExeCh->GetpScript ()->Index.Is ( 12 ) )
				{
					hitstop = 30;
				}
				else
				{
					hitstop = 2;
				}
			}
		}
		//ギャバダルガ
		if ( pExeCh->GetCharaName () == CHARA_GYAVADARUGA )
		{
			if ( m_pSequence->Name.Is ( U"波動" ) )
			{
				hitstop += 10;
			}
		}
		//月日星
		if ( pExeCh->GetCharaName() == CHARA_TSUKIHIBOSHI )
		{
			bool bA3 = pExeCh->IsNameAction ( U"超必殺技A3" );
			bool baA3 = pExeCh->IsNameAction ( U"空中超必殺技A3" );
			if ( bA3 || baA3 )
			{
				hitstop  = 2;
			}
			bool bA4 = pExeCh->IsNameAction ( U"超必殺技A4" );
			bool baA4 = pExeCh->IsNameAction ( U"空中超必殺技A4" );
			if ( bA4 || baA4 )
			{
				hitstop  += 10;
			}
		}

		//レイナ
		if ( pExeCh->GetCharaName() == CHARA_REINA )
		{
			bool bA = pExeCh->IsNameAction ( U"ヴォルデーリャ成立1" );
			if ( bA )
			{
				hitstop  = 1;
			}
		}

		//E0
		if ( pExeCh->GetCharaName() == CHARA_ENEMY_ZERO )
		{
			bool bA = pExeCh->IsNameAction ( U"超必殺技A1" );
			if ( bA )
			{
				hitstop  = 2;
			}
		}

		m_tmrHitstop->Start ( hitstop );		//ヒットストップの設定

//		m_tmrHitPitch->WaitStart ( hitstop );	//ヒット間隔のカウント
		//※ヒットストップ分を待機してからスタート
		HitPitchWaitStart ( hitstop );

		//同一アクション内ヒット数
		++ m_hitNum;

		//@info 連続ヒット数は常に加算し、ニュートラル状態で「相手(m_pOther)」の値を０に戻す
		// >>	"ExeChara_Special.cpp"
		// void ExeChara::SpecialAction ()

		//ガード時は加算しない

#if 0
		//連続ヒット数
		++ m_chainHitNum;
		m_pParam->UpdateIfMax_Chain ( m_playerID, m_chainHitNum );
#endif // 0
	}

	void BtlParam::IncChainHitNum ()
	{
		//連続ヒット数
		++ m_chainHitNum;
		m_pParam->GetPrmResult().UpdateIfMax_Chain ( m_playerID, m_chainHitNum );
	}

	void BtlParam::HitPitchWaitStart ( UINT time )
	{
		m_tmrHitPitch->Clear ();
		m_tmrHitPitch->WaitStart ( time );	//ヒット間隔のカウント
	}


	void BtlParam::CalcBalance ( P_Frame pFrm )
	{
		//バランス処理
		int32_t sb = pFrm->Get_FP_B().Balance_I.Get();
#if 0
		int32_t b = GetBalance ();
		b -= sb;
		SetBalance ( b );
#endif // 0
		AddBalance ( -sb );
	}


	//白ダメージ確定化(必殺技などによるダメージ確定化)
	void BtlParam::DecisionWhiteDamage ()
	{
		m_white_damage = 0;
	}


	//敗北処理
	void BtlParam::SetLose ()
	{
		m_white_damage = 0;
		m_life = 0;
	}

	//------------------------------------------------
	//ブレイクゲージ
	void BtlParam::BreakGauge ()
	{
		// 毎フレーム、ヒットストップ時も計算する
		
		const int32_t BR_MAX = 5000;		//最大
		//const int32_t BR_START = 2500;		//開始
		const int32_t BR_MIN = -5000;		//最小

		const int32_t BREAK_RECOVERY = 10;	//自然回復値[/F]
		//const int32_t BREAK_RECOVERY = 1;	//自然回復値[/F]
		const int32_t BREAK_RECOVERY_KEY = 100;	//能動回復値[回数]
		//const int32_t BREAK_TIME_PITCH = 10;	//赤ブレイク状態からカウント[/F]
		const int32_t BREAK_TIME_PITCH = 15;	//赤ブレイク状態からカウント[/F]
		//const int32_t BREAK_TIME_PITCH = 20;	//赤ブレイク状態からカウント[/F]

#if 0

		//終了チェック
		P_ExeChara pOhter = m_pOther.lock ();
		bool bOD = pOhter->IsOverdrive ();			//相手が超必殺のときOFF
		bool bDown = m_pExeChara.lock()->IsNameAction ( U"ダウン" );	//自身がダウン時にもOFF

		if ( bOD || bDown )
		{
			BreakReset ();
			return;
		}

#endif // 0


		//通常処理
		if ( m_bBreakHit )
		{ 
			m_bBreakHit = F; 
		}	//ヒット時は初回のみ
	

		//ブレイク状態
		if ( m_break < 0 )
		{
			//減算
			m_break -= BREAK_TIME_PITCH;

			//最小値まで減算したら、初期値に戻す
			if ( m_break < BR_MIN )
			{
				BreakReset ();
			}
			
			m_bBreakOn = F;	//初回オフ
		}
		//通常状態
		else
		{
			//開始状態
			if ( m_bBreak )
			{
				//入力
				P_CharaInput pInput = m_pExeChara.lock ()->GetpCharaInput ();

				//いずれかの入力があったら
				if ( pInput->PushSomething_Btl () )
				{
					//能動回復
					m_break += BREAK_RECOVERY_KEY;
				}

				//自然回復
				if ( m_break < BR_MAX )
				{
					m_break += BREAK_RECOVERY;
				}

				//回復しきったら初期値に戻す
				if ( BR_MAX <= m_break )
				{
					BreakReset ();

					//回復時にボーナス
					const int32_t BREAK_RECOVERY_BONUS = 1000;
					AddBalance ( BREAK_RECOVERY_BONUS );
				}
			}
		}
	}

	void BtlParam::BreakReset ()
	{
		m_break = BREAK_START;
		m_bBreak = F;
		m_bBreakOn = F;	//初回オフ
		m_bBreakHit = F;	//初回オフ
		m_breakPush = 0;	//初回オフ
		m_bBreakDisp = F;	//オフ
	}

	void BtlParam::AddBreak ( int32_t n )
	{
		m_break += n;
		if ( m_break < BREAK_MIN ) { m_break = BREAK_MIN; }
		if ( BREAK_MAX < m_break ) { m_break = BREAK_MAX; }
	}

	void BtlParam::AddBreakPush ( int32_t n )
	{
		m_breakPush += n;
	}


}

//namespace GAME

