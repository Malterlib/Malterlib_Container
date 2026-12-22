// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <Mib/Container/PackedMap>

using namespace NMib;
using namespace NMib::NContainer;
using namespace NMib::NStorage;
using namespace NMib::NStr;

namespace
{
	using CStaticAllocator = NMemory::TCAllocator_Static<4096>;

	struct CContainerMoveStaticAllocator_Tests : public NTest::CTest
	{
		void f_DoTests();
	};

	// The source ends before the result is read, and with it the storage inside its allocator
	template <typename tf_CContainer, typename tf_FFill, typename tf_FCheck>
	void fg_TestMove(tf_FFill const &_fFill, tf_FCheck const &_fCheck)
	{
		{
			DMibTestPath("Construct");
			TCUniquePointer<tf_CContainer> pSource = fg_Construct();
			_fFill(*pSource);
			tf_CContainer Destination(fg_Move(*pSource));
			DMibExpectTrue(pSource->f_IsEmpty());
			pSource.f_Clear();
			_fCheck(Destination);
		}

		{
			DMibTestPath("Assign");
			TCUniquePointer<tf_CContainer> pSource = fg_Construct();
			_fFill(*pSource);
			tf_CContainer Destination;
			_fFill(Destination);
			Destination = fg_Move(*pSource);
			DMibExpectTrue(pSource->f_IsEmpty());
			pSource.f_Clear();
			_fCheck(Destination);
		}
	}

	void CContainerMoveStaticAllocator_Tests::f_DoTests()
	{
		DMibTestSuite("Map")
		{
			using CMap = TCMap<CStr, CStr, CSort_Default, CStaticAllocator>;
			fg_TestMove<CMap>
				(
					[](CMap &o_Map)
					{
						o_Map["Key"] = "Value";
					}
					, [](CMap const &_Map)
					{
						DMibAssert(_Map.f_GetLen(), ==, 1);
						DMibExpect(*_Map.f_FindEqual("Key"), ==, CStr("Value"));
					}
				)
			;
		};

		DMibTestSuite("Set")
		{
			using CSet = TCSet<CStr, CSort_Default, CStaticAllocator>;
			fg_TestMove<CSet>
				(
					[](CSet &o_Set)
					{
						o_Set["Key"];
					}
					, [](CSet const &_Set)
					{
						DMibAssert(_Set.f_GetLen(), ==, 1);
						DMibExpect(_Set.f_FindEqual("Key"), !=, nullptr);
					}
				)
			;
		};

		DMibTestSuite("LinkedList")
		{
			using CList = TCLinkedList<CStr, CStaticAllocator>;
			fg_TestMove<CList>
				(
					[](CList &o_List)
					{
						o_List.f_Insert("Value");
					}
					, [](CList const &_List)
					{
						DMibAssertFalse(_List.f_IsEmpty());
						DMibExpect(_List.f_GetFirst(), ==, CStr("Value"));
					}
				)
			;
		};

		DMibTestSuite("PackedMap")
		{
			using CMap = TCPackedMap<CStr, CStr, CSort_Default, NMemory::TCAllocator_Static<16384>>;
			fg_TestMove<CMap>
				(
					[](CMap &o_Map)
					{
						o_Map["Key"] = "Value";
					}
					, [](CMap const &_Map)
					{
						DMibAssert(_Map.f_GetLen(), ==, 1);
						DMibExpect(*_Map.f_FindEqual("Key"), ==, CStr("Value"));
					}
				)
			;
		};
	}

	DMibTestRegister(CContainerMoveStaticAllocator_Tests, Malterlib::Container);
}
