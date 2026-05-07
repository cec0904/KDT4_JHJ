#include "pch.h"
#include <vector>

// 버추얼 테이블

class CObj
{
public:
    CObj(const std::string& _Name, const int& _Hp)
        : m_Name(_Name)
        , m_Hp(_Hp)
    {

    }

    virtual ~CObj() = default;

public:
    virtual void OnReceiveEvent(int _Value, std::string _Name)
    {
        // 이거 상속 받으면 함수 포인터 호출


    }
    //m_Events.push_back({ _Obj, _Func });
    //virtual void AddEvent(CObj* _Obj, pEventFunc _Func) PURE;

    void DamageMessage(int _damage, std::string _Name)
    {
        m_Name = _Name;

        if (m_Hp <= 0)
        {
            m_Hp = 0;
        }

        std::cout << m_Name << " 가 공격을 받았습니다." << "[체력 :] " << m_Hp << std::endl;
        std::cout << std::endl;
    }

    void HalfHp(int _damage, std::string _Name)
    {
        m_Name = _Name;

        if (m_Hp <= 50)
        {
            std::cout << std::endl;
            std::cout << "================[경고!!!]================" << std::endl;
            std::cout << m_Name << " 의 체력이 50% 이하입니다." << "[체력 :] " << m_Hp << std::endl;
            std::cout << "================[경고!!!]================" << std::endl;
            std::cout << std::endl;
        }
    }

    void Dead(int _damage, std::string _Name)
    {
        m_Name = _Name;

        if (m_Hp <= 0)
        {
            m_Hp = 0;

            std::cout  << m_Name << "  죽었습니다." << "체력 : " << m_Hp << std::endl;
        }
    }

protected:
    std::string m_Name;
    int m_Hp = 100;

private:

};

typedef void(CObj::* pEventFunc)(int, std::string);

typedef struct tagEvent
{

    CObj* CallObj;
    pEventFunc func;

}EVENT;

class CPlayer : public CObj
{

public:
    CPlayer(std::string _Name)
        :CObj(_Name, 100)
        ,m_Exp(0)
    {

    }

    virtual ~CPlayer()
    {

    }

public:
    void AddEvent(CObj* _Obj, pEventFunc _Func)
    {
        m_Events.push_back({ _Obj, _Func });
    }

    void TakeDamage(int _Damage, std::string _Name)
    {
        m_Hp -= _Damage;

        for (auto& Event : m_Events)
        {
            (Event.CallObj->*Event.func)(_Damage, _Name);
        }
    }

    void OnReceiveEvent(int _Value, std::string _Name) override
    {
        const int iDamage = _Value;
        // 이거 상속 받으면 함수 포인터 호출
        std::cout << m_Name << "은 " << iDamage << " 데미지 를 줬습니다." << std::endl;

    }

protected:

private:
    int m_Exp;

    std::vector<EVENT> m_Events;
};

class CMonster : public CObj
{
public:
    CMonster(std::string _Name)
        :CObj(_Name, 100)
        ,m_Exp(30)
    {

    }

    virtual ~CMonster()
    {

    }

public:
    void AddEvent(CObj* _Obj, pEventFunc _Func)
    {
        m_Events.push_back({ _Obj, _Func });
    }

    void TakeDamage(int _Damage, std::string _Name)
    {
        m_Hp -= _Damage;

        for (auto& Event : m_Events)
        {
            (Event.CallObj->*Event.func)(_Damage, _Name);
        }
    }

    void OnReceiveEvent(int _Value, std::string _Name) override
    {
        // 이거 상속 받으면 함수 포인터 호출
        std::cout << m_Name << "은 " << _Value << " 데미지 를 줬습니다." << std::endl;

    }

    

protected:

private:
    int m_Exp = 30;

    // 피격을 맞았을 때 호출해줄 함수포인터 모음
    // 생각해봐야 할 것은?
    // 일반 함수는 호출할 함수 주소만 있으면 됬는데
    // 멤버 함수는 누가 이 함수를 호출할 지 필요하다...

    // 그럼 객체도 같이 넣어줘야 한다.
    std::vector<EVENT> m_Events;

};

int main()
{
    CPlayer Player("전사");
    CMonster Monster("슬라임");

    Monster.AddEvent(&Player, &CObj::OnReceiveEvent);

    Monster.AddEvent(&Monster, &CObj::DamageMessage);
    Monster.AddEvent(&Monster, &CObj::HalfHp);
    Monster.AddEvent(&Monster, &CObj::Dead);

    Player.AddEvent(&Monster, &CObj::OnReceiveEvent);

    Player.AddEvent(&Player, &CObj::DamageMessage);
    Player.AddEvent(&Player, &CObj::HalfHp);
    Player.AddEvent(&Player, &CObj::Dead);

    Monster.TakeDamage(10, "슬라임");
    Player.TakeDamage(30, "전사");
    Monster.TakeDamage(40, "슬라임");
    Player.TakeDamage(10, "전사");
    Monster.TakeDamage(30, "슬라임");
    Player.TakeDamage(40, "전사");
    Monster.TakeDamage(20, "슬라임");

    return 0;
}
