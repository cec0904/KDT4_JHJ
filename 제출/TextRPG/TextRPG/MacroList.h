#pragma once

#define STR_MAX 256
#define ARR_MAX 20
#define NO_INVEN -99

// Util
#define SAFE_DELETE(Ptr) if(Ptr != nullptr) {delete Ptr; Ptr = nullptr;}
#define ENUM_CLASS(EnumClass) static_cast<size_t>(EnumClass)

#define MSG_ERR_BOX(Message) MessageBox(nullptr, TEXT(Message), TEXT(Message), MB_ICONERROR | MB_OK); assert(0)

#define CHECK_DOWNCAST(PTR, TEXT) if (PTR == nullptr) {	MSG_ERR_BOX(TEXT "다운 캐스팅 실패!"); }

#define ATTACK_INDEX	ENUM_CLASS(ITEM_TYPE::ATTACK_ITEM) - 1
#define ARMOR_INDEX	ENUM_CLASS(ITEM_TYPE::ARMOR_ITEM) - 1

// Text
#define LOG "[LOG] : "

#define STD_ENDL std::cout << std::endl

#define LODING_TEXT(_LODING_TEXT) CConsoleMgr::Get()->Ready_Show_Londing_Animation(_LODING_TEXT);

#define PLAYER_LEVEL_EXP_MULTIPLIER 1.5f

//\033[0; 32m[예) 방어력 1이면, 2 데미지를 흡수]\033[0m"

#define ANSI_RED_TEXT(DESC) "\033[0;31m" DESC "\033[0m"
#define ANSI_GREEN_TEXT(DESC) "\033[0;32m" DESC "\033[0m"
#define ANSI_BLUE_TEXT(DESC) "\033[0;34m" DESC "\033[0m"