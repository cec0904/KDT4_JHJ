#pragma once
#include "../050_BingoClass/Defines.h"

class CBingoMgr
{
public:
	static CBingoMgr& Get()
	{

		return m_Instance;
	}

public:
	void Ready_GameLoop();
	void Ready_BoardSetting();
	void Ready_Suffle();
	void Ready_CheckSystem();

	void Print_Board();
	void Set_InputValue();
	void Scan_BingoFlags();

	bool& GetIsGameLoop()
	{
		return BingoInfo.bIsGameLoop;
	}

	void SetIsGameLoop(bool _bLoop)
	{
		BingoInfo.bIsGameLoop = _bLoop;
	}

protected:

private:
	static CBingoMgr m_Instance;

	int		arrBingoBoard[5][5] = {};

	const	int ROW = 5;
	const	int COL = 5;

	const	int BINGO_BOARD_SIZE = 25;
	const	int BINGO_LENGTH = 12;

	BINGOIFO BingoInfo = {};
	
};

