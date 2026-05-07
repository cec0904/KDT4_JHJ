#include "pch.h"
#include <iostream>
#include <vector>

typedef void(*pEventFunction)(int, bool);

class CMonser
{
public:
    CMonser() = default;
    virtual ~CMonser() = default;
    
public:
    void AddEvent(pEventFunction _EventFunction)
    {
        vecHandles.push_back(_EventFunction);
    }

    void TakeDamage(int _Damage)
    {
        m_iHp -= _Damage;
        // 데미지 들어온 함수다.
        for (auto& Func : vecHandles)
        {
            Func(m_iHp, m_Dead);
        }
    }

    int& GetiAttack()
    {
        return m_iAttck;
    }

    int& GetiHp()
    {
        return m_iHp;
    }

protected:

private:
    int m_iHp = 100;
    int m_iAttck = 5;
    bool m_Dead = false;

    // void(*pEventHandler)(int)
    std::vector<pEventFunction> vecHandles;
};

class CPlayer
{
public:
    CPlayer() = default;
    virtual ~CPlayer() = default;

public:
    void AddEvent(pEventFunction _EventFunction)
    {
        vecHandles.push_back(_EventFunction);
    }

    void TakeDamage(int _Damage)
    {
        m_iHp -= _Damage;
        // 데미지 들어온 함수다.
        for (auto& Func : vecHandles)
        {
            Func(m_iHp, m_Dead);
        }
    }

    int& GetiAttack()
    {
        return m_iAttck;
    }

    int& GetiHp()
    {
        return m_iHp;
    }

protected:

private:
    int m_iHp = 100;
    int m_iAttck = 10;
    bool m_Dead = false;

    std::vector<pEventFunction> vecHandles;
};

void OnMonsterDamageMessage(int _Hp, bool _bIsDead)
{
    std::cout << "체력 : " << _Hp << " 몬스터가 공격을 받았습니다." << std::endl;
    std::cout << std::endl;
}

void OnMonsterDead(int _Hp, bool _bIsDead)
{
    if (_bIsDead == true)
    {
        return;
    }

    if (_Hp <= 0)
    {
        std::cout << "체력 : " << _Hp << " 몬스터가 죽었습니다." << std::endl;
        _bIsDead = true;
    }
}

void OnMonsterHalfHp(int _Hp, bool _bIsDead)
{
    if (_Hp <= 50)
    {
        std::cout << "체력 : " << _Hp << " 몬스터의 체력이 50% 이하입니다." << std::endl;
    }
}

void OnPlayerDamageMessage(int _Hp, bool _bIsDead)
{
    std::cout << "체력 : " << _Hp << " 플레이어가 공격을 받았습니다." << std::endl;
    std::cout << std::endl;
}

void OnPlayerDead(int _Hp, bool _bIsDead)
{
    if (_bIsDead == true)
    {
        return;
    }

    if (_Hp <= 0)
    {
        std::cout << "체력 : " << _Hp << " 플레이어가 죽었습니다." << std::endl;
        _bIsDead = true;
    }
}

void OnPlayerHalfHp(int _Hp, bool _bIsDead)
{
    if (_Hp <= 50)
    {
        std::cout << "체력 : " << _Hp << " 플레이어의 체력이 50% 이하입니다." << std::endl;
    }
}

int main()
{
    CMonser Orc;
    CPlayer Player;

    // 함수 등록
    Orc.AddEvent(OnMonsterDamageMessage);
    Orc.AddEvent(OnMonsterHalfHp);
    Orc.AddEvent(OnMonsterDead);

    // 플레이어 함수 등록
    Player.AddEvent(OnPlayerDamageMessage);
    Player.AddEvent(OnPlayerHalfHp);
    Player.AddEvent(OnPlayerDead);

    // 데미지 주기
    Orc.TakeDamage(Player.GetiAttack());

    Player.TakeDamage(Orc.GetiAttack());

    Orc.TakeDamage(Player.GetiAttack());

    Player.TakeDamage(Orc.GetiAttack());

    Orc.TakeDamage(Player.GetiAttack());

    Player.TakeDamage(Orc.GetiAttack());

    Orc.TakeDamage(Player.GetiAttack());

    Player.TakeDamage(Orc.GetiAttack());

    Orc.TakeDamage(Player.GetiAttack());

    Player.TakeDamage(Orc.GetiAttack());

    Orc.TakeDamage(Player.GetiAttack());

    Player.TakeDamage(Orc.GetiAttack());

    Orc.TakeDamage(Player.GetiAttack());

    Player.TakeDamage(Orc.GetiAttack());

    Orc.TakeDamage(Player.GetiAttack());
    return 0;
}
