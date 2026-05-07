#pragma once
BEGIN(JUNG)

	class CVector
	{
	public:
		CVector();
		virtual ~CVector();

		void	Init(int _Value);
		size_t	Capacity();
		size_t	Size();
		void	Sort();
		void	push_back(const int& _Value);
		size_t	back();
		void	Release();

		// 연산자도 사용자 정의가 가능하다.
		// 키워드는 operator 라는 키워드를 사용할 수 있다.
		int& operator[](int index)
		{
			return m_AllocPtr[index];
		}

		// 이렇게 하면 size_t 반환 가능하다.
		operator size_t()
		{
			return m_Size;
		}
	protected:

	private:
		int* m_AllocPtr = nullptr;
		size_t m_Size = 0;
	};
END

