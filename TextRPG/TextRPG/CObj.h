#pragma once
class CObj 
{
public:
    virtual INT& GetArmor()
    {
        return m_Armor;
    }

    virtual void SetArmor(const INT& _Armor)
    {
        m_Armor = _Armor;
    }

    virtual void SetName(const std::string& _strName) PURE;
    virtual std::string& GetName() PURE;
    virtual void SetHp(const INT& _Hp) PURE;
    virtual INT& GetHp() PURE;
    virtual INT& GetAttack() PURE;
    virtual void SetAttack(const INT& _Att) PURE;
    virtual void SetMaxHp(const INT& _MaxHp) PURE;
    virtual INT& GetMaxHp() PURE;


protected:
	std::string m_Name = {};

	INT m_Hp;
	INT m_MaxHp;

	INT m_Attack;
	INT m_Armor;

private:

};

