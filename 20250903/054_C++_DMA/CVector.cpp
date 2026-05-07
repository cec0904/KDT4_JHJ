#include "pch.h"
#include "CVector.h"

BEGIN(JUNG)
    CVector::CVector()
    {
        m_AllocPtr = (int*)malloc(sizeof(INT) * 32);
        ZeroMemory(m_AllocPtr, sizeof(INT) * 32);
    }

    CVector::~CVector()
    {
        Release();
    }

    void CVector::Init(int _Value)
    {
        size_t vecSize = (_msize(m_AllocPtr) / sizeof(int));

        for (size_t xSize = 0; xSize < vecSize; ++xSize)
        {
            m_AllocPtr[xSize] = _Value;
        }
    }

    size_t CVector::Capacity()
    {
        size_t vecSize = (size_t)(_msize(m_AllocPtr) / sizeof(int));

        return vecSize;
    }

    size_t CVector::Size()
    {
        return m_Size;
    }

    void CVector::Sort()
    {
        for (int y = 0; y < m_Size - 1; ++y)
        {
            for (int x = 0; x < m_Size - 1 - y; ++x)
            {
                if (m_AllocPtr[x] > m_AllocPtr[x + 1])
                {
                    int temp = m_AllocPtr[x];
                    m_AllocPtr[x] = m_AllocPtr[x + 1];
                    m_AllocPtr[x + 1] = temp;
                }
            }
        }
    }

    void CVector::push_back(const int& _Value)
    {
        size_t vecNewCapacity = 0;
        size_t vecCheckCapacity = 0;

        size_t vecBeforeCapacity = Capacity();
        if ((m_Size >= vecBeforeCapacity))
        {
            // 용량이 부족하면 더 큰 메모리 할당

            vecCheckCapacity = Capacity();

            if (vecCheckCapacity == 0)
            {
                vecNewCapacity = 1;
            }
            else
            {
                vecNewCapacity = (Capacity() * 2);
            }

            int* vecNewBuffer = (int*)malloc(sizeof(int) * vecNewCapacity);

            if (m_AllocPtr != nullptr)
            {
                for (size_t i = 0; i < m_Size; ++i)
                {
                    vecNewBuffer[i] = m_AllocPtr[i];
                }

                // 기존 메모리 해제
                SAFE_DELETE(m_AllocPtr);
            }
            
            //복사
            m_AllocPtr = vecNewBuffer;
            SAFE_DELETE(vecNewBuffer);
        }

        // 새 요소 추가
        m_AllocPtr[m_Size] = _Value;
        ++m_Size;
    }

    size_t CVector::back()
    {
        size_t vecBackValue = m_AllocPtr[(m_Size - 1)];
        m_AllocPtr[(m_Size - 1)] = 0;

        --m_Size;

        return vecBackValue;
    }

    void CVector::Release()
    {
        SAFE_DELETE(m_AllocPtr);
        m_Size = 0;
    }
END

