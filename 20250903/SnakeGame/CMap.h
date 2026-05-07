#pragma once


class CMap
{
public:
	friend class CSnake;
public:
	static void Setting();
	static void Render();
	static void ClearMap();

	static std::vector<std::vector<CHAR>>& GetMap();

protected:

private:
	static std::vector<std::vector<CHAR>> vecMap;
};

