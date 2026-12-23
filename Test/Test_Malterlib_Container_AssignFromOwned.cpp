// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <Mib/Container/PackedMap>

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

		CStr m_Value;
		TCVector<CElement> m_Vector;
		TCMap<int, CElement> m_Map;
		TCLinkedList<CElement> m_List;
		TCPackedMap<int, CElement> m_PackedMap;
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

		DMibTestSuite("PackedMapMove")
		{
			TCPackedMap<int, CElement> Elements;
			Elements[1] = CElement(1);
			Elements[1].m_PackedMap[2] = CElement(2);

			Elements = fg_Move(Elements[1].m_PackedMap);

			DMibAssert(Elements.f_GetLen(), ==, 1);
			DMibExpect(Elements[2].m_Value, ==, CElement(2).m_Value);
		};

		DMibTestSuite("RegistryMove")
		{
			CRegistry Registry;
			Registry.f_ParseStr("Child\n{\n\tKey Value\n}\n");

			Registry = fg_Move(*Registry.f_GetChild("Child"));

			DMibExpect(Registry.f_GetValue("Key", ""), ==, "Value");
		};

		DMibTestSuite("RegistryCopy")
		{
			CRegistry Registry;
			Registry.f_ParseStr("Child\n{\n\tKey Value\n}\n");

			Registry = *Registry.f_GetChild("Child");

			DMibExpect(Registry.f_GetValue("Key", ""), ==, "Value");
		};

		DMibTestSuite("RegistrySetContents")
		{
			CRegistry Copied;
			Copied.f_ParseStr("Child\n{\n\tKey Value\n}\n");
			Copied.f_SetContents(*Copied.f_GetChild("Child"));
			DMibExpect(Copied.f_GetValue("Key", ""), ==, "Value");

			CRegistry Moved;
			Moved.f_ParseStr("Child\n{\n\tKey Value\n}\n");
			Moved.f_SetContents(fg_Move(*Moved.f_GetChild("Child")));
			DMibExpect(Moved.f_GetValue("Key", ""), ==, "Value");
		};

		DMibTestSuite("RegistryFromSibling")
		{
			using CUniqueRegistry = TCRegistry<CStr, CStr, ERegistryFlag_None>;

			auto fMake = []
				{
					CUniqueRegistry Registry;
					Registry.f_ParseStr("A\n{\n\tKey ValueA\n}\nB\n{\n\tKey ValueB\n}\n");
					return Registry;
				}
			;

			{
				DMibTestPath("Copy");
				CUniqueRegistry Registry = fMake();
				*Registry.f_GetChild("A") = *Registry.f_GetChild("B");
				DMibExpect(Registry.f_GetValue("B/Key", ""), ==, "ValueB");
				DMibExpect(Registry.f_GetChild("A"), ==, nullptr);
			}

			{
				DMibTestPath("Move");
				CUniqueRegistry Registry = fMake();
				*Registry.f_GetChild("A") = fg_Move(*Registry.f_GetChild("B"));
				DMibExpect(Registry.f_GetValue("B/Key", ""), ==, "ValueB");
				DMibExpect(Registry.f_GetChild("A"), ==, nullptr);
			}
		};

		DMibTestSuite("RegistryFromParent")
		{
			CRegistry Registry;
			Registry.f_ParseStr("Child\n{\n\tKey Value\n}\n");

			{
				DMibTestPath("Copy");
				Registry.f_GetChild("Child")->f_SetContents(Registry);
				DMibExpect(Registry.f_GetValue("Child/Child/Key", ""), ==, "Value");
			}

			{
				DMibTestPath("Move");
				Registry.f_GetChild("Child")->f_SetContents(fg_Move(Registry));
				DMibExpect(Registry.f_GetValue("Child/Child/Child/Key", ""), ==, "Value");
			}

			{
				DMibTestPath("MoveAssign");
				CRegistry Parent;
				Parent.f_ParseStr("Child\n{\n\tKey Value\n}\n");

				auto *pChild = Parent.f_GetChild("Child");
				*pChild = fg_Move(Parent);
				DMibExpect(pChild->f_GetValue("Child/Key", ""), ==, "Value");
			}

			{
				DMibTestPath("Unrelated");
				CRegistry Source;
				Source.f_ParseStr("Other\n{\n\tKey OtherValue\n}\n");

				Registry.f_GetChild("Child")->f_SetContents(Source);
				DMibExpect(Registry.f_GetValue("Child/Other/Key", ""), ==, "OtherValue");
				DMibExpect(Registry.f_GetChild("Child")->f_GetChild("Child"), ==, nullptr);
				DMibExpect(Source.f_GetValue("Other/Key", ""), ==, "OtherValue");
			}
		};

		DMibTestSuite("RegistryToItself")
		{
			CRegistry Registry;
			Registry.f_ParseStr("Child\n{\n\tKey Value\n}\n");

			auto &Alias = Registry;

			{
				DMibTestPath("Copy");
				Registry = Alias;
				DMibExpect(Registry.f_GetValue("Child/Key", ""), ==, "Value");
			}

			{
				DMibTestPath("Move");
				Registry = fg_Move(Alias);
				DMibExpect(Registry.f_GetValue("Child/Key", ""), ==, "Value");
			}
		};
	}

	DMibTestRegister(CContainerAssignFromOwned_Tests, Malterlib::Container);
}
