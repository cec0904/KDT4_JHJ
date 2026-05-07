#pragma once
class CBlock final
{
public:
	CBlock();
	~CBlock();

public:
	void	Setting();
	void	Ready_Block_Create();
	void	Ready_Rotation();

protected:

private:
	BLOCK_TYPE	m_eType = BLOCK_TYPE::NONE;
	DIRECTION	m_eDir = DIRECTION::NONE;
	POSTION		m_tPostion = {};

	char arrBlock[BLOCK_WIDTH][BLOCK_HEIGHT] = {};

};

