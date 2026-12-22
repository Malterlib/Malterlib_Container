// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

using namespace NMib;
using namespace NMib::NContainer;
using namespace NMib::NStr;

namespace
{
	// An element owns containers of its own kind, so a container can be assigned from what one of its own elements owns
	struct CElement
	{
		CElement() = default;
		CElement(int _Value);
		CElement(CElement &&_Other) = default;
		CElement &operator = (CElement &&_Other) = default;

		CStr m_Value;
		TCVector<CElement> m_Vector;
		TCMap<int, CElement> m_Map;
		TCLinkedList<CElement> m_List;
	};

	CElement::CElement(int _Value)
		: m_Value("The value of this element, which needs an allocation of its own: {}"_f << _Value)
	{
	}

	struct CContainerAssignFromOwned_Tests : public NTest::CTest
	{
		void f_DoTests();
	};

	void CContainerAssignFromOwned_Tests::f_DoTests()
	{
		DMibTestSuite("VectorMove")
		{
			TCVector<CElement> Elements;
			Elements.f_Insert(CElement(1));
			Elements[0].m_Vector.f_Insert(CElement(2));
			Elements[0].m_Vector.f_Insert(CElement(3));

			Elements = fg_Move(Elements[0].m_Vector);

			DMibAssert(Elements.f_GetLen(), ==, 2);
			DMibExpect(Elements[0].m_Value, ==, CElement(2).m_Value);
			DMibExpect(Elements[1].m_Value, ==, CElement(3).m_Value);
		};

		DMibTestSuite("MapMove")
		{
			TCMap<int, CElement> Elements;
			Elements[1] = CElement(1);
			Elements[1].m_Map[2] = CElement(2);
			Elements[1].m_Map[3] = CElement(3);

			Elements = fg_Move(Elements[1].m_Map);

			DMibAssert(Elements.f_GetLen(), ==, 2);
			DMibExpect(Elements[2].m_Value, ==, CElement(2).m_Value);
			DMibExpect(Elements[3].m_Value, ==, CElement(3).m_Value);
		};

		DMibTestSuite("LinkedListMove")
		{
			TCLinkedList<CElement> Elements;
			Elements.f_Insert(CElement(1));
			Elements.f_GetFirst().m_List.f_Insert(CElement(2));

			Elements = fg_Move(Elements.f_GetFirst().m_List);

			DMibAssertFalse(Elements.f_IsEmpty());
			DMibExpect(Elements.f_GetFirst().m_Value, ==, CElement(2).m_Value);
		};
	}

	DMibTestRegister(CContainerAssignFromOwned_Tests, Malterlib::Container);
}
