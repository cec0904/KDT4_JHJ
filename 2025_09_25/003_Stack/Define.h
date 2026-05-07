#pragma once
#define BEGIN(NAMESPACE) namespace NAMESPACE {
#define END }

#define INITSIZE 5

#define ERR_MSG_BOX(___TEXT) {MessageBoxA(NULL, ___TEXT, ___TEXT, MB_ICONERROR | MB_OK);}
