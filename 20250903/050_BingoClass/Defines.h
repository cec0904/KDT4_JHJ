#pragma once

#define NO_EVENT	0
#define EVENT		1
#define SAFE_DELETE(p) if(p == nullptr) {delete p; p = nullptr;}

typedef struct _tagBingoInfo
{
	int		iSelectValue = 0;
	int		iBingoCount = 0;
	int		iBingoCheckCount = 0;

	bool bIsOpen[5][5] =
	{
		false,
	};

	bool bIsBingo[12] =
	{
		false,
	};

	bool	bIsGameLoop = false;

}BINGOIFO, * pBINGO_INFO;