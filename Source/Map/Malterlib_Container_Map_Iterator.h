// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NContainer::NPrivate
{
	template <typename t_CMap, EMapIteratorAccess t_Access, EMapIteratorFlags t_Flags>
	struct DMibEntryIterator TCMapIterator
	{
		using CMap = t_CMap;

	private:
		friend t_CMap;

		using CNodePublic = typename t_CMap::CNode;
		using CNodeDestructive = typename t_CMap::CNodeDestructive;
		using CKey = typename t_CMap::CKey;
		using CNodeHandle = typename t_CMap::CNodeHandle;

		using CUserData = TCConditional
			<
				t_Access == EMapIteratorAccess_Value
				, typename t_CMap::CUserData
				, TCConditional
				<
					t_Access == EMapIteratorAccess_Key
					, TCConditional<!!(t_Flags & EMapIteratorFlags_Destructive), CKey, CKey const>
					, TCConditional<!!(t_Flags & EMapIteratorFlags_Destructive), CNodeDestructive, CNodePublic>
				>
			>
		;
		using CMapQualified = NTraits::TCSetConst<t_CMap, !!(t_Flags & EMapIteratorFlags_Const)>;
		using CUserDataQualified = TCConditional<!!(t_Flags & EMapIteratorFlags_Const) && !(t_Flags & EMapIteratorFlags_Destructive), NTraits::TCAddConst<CUserData>, CUserData>;

	public: // NOLINT(malterlib-member-order): the public declarations use the private CKey, CNodeHandle, CMapQualified and CUserDataQualified
		TCMapIterator()
			requires (!(t_Flags & EMapIteratorFlags_Destructive))
		;

		TCMapIterator(DMibKeepsArgument CMapQualified &_Map)
			requires (!(t_Flags & EMapIteratorFlags_Destructive))
		;

		TCMapIterator(t_CMap &&_Map)
			requires (!!(t_Flags & EMapIteratorFlags_Destructive))
		;

		template <typename tf_CKey>
		TCMapIterator(DMibKeepsArgument CMapQualified &_Map, tf_CKey const &_Key)
			requires (!(t_Flags & EMapIteratorFlags_Reverse) && !(t_Flags & EMapIteratorFlags_Destructive))
		;

		TCMapIterator(TCMapIterator const &_iOther)
			requires (!(t_Flags & EMapIteratorFlags_Destructive))
		= default;

		TCMapIterator(TCMapIterator &&_iOther)
			requires (!!(t_Flags & EMapIteratorFlags_Destructive))
		;

		TCMapIterator(TCMapIterator const &_iOther)
			requires (!!(t_Flags & EMapIteratorFlags_Destructive))
		= delete;

		~TCMapIterator();

		TCMapIterator &operator = (TCMapIterator const &_iOther)
			requires (!(t_Flags & EMapIteratorFlags_Destructive))
		= default;
		TCMapIterator &operator = (TCMapIterator const &_iOther)
			requires (!!(t_Flags & EMapIteratorFlags_Destructive))
		= delete;

		TCMapIterator &operator = (TCMapIterator &&_iOther)
			requires (!!(t_Flags & EMapIteratorFlags_Destructive))
		;

		DMibGivesEntry TCMapIterator f_GetIterator() const
			requires (!(t_Flags & EMapIteratorFlags_Destructive))
		;

		TCMapIterator &operator = (DMibKeepsArgument CMapQualified &_Map)
			requires (!(t_Flags & EMapIteratorFlags_Destructive))
		;

		inline_medium umint f_GetLen() const;
		DMibKeepsEntries inline_medium void f_Next();
		DMibKeepsEntries inline_medium void f_Prev()
			requires (!!(t_Flags & EMapIteratorFlags_Bidirectional))
		;

		DMibRemovesEntries void f_Remove()
			requires (!(t_Flags & EMapIteratorFlags_Destructive))
		;

		DMibRemovesEntries CNodeHandle f_ExtractNode()
			requires (!!(t_Flags & EMapIteratorFlags_Destructive) && !!(t_Flags & EMapIteratorFlags_Bidirectional))
		;

		CKey const &f_GetKey() const
			requires (t_Access == EMapIteratorAccess_Value)
		;

		constexpr inline_always explicit operator bool () const;

		DMibReturnsReachable() inline_small CUserDataQualified *f_GetCurrent() const;
		DMibReturnsReachable() inline_small operator CUserDataQualified * () const;
		DMibReturnsReachable() inline_small CUserDataQualified *operator -> () const;

		DMibKeepsEntries inline_small void operator ++ ();
		DMibKeepsEntries inline_small void operator -- ()
			requires (!!(t_Flags & EMapIteratorFlags_Bidirectional))
		;

	private:
		using CValue = typename CNodePublic::CValue;
		using CAVLTree = typename t_CMap::CAVLTree;
		using CNodeCompare = typename t_CMap::CNodeCompare;

		typename CAVLTree::CIterator mp_Iter;
		CMapQualified *mp_pMap;
	};
}
