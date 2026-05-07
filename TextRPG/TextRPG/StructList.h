#pragma once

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