#pragma once
#include <vector>

typedef struct tagItem
{
public:
	tagItem()
	{

	}

	tagItem(const std::string& _strName
		, const ITEM_TYPE& _eItemType
		, const INT& _SellGold
		, const INT& _BuyGold
		, const std::string& _Desc
		, const INT& _iAtttack
		, const INT& _iDefense)
	{
		m_strName = _strName;
		m_eItemType = _eItemType;
		m_SellGold = _SellGold;
		m_BuyGold = _BuyGold;

		m_Desc = _Desc;

		m_iAttack = _iAtttack;
		m_iDefense = _iDefense;

	}

	virtual ~tagItem()
	{

	}

public:
	std::string		m_strName = {};
	ITEM_TYPE		m_eItemType = ITEM_TYPE::NONE;
	INT				m_SellGold = 0;
	INT				m_BuyGold = 0;

	std::string		m_Desc = {};

	INT				m_iAttack = 0;
	INT				m_iDefense = 0;
}ITEM;

typedef struct _tagGameData
{
public:
	// 이름
	char			m_Data_strName[STR_MAX] = {};

	// 최대체력
	INT				m_Data_MaxHp = 0;

	// 체력
	INT				m_Data_Hp = 0;

	// 공격력
	INT				m_Data_Attack = 0;

	// 방어력
	INT				m_Data_Armor = 0;

public:
	// 현재 장착하고 있는 아이템
	//ITEM				m_Data_PlayerEquip[2] = {};

	bool				m_Data_IsEquip[2] = {};

	// 돈
	UINT				m_Data_Money = 0;

public:
	// 현재 레벨
	UINT				m_Data_uiLevel = 0;

	// 최대 경험치 양
	UINT				m_Data_MaxExp = 0;

	// 현재 경험치 양
	UINT				m_Data_uiExp = 0;
}GAME_DATA;


typedef struct _tagITEM_DATA
{

	char m_ItemStr[STR_MAX] = {};

	ITEM_TYPE m_eItemType = ITEM_TYPE::NONE;

	INT				m_SellGold = 0;
	INT				m_BuyGold = 0;

	char			m_ItemStrDesc[STR_MAX] = {};

	INT				m_iAttack = 0;
	INT				m_iDefense = 0;

}ITEM_DATA;